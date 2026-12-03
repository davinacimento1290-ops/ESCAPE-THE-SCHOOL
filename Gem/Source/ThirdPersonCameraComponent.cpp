#include <SchoolGameplay/ThirdPersonCameraComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/Interface/Interface.h>
#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/MathUtils.h>

#include <AzFramework/Physics/PhysicsScene.h>
#include <AzFramework/Physics/Common/PhysicsSceneQueries.h>

#include <algorithm>
#include <cmath>

namespace SchoolGameplay
{
    AZ_COMPONENT_IMPL(ThirdPersonCameraComponent, "ThirdPersonCameraComponent", ThirdPersonCameraComponentTypeId);

    void ThirdPersonCameraComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<ThirdPersonCameraComponent, AZ::Component>()
                ->Version(3)
                ->Field("TargetEntity", &ThirdPersonCameraComponent::m_targetEntity)
                ->Field("Distance", &ThirdPersonCameraComponent::m_distance)
                ->Field("TargetHeight", &ThirdPersonCameraComponent::m_targetHeight)
                ->Field("PitchDegrees", &ThirdPersonCameraComponent::m_pitchDegrees)
                ->Field("Sensitivity", &ThirdPersonCameraComponent::m_sensitivity)
                ->Field("Smoothing", &ThirdPersonCameraComponent::m_smoothing)
                ->Field("CollisionRadius", &ThirdPersonCameraComponent::m_collisionRadius)
                ->Field("CollisionPadding", &ThirdPersonCameraComponent::m_collisionPadding)
                ->Field("MinimumDistance", &ThirdPersonCameraComponent::m_minDistance)
                ->Field("DistanceRecoverySpeed", &ThirdPersonCameraComponent::m_distanceRecoverySpeed);
        }
    }

    void ThirdPersonCameraComponent::Activate()
    {
        m_distance = std::max(m_distance, 0.1f);
        m_collisionRadius = std::max(m_collisionRadius, 0.01f);
        m_collisionPadding = std::max(m_collisionPadding, 0.0f);
        // Allow the camera to move almost onto the focus point if a wall is very close.
        // A fixed 0.35 m floor could otherwise keep the camera on the far side of a wall.
        m_minDistance = std::clamp(m_minDistance, 0.0f, m_distance);
        m_distanceRecoverySpeed = std::max(m_distanceRecoverySpeed, 0.1f);
        m_currentDistance = m_distance;
        m_pitchRadians = AZ::DegToRad(m_pitchDegrees);

        if (m_targetEntity.IsValid())
        {
            PlayerControlBus::Handler::BusConnect(m_targetEntity);
        }
        AZ::TickBus::Handler::BusConnect();
    }

    void ThirdPersonCameraComponent::Deactivate()
    {
        AZ::TickBus::Handler::BusDisconnect();
        PlayerControlBus::Handler::BusDisconnect();
    }

    void ThirdPersonCameraComponent::OnLookInput(const AZ::Vector2& delta)
    {
        m_yawRadians += delta.GetX() * m_sensitivity * AZ::DegToRad(1.0f);
        m_pitchRadians = std::clamp(
            m_pitchRadians - delta.GetY() * m_sensitivity * AZ::DegToRad(1.0f),
            AZ::DegToRad(-25.0f),
            AZ::DegToRad(55.0f));
    }

    void ThirdPersonCameraComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        if (deltaTime <= 0.0f || !m_targetEntity.IsValid())
        {
            return;
        }

        AZ::Transform targetTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            targetTransform, m_targetEntity, &AZ::TransformInterface::GetWorldTM);

        const AZ::Vector3 target =
            targetTransform.GetTranslation() + AZ::Vector3(0.0f, 0.0f, m_targetHeight);

        AZ::Transform cameraTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            cameraTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);
        const AZ::Vector3 currentPosition = cameraTransform.GetTranslation();

        const float orbitDistance = std::max(m_distance, m_minDistance);
        const float horizontalDistance = orbitDistance * std::cos(m_pitchRadians);
        const AZ::Vector3 offset(
            -std::sin(m_yawRadians) * horizontalDistance,
            -std::cos(m_yawRadians) * horizontalDistance,
            std::sin(m_pitchRadians) * orbitDistance);
        const AZ::Vector3 cameraDirection = offset / orbitDistance;

        // PhysX sphere casts test a volume, which is safer than a zero-width ray.
        // The first cast constrains the target-to-camera line of sight.
        auto castSafeDistance = [&](const AZ::Vector3& start, const AZ::Vector3& direction, float distance)
        {
            float safeDistance = distance;
            if (distance <= 0.001f)
            {
                return safeDistance;
            }

            if (auto* sceneInterface = AZ::Interface<AzPhysics::SceneInterface>::Get())
            {
                const AzPhysics::SceneHandle sceneHandle =
                    sceneInterface->GetSceneHandle(AzPhysics::DefaultPhysicsSceneName);

                if (sceneHandle != AzPhysics::InvalidSceneHandle)
                {
                    AzPhysics::ShapeCastRequest request =
                        AzPhysics::ShapeCastRequestHelpers::CreateSphereCastRequest(
                            m_collisionRadius,
                            AZ::Transform::CreateTranslation(start),
                            direction,
                            distance,
                            AzPhysics::SceneQuery::QueryType::StaticAndDynamic,
                            AzPhysics::CollisionGroup::All,
                            nullptr);

                    request.m_reportMultipleHits = true;
                    request.m_maxResults = 64;

                    const AzPhysics::SceneQueryHits hits =
                        sceneInterface->QueryScene(sceneHandle, &request);

                    for (const AzPhysics::SceneQueryHit& hit : hits.m_hits)
                    {
                        if (!hit.IsValid() || hit.m_entityId == m_targetEntity)
                        {
                            continue;
                        }

                        safeDistance = std::min(
                            safeDistance,
                            std::max(0.0f, hit.m_distance - m_collisionRadius - m_collisionPadding));
                    }
                }
            }
            return safeDistance;
        };

        const float safeOrbitDistance =
            castSafeDistance(target, cameraDirection, orbitDistance);
        const AZ::Vector3 orbitPosition = target + cameraDirection * safeOrbitDistance;

        // A second sweep checks the camera's actual movement path. This prevents
        // orbit rotation from cutting through the outside of a corner.
        AZ::Vector3 desiredPosition = orbitPosition;
        AZ::Vector3 path = desiredPosition - currentPosition;
        float pathLength = path.GetLength();
        bool pathBlocked = false;

        if (pathLength > 0.02f)
        {
            const AZ::Vector3 pathDirection = path / pathLength;
            const float safePathLength = castSafeDistance(currentPosition, pathDirection, pathLength);
            if (safePathLength < pathLength - 0.002f)
            {
                desiredPosition = currentPosition + pathDirection * safePathLength;
                pathBlocked = true;
            }
        }

        const bool retracting = safeOrbitDistance < m_currentDistance || pathBlocked;
        if (safeOrbitDistance < m_currentDistance)
        {
            m_currentDistance = safeOrbitDistance;
        }
        else
        {
            const float recoveryBlend = 1.0f - std::exp(-m_distanceRecoverySpeed * deltaTime);
            m_currentDistance += (safeOrbitDistance - m_currentDistance) * recoveryBlend;
        }

        if (!pathBlocked)
        {
            const float positionBlend = retracting
                ? 1.0f
                : 1.0f - std::exp(-m_smoothing * deltaTime);
            cameraTransform.SetTranslation(
                currentPosition + (desiredPosition - currentPosition) * positionBlend);
        }
        else
        {
            // Stop at the first safe point on the swept path instead of crossing the wall.
            cameraTransform.SetTranslation(desiredPosition);
        }

        const AZ::Quaternion yaw = AZ::Quaternion::CreateRotationZ(m_yawRadians);
        const AZ::Quaternion pitch = AZ::Quaternion::CreateRotationX(-m_pitchRadians);
        cameraTransform.SetRotation(yaw * pitch);

        AZ::TransformBus::Event(
            GetEntityId(), &AZ::TransformInterface::SetWorldTM, cameraTransform);
    }
}

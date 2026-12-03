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
                ->Version(2)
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
        m_minDistance = std::clamp(m_minDistance, 0.1f, m_distance);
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

        const float orbitDistance = std::max(m_distance, m_minDistance);
        const float horizontalDistance = orbitDistance * std::cos(m_pitchRadians);
        const AZ::Vector3 offset(
            -std::sin(m_yawRadians) * horizontalDistance,
            -std::cos(m_yawRadians) * horizontalDistance,
            std::sin(m_pitchRadians) * orbitDistance);
        const AZ::Vector3 cameraDirection = offset / orbitDistance;

        // Sweep a small sphere from the focus point to the desired camera position.
        // Unlike a line ray, the sphere accounts for the camera's near-field volume.
        float safeDistance = orbitDistance;
        if (auto* sceneInterface = AZ::Interface<AzPhysics::SceneInterface>::Get())
        {
            const AzPhysics::SceneHandle sceneHandle =
                sceneInterface->GetSceneHandle(AzPhysics::DefaultPhysicsSceneName);

            if (sceneHandle != AzPhysics::InvalidSceneHandle)
            {
                AzPhysics::ShapeCastRequest request =
                    AzPhysics::ShapeCastRequestHelpers::CreateSphereCastRequest(
                        m_collisionRadius,
                        AZ::Transform::CreateTranslation(target),
                        cameraDirection,
                        orbitDistance,
                        AzPhysics::SceneQuery::QueryType::StaticAndDynamic,
                        AzPhysics::CollisionGroup::All,
                        nullptr);

                // Multiple hits allow the player's own character controller to be ignored
                // while still finding a wall or prop farther along the same sweep.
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

        safeDistance = std::clamp(safeDistance, m_minDistance, orbitDistance);

        // Retract immediately when an obstruction appears so the camera cannot ease
        // through the wall. Restore the preferred distance gradually after it clears.
        const bool retracting = safeDistance < m_currentDistance;
        if (retracting)
        {
            m_currentDistance = safeDistance;
        }
        else
        {
            const float recoveryBlend = 1.0f - std::exp(-m_distanceRecoverySpeed * deltaTime);
            m_currentDistance += (safeDistance - m_currentDistance) * recoveryBlend;
        }

        const AZ::Vector3 desiredPosition = target + cameraDirection * m_currentDistance;

        AZ::Transform cameraTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            cameraTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);

        const AZ::Vector3 currentPosition = cameraTransform.GetTranslation();
        const float positionBlend = retracting
            ? 1.0f
            : 1.0f - std::exp(-m_smoothing * deltaTime);
        cameraTransform.SetTranslation(
            currentPosition + (desiredPosition - currentPosition) * positionBlend);

        // Camera local +Y faces the target; rotate around world up, then apply pitch.
        const AZ::Quaternion yaw = AZ::Quaternion::CreateRotationZ(m_yawRadians);
        const AZ::Quaternion pitch = AZ::Quaternion::CreateRotationX(-m_pitchRadians);
        cameraTransform.SetRotation(yaw * pitch);

        AZ::TransformBus::Event(
            GetEntityId(), &AZ::TransformInterface::SetWorldTM, cameraTransform);
    }
}

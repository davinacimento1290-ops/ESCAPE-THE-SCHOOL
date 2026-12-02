#include <SchoolGameplay/ThirdPersonCameraComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/Math/Quaternion.h>
#include <AzCore/Math/MathUtils.h>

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
                ->Version(1)
                ->Field("TargetEntity", &ThirdPersonCameraComponent::m_targetEntity)
                ->Field("Distance", &ThirdPersonCameraComponent::m_distance)
                ->Field("TargetHeight", &ThirdPersonCameraComponent::m_targetHeight)
                ->Field("PitchDegrees", &ThirdPersonCameraComponent::m_pitchDegrees)
                ->Field("Sensitivity", &ThirdPersonCameraComponent::m_sensitivity)
                ->Field("Smoothing", &ThirdPersonCameraComponent::m_smoothing);
        }
    }

    void ThirdPersonCameraComponent::Activate()
    {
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

        const float horizontalDistance = m_distance * std::cos(m_pitchRadians);
        const AZ::Vector3 offset(
            -std::sin(m_yawRadians) * horizontalDistance,
            -std::cos(m_yawRadians) * horizontalDistance,
            std::sin(m_pitchRadians) * m_distance);

        AZ::Transform cameraTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            cameraTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);

        const AZ::Vector3 currentPosition = cameraTransform.GetTranslation();
        const AZ::Vector3 desiredPosition = target + offset;
        const float blend = 1.0f - std::exp(-m_smoothing * deltaTime);
        cameraTransform.SetTranslation(currentPosition + (desiredPosition - currentPosition) * blend);

        // Camera local +Y faces the target; rotate around world up, then pitch downward.
        const AZ::Quaternion yaw = AZ::Quaternion::CreateRotationZ(m_yawRadians);
        const AZ::Quaternion pitch = AZ::Quaternion::CreateRotationX(-m_pitchRadians);
        cameraTransform.SetRotation(yaw * pitch);

        AZ::TransformBus::Event(
            GetEntityId(), &AZ::TransformInterface::SetWorldTM, cameraTransform);
    }
}

#include <SchoolGameplay/PlayerMovementComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Component/TransformBus.h>

#include <algorithm>
#include <cmath>

namespace SchoolGameplay
{
    AZ_COMPONENT_IMPL(PlayerMovementComponent, "PlayerMovementComponent", PlayerMovementComponentTypeId);

    void PlayerMovementComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<PlayerMovementComponent, AZ::Component>()
                ->Version(1)
                ->Field("CameraEntity", &PlayerMovementComponent::m_cameraEntity)
                ->Field("WalkSpeed", &PlayerMovementComponent::m_walkSpeed)
                ->Field("SprintSpeed", &PlayerMovementComponent::m_sprintSpeed);
        }
    }

    void PlayerMovementComponent::Activate()
    {
        PlayerControlBus::Handler::BusConnect(GetEntityId());
        AZ::TickBus::Handler::BusConnect();
    }

    void PlayerMovementComponent::Deactivate()
    {
        AZ::TickBus::Handler::BusDisconnect();
        PlayerControlBus::Handler::BusDisconnect();
        m_moveInput = AZ::Vector2::CreateZero();
        m_sprinting = false;
    }

    void PlayerMovementComponent::OnMoveInput(const AZ::Vector2& value)
    {
        m_moveInput.Set(
            std::clamp(value.GetX(), -1.0f, 1.0f),
            std::clamp(value.GetY(), -1.0f, 1.0f));
    }

    void PlayerMovementComponent::OnSprintInput(bool pressed)
    {
        m_sprinting = pressed;
    }

    void PlayerMovementComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        if (deltaTime <= 0.0f || m_moveInput.GetLengthSq() < 0.0001f)
        {
            return;
        }

        AZ::Transform playerTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            playerTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);

        AZ::Vector3 forward = playerTransform.GetBasisY();
        AZ::Vector3 right = playerTransform.GetBasisX();

        if (m_cameraEntity.IsValid())
        {
            AZ::Transform cameraTransform = AZ::Transform::CreateIdentity();
            AZ::TransformBus::EventResult(
                cameraTransform, m_cameraEntity, &AZ::TransformInterface::GetWorldTM);
            forward = cameraTransform.GetBasisY();
            right = cameraTransform.GetBasisX();
        }

        // Keep movement on the ground plane; camera pitch must not make the player fly.
        forward.SetZ(0.0f);
        right.SetZ(0.0f);
        forward.NormalizeSafe();
        right.NormalizeSafe();

        AZ::Vector3 direction =
            right * m_moveInput.GetX() + forward * m_moveInput.GetY();

        const float directionLengthSq = direction.GetLengthSq();
        if (directionLengthSq < 0.0001f)
        {
            return;
        }
        if (directionLengthSq > 1.0f)
        {
            direction.NormalizeSafe();
        }

        const float speed = m_sprinting ? m_sprintSpeed : m_walkSpeed;
        const AZ::Vector3 nextPosition =
            playerTransform.GetTranslation() + direction * (speed * deltaTime);

        // Face the direction of travel. O3DE uses +Z as the up axis.
        const float yaw = std::atan2(direction.GetX(), direction.GetY());
        playerTransform.SetTranslation(nextPosition);
        playerTransform.SetRotation(AZ::Quaternion::CreateRotationZ(yaw));

        AZ::TransformBus::Event(
            GetEntityId(), &AZ::TransformInterface::SetWorldTM, playerTransform);
    }
}

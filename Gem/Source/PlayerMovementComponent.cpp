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
                ->Version(2)
                ->Field("CameraEntity", &PlayerMovementComponent::m_cameraEntity)
                ->Field("WalkSpeed", &PlayerMovementComponent::m_walkSpeed)
                ->Field("SprintSpeed", &PlayerMovementComponent::m_sprintSpeed)
                ->Field("StealthSpeed", &PlayerMovementComponent::m_stealthSpeed)
                ->Field("MaxStamina", &PlayerMovementComponent::m_maxStamina)
                ->Field("Stamina", &PlayerMovementComponent::m_stamina)
                ->Field("SprintDrainPerSecond", &PlayerMovementComponent::m_sprintDrainPerSecond)
                ->Field("StaminaRecoveryPerSecond", &PlayerMovementComponent::m_staminaRecoveryPerSecond);
        }
    }

    void PlayerMovementComponent::Activate()
    {
        m_maxStamina = AZStd::GetMax(m_maxStamina, 0.1f);
        m_stamina = AZStd::GetClamp(m_stamina, 0.0f, m_maxStamina);
        m_walkSpeed = AZStd::GetMax(m_walkSpeed, 0.0f);
        m_sprintSpeed = AZStd::GetMax(m_sprintSpeed, 0.0f);
        m_stealthSpeed = AZStd::GetMax(m_stealthSpeed, 0.0f);
        m_sprintDrainPerSecond = AZStd::GetMax(m_sprintDrainPerSecond, 0.0f);
        m_staminaRecoveryPerSecond = AZStd::GetMax(m_staminaRecoveryPerSecond, 0.0f);
        PlayerControlBus::Handler::BusConnect(GetEntityId());
        AZ::TickBus::Handler::BusConnect();
    }

    void PlayerMovementComponent::Deactivate()
    {
        AZ::TickBus::Handler::BusDisconnect();
        PlayerControlBus::Handler::BusDisconnect();
        m_moveInput = AZ::Vector2::CreateZero();
        m_sprinting = false;
        m_stealthMoving = false;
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

    void PlayerMovementComponent::OnStealthMoveInput(bool pressed)
    {
        m_stealthMoving = pressed;
    }

    void PlayerMovementComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        if (deltaTime <= 0.0f)
        {
            return;
        }

        const bool hasMovementInput = m_moveInput.GetLengthSq() >= 0.0001f;
        const bool sprintingThisFrame =
            m_sprinting && !m_stealthMoving && hasMovementInput && m_stamina > 0.0f;

        if (sprintingThisFrame)
        {
            m_stamina = AZStd::GetMax(0.0f, m_stamina - m_sprintDrainPerSecond * deltaTime);
        }
        else
        {
            m_stamina = AZStd::GetMin(
                m_maxStamina, m_stamina + m_staminaRecoveryPerSecond * deltaTime);
        }

        if (!hasMovementInput)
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

        float speed = m_walkSpeed;
        if (m_stealthMoving)
        {
            speed = m_stealthSpeed;
        }
        else if (sprintingThisFrame)
        {
            speed = m_sprintSpeed;
        }

        const AZ::Vector3 nextPosition =
            playerTransform.GetTranslation() + direction * (speed * deltaTime);

        const float yaw = std::atan2(direction.GetX(), direction.GetY());
        playerTransform.SetTranslation(nextPosition);
        playerTransform.SetRotation(AZ::Quaternion::CreateRotationZ(yaw));

        AZ::TransformBus::Event(
            GetEntityId(), &AZ::TransformInterface::SetWorldTM, playerTransform);
    }
}

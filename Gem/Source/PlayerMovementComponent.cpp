#include <SchoolGameplay/PlayerMovementComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzCore/Component/TransformBus.h>
#include <AzCore/Math/Quaternion.h>
#include <AzFramework/Physics/CharacterBus.h>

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
                ->Version(3)
                ->Field("CameraEntity", &PlayerMovementComponent::m_cameraEntity)
                ->Field("WalkSpeed", &PlayerMovementComponent::m_walkSpeed)
                ->Field("SprintSpeed", &PlayerMovementComponent::m_sprintSpeed)
                ->Field("StealthSpeed", &PlayerMovementComponent::m_stealthSpeed)
                ->Field("MaxStamina", &PlayerMovementComponent::m_maxStamina)
                ->Field("Stamina", &PlayerMovementComponent::m_stamina)
                ->Field("SprintDrainPerSecond", &PlayerMovementComponent::m_sprintDrainPerSecond)
                ->Field("StaminaRecoveryPerSecond", &PlayerMovementComponent::m_staminaRecoveryPerSecond)
                ->Field("Gravity", &PlayerMovementComponent::m_gravity)
                ->Field("TerminalFallSpeed", &PlayerMovementComponent::m_terminalFallSpeed);
        }
    }

    void PlayerMovementComponent::Activate()
    {
        m_maxStamina = std::max(m_maxStamina, 0.1f);
        m_stamina = std::clamp(m_stamina, 0.0f, m_maxStamina);
        m_walkSpeed = std::max(m_walkSpeed, 0.0f);
        m_sprintSpeed = std::max(m_sprintSpeed, 0.0f);
        m_stealthSpeed = std::max(m_stealthSpeed, 0.0f);
        m_sprintDrainPerSecond = std::max(m_sprintDrainPerSecond, 0.0f);
        m_staminaRecoveryPerSecond = std::max(m_staminaRecoveryPerSecond, 0.0f);
        m_gravity = std::max(m_gravity, 0.0f);
        m_terminalFallSpeed = std::max(m_terminalFallSpeed, 1.0f);
        m_verticalVelocity = 0.0f;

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
        m_verticalVelocity = 0.0f;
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

        bool hasCharacterController = false;
        Physics::CharacterRequestBus::EventResult(
            hasCharacterController, GetEntityId(), &Physics::CharacterRequests::IsPresent);

        // Do not silently fall back to transform teleportation. The player entity must
        // contain the O3DE PhysX Character Controller component.
        if (!hasCharacterController)
        {
            return;
        }

        const bool hasMovementInput = m_moveInput.GetLengthSq() >= 0.0001f;
        const bool sprintingThisFrame =
            m_sprinting && !m_stealthMoving && hasMovementInput && m_stamina > 0.0f;

        if (sprintingThisFrame)
        {
            m_stamina = std::max(0.0f, m_stamina - m_sprintDrainPerSecond * deltaTime);
        }
        else
        {
            m_stamina = std::min(
                m_maxStamina, m_stamina + m_staminaRecoveryPerSecond * deltaTime);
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

        AZ::Vector3 direction = AZ::Vector3::CreateZero();
        if (hasMovementInput)
        {
            direction = right * m_moveInput.GetX() + forward * m_moveInput.GetY();
            const float directionLengthSq = direction.GetLengthSq();
            if (directionLengthSq > 1.0f)
            {
                direction.NormalizeSafe();
            }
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

        const AZ::Vector3 horizontalDisplacement = direction * (speed * deltaTime);

        // The PhysX character controller is kinematic, so gravity is applied as
        // vertical displacement and collision resolution is delegated to PhysX.
        m_verticalVelocity = std::max(
            -m_terminalFallSpeed, m_verticalVelocity - m_gravity * deltaTime);
        const float requestedVerticalDisplacement = m_verticalVelocity * deltaTime;

        const AZ::Vector3 previousPosition = playerTransform.GetTranslation();
        const AZ::Vector3 requestedDisplacement(
            horizontalDisplacement.GetX(),
            horizontalDisplacement.GetY(),
            requestedVerticalDisplacement);

        Physics::CharacterRequestBus::Event(
            GetEntityId(), &Physics::CharacterRequests::Move, requestedDisplacement, deltaTime);

        AZ::Transform movedTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            movedTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);
        const float actualVerticalDisplacement =
            movedTransform.GetTranslation().GetZ() - previousPosition.GetZ();

        // If PhysX blocks requested vertical motion, treat it as floor/ceiling contact
        // and clear the accumulated falling velocity.
        const bool blockedDownwardMotion =
            requestedVerticalDisplacement < -0.0001f &&
            actualVerticalDisplacement > requestedVerticalDisplacement + 0.002f;
        const bool blockedUpwardMotion =
            requestedVerticalDisplacement > 0.0001f &&
            actualVerticalDisplacement < requestedVerticalDisplacement - 0.002f;
        if (blockedDownwardMotion || blockedUpwardMotion)
        {
            m_verticalVelocity = 0.0f;
        }

        if (direction.GetLengthSq() >= 0.0001f)
        {
            const float yaw = std::atan2(direction.GetX(), direction.GetY());
            Physics::CharacterRequestBus::Event(
                GetEntityId(),
                &Physics::CharacterRequests::SetRotation,
                AZ::Quaternion::CreateRotationZ(yaw));
        }
    }
}

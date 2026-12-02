#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Math/Vector2.h>
#include <AzCore/Component/EntityId.h>

#include <SchoolGameplay/PlayerControlBus.h>
#include <SchoolGameplay/SchoolGameplayTypeIds.h>

namespace SchoolGameplay
{
    //! Camera-relative third-person locomotion controller.
    //! Collision/grounding is intentionally delegated to the configured PhysX character
    //! controller in the level; this component owns input interpretation and locomotion intent.
    class PlayerMovementComponent final
        : public AZ::Component
        , private AZ::TickBus::Handler
        , private PlayerControlBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(PlayerMovementComponent);

        static void Reflect(AZ::ReflectContext* context);

        void Activate() override;
        void Deactivate() override;

    private:
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;
        void OnMoveInput(const AZ::Vector2& value) override;
        void OnSprintInput(bool pressed) override;

        AZ::EntityId m_cameraEntity;
        AZ::Vector2 m_moveInput = AZ::Vector2::CreateZero();
        float m_walkSpeed = 2.2f;
        float m_sprintSpeed = 4.1f;
        bool m_sprinting = false;
    };
}

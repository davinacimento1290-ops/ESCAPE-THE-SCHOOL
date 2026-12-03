#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Component/EntityId.h>

#include <SchoolGameplay/PlayerControlBus.h>
#include <SchoolGameplay/SchoolGameplayTypeIds.h>

namespace SchoolGameplay
{
    //! Smoothed third-person orbit camera with two PhysX sphere-cast obstruction checks.
    //! Attach to the active camera entity and assign the player entity as TargetEntity.
    class ThirdPersonCameraComponent final
        : public AZ::Component
        , private AZ::TickBus::Handler
        , private PlayerControlBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(ThirdPersonCameraComponent);

        static void Reflect(AZ::ReflectContext* context);

        void Activate() override;
        void Deactivate() override;

    private:
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;
        void OnLookInput(const AZ::Vector2& delta) override;

        AZ::EntityId m_targetEntity;
        float m_distance = 4.2f;
        float m_targetHeight = 1.45f;
        float m_pitchDegrees = 12.0f;
        float m_sensitivity = 0.18f;
        float m_smoothing = 10.0f;
        float m_collisionRadius = 0.20f;
        float m_collisionPadding = 0.12f;
        float m_minDistance = 0.05f;
        float m_distanceRecoverySpeed = 5.0f;

        float m_currentDistance = 4.2f;
        float m_yawRadians = 0.0f;
        float m_pitchRadians = 0.0f;
    };
}

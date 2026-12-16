#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Component/TickBus.h>
#include <AzCore/Math/Vector3.h>
#include <AzCore/std/string/string.h>

#include <SchoolGameplay/SchoolGameplayTypeIds.h>

namespace SchoolGameplay
{
    //! Converts the player's measured world-space locomotion into EMotionFX AnimGraph parameters.
    //! Place this on the same entity as the EMotionFX Actor and AnimGraph components.
    class PlayerAnimationComponent final
        : public AZ::Component
        , private AZ::TickBus::Handler
    {
    public:
        AZ_COMPONENT_DECL(PlayerAnimationComponent);

        static void Reflect(AZ::ReflectContext* context);
        void Activate() override;
        void Deactivate() override;

    private:
        void OnTick(float deltaTime, AZ::ScriptTimePoint time) override;

        AZ::Vector3 m_previousPosition = AZ::Vector3::CreateZero();
        bool m_hasPreviousPosition = false;
        float m_speed = 0.0f;
        float m_sprintThreshold = 3.0f;
        float m_stealthThreshold = 1.5f;
        float m_movementEpsilon = 0.08f;

        AZStd::string m_speedParameter = "Speed";
        AZStd::string m_movingParameter = "IsMoving";
        AZStd::string m_sprintingParameter = "IsSprinting";
        AZStd::string m_stealthParameter = "IsStealth";
    };
}

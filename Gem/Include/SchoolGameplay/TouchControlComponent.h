#pragma once

#include <AzCore/Component/Component.h>
#include <AzCore/Component/EntityId.h>
#include <AzCore/Math/Vector2.h>
#include <AzCore/std/containers/array.h>

#include <AzFramework/Input/Events/InputChannelEventListener.h>

#include <SchoolGameplay/PlayerControlBus.h>
#include <SchoolGameplay/SchoolGameplayTypeIds.h>

namespace SchoolGameplay
{
    //! Routes Android multi-touch channels into the player control bus.
    //! Left-side drag = virtual movement stick; right-side drag = camera look.
    //! Two reserved lower-right touch zones provide sprint and stealth holds.
    class TouchControlComponent final
        : public AZ::Component
        , private AzFramework::InputChannelEventListener
    {
    public:
        AZ_COMPONENT_DECL(TouchControlComponent);

        TouchControlComponent();
        static void Reflect(AZ::ReflectContext* context);

        void Activate() override;
        void Deactivate() override;

    private:
        enum class TouchZone : AZ::u8
        {
            Unassigned,
            Movement,
            Camera,
            Sprint,
            Stealth
        };

        struct TouchState
        {
            bool m_active = false;
            TouchZone m_zone = TouchZone::Unassigned;
            AZ::Vector2 m_origin = AZ::Vector2::CreateZero();
            AZ::Vector2 m_last = AZ::Vector2::CreateZero();
        };

        bool OnInputChannelEventFiltered(const AzFramework::InputChannel& inputChannel) override;
        AZ::s32 GetTouchIndex(const AzFramework::InputChannelId& channelId) const;
        void PublishMovement(const TouchState& state, const AZ::Vector2& position);
        void PublishButton(TouchZone zone, bool pressed);

        AZ::EntityId m_targetEntity;
        AZStd::array<TouchState, 10> m_touches{};
        float m_joystickRadius = 0.12f;
        float m_lookScale = 1000.0f;
    };
}

#include <SchoolGameplay/TouchControlComponent.h>

#include <AzCore/Serialization/SerializeContext.h>
#include <AzFramework/Input/Devices/Touch/InputDeviceTouch.h>
#include <AzFramework/Input/Channels/InputChannel.h>

#include <algorithm>

namespace SchoolGameplay
{
    AZ_COMPONENT_IMPL(TouchControlComponent, "TouchControlComponent", TouchControlComponentTypeId);

    TouchControlComponent::TouchControlComponent()
        : AzFramework::InputChannelEventListener(AzFramework::InputChannelEventListener::GetPriorityDefault(), false)
    {
    }

    void TouchControlComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<TouchControlComponent, AZ::Component>()
                ->Version(2)
                ->Field("TargetEntity", &TouchControlComponent::m_targetEntity)
                ->Field("JoystickRadius", &TouchControlComponent::m_joystickRadius)
                ->Field("LookScale", &TouchControlComponent::m_lookScale);
        }
    }

    void TouchControlComponent::Activate()
    {
        m_joystickRadius = std::max(m_joystickRadius, 0.02f);
        m_lookScale = std::max(m_lookScale, 1.0f);
        m_touches = {};
        Connect();
    }

    void TouchControlComponent::Deactivate()
    {
        Disconnect();

        if (m_targetEntity.IsValid())
        {
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnMoveInput, AZ::Vector2::CreateZero());
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnSprintInput, false);
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnStealthMoveInput, false);
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnInteractInput, false);
        }

        m_touches = {};
    }

    AZ::s32 TouchControlComponent::GetTouchIndex(const AzFramework::InputChannelId& channelId) const
    {
        const AzFramework::InputChannelId touchIds[] = {
            AzFramework::InputDeviceTouch::Touch::Index0,
            AzFramework::InputDeviceTouch::Touch::Index1,
            AzFramework::InputDeviceTouch::Touch::Index2,
            AzFramework::InputDeviceTouch::Touch::Index3,
            AzFramework::InputDeviceTouch::Touch::Index4,
            AzFramework::InputDeviceTouch::Touch::Index5,
            AzFramework::InputDeviceTouch::Touch::Index6,
            AzFramework::InputDeviceTouch::Touch::Index7,
            AzFramework::InputDeviceTouch::Touch::Index8,
            AzFramework::InputDeviceTouch::Touch::Index9
        };

        for (AZ::s32 index = 0; index < 10; ++index)
        {
            if (channelId == touchIds[index])
            {
                return index;
            }
        }
        return -1;
    }

    void TouchControlComponent::PublishMovement(const TouchState& state, const AZ::Vector2& position)
    {
        if (!m_targetEntity.IsValid())
        {
            return;
        }

        AZ::Vector2 movement = (position - state.m_origin) / m_joystickRadius;
        movement.Set(
            std::clamp(movement.GetX(), -1.0f, 1.0f),
            std::clamp(-movement.GetY(), -1.0f, 1.0f));

        if (movement.GetLengthSq() > 1.0f)
        {
            movement.NormalizeSafe();
        }

        PlayerControlBus::Event(
            m_targetEntity, &PlayerControlRequests::OnMoveInput, movement);
    }

    void TouchControlComponent::PublishButton(TouchZone zone, bool pressed)
    {
        if (!m_targetEntity.IsValid())
        {
            return;
        }

        switch (zone)
        {
        case TouchZone::Sprint:
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnSprintInput, pressed);
            break;
        case TouchZone::Stealth:
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnStealthMoveInput, pressed);
            break;
        case TouchZone::Interact:
            PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnInteractInput, pressed);
            break;
        case TouchZone::Pause:
            if (pressed)
            {
                PlayerControlBus::Event(m_targetEntity, &PlayerControlRequests::OnPauseInput);
            }
            break;
        default:
            break;
        }
    }

    bool TouchControlComponent::OnInputChannelEventFiltered(
        const AzFramework::InputChannel& inputChannel)
    {
        if (!m_targetEntity.IsValid())
        {
            return false;
        }

        const AZ::s32 touchIndex = GetTouchIndex(inputChannel.GetInputChannelId());
        if (touchIndex < 0)
        {
            return false;
        }

        TouchState& state = m_touches[static_cast<size_t>(touchIndex)];
        const auto* positionData =
            inputChannel.GetCustomData<AzFramework::InputChannel::PositionData2D>();

        if (inputChannel.IsStateBegan())
        {
            if (!positionData)
            {
                return false;
            }

            const AZ::Vector2 position = positionData->m_normalizedPosition;
            state.m_active = true;
            state.m_origin = position;
            state.m_last = position;

            // Reserve the top-right corner for pause before assigning camera look.
            if (position.GetX() >= 0.90f && position.GetY() <= 0.16f)
            {
                state.m_zone = TouchZone::Pause;
                PublishButton(state.m_zone, true);
            }
            else if (position.GetX() >= 0.66f && position.GetX() < 0.84f &&
                position.GetY() >= 0.72f)
            {
                state.m_zone = TouchZone::Interact;
                PublishButton(state.m_zone, true);
            }
            else if (position.GetX() >= 0.84f && position.GetY() >= 0.72f)
            {
                state.m_zone = TouchZone::Sprint;
                PublishButton(state.m_zone, true);
            }
            else if (position.GetX() >= 0.84f &&
                position.GetY() >= 0.52f && position.GetY() < 0.72f)
            {
                state.m_zone = TouchZone::Stealth;
                PublishButton(state.m_zone, true);
            }
            else if (position.GetX() <= 0.48f)
            {
                state.m_zone = TouchZone::Movement;
                PublishMovement(state, position);
            }
            else
            {
                state.m_zone = TouchZone::Camera;
            }
            return false;
        }

        if (!state.m_active)
        {
            return false;
        }

        if (inputChannel.IsStateEnded())
        {
            if (state.m_zone == TouchZone::Movement)
            {
                PlayerControlBus::Event(
                    m_targetEntity, &PlayerControlRequests::OnMoveInput, AZ::Vector2::CreateZero());
            }
            else if (state.m_zone == TouchZone::Sprint ||
                state.m_zone == TouchZone::Stealth ||
                state.m_zone == TouchZone::Interact)
            {
                PublishButton(state.m_zone, false);
            }

            state = {};
            return false;
        }

        if (positionData)
        {
            const AZ::Vector2 position = positionData->m_normalizedPosition;
            if (state.m_zone == TouchZone::Movement)
            {
                PublishMovement(state, position);
            }
            else if (state.m_zone == TouchZone::Camera)
            {
                const AZ::Vector2 delta = position - state.m_last;
                PlayerControlBus::Event(
                    m_targetEntity, &PlayerControlRequests::OnLookInput, delta * m_lookScale);
            }
            state.m_last = position;
        }

        return false;
    }
}

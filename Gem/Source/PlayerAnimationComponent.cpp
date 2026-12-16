#include <SchoolGameplay/PlayerAnimationComponent.h>

#include <AzCore/Component/TransformBus.h>
#include <AzCore/Serialization/SerializeContext.h>
#include <Integration/AnimGraphComponentBus.h>

#include <algorithm>

namespace SchoolGameplay
{
    AZ_COMPONENT_IMPL(PlayerAnimationComponent, "PlayerAnimationComponent", PlayerAnimationComponentTypeId);

    void PlayerAnimationComponent::Reflect(AZ::ReflectContext* context)
    {
        if (auto* serializeContext = azrtti_cast<AZ::SerializeContext*>(context))
        {
            serializeContext->Class<PlayerAnimationComponent, AZ::Component>()
                ->Version(1)
                ->Field("SprintThreshold", &PlayerAnimationComponent::m_sprintThreshold)
                ->Field("StealthThreshold", &PlayerAnimationComponent::m_stealthThreshold)
                ->Field("MovementEpsilon", &PlayerAnimationComponent::m_movementEpsilon)
                ->Field("SpeedParameter", &PlayerAnimationComponent::m_speedParameter)
                ->Field("MovingParameter", &PlayerAnimationComponent::m_movingParameter)
                ->Field("SprintingParameter", &PlayerAnimationComponent::m_sprintingParameter)
                ->Field("StealthParameter", &PlayerAnimationComponent::m_stealthParameter);
        }
    }

    void PlayerAnimationComponent::Activate()
    {
        m_sprintThreshold = std::max(m_sprintThreshold, 0.1f);
        m_stealthThreshold = std::clamp(m_stealthThreshold, 0.0f, m_sprintThreshold);
        m_movementEpsilon = std::max(m_movementEpsilon, 0.001f);
        m_hasPreviousPosition = false;
        m_speed = 0.0f;
        AZ::TickBus::Handler::BusConnect();
    }

    void PlayerAnimationComponent::Deactivate()
    {
        AZ::TickBus::Handler::BusDisconnect();
        m_hasPreviousPosition = false;
        m_speed = 0.0f;
    }

    void PlayerAnimationComponent::OnTick(float deltaTime, AZ::ScriptTimePoint)
    {
        if (deltaTime <= 0.0f)
        {
            return;
        }

        AZ::Transform worldTransform = AZ::Transform::CreateIdentity();
        AZ::TransformBus::EventResult(
            worldTransform, GetEntityId(), &AZ::TransformInterface::GetWorldTM);
        const AZ::Vector3 currentPosition = worldTransform.GetTranslation();

        if (!m_hasPreviousPosition)
        {
            m_previousPosition = currentPosition;
            m_hasPreviousPosition = true;
            return;
        }

        AZ::Vector3 displacement = currentPosition - m_previousPosition;
        m_previousPosition = currentPosition;
        displacement.SetZ(0.0f);
        m_speed = displacement.GetLength() / deltaTime;

        EMotionFX::AnimGraphInstance* graphInstance = nullptr;
        EMotionFX::Integration::AnimGraphComponentRequestBus::EventResult(
            graphInstance,
            GetEntityId(),
            &EMotionFX::Integration::AnimGraphComponentRequests::GetAnimGraphInstance);

        // The component remains safe when an actor/AnimGraph has not been assigned yet.
        // The authored AnimGraph must declare the parameter names configured above.
        if (!graphInstance)
        {
            return;
        }

        const bool moving = m_speed >= m_movementEpsilon;
        const bool sprinting = moving && m_speed >= m_sprintThreshold;
        const bool stealth = moving && m_speed <= m_stealthThreshold;

        EMotionFX::Integration::AnimGraphComponentRequestBus::Event(
            GetEntityId(),
            &EMotionFX::Integration::AnimGraphComponentRequests::SetNamedParameterFloat,
            m_speedParameter.c_str(),
            m_speed);
        EMotionFX::Integration::AnimGraphComponentRequestBus::Event(
            GetEntityId(),
            &EMotionFX::Integration::AnimGraphComponentRequests::SetNamedParameterBool,
            m_movingParameter.c_str(),
            moving);
        EMotionFX::Integration::AnimGraphComponentRequestBus::Event(
            GetEntityId(),
            &EMotionFX::Integration::AnimGraphComponentRequests::SetNamedParameterBool,
            m_sprintingParameter.c_str(),
            sprinting);
        EMotionFX::Integration::AnimGraphComponentRequestBus::Event(
            GetEntityId(),
            &EMotionFX::Integration::AnimGraphComponentRequests::SetNamedParameterBool,
            m_stealthParameter.c_str(),
            stealth);
    }
}

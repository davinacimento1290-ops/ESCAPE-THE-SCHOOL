#pragma once

#include <AzCore/EBus/EBus.h>
#include <AzCore/Math/Vector2.h>
#include <AzCore/Component/EntityId.h>

namespace SchoolGameplay
{
    //! Input contract shared by the touch HUD and gameplay systems.
    class PlayerControlRequests : public AZ::EBusTraits
    {
    public:
        using BusIdType = AZ::EntityId;
        static constexpr AZ::EBusAddressPolicy AddressPolicy = AZ::EBusAddressPolicy::ById;
        static constexpr AZ::EBusHandlerPolicy HandlerPolicy = AZ::EBusHandlerPolicy::Multiple;

        virtual ~PlayerControlRequests() = default;
        virtual void OnMoveInput(const AZ::Vector2& value) { AZ_UNUSED(value); }
        virtual void OnLookInput(const AZ::Vector2& delta) { AZ_UNUSED(delta); }
        virtual void OnSprintInput(bool pressed) { AZ_UNUSED(pressed); }
        virtual void OnStealthMoveInput(bool pressed) { AZ_UNUSED(pressed); }
        virtual void OnInteractInput(bool pressed) { AZ_UNUSED(pressed); }
        virtual void OnPauseInput() {}
    };

    using PlayerControlBus = AZ::EBus<PlayerControlRequests>;
}

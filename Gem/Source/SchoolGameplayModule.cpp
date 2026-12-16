#include <AzCore/Memory/SystemAllocator.h>
#include <AzCore/Module/Module.h>

#include <SchoolGameplay/SchoolGameplayTypeIds.h>
#include <SchoolGameplay/PlayerMovementComponent.h>
#include <SchoolGameplay/ThirdPersonCameraComponent.h>
#include <SchoolGameplay/TouchControlComponent.h>
#include <SchoolGameplay/PlayerAnimationComponent.h>

namespace SchoolGameplay
{
    class SchoolGameplayModule final : public AZ::Module
    {
    public:
        AZ_RTTI(SchoolGameplayModule, SchoolGameplayModuleTypeId, AZ::Module);
        AZ_CLASS_ALLOCATOR(SchoolGameplayModule, AZ::SystemAllocator);

        SchoolGameplayModule()
        {
            m_descriptors.insert(m_descriptors.end(), {
                PlayerMovementComponent::CreateDescriptor(),
                ThirdPersonCameraComponent::CreateDescriptor(),
                TouchControlComponent::CreateDescriptor(),
                PlayerAnimationComponent::CreateDescriptor()
            });
        }
    };
}

AZ_DECLARE_MODULE_CLASS(Gem_SchoolGameplay, SchoolGameplay::SchoolGameplayModule)

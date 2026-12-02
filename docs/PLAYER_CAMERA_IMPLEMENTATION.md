# Player and third-person camera — implementation status

## Components added

The `SchoolGameplay` O3DE Gem currently contains two runtime C++ components:

- `PlayerMovementComponent`: receives 2D movement input, converts it to camera-relative ground-plane movement, applies walk/sprint speed and rotates the entity toward travel direction.
- `ThirdPersonCameraComponent`: follows a target entity using a smoothed orbit offset and accepts look deltas to change yaw and pitch.

Both components subscribe to `PlayerControlBus`, addressed by the player entity ID. This lets a future touch-input adapter send movement/look/sprint commands without coupling the gameplay components to a specific UI implementation.

## Input contract

The input adapter will send:

- `OnMoveInput(AZ::Vector2)`: normalized horizontal/vertical movement in the range [-1, 1].
- `OnLookInput(AZ::Vector2)`: relative pointer/touch delta.
- `OnSprintInput(bool)`: sprint state.

The camera component must be configured with the player entity as its target. The movement component must reference the camera entity to calculate camera-relative direction.

## Current limitations — not yet a playable character

This is the first gameplay-code layer, not a finished player controller:

1. Movement currently updates the entity world transform directly. PhysX character-controller integration, collision response, grounding, gravity, stairs and slope handling are still pending.
2. Camera collision/obstruction handling is not implemented.
3. The touch HUD/input adapter is not implemented; only the C++ input bus contract exists.
4. Editor-facing component wrappers, prefab/level wiring and a real animated character asset are still pending.
5. No runtime build, Android package or device test has been completed.

Do not mark these systems as fully playable until the missing integrations above are implemented and tested.

## Next implementation tasks

1. Add Editor component wrappers so designers can configure both components in O3DE Editor.
2. Integrate the PhysX character controller and use its movement/grounding API instead of direct transform translation.
3. Add camera obstruction checks and stable camera collision response.
4. Implement the Android touch adapter and connect its joystick/look zones to `PlayerControlBus`.
5. Create a player prefab with a rigged character and locomotion animation graph.
6. Validate the Gem with the pinned O3DE engine and then validate Android/Vulkan packaging.

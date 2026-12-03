# Player and third-person camera — implementation status

## Components

The `SchoolGameplay` O3DE Gem contains:

- `PlayerMovementComponent`: camera-relative walk, sprint and stealth movement; stamina drain/recovery; vertical gravity; requests movement through O3DE's generic PhysX character API.
- `ThirdPersonCameraComponent`: smoothed third-person orbit camera with yaw/pitch input.

## Required player entity setup

The player entity must include O3DE's **PhysX Character Controller** component. The controller is kinematic: it resolves collisions with static world geometry, but does not apply gravity automatically. The gameplay component therefore applies vertical acceleration and submits the combined displacement through `Physics::CharacterRequestBus`.

Configure the PhysX controller as a capsule sized for the character. Its collision layers must include the world geometry layer. The character entity's transform origin should be placed at the controller base/feet position.

The movement component intentionally does not teleport the entity when a PhysX controller is missing. In that case it remains stationary instead of silently using the old transform-only approximation.

## Input contract

The future touch adapter will send:

- `OnMoveInput(AZ::Vector2)`: normalized movement in [-1, 1].
- `OnLookInput(AZ::Vector2)`: relative camera-look delta.
- `OnSprintInput(bool)`: sprint request.
- `OnStealthMoveInput(bool)`: reduced-speed movement request.

## Physics behavior now implemented in source

- Horizontal displacement is submitted to the PhysX character controller, allowing its collision solver to constrain movement.
- Gravity and terminal falling speed are configurable.
- Vertical movement blocked by the controller clears the accumulated vertical velocity, preventing continued acceleration into a floor or ceiling.
- Sprint stamina drains only while sprinting with movement input and recovers otherwise.
- Stealth pace overrides sprint pace.

## Remaining engineering work

1. Verify the exact component configuration and bus behavior against the pinned O3DE engine by compiling and running an integration scene.
2. Replace the current blocked-vertical-motion contact heuristic with a dedicated grounded-state query if required by runtime tests; validate slopes, stairs, moving platforms and ledges.
3. Add camera obstruction queries so the camera does not pass through walls.
4. Add Editor-facing configuration wrappers and a player prefab containing the PhysX controller.
5. Implement Android touch controls and connect them to `PlayerControlBus`.
6. Add a rigged character and locomotion animation graph.

## Validation status

The code is committed but has not been compiled against O3DE. No integration scene, Android build, APK or device test exists yet. PhysX behavior is therefore an implementation in source awaiting engine-level validation, not a verified playable controller.

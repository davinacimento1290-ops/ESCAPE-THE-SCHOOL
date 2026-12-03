# Player and third-person camera — implementation status

## Components

The `SchoolGameplay` O3DE Gem contains:

- `PlayerMovementComponent`: camera-relative walk, sprint and stealth movement; stamina drain/recovery; vertical gravity; requests movement through O3DE's generic PhysX character API.
- `ThirdPersonCameraComponent`: smoothed third-person orbit camera with yaw/pitch input, PhysX sphere-cast obstruction detection, immediate inward correction and gradual distance recovery.

## Required player entity setup

The player entity must include O3DE's **PhysX Character Controller** component. The controller is kinematic: it resolves collisions with static world geometry, but does not apply gravity automatically. The gameplay component therefore applies vertical acceleration and submits the combined displacement through `Physics::CharacterRequestBus`.

Configure the PhysX controller as a capsule sized for the character. Its collision layers must include the world geometry layer. The character entity's transform origin should be placed at the controller base/feet position.

The movement component intentionally does not teleport the entity when a PhysX controller is missing. In that case it remains stationary instead of silently using the old transform-only approximation.

## Camera entity setup

Attach `ThirdPersonCameraComponent` to the same entity as the active O3DE camera transform and assign the player entity to `TargetEntity`. The player entity must also expose `PlayerControlBus` for camera-look input.

The camera performs a sphere cast from its focus point toward its desired orbit position in the default PhysX scene. The sphere radius gives the query volume; padding keeps the camera slightly away from the first obstruction. The player's own entity is ignored in the returned hit list. When an obstruction is found, the camera retracts immediately; when the path clears, it returns to the preferred distance smoothly.

Initial tuning values:
- Orbit distance: 4.2 m.
- Focus height: 1.45 m above the player transform origin.
- Sweep sphere radius: 0.20 m.
- Obstruction padding: 0.12 m.
- Minimum orbit distance: 0.35 m.
- Distance recovery speed: 5.0.

All camera collision values are reflected for later Editor configuration. The active scene must contain query-enabled PhysX colliders on the layers intended to block the camera. The current implementation queries `DefaultPhysicsSceneName`; a project using a custom physics scene must expose that scene choice as a configurable property before integration.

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
- Camera obstruction is checked with a PhysX sphere cast; camera distance contracts immediately on a hit and recovers smoothly after the path is clear.

## Remaining engineering work

1. Verify the exact component configuration and bus behavior against the pinned O3DE engine by compiling and running an integration scene.
2. Replace the current blocked-vertical-motion contact heuristic with a dedicated grounded-state query if required by runtime tests; validate slopes, stairs, moving platforms and ledges.
3. Validate camera sphere casts against the pinned engine and test corners, narrow doorways, low ceilings, dynamic props, the player's own collider and camera movement around walls.
4. Add Editor-facing configuration wrappers and a player prefab containing the PhysX controller.
5. Implement Android touch controls and connect them to `PlayerControlBus`.
6. Add a rigged character and locomotion animation graph.

## Validation status

The camera collision logic is committed as source code but has not been compiled against the pinned O3DE release or run in an integration scene. No Android build, APK or device test exists yet. The code is an implementation awaiting engine-level validation, not a verified playable camera.

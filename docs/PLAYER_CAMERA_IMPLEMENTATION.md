# Player, camera and Android touch input — implementation status

## Components

The `SchoolGameplay` O3DE Gem contains:

- `PlayerMovementComponent`: camera-relative walk, sprint and stealth movement; stamina drain/recovery; vertical gravity; movement requests through O3DE's PhysX character API.
- `ThirdPersonCameraComponent`: smoothed third-person orbit camera with yaw/pitch and two PhysX sphere casts: target-to-camera line of sight and current-to-next camera path.
- `TouchControlComponent`: Android multi-touch adapter using O3DE touch input channels and routing movement, camera look, sprint and stealth input to `PlayerControlBus`.

## Required player entity setup

The player entity must include O3DE's **PhysX Character Controller** component. The controller is kinematic: it resolves collisions with static world geometry, but does not apply gravity automatically. The gameplay component therefore applies vertical acceleration and submits the combined displacement through `Physics::CharacterRequestBus`.

Configure the PhysX controller as a capsule sized for the character. Its collision layers must include the world geometry layer. The character entity's transform origin should be placed at the controller base/feet position.

The movement component intentionally does not teleport the entity when a PhysX controller is missing. In that case it remains stationary instead of silently using the old transform-only approximation.

## Camera entity setup

Attach `ThirdPersonCameraComponent` to the same entity as the active O3DE camera transform and assign the player entity to `TargetEntity`. The player entity must also expose `PlayerControlBus` for camera-look input.

The first sphere cast starts at the camera focus point and sweeps toward the preferred orbit position. It contracts the orbit distance before the camera volume can enter a query-enabled obstacle. The second sphere cast sweeps from the camera's current position to its next orbit position; this is specifically intended to prevent the camera cutting through the outside of a corner while the player rotates the view.

The player's own entity is ignored in both query result lists. On obstruction, the camera moves to the safe point on the swept path; after the path clears, it restores the preferred orbit distance gradually.

Initial tuning values:
- Orbit distance: 4.2 m.
- Focus height: 1.45 m above the player transform origin.
- Sweep sphere radius: 0.20 m.
- Obstruction padding: 0.12 m.
- Minimum orbit distance: 0.05 m, so a nearby wall can force the camera close to the focus point.
- Distance recovery speed: 5.0.

All camera collision values are reflected for later Editor configuration. The active scene must contain query-enabled PhysX colliders on the layers intended to block the camera. The current implementation queries `DefaultPhysicsSceneName`; a project using a custom physics scene must expose that scene choice as a configurable property before integration.

## Android touch input adapter

Attach `TouchControlComponent` to an active entity and set `TargetEntity` to the player entity.

Current touch mapping uses O3DE's normalized touch positions (top-left is 0,0; bottom-right is 1,1):
- Touch beginning on the left 48% of the screen: virtual movement stick, centered where the finger first touched.
- Touch beginning on the right side: camera drag.
- Bottom-right reserved zone (x >= 0.84, y >= 0.72): hold sprint.
- Right-side lower reserved strip (x >= 0.84, 0.52 <= y < 0.72): hold stealth movement.

The adapter supports separate simultaneous touch channels for movement and camera look. Releasing a finger resets its corresponding movement/button state. Look sensitivity is adjustable through `LookScale`; joystick radius is adjustable through `JoystickRadius`.

**UI limitation:** this commit implements the actual touch-input routing and functional screen zones, not the final visible joystick/button artwork. A polished on-screen HUD, button graphics, safe-area layout, and interaction button are still pending. The current reserved zones are not visibly marked on screen.

## Physics behavior now implemented in source

- Horizontal displacement is submitted to the PhysX character controller, allowing its collision solver to constrain movement.
- Gravity and terminal falling speed are configurable.
- Vertical movement blocked by the controller clears the accumulated vertical velocity; this contact heuristic still requires runtime validation.
- Sprint stamina drains only while sprinting with movement input and recovers otherwise.
- Stealth pace overrides sprint pace.
- Camera obstruction uses two sphere casts and gradual distance recovery.

## Collision test scene

A repeatable O3DE Editor script is provided at `Editor/Scripts/CreateCameraCollisionLab.py`. It creates a disposable room from static PhysX colliders with a perimeter, a doorway, an L-shaped corner and an inner door frame. See `tests/camera_collision/README.md` for setup and the runtime test matrix.

The script uses the O3DE Editor Python Bindings API. It has not been run in an O3DE Editor session here; the exact component labels and editor property names must be confirmed in the pinned 26.05.0 installation. After generating the level, add the player and active camera entities as documented above.

## Remaining engineering work

1. Configure and compile the project against the exact O3DE 26.05.0 engine distribution.
2. Run the collision test scene and validate open space, walls, L-corners, doorways, lintels, the player's own collider and dynamic props.
3. Fix any runtime issues found and repeat the full test matrix.
4. Replace the current blocked-vertical-motion contact heuristic with a dedicated grounded-state query if runtime tests require it; validate slopes, stairs, moving platforms and ledges.
5. Add visible on-screen joystick and button artwork, safe-area handling, and a context-sensitive interaction button.
6. Add Editor-facing component wrappers and a player prefab.
7. Add a rigged character and locomotion animation graph.

## Validation status

The camera path sweep, touch input adapter and collision-scene generator are committed as source. They have not been compiled against O3DE 26.05.0, generated in Editor, or run in an integration scene. No Android build, APK or device test exists yet. These are implementations awaiting engine-level validation, not verified playable systems.

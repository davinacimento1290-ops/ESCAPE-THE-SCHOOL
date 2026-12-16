# Mobile HUD and character animation integration

## Current code delivered

### Touch input routing
`TouchControlComponent` now reserves separate multi-touch zones for:
- Left side: virtual movement stick.
- Right side: camera drag.
- Lower-right: sprint and stealth holds.
- Lower-right inner region: interact press/release.
- Upper-right corner: pause press.

The component publishes these through `PlayerControlBus`, including the new `OnInteractInput(bool)` and `OnPauseInput()` events. Gameplay systems can subscribe without depending on the visual UI. This is input plumbing, not proof of a finished visible HUD.

### Animation driver
`PlayerAnimationComponent` is registered in the gameplay Gem and links to the EMotionFX runtime. It measures horizontal world-space velocity and, when an AnimGraph instance exists on the same entity, updates these named parameters:
- `Speed` (float, metres/second)
- `IsMoving` (bool)
- `IsSprinting` (bool)
- `IsStealth` (bool)

The parameter names and movement thresholds are configurable in the component. The AnimGraph must define matching parameters and transitions. The component safely does nothing when no runtime AnimGraph instance is assigned.

## Still required before calling the HUD complete

The project does not yet contain an authored LyShine `.uicanvas` asset. The visual HUD still needs to be created in O3DE UI Editor and connected to the touch input component. Required visual hierarchy:

1. Top-left: chapter title, objective text and small objective progress indicator.
2. Top-right: pause button with a safe-area margin.
3. Bottom-left: translucent joystick base and movable thumb.
4. Bottom-right: clearly separated interact, sprint and stealth buttons with pressed/disabled states.
5. Contextual interaction prompt near screen centre-bottom.
6. Inventory/key indicator and stamina bar.
7. Pause overlay: resume, restart checkpoint, settings and exit-to-menu.
8. Settings: camera sensitivity, audio levels, vibration toggle and graphics preset.

The canvas must use anchors and safe-area-aware offsets rather than fixed screen pixels. Touch regions and visual hit targets must match; touch and camera look must work simultaneously. The HUD must be checked in portrait/landscape policy and on a physical Android screen.

## Still required before calling the character animated

The repository does not yet include a production character mesh, skeleton, skin weights, animation clips, Motion Set or AnimGraph asset. The new driver is the runtime bridge only. To finish the character:
1. Add an original rigged humanoid model through O3DE Scene Pipeline.
2. Import idle, walk, run, crouch/stealth and interaction clips.
3. Create a Motion Set and AnimGraph with the four parameters above.
4. Add EMotionFX Actor and AnimGraph components to the same player entity as the animation driver.
5. Validate foot contact, turn-in-place, start/stop blending and state transitions in runtime.

No placeholder mannequin or transform wobble is presented as final character animation.

## Validation status

- Source and Gem registration committed.
- Static source audit is expected to verify file presence and syntax only.
- C++ compile against O3DE 26.05.0 has not yet been confirmed.
- UI canvas creation, asset import, animation graph authoring and physical-device testing remain pending.

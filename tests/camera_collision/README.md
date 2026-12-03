# Camera collision test scene

## Purpose

`CameraCollisionLab` is a disposable physics test room for validating the third-person camera before any school environment is authored. It is deliberately plain and contains only test geometry.

## Generate the scene in O3DE Editor

1. Use the pinned O3DE 26.05.0 installation with the PhysX Gem enabled.
2. Enable the Python Editor Bindings Gem for the project and rebuild the Editor if necessary.
3. Open the project in O3DE Editor.
4. Run `Editor/Scripts/CreateCameraCollisionLab.py` from the Editor Python Console or the Editor's Python Scripts tool.
5. Confirm that the level `CameraCollisionLab` is saved and that the PhysX Collider components have Draw Collider enabled.
6. Add a player entity with a PhysX Character Controller and the gameplay movement component.
7. Add an active camera entity with the Camera component and ThirdPersonCameraComponent; assign the player entity as TargetEntity.
8. Add TouchControlComponent to an active entity and assign the same player entity as TargetEntity when testing on Android.

The script uses documented Editor entity/component APIs and creates static PhysX collider entities. It has not been run in an O3DE Editor session here, so generation and component labels still need to be confirmed against the installed 26.05.0 Editor.

## Test layout

- Floor grid: validates that the character has a stable physical surface.
- Room perimeter: long walls on three sides.
- Back-wall doorway: tests the camera as the player passes through an opening.
- Inner L-shaped corner: tests camera orbit rotation around a sharp corner.
- Inner narrow doorway frame: tests camera clearance around close side posts and a lintel.

## Required runtime test matrix

| Test | Action | Expected result |
|---|---|---|
| Open space | Rotate camera through a full turn | Camera maintains preferred orbit distance |
| Flat wall | Walk toward wall and rotate | Camera retracts before entering wall |
| L-corner | Rotate around the inside and outside of the corner | Camera path sweep prevents cutting through the corner |
| Doorway | Walk through opening while turning camera | Camera retracts and restores distance without crossing either post |
| Lintel | Tilt camera upward/downward below the header | Camera remains on the near side of the header |
| Player collider | Rotate close to the player | Player's own entity does not pull the camera into the capsule |
| Dynamic prop | Move a query-enabled dynamic collider through the camera path | Camera responds to the obstruction |
| Recovery | Move away from a wall | Preferred orbit distance returns smoothly |

Record device, frame rate, repro steps and logs for every failure. A scene that merely opens in Editor is not proof that the camera works; all runtime cases must be executed.

## Current status

The scene generator script is committed, but it has not been executed in O3DE Editor. No physical scene, camera runtime test, Android build or device result is claimed yet.

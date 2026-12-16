# ESCAPE THE SCHOOL — Game Design & Vertical Slice

**Product:** ESCAPE THE SCHOOL  
**Target:** Android  
**Engine:** Open 3D Engine (O3DE) 26.05.0  
**Language:** C++  
**Camera:** Third person  
**Rendering target:** Atom / Vulkan (must be verified on-device)  
**Status:** Design baseline; implementation and validation are tracked separately in MASTER_PLAN.md.

## Product pillars

1. Readable survival horror: clear objectives and threat cues without graphic content.
2. Purposeful exploration: every room supports navigation, clues, resources, or progression.
3. Fair threat behavior: investigation and pursuit are communicated through animation, audio, and readable states.
4. Mobile-first controls: movement and camera work simultaneously; touch targets respect safe areas.
5. Stable performance: visual quality scales to the device; stability and input responsiveness take priority over expensive effects.

## First playable vertical slice — Chapter 1: The Awakening

### Player experience
- Start in a classroom after the school has been deserted.
- Discover a clear first objective through environmental storytelling and a concise prompt.
- Leave the classroom and explore a connected corridor.
- Find a clue and a key item.
- Solve one environmental puzzle to unlock the next area.
- Trigger a non-graphic threat encounter. The creature investigates sound/visibility, searches the last known location, and returns to patrol if it loses the player.
- Reach the chapter exit and show a completion state.

### Required systems

| System | Minimum acceptance criteria |
|---|---|
| Player controller | PhysX Character Controller; grounded movement; walk, sprint and stealth; no transform teleport fallback |
| Camera | Third-person orbit; pitch limits; collision handling at walls, corners and door frames |
| Touch HUD | Visible joystick, camera drag, sprint, crouch/stealth, interact and pause; multi-touch; safe-area aware |
| Level | Connected classroom and corridor; static collision; readable navigation; no player/camera clipping |
| Interaction | Context prompt; camera-forward query; range/visibility validation; doors, key pickup and one puzzle interaction |
| Objective flow | Explicit objective state; update on pickup/puzzle/exit; completion state |
| Threat AI | Patrol, investigate, search, pursue and return-to-patrol states; readable transitions; no unfair teleporting |
| Save | Persist checkpoint and chapter progress; handle missing/corrupt save safely |
| Audio | Ambient loop, footsteps, interaction feedback, threat cues and spatial attenuation |
| Pause/settings | Resume, restart checkpoint, sensitivity, audio levels and graphics preset |

## Proposed runtime architecture

- PlayerControlBus: stable gameplay input contract between touch/UI and the player.
- PlayerMovementComponent: PhysX character movement, stamina, walk/sprint/stealth and grounded-state handling.
- ThirdPersonCameraComponent: camera orbit, collision queries, smoothing and sensitivity.
- TouchControlComponent: multi-touch ownership and routing only; visual HUD is a separate UI layer.
- InteractionComponent: camera-forward query, range/visibility validation and one interaction request per input edge.
- Interactable contract: entity-level interaction interface for doors, pickups and puzzle objects.
- ObjectiveComponent: explicit objective IDs and state transitions; UI observes state rather than owning gameplay rules.
- ThreatAIComponent: finite-state machine with patrol, investigate, search, chase and cooldown states.
- SaveGameService: versioned local save data, atomic write strategy, validation and safe defaults.
- UI layer: objective prompt, interaction prompt, inventory/key indicator, pause menu, settings and chapter completion.

Gameplay rules must not depend on UI visibility. UI sends input requests and renders authoritative gameplay state.

## Content and art direction

- Original school layout, characters, creature, props, symbols, sounds and branding.
- Modular school kit: floor, wall, corner, doorway, window, ceiling, stairs and classroom partitions.
- PBR materials with restrained wear, dirt and moisture; visual storytelling through lighting and composition.
- Threat silhouette remains readable in low light; essential navigation cues stay visible.
- Final character requires a rig, locomotion animation set, interaction animation and animation state graph.
- Blockout geometry is for scale/navigation validation only and is not final art.

## Android performance and quality gates

- Establish a measured baseline on the target device before selecting final quality defaults.
- Profile CPU, GPU, memory, thermal behavior, loading time and frame pacing; do not infer performance from editor preview.
- Provide Low / Balanced / High presets, safe defaults and optional resolution scaling.
- Avoid unbounded tick work, repeated per-frame allocations, and expensive scene queries without profiling.
- Verify simultaneous movement + camera drag, interruptions, pause/resume and orientation changes.
- Vulkan is a target requirement; verify device startup and rendering before calling the Android renderer complete.

## Delivery gates

### Gate A — Engine and build
- O3DE 26.05.0 registered and project configured.
- C++ Gem and GameLauncher compile.
- Android package generated by CI.
- Install and launch on a physical Android device; record logs and renderer backend.

### Gate B — Controller and level
- Player prefab includes PhysX Character Controller.
- Touch HUD is visible and functional.
- School blockout is generated in Editor and collision-tested.
- Camera and movement test matrix passes.

### Gate C — Vertical slice
- Key pickup, door, puzzle, objective flow, threat AI and chapter exit work end-to-end.
- Save/checkpoint survives app restart.
- No blocker crash or softlock in repeated chapter runs.

### Gate D — Production readiness
- Final art/audio pass, accessibility, device profiling, regression suite and release signing.
- Build success, installation success and device gameplay test are reported as separate facts.

## Explicit non-goals for the first slice

- Multiplayer.
- Procedural school generation.
- Multiple chapters.
- Monetization or online accounts.
- Final cinematic/story campaign.
- High-end visual effects that have not passed mobile profiling.

These can be evaluated after the first complete chapter is stable.

# NarakaLauncher

A starter SKSE plugin project for Skyrim Special Edition 1.5.97. The intended feature is a Naraka-inspired melee launcher triggered by **Shift + Right Mouse Button (RMB)**, with OAR/custom HKX animation support planned.

> **Prototype status:** the input chord is implemented and now schedules a launcher request through SKSE's game-thread task interface. The dispatcher reads Skyrim's current crosshair actor and rejects targets outside the configured prototype range (220 game units). It records the selected actor handle for the next combat stage. It does not yet launch enemies, trigger animations, deal damage, or apply Havok velocity.

## Target environment

- Skyrim SE runtime: `1.5.97`
- SKSE: matching SE 1.5.97 build
- C++: C++23
- Build integration: CommonLibSSE-NG via CMake
- Animation distribution: OAR conditions + custom HKX files (planned)

## Input binding

The official prototype binding is **Shift + Right Mouse Button (RMB)**. Either Shift key is accepted. The chord can be entered in either order (hold Shift then press RMB, or hold RMB then press Shift); it queues one request when both are held and rearms after either side is released.

The input callback does not access actors. It submits a lambda through `SKSE::GetTaskInterface()->AddTask()`. Target lookup is performed by the dispatcher on the game thread.

## Target selection

The prototype uses `RE::CrosshairPickData::targetActor` as the source of truth. This selects the actor currently under Skyrim's crosshair, rather than scanning for an arbitrary nearby NPC. The selector rejects an empty/non-actor target, the player, and targets farther than 220 world units.

Because the selected actor is already the engine's crosshair pick, the initial prototype relies on Skyrim's camera/crosshair targeting rather than adding a second custom field-of-view cone. A dedicated cone/raycast can be added later if testing shows the crosshair pick is too restrictive or behaves unexpectedly.

The selected reference is retained as an `RE::ObjectRefHandle`, not a raw pointer, for later validation by the combat layer. The dispatcher currently records the handle only; it does not start combat.

## Repository layout

```text
include/Input/InputHandler.h             Input event sink declaration
src/Input/InputHandler.cpp               Shift + RMB chord and task scheduling
include/Combat/TargetSelector.h          Crosshair target selector interface
src/Combat/TargetSelector.cpp            Actor and range validation
include/Combat/LauncherDispatcher.h      Game-thread dispatcher interface
src/Combat/LauncherDispatcher.cpp        Game-thread request processing
src/main.cpp                             SKSE plugin entry point
config/NarakaLauncher.ini                Initial tuning/configuration template
docs/INPUT.md                            Input and targeting notes
```

## Build

1. Install Visual Studio 2022 with the **Desktop development with C++** workload.
2. Install/configure CommonLibSSE-NG and make its CMake package discoverable.
3. Configure and build with CMake, for example:

   ```powershell
   cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
   cmake --build build --config Release
   ```

4. Copy the resulting `NarakaLauncher.dll` to:

   ```text
   Data/SKSE/Plugins/NarakaLauncher.dll
   ```

5. Keep the matching SKSE runtime and CommonLibSSE-NG build environment aligned with Skyrim SE 1.5.97.

Exact CommonLibSSE-NG setup can vary by toolchain; consult its official repository for the current installation instructions.

## Roadmap

- [x] SKSE plugin entry point
- [x] Register input event sink
- [x] Detect Shift + RMB in either press order
- [x] Track left/right Shift independently
- [x] Dispatch requests through the SKSE game-thread task queue
- [x] Read the current crosshair actor
- [x] Reject targets outside the 220-unit prototype range
- [ ] Add target eligibility checks (dead, disabled, teammate/friendly, essential/protected)
- [ ] Add a configurable custom field-of-view/raycast policy if needed
- [ ] Read input and combat tuning values from INI
- [ ] Trigger OAR animation using a custom animation event
- [ ] Apply damage and Havok launch response

## License

MIT. See [`LICENSE`](LICENSE).

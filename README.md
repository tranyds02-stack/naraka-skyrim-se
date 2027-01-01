# NarakaLauncher

A starter SKSE plugin project for Skyrim Special Edition 1.5.97. The intended feature is a Naraka-inspired melee launcher triggered by **Shift + Right Mouse Button (RMB)**, with OAR/custom HKX animation support planned.

> **Prototype status:** this repository is an architectural starter, not a finished combat mod. The input layer now tracks the left and right Shift keys independently and queues a launcher request when the Shift+RMB chord becomes active. It does not yet select or launch enemies, trigger animations, deal damage, or apply Havok velocity.

## Target environment

- Skyrim SE runtime: `1.5.97`
- SKSE: matching SE 1.5.97 build
- C++: C++23
- Build integration: CommonLibSSE-NG via CMake
- Animation distribution: OAR conditions + custom HKX files (planned)

## Input binding

The official prototype binding is **Shift + Right Mouse Button (RMB)**. Either Shift key is accepted. The chord can be entered in either order (hold Shift then press RMB, or hold RMB then press Shift); it queues one request when both are held and rearms after either side is released.

The input sink exposes `ConsumeLauncherRequest()` for a future game-thread combat dispatcher. The atomic request flag is only a handoff mechanism: no actor, animation, damage, or Havok work is performed in the input callback. See [`docs/INPUT.md`](docs/INPUT.md).

## Repository layout

```text
include/Input/InputHandler.h   Input event sink declaration and request handoff
src/Input/InputHandler.cpp     Shift + RMB chord state tracking
src/main.cpp                   SKSE plugin entry point
config/NarakaLauncher.ini      Initial tuning/configuration template
docs/INPUT.md                  Input behavior and implementation notes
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
- [x] Queue a thread-safe launcher request from the input callback
- [ ] Read key bindings from INI
- [ ] Consume launcher requests on a safe game-thread context
- [ ] Target selection / hit detection
- [ ] Trigger OAR animation using a custom animation event
- [ ] Apply damage and Havok launch response

## License

MIT. See [`LICENSE`](LICENSE).

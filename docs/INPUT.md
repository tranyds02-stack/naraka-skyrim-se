# Input and target selection

## Official binding

**Shift + Right Mouse Button (RMB)**.

Either left Shift or right Shift is accepted. The chord works in either order:

- Hold Shift, then press RMB.
- Hold RMB, then press Shift.

A request is queued once when the chord first becomes active. Releasing RMB or both Shift keys rearms the chord. If both Shift keys are held, releasing one does not clear the other.

## Thread handoff

The input callback only updates the chord state and submits a task with `SKSE::GetTaskInterface()->AddTask()`. The task callback invokes `LauncherDispatcher::ProcessLauncherRequest()` on the game thread.

Actor lookup and crosshair state access must stay inside that game-thread task. The input callback must not inspect actors, play animations, apply damage, or modify Havok state.

## Target selection

`TargetSelector::FindCrosshairTarget()` reads `RE::CrosshairPickData::targetActor`, resolves the reference handle, and checks:

- The crosshair data and player are available.
- The picked reference resolves to an `RE::Actor`.
- The target is not the player.
- The target is within the requested range (currently 220 world units).

The crosshair pick already represents Skyrim's camera targeting. The prototype therefore does not yet apply a separate 65-degree cone test. The INI's FieldOfView value is not wired into this code yet.

The dispatcher stores the selected actor as an `RE::ObjectRefHandle` for subsequent validation. This avoids retaining a naked actor pointer across frames. The current stage only selects and records a target; it does not yet perform combat actions.

## Remaining work

1. Add actor eligibility checks (dead, disabled, friendly/teammate, essential/protected).
2. Decide whether crosshair picking is sufficient or a custom FOV/raycast selector is needed.
3. Load range and other combat tuning from `config/NarakaLauncher.ini`.
4. Trigger the custom OAR/HKX launcher animation.
5. Apply damage and a controlled Havok launch response.

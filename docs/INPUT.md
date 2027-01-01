# Input behavior

## Official binding

**Shift + Right Mouse Button (RMB)**.

Either left Shift or right Shift is accepted. The chord works in either order:

- Hold Shift, then press RMB.
- Hold RMB, then press Shift.

A request is queued once when the chord first becomes active. Releasing RMB or both Shift keys rearms the chord. If both Shift keys are held, releasing one does not clear the other.

## Implementation

- Registers an SKSE input event sink.
- Tracks left Shift, right Shift, and RMB as separate states.
- Detects the transition from an inactive chord to an active chord.
- Publishes a pending request through an atomic flag.
- Exposes `ConsumeLauncherRequest()` so a future game-thread dispatcher can consume the pending request.

The atomic flag is a minimal handoff, not a task scheduler. It can represent one pending request at a time; repeated requests arriving before consumption are coalesced. The input callback must not look up actors, play animations, apply damage, or modify Havok state.

## Remaining work

1. Connect `ConsumeLauncherRequest()` to a safe game-thread/task mechanism.
2. Add target selection and range/field-of-view checks.
3. Trigger the custom OAR/HKX launcher animation.
4. Apply damage and a controlled Havok launch response.
5. Load key binding and tuning values from `config/NarakaLauncher.ini`.

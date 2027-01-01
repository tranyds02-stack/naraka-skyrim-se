#pragma once

#include <atomic>
#include <RE/Skyrim.h>

namespace NarakaLauncher
{
    class InputHandler final : public RE::BSTEventSink<RE::InputEvent*>
    {
    public:
        static InputHandler* GetSingleton();

        RE::BSEventNotifyControl ProcessEvent(
            RE::InputEvent* const* a_events,
            RE::BSTEventSource<RE::InputEvent*>* a_eventSource) override;

        // The game-thread combat layer can consume this request later.
        // Input callbacks only enqueue intent; they do not touch actors or Havok.
        [[nodiscard]] bool ConsumeLauncherRequest() noexcept;

    private:
        InputHandler() = default;

        void UpdateChordState() noexcept;
        void QueueLauncherRequest() noexcept;

        bool leftShiftHeld_{ false };
        bool rightShiftHeld_{ false };
        bool rightMouseHeld_{ false };
        bool launcherLatched_{ false };

        std::atomic_bool launcherRequestPending_{ false };
    };
}

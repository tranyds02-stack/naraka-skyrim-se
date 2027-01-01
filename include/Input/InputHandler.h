#pragma once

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

    private:
        InputHandler() = default;

        void UpdateChordState();
        void QueueLauncherRequest();

        bool leftShiftHeld_{ false };
        bool rightShiftHeld_{ false };
        bool rightMouseHeld_{ false };
        bool launcherLatched_{ false };
    };
}

#include "Input/InputHandler.h"

namespace NarakaLauncher
{
    namespace
    {
        // DirectInput scan codes used by Skyrim keyboard button events.
        constexpr std::uint32_t kLeftShiftScanCode = 0x2A;
        constexpr std::uint32_t kRightShiftScanCode = 0x36;

        // Skyrim mouse button IDs: 0 = left, 1 = right.
        constexpr std::uint32_t kRightMouseButton = 1;
    }

    InputHandler* InputHandler::GetSingleton()
    {
        static InputHandler singleton;
        return std::addressof(singleton);
    }

    void InputHandler::QueueLauncherRequest() noexcept
    {
        launcherRequestPending_.store(true, std::memory_order_release);
    }

    void InputHandler::UpdateChordState() noexcept
    {
        const bool chordHeld =
            (leftShiftHeld_ || rightShiftHeld_) && rightMouseHeld_;

        // Trigger once when the chord becomes active, regardless of which
        // button was pressed first. Releasing either side rearms the chord.
        if (chordHeld && !launcherLatched_) {
            launcherLatched_ = true;
            QueueLauncherRequest();
        } else if (!chordHeld) {
            launcherLatched_ = false;
        }
    }

    bool InputHandler::ConsumeLauncherRequest() noexcept
    {
        return launcherRequestPending_.exchange(false, std::memory_order_acq_rel);
    }

    RE::BSEventNotifyControl InputHandler::ProcessEvent(
        RE::InputEvent* const* a_events,
        RE::BSTEventSource<RE::InputEvent*>*)
    {
        if (!a_events) {
            return RE::BSEventNotifyControl::kContinue;
        }

        for (auto* event = *a_events; event; event = event->next) {
            if (event->GetEventType() != RE::INPUT_EVENT_TYPE::kButton) {
                continue;
            }

            const auto* button = event->AsButtonEvent();
            if (!button) {
                continue;
            }

            const bool isDown = button->IsDown();
            const bool isUp = button->IsUp();
            if (!isDown && !isUp) {
                continue;
            }

            const auto device = button->GetDevice();
            const auto idCode = button->GetIDCode();

            if (device == RE::INPUT_DEVICE::kKeyboard) {
                if (idCode == kLeftShiftScanCode) {
                    if (isDown) {
                        leftShiftHeld_ = true;
                    } else {
                        leftShiftHeld_ = false;
                    }
                    UpdateChordState();
                } else if (idCode == kRightShiftScanCode) {
                    if (isDown) {
                        rightShiftHeld_ = true;
                    } else {
                        rightShiftHeld_ = false;
                    }
                    UpdateChordState();
                }
                continue;
            }

            if (device == RE::INPUT_DEVICE::kMouse && idCode == kRightMouseButton) {
                rightMouseHeld_ = isDown;
                UpdateChordState();
            }
        }

        return RE::BSEventNotifyControl::kContinue;
    }
}

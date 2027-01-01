#include "Combat/LauncherDispatcher.h"

#include "Combat/TargetSelector.h"

namespace NarakaLauncher
{
    namespace
    {
        // Matches the initial launcher range documented in NarakaLauncher.ini.
        constexpr float kLauncherRange = 220.0f;
    }

    RE::ObjectRefHandle LauncherDispatcher::lastSelectedTarget_{};

    void LauncherDispatcher::ProcessLauncherRequest()
    {
        // This function runs on SKSE's game thread. CrosshairPickData is read
        // here rather than from the input callback.
        lastSelectedTarget_ = TargetSelector::FindCrosshairTarget(kLauncherRange);

        // The next combat stage will consume this handle to validate combat
        // state and start the launcher animation/damage sequence.
    }

    RE::ObjectRefHandle LauncherDispatcher::GetLastSelectedTarget()
    {
        return lastSelectedTarget_;
    }
}

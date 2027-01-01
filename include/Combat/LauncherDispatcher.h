#pragma once

#include <RE/Skyrim.h>

namespace NarakaLauncher
{
    class LauncherDispatcher
    {
    public:
        // Called only by SKSE's game-thread task queue.
        static void ProcessLauncherRequest();

        // Game-thread-only accessor for the next combat implementation stage.
        [[nodiscard]] static RE::ObjectRefHandle GetLastSelectedTarget();

    private:
        static RE::ObjectRefHandle lastSelectedTarget_;
    };
}

#pragma once

#include <RE/Skyrim.h>

namespace NarakaLauncher
{
    class TargetSelector
    {
    public:
        // Returns the engine's current crosshair actor only when it is within
        // the requested world-space range. The returned handle must be
        // resolved and used on the game thread.
        [[nodiscard]] static RE::ObjectRefHandle FindCrosshairTarget(float a_maxRange);
    };
}

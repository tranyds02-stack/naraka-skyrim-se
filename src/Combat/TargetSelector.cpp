#include "Combat/TargetSelector.h"

#include <cmath>

namespace NarakaLauncher
{
    RE::ObjectRefHandle TargetSelector::FindCrosshairTarget(const float a_maxRange)
    {
        const auto* player = RE::PlayerCharacter::GetSingleton();
        const auto* crosshair = RE::CrosshairPickData::GetSingleton();
        if (!player || !crosshair || a_maxRange <= 0.0f) {
            return {};
        }

        const auto targetHandle = crosshair->targetActor;
        auto* targetRef = targetHandle.get();
        auto* targetActor = targetRef ? skyrim_cast<RE::Actor*>(targetRef) : nullptr;
        if (!targetActor || targetActor == player) {
            return {};
        }

        const auto dx = targetActor->GetPositionX() - player->GetPositionX();
        const auto dy = targetActor->GetPositionY() - player->GetPositionY();
        const auto dz = targetActor->GetPositionZ() - player->GetPositionZ();
        const auto distanceSquared = (dx * dx) + (dy * dy) + (dz * dz);

        if (distanceSquared > (a_maxRange * a_maxRange)) {
            return {};
        }

        return targetHandle;
    }
}

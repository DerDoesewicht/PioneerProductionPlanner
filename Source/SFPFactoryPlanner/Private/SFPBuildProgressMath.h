#pragma once
#include <algorithm>
#include <cstdint>
namespace SFPBuildProgressMath
{
inline int Done(int required, int automatic, int correction)
{
    return static_cast<int>(std::clamp<std::int64_t>(
        static_cast<std::int64_t>(automatic) + correction, 0, std::max(0, required)));
}
inline int AfterObservation(int required, int previousAutomatic, int correction, int observed)
{
    const std::int64_t delta = static_cast<std::int64_t>(std::max(0, observed)) - std::max(0, previousAutomatic);
    std::int64_t remaining = correction;
    // A matching world change catches up with a manual correction. Do not count
    // the same demolition/construction twice when the next server snapshot arrives.
    if (remaining > 0 && delta > 0) remaining = std::max<std::int64_t>(0, remaining - delta);
    if (remaining < 0 && delta < 0) remaining = std::min<std::int64_t>(0, remaining - delta);
    return static_cast<int>(std::clamp<std::int64_t>(static_cast<std::int64_t>(std::max(0, observed)) + remaining,
        0, std::max(0, required)));
}
inline int CorrectionFor(int required, int automatic, int desired)
{
    return std::clamp(desired, 0, std::max(0, required)) - std::max(0, automatic);
}
}

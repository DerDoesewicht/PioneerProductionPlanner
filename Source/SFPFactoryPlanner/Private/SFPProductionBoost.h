#pragma once
#include <algorithm>
#include <cmath>

namespace SFPProductionBoost
{
// An explicit planner assumption, not an edit to the actual game machine.
constexpr double MaximumOverride = 1000.0;
inline bool ValidOverride(double Value)
{
    return std::isfinite(Value) && Value >= 1.0 && Value <= MaximumOverride;
}
template<class Settings> inline bool UsesOverride(const Settings& S)
{
    return S.bOverrideProductionBoost && ValidOverride(S.ProductionBoostOverride);
}
template<class Config> inline int Sloops(const Config& C, int Count)
{
    if (!C.bCanChangeProductionBoost || C.ProductionBoostPerSloop <= 0.0001) return 0;
    return std::min(std::max(0, Count), C.bRuntimeMaxProductionBoostKnown ? std::max(0, C.MaxSomersloops) : 64);
}
template<class Config, class Settings> inline double Resolve(const Config& C, const Settings& S)
{
    if (UsesOverride(S)) return S.ProductionBoostOverride;
    double Boost = std::max(0.001, C.BaseProductionBoost + Sloops(C, S.SomersloopCount) * C.ProductionBoostPerSloop);
    if (C.bRuntimeMaxProductionBoostKnown) Boost = std::min(C.MaxProductionBoost, Boost);
    return std::isfinite(Boost) && Boost > 0.0 ? Boost : 1.0;
}
}

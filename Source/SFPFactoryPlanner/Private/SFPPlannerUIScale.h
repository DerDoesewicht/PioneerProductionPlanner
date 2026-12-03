#pragma once
#include <algorithm>
#include <cmath>

namespace SFPPlannerUIScale
{
inline int SanitizePreference(int Value)
{
    return Value == 0 || Value == 100 || Value == 125 || Value == 150 || Value == 175 || Value == 200 ? Value : 0;
}
// Input is the outer widget's local size, before this additional scale.
// Existing platform/Slate DPI is already accounted for by that geometry.
inline double Resolve(double Width, double Height, int Preference)
{
    if (!std::isfinite(Width) || !std::isfinite(Height) || Width <= 0 || Height <= 0) return 1.0;
    const int Valid = SanitizePreference(Preference);
    const double Requested = Valid == 0 ? std::clamp(Height / 1080.0, 1.0, 2.0) : Valid / 100.0;
    const double Fit = std::min(Width / 1280.0, Height / 720.0);
    return std::max(0.1, std::min(Requested, Fit));
}
}

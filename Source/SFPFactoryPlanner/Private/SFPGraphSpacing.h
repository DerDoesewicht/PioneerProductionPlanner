#pragma once
#include <algorithm>
#include <cmath>
namespace SFPGraphSpacing
{
inline double RowSpacing(double Width, int Rows, double Aspect, bool Spacious)
{
    if (!Spacious || Rows < 2 || !std::isfinite(Width) || Width <= 0) return 570.0;
    if (!std::isfinite(Aspect) || Aspect <= 0) Aspect = 1.8;
    // Expand vertically, never fold/reverse stages or compress existing lanes.
    const double Desired = Width / std::clamp(Aspect, 1.0, 4.0) / (Rows - 1);
    return std::clamp(Desired, 740.0, 2280.0);
}
}

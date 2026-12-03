#pragma once
#include <algorithm>
namespace SFPChecklistNavigation
{
inline int Pages(int openGroups) { return std::max(1, openGroups / 4 + (openGroups % 4 != 0 ? 1 : 0)); }
inline int Step(int page, int direction, int openGroups)
{
    const int last = Pages(openGroups) - 1;
    return std::clamp(std::clamp(page, 0, last) + (direction > 0 ? 1 : direction < 0 ? -1 : 0), 0, last);
}
inline bool Before(double x, double y, int id, double otherX, double otherY, int otherId)
{
    if (x != otherX) return x < otherX;
    if (y != otherY) return y < otherY;
    return id < otherId;
}
}

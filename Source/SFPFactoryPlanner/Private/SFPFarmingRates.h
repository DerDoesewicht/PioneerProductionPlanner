#pragma once
#include <cmath>
namespace SFPFarmingRates
{
inline bool Valid(double seconds, double amount)
{
    return std::isfinite(seconds) && std::isfinite(amount) && seconds > 0.0 && amount > 0.0;
}
inline double PerMinute(double seconds, double amount)
{
    return Valid(seconds, amount) ? amount * 60.0 / seconds : 0.0;
}
}

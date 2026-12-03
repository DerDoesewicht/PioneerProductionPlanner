#pragma once
#include <cmath>
#include <algorithm>
#include <limits>
namespace SFPPowerInputCapacity
{
inline double LineTotal(int Lines, double Rate)
{
    return Lines>=1 && Lines<=1000 && std::isfinite(Rate) && Rate>=0 && Rate<=1000000
        ? Lines*Rate : std::numeric_limits<double>::quiet_NaN();
}
inline bool Fits(double Used,double Available)
{
    return std::isfinite(Used) && std::isfinite(Available) && Used>=0 && Available>=0
        && Used<=Available+std::max(1e-5,Available*1e-7);
}
enum class Probe { Fits, Exceeds, Failed };
struct Result { double MW=0; bool Capped=false; bool Failed=false; };
// Search only the selected recipe configuration. A solver error is not proof
// of a capacity limit: propagate it instead of reporting an artificial maximum.
template<class Evaluate> Result Maximize(Evaluate Test)
{
    double Low=0,High=1;
    for(int Step=0;Step<31;++Step)
    {
        const auto State=Test(High);
        if(State==Probe::Failed) return {Low,false,true};
        if(State==Probe::Exceeds) break;
        Low=High;
        if(High>=1e9) return {Low,true,false};
        High=std::min(1e9,High*2);
    }
    for(int Step=0;Step<40 && High-Low>std::max(1e-5,Low*1e-8);++Step)
    {
        const double Mid=(Low+High)*0.5;
        const auto State=Test(Mid);
        if(State==Probe::Failed) return {Low,false,true};
        if(State==Probe::Fits) Low=Mid; else High=Mid;
    }
    return {Low,false,false};
}
}

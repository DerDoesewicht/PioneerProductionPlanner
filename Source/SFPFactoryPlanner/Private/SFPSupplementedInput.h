#pragma once
#include <algorithm>
namespace SFPSupplementedInput
{
struct Split { double External; double Production; };
inline Split Allocate(double Required,double Capacity,double Allocated)
{
    const double External=std::min(std::max(0.0,Required),std::max(0.0,Capacity-Allocated));
    return {External,std::max(0.0,Required-External)};
}
}

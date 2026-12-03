#include "SFPPowerInputCapacity.h"
#include <cassert>
#include <iostream>
using namespace SFPPowerInputCapacity;
int main()
{
 const double sulfur=LineTotal(1,1200)+LineTotal(1,600)+LineTotal(1,300);
 const double coal=LineTotal(4,600),oil=LineTotal(3,1200)+LineTotal(1,600);
 assert(sulfur==2100 && coal==2400 && oil==4200);
 assert(!std::isfinite(LineTotal(0,600)) && !std::isfinite(LineTotal(1,-1)));
 assert(!std::isfinite(LineTotal(1,std::numeric_limits<double>::infinity())));
 // Synthetic recipe fixture, deliberately not a claim about game recipes.
 // Demand coefficients include 20% self-consumption and 10% reserve.
 double retained=0;
 auto r=Maximize([&](double mw){double gross=mw*1.1/0.8;
   if(!Fits(gross*.2,sulfur)||!Fits(gross*.1,coal)||!Fits(gross*.4,oil))return Probe::Exceeds;
   retained=mw;return Probe::Fits;});
 assert(!r.Failed && !r.Capped && std::abs(r.MW-10500*.8/1.1)<.01 && r.MW==retained);
 // Another selected fuel has different material coefficients.
 auto changed=Maximize([&](double mw){return Fits(mw*.5,coal)&&Fits(mw*.1,oil)?Probe::Fits:Probe::Exceeds;});
 assert(std::abs(changed.MW-4800)<.01);
 auto zero=Maximize([](double mw){return mw>0?Probe::Exceeds:Probe::Fits;});assert(zero.MW==0&&!zero.Failed);
 auto missing=Maximize([](double){return Probe::Exceeds;});assert(missing.MW==0);
 auto error=Maximize([](double mw){return mw>=32?Probe::Failed:Probe::Fits;});assert(error.Failed && !error.Capped);
 auto unbounded=Maximize([](double){return Probe::Fits;});assert(unbounded.Capped && unbounded.MW==1e9);
 auto fractional=Maximize([](double mw){return mw<=.3?Probe::Fits:Probe::Exceeds;});assert(std::abs(fractional.MW-.3)<1e-5);
 assert(Fits(4200,4200) && !Fits(4201,4200) && !Fits(-1,1));
 std::cout<<"PASS: entered line totals, duplicate aggregation, selected fuel coefficients, reserve/self-consumption, bounded maximum, zero/missing input, solver-error propagation, search ceiling and fractional capacity.\n";
}

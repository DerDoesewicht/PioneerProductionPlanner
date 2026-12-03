#pragma once
#include <string>
#include <vector>
using FString=std::string;
template<class T> struct TestArray : std::vector<T> {
 template<class Predicate> const T* FindByPredicate(Predicate P) const { for(const auto& X:*this) if(P(X))return &X;return nullptr; }
};
struct FSFPMachineRuntimeConfig {
 bool bCanChangePotential=true,bRuntimeMaxPotentialKnown=true,bCanChangeProductionBoost=true,bRuntimeMaxProductionBoostKnown=true;
 double MinPotential=.01,MaxPotential=2.5,BaseProductionBoost=1,MaxProductionBoost=2,ProductionBoostPerSloop=.5,ProductionBoostPowerExponent=2;
 int MaxSomersloops=2;
};
struct FSFPMachinePlanSettings {
 double ClockPercent=250,ProductionBoostOverride=1;
 bool bManualClock=true,bOverrideProductionBoost=false,bBalanceClocks=false;
 int SomersloopCount=0;
};
struct FSFPPlannerItemRate {FString ClassPath;double RatePerMinute=0;};
struct FSFPPlannerRecipe {
 TestArray<FSFPPlannerItemRate> Products;
 FSFPMachineRuntimeConfig MachineConfig;
 bool bFuelPowered=false;
 double BasePowerMW=10,PowerExponent=1.6;
};

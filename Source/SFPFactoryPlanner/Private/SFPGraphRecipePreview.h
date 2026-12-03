#pragma once
#include "SFPProductionBoost.h"
#include "SFPPlannerTypes.h"
#include "SFPVariablePower.h"

// Same operating limits as BuildDemand; rates are per minute at the clicked
// step's output, not per craft or per 100%-clock machine.
namespace SFPGraphRecipePreview
{
struct FPreview
{
    bool Valid = false;
    double Cycles = 0, Boost = 1, Clock = 1;
    SFPVariablePower::ConfiguredClocking Machines;
};
inline FPreview Calculate(const FSFPPlannerRecipe& Recipe, const FString& Item,
    double Demand, const FSFPMachinePlanSettings& Settings, bool Automatic)
{
    FPreview Out;
    const auto* Product = Recipe.Products.FindByPredicate([&](const FSFPPlannerItemRate& P) { return P.ClassPath == Item; });
    if (!Product || !std::isfinite(Demand) || Demand <= 0
        || !std::isfinite(Product->RatePerMinute) || Product->RatePerMinute <= 0) return Out;
    const auto& C = Recipe.MachineConfig;
    Out.Clock = SFPVariablePower::RequestedMachineClock(Settings.ClockPercent, Settings.bManualClock,
        Automatic, C.bCanChangePotential, C.bRuntimeMaxPotentialKnown, C.MaxPotential);
    if (C.bCanChangePotential)
        Out.Clock = std::min(std::max(C.MinPotential, Out.Clock), C.bRuntimeMaxPotentialKnown ? C.MaxPotential : 10.0);
    Out.Boost = SFPProductionBoost::Resolve(C, Settings);
    if (!std::isfinite(Out.Boost) || Out.Boost <= 0 || !std::isfinite(Out.Clock) || Out.Clock <= 0) return Out;
    Out.Cycles = Demand / Product->RatePerMinute / Out.Boost;
    Out.Machines = SFPVariablePower::ClockedPowerConfigured(Recipe.BasePowerMW, Out.Cycles,
        Out.Clock, Recipe.PowerExponent, Out.Boost, C.ProductionBoostPowerExponent,
        Settings.bBalanceClocks && C.bCanChangePotential, C.MinPotential);
    Out.Valid = std::isfinite(Out.Cycles);
    return Out;
}
}

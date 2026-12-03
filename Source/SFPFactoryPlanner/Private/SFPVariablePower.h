#pragma once
#include <algorithm>
#include <cmath>

namespace SFPVariablePower
{
    inline double MaximumWithShards(double Base, bool HasSlots, double Slots, double Bonus)
    {
        if (!std::isfinite(Base) || Base <= 0) return 1.0;
        if (!HasSlots || !std::isfinite(Slots) || Slots < 0 || Slots > 1024
            || std::floor(Slots) != Slots || !std::isfinite(Bonus) || Bonus < 0) return Base;
        const double Maximum = Base + Slots * Bonus;
        return std::isfinite(Maximum) && Maximum <= 1000 ? Maximum : Base;
    }

    // Automatic packing requires a discovered runtime limit. Never guess a
    // vanilla limit for modded machines; explicit clocks retain precedence.
    inline double RequestedMachineClock(double ManualPercent, bool Manual,
        bool Automatic, bool CanChange, bool KnownMaximum, double Maximum)
    {
        if (!CanChange) return 1.0;
        if (Automatic && !Manual && std::abs(ManualPercent - 100.0) < 1e-9
            && KnownMaximum && std::isfinite(Maximum) && Maximum > 0.0)
            return Maximum;
        return std::isfinite(ManualPercent) && ManualPercent > 0.0 ? ManualPercent / 100.0 : 1.0;
    }

struct Range { double Minimum = 0, Maximum = 0, Mean = 0; };
inline bool RecipeRange(double Constant, double Factor, double CurveMin,
    double CurveMax, double CurveMean, Range& Out)
{
    if (!std::isfinite(Constant) || !std::isfinite(Factor)
        || !std::isfinite(CurveMin) || !std::isfinite(CurveMax)
        || !std::isfinite(CurveMean) || CurveMin > CurveMax) return false;
    double A = Constant + Factor * CurveMin;
    double B = Constant + Factor * CurveMax;
    Out = {std::min(A, B), std::max(A, B), Constant + Factor * CurveMean};
    return std::isfinite(Out.Minimum) && std::isfinite(Out.Maximum)
        && std::isfinite(Out.Mean) && Out.Minimum >= -0.001
        && Out.Mean >= Out.Minimum - 0.001 && Out.Mean <= Out.Maximum + 0.001;
}
inline double ClockedPower(double PerMachine, double Machines, double Exponent)
{
    if (Machines <= 0) return 0;
    const double Full = std::floor(Machines);
    return PerMachine * (Full + std::pow(Machines - Full, Exponent));
}

struct ConfiguredClocking
{
    int BuiltMachines = 0;
    int FullClockMachines = 0;
    double PartialClock = 0.0;
    double BalancedClock = 0.0;
    double Power = 0.0;
};

/**
 * Distribute a 100%-clock cycle-equivalent machine count over physical machines
 * capped at MaxClock. ProductionBoost affects power only here; the caller is
 * responsible for reducing required production cycles by the boost.
 */
inline ConfiguredClocking ClockedPowerConfigured(
    double PerMachine,
    double CycleEquivalentMachines,
    double MaxClock,
    double PowerExponent,
    double ProductionBoost,
    double ProductionBoostPowerExponent,
    bool BalanceClocks = false,
    double MinimumClock = 0.0)
{
    ConfiguredClocking Out;
    if (!std::isfinite(CycleEquivalentMachines) || CycleEquivalentMachines <= 0.0) return Out;
    const double SafeClock = std::isfinite(MaxClock) && MaxClock > 0.0 ? MaxClock : 1.0;
    const double SafePowerExponent = std::isfinite(PowerExponent) && PowerExponent > 0.0 ? PowerExponent : 1.0;
    const double SafeBoost = std::isfinite(ProductionBoost) && ProductionBoost > 0.0 ? ProductionBoost : 1.0;
    const double SafeBoostExponent = std::isfinite(ProductionBoostPowerExponent) && ProductionBoostPowerExponent > 0.0
        ? ProductionBoostPowerExponent : 1.0;

    // Runtime recipe rates originate from float properties. A mathematically
    // exact boundary such as 1.5 cycle-equivalent machines at 150% can therefore
    // arrive a few ULP above the boundary. Snap only near-integer machine ratios
    // so the planner does not add a second machine at an effectively 0% clock.
    const double MachineRatio = CycleEquivalentMachines / SafeClock;
    const double RoundedMachineRatio = std::round(MachineRatio);
    constexpr double MachineBoundaryTolerance = 1e-6;
    Out.FullClockMachines = static_cast<int>(
        std::abs(MachineRatio - RoundedMachineRatio) <= MachineBoundaryTolerance
            ? RoundedMachineRatio
            : std::floor(MachineRatio));
    double Remainder = CycleEquivalentMachines - static_cast<double>(Out.FullClockMachines) * SafeClock;
    const double RemainderTolerance = std::max(1e-9, SafeClock * MachineBoundaryTolerance);
    if (std::abs(Remainder) <= RemainderTolerance) Remainder = 0.0;
    if (Remainder > SafeClock) Remainder = SafeClock;
    Out.PartialClock = Remainder;
    Out.BuiltMachines = Out.FullClockMachines + (Remainder > 0.0 ? 1 : 0);
    if (Out.BuiltMachines <= 0) Out.BuiltMachines = 1;

    const double BoostMultiplier = std::pow(SafeBoost, SafeBoostExponent);
    if (BalanceClocks)
    {
        const double EqualClock = std::min(SafeClock, CycleEquivalentMachines / Out.BuiltMachines);
        const double Minimum = std::isfinite(MinimumClock) ? std::max(0.0, MinimumClock) : 0.0;
        // Do not turn an infeasible below-minimum clock into a valid-looking balanced plan.
        if (EqualClock >= Minimum && EqualClock > 0.0)
        {
            Out.BalancedClock = EqualClock;
            Out.FullClockMachines = Out.BuiltMachines;
            Out.PartialClock = 0.0;
            Out.Power = PerMachine * BoostMultiplier * Out.BuiltMachines * std::pow(EqualClock, SafePowerExponent);
            return Out;
        }
    }
    Out.Power = PerMachine * BoostMultiplier
        * (static_cast<double>(Out.FullClockMachines) * std::pow(SafeClock, SafePowerExponent)
            + (Remainder > 0.0 ? std::pow(Remainder, SafePowerExponent) : 0.0));
    return Out;
}
struct AlienAugmentation
{
    double BaseBeforeMultiplier = 0.0;
    double Multiplier = 1.0;
    double GrossPower = 0.0;
    double Contribution = 0.0;
};

/** Apply Alien Power Augmenter generation without baking vanilla constants into the math helper. */
inline AlienAugmentation ApplyAlienAugmentation(
    double GeneratorGrossPower,
    int PassiveCount,
    int FueledCount,
    double BasePowerPerAugmenter,
    double PassiveBoostPerAugmenter,
    double FueledBoostPerAugmenter)
{
    AlienAugmentation Out;
    const double SafeGenerator = std::isfinite(GeneratorGrossPower) ? std::max(0.0, GeneratorGrossPower) : 0.0;
    const int SafePassive = std::max(0, PassiveCount);
    const int SafeFueled = std::max(0, FueledCount);
    const double SafeBase = std::isfinite(BasePowerPerAugmenter) ? std::max(0.0, BasePowerPerAugmenter) : 0.0;
    const double SafePassiveBoost = std::isfinite(PassiveBoostPerAugmenter) ? std::max(0.0, PassiveBoostPerAugmenter) : 0.0;
    const double SafeFueledBoost = std::isfinite(FueledBoostPerAugmenter) ? std::max(0.0, FueledBoostPerAugmenter) : 0.0;
    const double AugmenterBase = static_cast<double>(SafePassive + SafeFueled) * SafeBase;
    Out.BaseBeforeMultiplier = SafeGenerator + AugmenterBase;
    Out.Multiplier = 1.0 + static_cast<double>(SafePassive) * SafePassiveBoost
        + static_cast<double>(SafeFueled) * SafeFueledBoost;
    Out.GrossPower = Out.BaseBeforeMultiplier * Out.Multiplier;
    Out.Contribution = std::max(0.0, Out.GrossPower - SafeGenerator);
    return Out;
}

/** Generator MW required before augmentation to reach a requested total gross output. */
inline double GeneratorGrossForTarget(
    double RequiredTotalGrossPower,
    int PassiveCount,
    int FueledCount,
    double BasePowerPerAugmenter,
    double PassiveBoostPerAugmenter,
    double FueledBoostPerAugmenter)
{
    const AlienAugmentation ZeroGenerator = ApplyAlienAugmentation(
        0.0, PassiveCount, FueledCount, BasePowerPerAugmenter,
        PassiveBoostPerAugmenter, FueledBoostPerAugmenter);
    const double Required = std::isfinite(RequiredTotalGrossPower) ? std::max(0.0, RequiredTotalGrossPower) : 0.0;
    if (ZeroGenerator.Multiplier <= 0.0) return Required;
    return std::max(0.0, Required / ZeroGenerator.Multiplier
        - (ZeroGenerator.BaseBeforeMultiplier));
}

}

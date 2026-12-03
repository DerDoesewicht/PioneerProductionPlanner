#pragma once
#include <cmath>

// Long-run renewal yield for KAPI RollSlugs: reset after success, increasing
// chance after failure. Does not use a live machine's transient bonus counter.
namespace SFPSlugYield
{
inline double PerCycle(double ProbabilityPercent, double Multiplier, bool Increasing)
{
    if (!std::isfinite(ProbabilityPercent) || ProbabilityPercent <= 0.0) return 0.0;
    if (ProbabilityPercent >= 100.0) return 1.0;
    if (!Increasing || !std::isfinite(Multiplier) || Multiplier <= 0.0)
        return ProbabilityPercent / 100.0;
    double Survival = 1.0, ExpectedTrials = 0.0;
    float Chance = static_cast<float>(ProbabilityPercent);
    const float Step = static_cast<float>(ProbabilityPercent * Multiplier);
    if (Step <= 0.0f) return ProbabilityPercent / 100.0;
    for (int Index = 0; Index < 200000; ++Index)
    {
        ExpectedTrials += Survival;
        const double P = Chance >= 100.0f ? 1.0 : Chance / 100.0;
        Survival *= 1.0 - P;
        if (Survival < 1e-13) return 1.0 / ExpectedTrials;
        const float Next = Chance + Step;
        if (Next == Chance) return 1.0 / (ExpectedTrials + Survival / P);
        Chance = Next > 100.0f ? 100.0f : Next;
    }
    // Reject pathological metadata instead of inventing a converged rate.
    return 0.0;
}
}

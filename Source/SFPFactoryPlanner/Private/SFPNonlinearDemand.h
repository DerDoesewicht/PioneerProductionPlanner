#pragma once
#include <algorithm>
#include <cmath>
#include <vector>
#include <utility>
namespace SFPNonlinearDemand
{
using Vector = std::vector<double>;
inline bool FiniteNonnegative(const Vector& V)
{
    for (double X : V) if (!std::isfinite(X) || X < 0.0) return false;
    return true;
}
inline bool Close(const Vector& A, const Vector& B)
{
    if (A.size() != B.size()) return false;
    for (size_t I=0; I<A.size(); ++I)
        if (std::abs(A[I]-B[I]) > 1e-7 * std::max(1.0, std::max(A[I],B[I]))) return false;
    return true;
}
// Solve non-linear fuel/operating-fluid inputs together with their upstream
// material supply. Never publish a non-converged or non-finite plan.
template<class Evaluate, class Solve>
bool Converge(Vector& Rates, Vector& Actual, Evaluate EvaluateDemand, Solve SolveSupply)
{
    Vector Used;
    bool HasUsed=false;
    const size_t RateCount=Rates.size();
    for (int Pass=0; Pass<64; ++Pass)
    {
        if (!FiniteNonnegative(Rates) || !EvaluateDemand(Rates, Actual) || !FiniteNonnegative(Actual)) return false;
        if (Actual.empty() || (HasUsed && Close(Actual,Used))) return true;
        if (HasUsed && Actual.size()!=Used.size()) return false;
        Vector Next=Actual;
        if (HasUsed) for(size_t I=0; I<Next.size(); ++I) Next[I]=0.5*Actual[I]+0.5*Used[I];
        Vector NewRates;
        if (!SolveSupply(Next,NewRates) || NewRates.size()!=RateCount || !FiniteNonnegative(NewRates)) return false;
        Used=std::move(Next); Rates=std::move(NewRates); HasUsed=true;
    }
    return false;
}
inline double FuelRate(double PowerMW, double EnergyMJ, bool Fluid)
{
    if (!std::isfinite(PowerMW) || PowerMW < 0 || !std::isfinite(EnergyMJ) || EnergyMJ <= 0) return -1;
    return PowerMW * 60.0 / EnergyMJ / (Fluid ? 1000.0 : 1.0);
}
}

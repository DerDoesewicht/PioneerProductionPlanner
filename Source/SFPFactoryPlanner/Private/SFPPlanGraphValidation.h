#pragma once
#include <cmath>
namespace SFPPlanGraphValidation
{
enum class Error { None, Empty, NodeId, Number, Edge };
template<class Nodes, class Edges> Error Check(const Nodes& N, const Edges& E)
{
    int Count=0;
    for(const auto& X:N)
    {
        if(X.Id!=Count++) return Error::NodeId;
        if(!std::isfinite(X.RatePerMinute) || X.RatePerMinute<0 || !std::isfinite(X.MachineCount) || X.MachineCount<0
            || !std::isfinite(X.PowerMW) || X.PowerMW<0 || !std::isfinite(X.ProductionBoost) || X.ProductionBoost<=0
            || !std::isfinite(X.FuelRatePerMinute) || X.FuelRatePerMinute<0 || !std::isfinite(X.ConfiguredClockPercent) || X.ConfiguredClockPercent<0
            || !std::isfinite(X.BalancedClockPercent) || X.BalancedClockPercent<0 || X.BalancedClockPercent>X.ConfiguredClockPercent
            || X.BuiltMachineCount<0) return Error::Number;
    }
    if(Count==0) return Error::Empty;
    bool HasEdge=false;
    for(const auto& X:E)
    {
        HasEdge=true;
        if(X.SourceNodeId<0 || X.SourceNodeId>=Count || X.TargetNodeId<0 || X.TargetNodeId>=Count
            || !std::isfinite(X.RatePerMinute) || X.RatePerMinute<0) return Error::Edge;
    }
    return HasEdge ? Error::None : Error::Empty;
}
}

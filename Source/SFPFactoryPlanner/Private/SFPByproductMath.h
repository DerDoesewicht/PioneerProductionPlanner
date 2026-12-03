#pragma once
#include <vector>
#include <set>
#include <map>
#include <cmath>
#include <algorithm>
#include <limits>
#include <utility>

namespace SFPByproductMath
{
constexpr double Epsilon = 1e-8;
struct Link { int From, To, Item, Template; double Rate; };

// Undo transport-only junctions without changing per-item mass flow.
inline bool Flatten(const std::vector<Link>& Input, const std::set<int>& Routing,
    std::vector<Link>& Output)
{
    Output.clear();
    for (const auto& Start : Input)
    {
        if (Routing.count(Start.From) || Start.Rate <= Epsilon) continue;
        struct Pending { Link Edge; std::set<int> Visited; };
        std::vector<Pending> Queue{{Start, {}}};
        while (!Queue.empty())
        {
            auto Current = Queue.back(); Queue.pop_back();
            if (!Routing.count(Current.Edge.To)) { Output.push_back(Current.Edge); continue; }
            if (!Current.Visited.insert(Current.Edge.To).second) return false;
            double Total = 0;
            for (const auto& Next : Input)
                if (Next.From == Current.Edge.To && Next.Item == Start.Item) Total += Next.Rate;
            if (!std::isfinite(Total) || Total <= Epsilon) return false;
            for (const auto& Next : Input)
            {
                if (Next.From != Current.Edge.To || Next.Item != Start.Item || Next.Rate <= Epsilon) continue;
                auto Edge = Current.Edge;
                Edge.To = Next.To; Edge.Rate *= Next.Rate / Total;
                Queue.push_back({Edge, Current.Visited});
                if (Queue.size() + Output.size() > 100000) return false;
            }
        }
    }
    return true;
}

// Replace an extension's external source with actual remaining by-product edges.
// Transactional: on shortage, neither graph is changed.
inline bool Consume(std::vector<Link>& Base, std::vector<Link>& Extension,
    const std::set<int>& Sinks, int Source, int Item)
{
    double Available = 0, Need = 0;
    for (const auto& E : Base) if (Sinks.count(E.To) && E.Item == Item) Available += E.Rate;
    for (const auto& E : Extension) if (E.From == Source && E.Item == Item) Need += E.Rate;
    if (!std::isfinite(Need) || !std::isfinite(Available) || Need <= Epsilon
        || Need > Available + std::max(Epsilon, Available * 1e-7)) return false;
    auto B = Base; auto X = Extension;
    std::vector<Link> Added;
    for (auto& Demand : X)
    {
        if (Demand.From != Source || Demand.Item != Item) continue;
        double Remaining = Demand.Rate;
        for (auto& Supply : B)
        {
            if (!Sinks.count(Supply.To) || Supply.Item != Item) continue;
            const double Used = std::min(Remaining, Supply.Rate);
            if (Used > Epsilon)
            {
                Added.push_back({Supply.From, Demand.To, Item, Demand.Template, Used});
                Supply.Rate -= Used; Remaining -= Used;
            }
        }
        if (Remaining > std::max(Epsilon, Demand.Rate * 1e-7)) return false;
        Demand.Rate = 0;
    }
    Base = std::move(B); Extension = std::move(X);
    Extension.insert(Extension.end(), Added.begin(), Added.end());
    return true;
}

inline double Scale(const std::map<int, double>& Inputs, const std::map<int, double>& Surplus)
{
    double Result = std::numeric_limits<double>::infinity();
    for (const auto& Input : Inputs)
    {
        if (!std::isfinite(Input.second) || Input.second <= Epsilon) return 0;
        const auto Found = Surplus.find(Input.first);
        if (Found != Surplus.end() && Found->second > Epsilon)
            Result = std::min(Result, Found->second / Input.second);
    }
    return std::isfinite(Result) && Result > Epsilon ? Result : 0;
}
}

namespace SFPByproductMath
{
// Keep only an evaluated feasible result. No untested target is returned.
template<class Evaluate>
bool FindFeasibleAmount(double Upper, Evaluate Check)
{
    if (!std::isfinite(Upper) || Upper <= Epsilon) return false;
    if (Check(Upper)) return true;
    double High = Upper, Low = Upper;
    bool Found = false;
    for (int I = 0; I < 12; ++I)
    {
        Low *= 0.5;
        if (Check(Low)) { Found = true; break; }
        High = Low;
    }
    if (!Found) return false;
    for (int I = 0; I < 8; ++I)
    {
        const double Mid = (Low + High) * 0.5;
        if (Check(Mid)) Low = Mid; else High = Mid;
    }
    return true;
}
}

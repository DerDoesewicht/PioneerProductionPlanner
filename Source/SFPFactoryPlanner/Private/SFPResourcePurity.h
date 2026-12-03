#pragma once

// Planner order is Impure, Normal, Pure. Native enum names, not localized
// labels, substrings or enum ordinals, define the mapping. RP_Inpure is the
// spelling in FactoryGame (and contains "pure", which broke the old reader).
namespace SFPResourcePurity
{
    template <typename PurityEnum>
    constexpr int ToPlannerIndex(PurityEnum Value)
    {
        switch (Value)
        {
        case PurityEnum::RP_Inpure: return 0;
        case PurityEnum::RP_Normal: return 1;
        case PurityEnum::RP_Pure: return 2;
        default: return -1;
        }
    }
}

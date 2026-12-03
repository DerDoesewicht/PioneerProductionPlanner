#include "SFPResourcePurity.h"
#include <cassert>
#include <iostream>
#include <string_view>

// Deliberately shuffled native values catch accidental ordinal passthrough.
enum class NativePurity { RP_Inpure = 7, RP_Normal = 4, RP_Pure = 0, Unknown = 99 };
int main()
{
    using SFPResourcePurity::ToPlannerIndex;
    static_assert(ToPlannerIndex(NativePurity::RP_Inpure) == 0);
    static_assert(ToPlannerIndex(NativePurity::RP_Normal) == 1);
    static_assert(ToPlannerIndex(NativePurity::RP_Pure) == 2);
    static_assert(ToPlannerIndex(NativePurity::Unknown) == -1);
    // Reproduce the old substring collision from the reported impure node.
    constexpr std::string_view legacy = "RP_Inpure";
    static_assert(legacy.find("Impure") == std::string_view::npos);
    static_assert(legacy.find("pure") != std::string_view::npos);
    int totals[3] = {};
    for (auto value : {NativePurity::RP_Inpure, NativePurity::Unknown})
    {
        const int index = ToPlannerIndex(value);
        if (index >= 0) ++totals[index];
    }
    assert(totals[0] == 1 && totals[1] == 0 && totals[2] == 0);
    std::cout << "resource_purity: PASS (impure inventory, all purities, unknown, shuffled ordinals)\n";
}

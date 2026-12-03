#pragma once
#include <string_view>
#include <cstdint>

// Only identity/routing rules live here. Amounts and speeds come from runtime CDOs.
namespace SFPPEPCompatibility
{
inline bool DisabledExtractor(bool PEPModuleLoaded, std::string_view Recipe, bool HasProducer)
{
    if (!PEPModuleLoaded || HasProducer) return false;
    return Recipe == "/Game/FactoryGame/Recipes/Buildings/Recipe_WaterPump.Recipe_WaterPump_C"
        || Recipe == "/Game/FactoryGame/Recipes/Buildings/Recipe_OilPump.Recipe_OilPump_C"
        || Recipe == "/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingSmasher.Recipe_FrackingSmasher_C"
        || Recipe == "/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingExtractor.Recipe_FrackingExtractor_C";
}
inline bool IsRawBiomass(std::string_view Resource)
{
    return Resource == "/PEP_Mod/BuildableResourceNodes/NodeBuildables/Biomass/SKBK_RDesc_Biomass.SKBK_RDesc_Biomass_C";
}
// PEP science processors serialize a product entry with Amount=0.
// A sink/research operation must not become a production recipe.
inline bool HasProductOutput(std::int64_t Amount) { return Amount > 0; }
inline bool ValidPurity(int Purity) { return Purity >= 0 && Purity <= 2; }
inline bool AllowPurity(bool OptionalResource, unsigned Mask, int Purity)
{
    return ValidPurity(Purity) && (!OptionalResource || (Mask & (1u << Purity)) != 0);
}
}

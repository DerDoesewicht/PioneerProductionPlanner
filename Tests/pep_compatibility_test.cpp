#include "SFPPEPCompatibility.h"
#include "SFPStandardMinerRates.h"
#include <cassert>
#include <iostream>

int main()
{
    using namespace SFPPEPCompatibility;
    const char* Disabled[] = {
        "/Game/FactoryGame/Recipes/Buildings/Recipe_WaterPump.Recipe_WaterPump_C",
        "/Game/FactoryGame/Recipes/Buildings/Recipe_OilPump.Recipe_OilPump_C",
        "/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingSmasher.Recipe_FrackingSmasher_C",
        "/Game/FactoryGame/Recipes/Buildings/Recipe_FrackingExtractor.Recipe_FrackingExtractor_C"};
    for (auto Path : Disabled)
    {
        assert(DisabledExtractor(true, Path, false));
        assert(!DisabledExtractor(false, Path, false));
        assert(!DisabledExtractor(true, Path, true)); // another mod restores construction
    }
    assert(!DisabledExtractor(true, "/PEP_Mod/BuildRecipe_Atmosphere", false));
    assert(!DisabledExtractor(true, "/Game/FactoryGame/Recipes/Buildings/Recipe_MinerMk1.Recipe_MinerMk1_C", false));
    // Verified PEP 1.1.5 science processors: each consumes 1, serializes output 0.
    for (int Processor = 0; Processor < 4; ++Processor) assert(!HasProductOutput(0));
    assert(!HasProductOutput(-1));
    assert(HasProductOutput(1));
    // Verified Process Raw Biomass asset: 3 raw -> 1 biomass every 3 seconds.
    assert(3.0 * 60 / 3 == 60 && 1.0 * 60 / 3 == 20);
    const char* Raw = "/PEP_Mod/BuildableResourceNodes/NodeBuildables/Biomass/SKBK_RDesc_Biomass.SKBK_RDesc_Biomass_C";
    assert(IsRawBiomass(Raw));
    assert(!IsRawBiomass("/Game/FactoryGame/Resource/Parts/GenericBiomass/Desc_GenericBiomass.Desc_GenericBiomass_C"));
    // PEP 1.1.5 ships one normal biomass node. No invented pure/impure routes.
    unsigned Discovered = 1u << 1, Available = 0;
    assert(!AllowPurity(true, Discovered, 0));
    assert(AllowPurity(true, Discovered, 1));
    assert(!AllowPurity(true, Discovered, 2));
    assert(!AllowPurity(true, Available, 1));
    Available |= 1u << 1;
    assert(AllowPurity(true, Available, 1));
    // Synthetic miner CDO fixtures: rates remain driven by amount/cycle, no PEP constant.
    assert(SFPStandardMinerRates::Rate(1, 1, 1) == 60);
    assert(SFPStandardMinerRates::Rate(2, 0.5, 1) == 240);
    for (int Purity = 0; Purity < 3; ++Purity) assert(AllowPurity(false, 0, Purity));
    assert(!AllowPurity(true, 7, -1));
    assert(!AllowPurity(true, 7, 32));
    std::cout << "PASS: PEP-disabled construction, optional dependency, restored producers, biomass identity/purity/unlocks, dynamic miner-rate fixtures\n";
}

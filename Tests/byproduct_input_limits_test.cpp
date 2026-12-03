#include "SFPPowerInputCapacity.h"
#include "SFPByproductMath.h"
#include <cassert>
#include <iostream>

int main()
{
    using namespace SFPPowerInputCapacity;
    // Reproduce a maximum-search result that the old Add check rejected even
    // when the proposed extension did not consume this saturated input at all.
    double accepted = 0;
    const auto maximum = Maximize([&](double demand) {
        if (!Fits(demand, 2100.0)) return Probe::Exceeds;
        accepted = demand;
        return Probe::Fits;
    });
    assert(!maximum.Failed && !maximum.Capped);
    assert(accepted > 2100.0 + 1e-6); // old ApplyByproduct would reject this
    assert(Fits(accepted, 2100.0));
    assert(!Fits(accepted + 0.01, 2100.0)); // still reject real excess

    // Synthetic recipe fixture, not an assertion about Satisfactory recipes:
    // supplied crude oil 4800, already used 3870, available by-product 645.
    // Product uses 1.5 oil and 0.8 by-product per unit. Partial output must work
    // despite the unrelated saturated input above.
    double product = 0;
    assert(!SFPByproductMath::FindFeasibleAmount(806.25, [&](double amount) {
        return accepted <= 2100.0 + 1e-6 && Fits(3870 + 1.5 * amount, 4800);
    }));
    assert(SFPByproductMath::FindFeasibleAmount(806.25, [&](double amount) {
        if (!Fits(accepted, 2100) || !Fits(3870 + 1.5 * amount, 4800)
            || !Fits(0.8 * amount, 645)) return false;
        product = amount;
        return true;
    }));
    // Existing preview search uses eight bisection refinements.
    assert(product > 618 && product <= 620.001);

    // The power extension spends some production on its own electricity:
    // keep the same limits; do not turn gross output into net power directly.
    double netPower = 0;
    assert(SFPByproductMath::FindFeasibleAmount(806.25, [&](double net) {
        const double totalProduct = net * 1.1;
        if (!Fits(accepted, 2100) || !Fits(3870 + 1.5 * totalProduct, 4800)
            || !Fits(0.8 * totalProduct, 645)) return false;
        netPower = net;
        return true;
    }));
    assert(netPower > 562 && netPower < product);
    assert(!Fits(4801, 4800));
    assert(!Fits(-1, 4800));
    assert(!Fits(std::numeric_limits<double>::quiet_NaN(), 4800));
    std::cout << "PASS: reproduced old maximum/Add tolerance mismatch; shared tolerance permits partial product/power extension and rejects real excess.\n";
}

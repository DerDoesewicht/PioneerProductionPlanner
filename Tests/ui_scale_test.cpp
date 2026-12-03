#include "SFPPlannerUIScale.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <limits>

int main()
{
    using namespace SFPPlannerUIScale;
    auto Eq = [](double A, double B) { return std::abs(A-B) < 1e-8; };
    assert(Eq(Resolve(1920,1080,0),1));
    assert(Eq(Resolve(2560,1440,0),4.0/3.0));
    assert(Eq(Resolve(3840,2160,0),2));
    assert(Eq(Resolve(7680,1440,0),4.0/3.0)); // ultrawide width must not inflate scale
    assert(Eq(Resolve(1920,1080,150),1.5));
    assert(Eq(Resolve(1280,720,200),1)); // do not clip close/menu controls
    assert(Eq(Resolve(3840,2160,100),1)); // explicit override
    assert(Eq(Resolve(1920,1080,0),1)); // 4K at existing 2x DPI = 1920x1080 local
    assert(SanitizePreference(-50)==0 && SanitizePreference(999)==0);
    assert(Eq(Resolve(3840,2160,999),2));
    assert(Eq(Resolve(0,0,200),1));
    assert(Eq(Resolve(std::numeric_limits<double>::quiet_NaN(),1080,0),1));
    for (int W : {1280,1366,1920,2560,3440,3840,7680})
        for (int H : {720,768,1080,1440,2160})
            for (int P : {0,100,125,150,175,200})
            {
                double S=Resolve(W,H,P);
                assert(std::isfinite(S) && S>0 && S<=2);
                assert(W/S>=1280-1e-6 && H/S>=720-1e-6);
            }
    std::cout << "PASS: UI scaling 720p/1080p/1440p/4K/ultrawide, manual override, inherited DPI, viewport fit, invalid preferences\n";
}

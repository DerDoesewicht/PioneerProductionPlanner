#include "SFPByproductMath.h"
#include <cassert>
#include <iostream>
using namespace SFPByproductMath;
int main(){
 // Material crosses a routing junction into a surplus sink.
 std::vector<Link> raw{{0,1,0,0,100},{1,2,0,1,100}},base,extra{{3,4,0,2,60}};
 assert(Flatten(raw,{1},base));assert(base.size()==1&&base[0].From==0&&base[0].To==2);
 assert(Consume(base,extra,{2},3,0));
 double remaining=0,connected=0;
 for(const auto& e:base)if(e.To==2)remaining+=e.Rate;
 for(const auto& e:extra)if(e.From==0&&e.To==4)connected+=e.Rate;
 assert(remaining==40&&connected==60);
 auto preserved=base;std::vector<Link> tooMuch{{5,6,0,3,41}};
 assert(!Consume(base,tooMuch,{2},5,0));assert(base[0].Rate==preserved[0].Rate&&tooMuch[0].Rate==41);
 double kept=0;assert(FindFeasibleAmount(100,[&](double x){if(x>40)return false;kept=x;return true;}));assert(kept>39&&kept<=40);
 assert(!FindFeasibleAmount(100,[](double){return false;}));
 std::cout<<"PASS: byproduct routing flattening, actual new graph link, residual conservation, transactional rejection and bounded preview search.\n";
}

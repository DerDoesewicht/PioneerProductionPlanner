#include "SFPNonlinearDemand.h"
#include "SFPVariablePower.h"
#include "SFPMaterialBalance.h"
#include <cassert>
#include <iostream>
using V=std::vector<double>;
bool near(double a,double b){return std::abs(a-b)<=1e-6*std::max(1.,std::max(a,b));}
int main(){
 // Real material solver, shared burner graph: seeded fuel 1.0, later demand 1.01.
 // Both outputs are constrained; fuel is also an ordinary ingredient.
 for(bool balanced:{false,true})for(double need:{.4,1.,1.01,1.5,3.,4.3}) {
  V rates{1,1},actual;
  const double ingredient=.2;
  bool ok=SFPNonlinearDemand::Converge(rates,actual,
   [&](const V& x,V& out){
    auto c=SFPVariablePower::ClockedPowerConfigured(1,x[0],1,1.321928,1,1,balanced,.01);
    out={c.Power};return true;},
   [&](const V& fuel,V& x){
    return SFPMaterialBalance::Solve({{1,0},{2,0},{-ingredient,1}},
      {need,2*need,fuel[0]},{0,1},{1,1},x);});
  assert(ok&&near(rates[0],need));
  auto c=SFPVariablePower::ClockedPowerConfigured(1,need,1,1.321928,1,1,balanced,.01);
  assert(near(actual[0],c.Power));assert(near(rates[1],c.Power+ingredient*need));
 }
 // An oversized seed must not reject a feasible capped fuel supply.
 // DynamicNet removes the seed component before the first solve.
 {
  V rates,actual;
  const SFPMaterialBalance::Matrix seed={{1,0},{-2,1},{0,-1}};
  const SFPMaterialBalance::Matrix dynamic={{1,0},{0,1},{0,-1}};
  const V demand={1.01,0,-.85};
  assert(!SFPMaterialBalance::Solve(seed,demand,{0,1},{1,1},rates));
  assert(SFPMaterialBalance::Solve(dynamic,demand,{0,1},{1,1},rates));
  assert(SFPNonlinearDemand::Converge(rates,actual,
   [](const V& r,V& out){out={SFPVariablePower::ClockedPowerConfigured(1,r[0],1,1.321928,1,1,true,.01).Power};return true;},
   [&](const V& fuel,V& r){auto d=demand;d[1]+=fuel[0];return SFPMaterialBalance::Solve(dynamic,d,{0,1},{1,1},r);}));
  assert(rates[1]<=.85 && near(rates[1],actual[0]));
 }
 auto a=SFPVariablePower::ClockedPowerConfigured(1,1,1,1.321928,1,1,true,.01);
 auto b=SFPVariablePower::ClockedPowerConfigured(1,1.01,1,1.321928,1,1,true,.01);
 assert(b.Power<a.Power); // regression that positive fuel deltas alone cannot handle
 // Upstream burner consumes the same fuel it produces; stable fixed point.
 V x{1,1},d;
 assert(SFPNonlinearDemand::Converge(x,d,[](const V& r,V& out){out={.2*r[1]};return true;},
  [](const V& in,V& r){r={1,1+in[0]};return true;}));
 assert(near(x[1],1.25));
 // Coupled operating fluid: physical count depends on the final production load.
 x={1,1};
 assert(SFPNonlinearDemand::Converge(x,d,[](const V& r,V& out){
  auto c=SFPVariablePower::ClockedPowerConfigured(1,r[0],1,1.6,1,1,true,.01);
  out={double(c.BuiltMachines)*2,c.Power};return true;},
  [](const V& in,V& r){r={1.7,in[0]+in[1]};return true;}));
 assert(d[0]==4);
 // Non-convergent/singular supply, invalid values and wrong shapes must fail.
 x={1};assert(!SFPNonlinearDemand::Converge(x,d,[](const V& r,V& o){o={r[0]+1};return true;},[](const V& a,V& r){r=a;return true;}));
 x={1};assert(!SFPNonlinearDemand::Converge(x,d,[](const V&,V& o){o={-1};return true;},[](const V&,V&){return true;}));
 x={1};assert(!SFPNonlinearDemand::Converge(x,d,[](const V&,V& o){o={1};return true;},[](const V&,V&){return false;}));
 assert(near(SFPNonlinearDemand::FuelRate(10,20,false),30));
 assert(near(SFPNonlinearDemand::FuelRate(10,20,true),.03));
 std::cout<<"PASS: actual LP + nonlinear burner/ingredient/coproduct balance, lower fuel after balanced split, supply feedback, physical operating fluid, bounded failure, fluid units.\n";
}

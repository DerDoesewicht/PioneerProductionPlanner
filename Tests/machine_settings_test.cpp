#include "SFPVariablePower.h"
#include "SFPProductionBoost.h"
#include "SFPMaterialBalance.h"
#include <cassert>
#include <limits>
#include <random>
#include <iostream>
struct Config {
 bool bCanChangeProductionBoost=true, bRuntimeMaxProductionBoostKnown=true;
 double BaseProductionBoost=1, MaxProductionBoost=2, ProductionBoostPerSloop=.5;
 int MaxSomersloops=2;
};
struct Settings {
 bool bOverrideProductionBoost=false;
 double ProductionBoostOverride=1;
 int SomersloopCount=0;
};
bool near(double a,double b) { return std::abs(a-b)<1e-8*std::max(1.,std::max(std::abs(a),std::abs(b))); }
int main() {
 using namespace SFPVariablePower;
 Config c;Settings s;
 assert(SFPProductionBoost::Resolve(c,s)==1);
 s.SomersloopCount=2;assert(SFPProductionBoost::Resolve(c,s)==2);
 for(double boost:{3.,5.,9.,2.75,1000.}) {
  s.bOverrideProductionBoost=true;s.ProductionBoostOverride=boost;
  assert(SFPProductionBoost::Resolve(c,s)==boost); // replaces rather than multiplies vanilla 2x
  double cycles=900./30./SFPProductionBoost::Resolve(c,s);
  assert(near(cycles*30.*boost,900.));
  assert(near(cycles*15.,450./boost)); // ingredient per cycle stays unchanged
  assert(near(cycles*10.*boost,300.)); // coproduct uses same output boost
  SFPMaterialBalance::Vector rates;
  bool solved=SFPMaterialBalance::Solve({{-15,1},{30*boost,0},{10*boost,0}},
      {0,102*boost,34*boost},{0,1},{1,1},rates);
  if(!solved) std::cerr<<"Material fixture failed at boost "<<boost<<"\n";
  assert(solved);
  assert(near(rates[0],3.4) && near(rates[1],51));
  auto afterBalance=ClockedPowerConfigured(10,rates[0],2.5,1.6,boost,2,true,.01);
  assert(afterBalance.BuiltMachines==2 && near(afterBalance.BalancedClock,1.7));
 }
 for(double invalid:{0.,-1.,.99,1000.01,std::numeric_limits<double>::infinity(),std::numeric_limits<double>::quiet_NaN()}) {
  s.ProductionBoostOverride=invalid;
  assert(!SFPProductionBoost::UsesOverride(s));assert(SFPProductionBoost::Resolve(c,s)==2);
 }
 s.ProductionBoostOverride=9;s.bOverrideProductionBoost=false;
 assert(SFPProductionBoost::Resolve(c,s)==2); // turning override off restores saved vanilla sloops
 s.bOverrideProductionBoost=true;c.bCanChangeProductionBoost=false;
 assert(SFPProductionBoost::Resolve(c,s)==9); // explicit mod assumption works without runtime capability discovery
 s.bOverrideProductionBoost=false;assert(SFPProductionBoost::Resolve(c,s)==1);
 auto packed=ClockedPowerConfigured(10,3.4,2.5,1.6,1,2);
 assert(packed.BuiltMachines==2 && packed.FullClockMachines==1 && near(packed.PartialClock,.9));
 assert(packed.BalancedClock==0);
 auto balanced=ClockedPowerConfigured(10,3.4,2.5,1.6,1,2,true,.01);
 assert(balanced.BuiltMachines==2 && balanced.FullClockMachines==2 && near(balanced.BalancedClock,1.7));
 assert(balanced.PartialClock==0 && balanced.Power<packed.Power);
 assert(near(balanced.Power,20*std::pow(1.7,1.6)));
 auto exact=ClockedPowerConfigured(10,5,2.5,1.6,1,2,true,.01);
 assert(exact.BuiltMachines==2 && exact.BalancedClock==2.5);
 auto low=ClockedPowerConfigured(10,.005,2.5,1.6,1,2,true,.01);
 assert(low.BalancedClock==0); // requested distribution cannot satisfy the discovered minimum
 auto empty=ClockedPowerConfigured(10,0,2.5,1.6,1,2,true,.01);
 assert(empty.BuiltMachines==0 && empty.Power==0);
 std::mt19937 random(180);
 for(int i=0;i<20000;i++) {
  double total=.1+(random()%1000000)/1000., cap=.1+(random()%9900)/1000.;
  auto a=ClockedPowerConfigured(12,total,cap,1.6,3,2);
  auto b=ClockedPowerConfigured(12,total,cap,1.6,3,2,true,.00001);
  assert(a.BuiltMachines==b.BuiltMachines);
  assert(b.BalancedClock<=cap && b.BalancedClock>0);
  assert(std::abs(b.BuiltMachines*b.BalancedClock-total)<=cap*1.1e-6);
  assert(b.Power<=a.Power+1e-6*std::max(1.,a.Power));
 }
 std::cout<<"PASS: overrides 3/5/9 and fractions, old defaults, invalid values, input/coproduct math, 340% split, power, limits, 20000 distributions.\n";
}

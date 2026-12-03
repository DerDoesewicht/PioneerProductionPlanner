#include "SFPGraphRecipePreview.h"
#include <cassert>
#include <iostream>
int main(){
 FSFPPlannerRecipe r;r.Products.push_back({"main",30});r.Products.push_back({"byproduct",10});
 FSFPMachinePlanSettings s;s.bBalanceClocks=true;s.bOverrideProductionBoost=true;
 for(double b:{3.,5.,9.}){
  s.ProductionBoostOverride=b;
  auto a=SFPGraphRecipePreview::Calculate(r,"main",102*b,s,false);
  auto secondary=SFPGraphRecipePreview::Calculate(r,"byproduct",34*b,s,false);
  assert(a.Valid&&secondary.Valid&&a.Boost==b);
  assert(std::abs(a.Cycles-3.4)<1e-10&&std::abs(a.Cycles-secondary.Cycles)<1e-10);
  assert(a.Machines.BuiltMachines==2&&std::abs(a.Machines.BalancedClock-1.7)<1e-10);
  assert(a.Clock==2.5); // configured ceiling is retained separately
 }
 r.bFuelPowered=true;
 auto burner=SFPGraphRecipePreview::Calculate(r,"main",918,s,false);
 assert(burner.Valid && burner.Boost==9 && std::abs(burner.Machines.BalancedClock-1.7)<1e-10);
 r.bFuelPowered=false;
 s.bBalanceClocks=false;
 auto packed=SFPGraphRecipePreview::Calculate(r,"main",918,s,false);
 assert(packed.Machines.BalancedClock==0&&std::abs(packed.Machines.PartialClock-.9)<1e-10);
 assert(!SFPGraphRecipePreview::Calculate(r,"missing",10,s,false).Valid);
 assert(!SFPGraphRecipePreview::Calculate(r,"main",0,s,false).Valid);
 std::cout<<"PASS: actual recipe preview header, primary/coproduct demand, override 3/5/9, balanced and packed modes.\n";
}

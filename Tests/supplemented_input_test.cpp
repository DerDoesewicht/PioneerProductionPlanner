#include "SFPSupplementedInput.h"
#include "SFPMaterialBalance.h"
#include <cassert>
#include <cmath>
#include <iostream>
using V=SFPMaterialBalance::Vector;
int main()
{
 using SFPSupplementedInput::Allocate;
 auto a=Allocate(1000,2100,0);assert(a.External==1000 && a.Production==0);
 auto b=Allocate(1500,2100,a.External);assert(b.External==1100 && b.Production==400);
 auto c=Allocate(500,2100,a.External+b.External);assert(c.External==0 && c.Production==500);
 auto z=Allocate(500,0,0);assert(z.External==0 && z.Production==500);
 auto full=Allocate(2700,2100,0);assert(full.External+full.Production==2700);
 // Synthetic converter consumes 2 iron and 0.5 SAM per extra sulfur.
 // This verifies allocation and actual LP constraints, not game recipe rates.
 auto solve=[&](double demand,double cap,V& x){
  const auto split=Allocate(demand,cap,0);
  return SFPMaterialBalance::Solve({
   {split.External,split.Production,0,0},
   {0,-2*split.Production,1,0},
   {0,-.5*split.Production,0,1},
   {-split.External,0,0,0}, {0,0,-1,0},{0,0,0,-1}},
   {demand,0,0,-cap,-1200,-300},{split.External,0,1,1},{1,1,1,1},x);
 };
 V x;
 assert(solve(2700,2100,x));
 assert(x[0]*2100<=2100.00001 && x[1]*600>=599.99999);
 assert(std::abs(x[2]-1200)<1e-4 && std::abs(x[3]-300)<1e-4);
 assert(!solve(2701,2100,x));
 assert(solve(600,0,x));assert(!solve(601,0,x));
 assert(solve(1500,2100,x));assert(std::abs(x[2])+std::abs(x[3])<1e-5);
 std::cout<<"PASS: shared supplied-input allocation, capped external supply plus selected production, real LP ingredient limits, zero supplied amount and no unnecessary conversion.\n";
}

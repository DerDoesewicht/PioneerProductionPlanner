#include "SFPPlanGraphValidation.h"
#include <vector>
#include <cassert>
#include <limits>
#include <iostream>
struct N{int Id=0,BuiltMachineCount=1;double RatePerMinute=1,MachineCount=1,PowerMW=1,ProductionBoost=1,FuelRatePerMinute=0,ConfiguredClockPercent=100,BalancedClockPercent=0;};
struct E{int SourceNodeId=0,TargetNodeId=1;double RatePerMinute=1;};
int main(){
 using namespace SFPPlanGraphValidation;
 std::vector<N> n(2);n[1].Id=1;std::vector<E> e(1);
 assert(Check(n,e)==Error::None);
 n[1].Id=0;assert(Check(n,e)==Error::NodeId);n[1].Id=1;
 e[0].TargetNodeId=4;assert(Check(n,e)==Error::Edge);e[0].TargetNodeId=1;
 n[0].PowerMW=std::numeric_limits<double>::quiet_NaN();assert(Check(n,e)==Error::Number);n[0].PowerMW=1;
 n[0].BalancedClockPercent=200;assert(Check(n,e)==Error::Number);n[0].BalancedClockPercent=85;
 assert(Check(n,e)==Error::None);
 n.clear();assert(Check(n,e)==Error::Empty);
 std::cout<<"PASS: duplicate IDs, broken edge targets, non-finite numbers, clock bounds, empty graph.\n";
}

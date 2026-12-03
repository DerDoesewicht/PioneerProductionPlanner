#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
planner_inc="Source/SFPFactoryPlanner/Private"
planner_test_dir=$(mktemp -d)
trap 'rm -rf "$planner_test_dir"' EXIT
for suite in machine_settings recipe_preview nonlinear_demand graph_validation power_input_capacity supplemented_input byproduct_graph byproduct_input_limits localization pep_compatibility ui_scale resource_purity; do
    g++ -std=c++17 -O2 -Wall -Wextra -pedantic -I Tests/stubs -I "$planner_inc" "Tests/${suite}_test.cpp" -o "$planner_test_dir/$suite"
    "$planner_test_dir/$suite"
done

# Validation — 1.9.1 PEP/UI R2

## Automated checks

The 12 standalone C++ suites passed on Linux. The tests were also run from the repository layout using `bash Tests/RUN-LINUX.sh`. A focused compile check reproduced the reported misleading-indentation error in the original ApplyPlanToUI localization block and accepted the corrected, explicitly braced block with g++ -Werror=misleading-indentation using stand-in types. All 12 suites were rerun successfully after the fix. The matching-header-first check passed for source .cpp files with a corresponding header. README links resolve locally; all 20 new screenshots are byte-identical copies of the supplied originals. No PEP assets or binaries are included.

```text
PASS: overrides 3/5/9 and fractions, old defaults, invalid values, input/coproduct math, 340% split, power, limits, 20000 distributions.
PASS: actual recipe preview header, primary/coproduct demand, override 3/5/9, balanced and packed modes.
PASS: actual LP + nonlinear burner/ingredient/coproduct balance, lower fuel after balanced split, supply feedback, physical operating fluid, bounded failure, fluid units.
PASS: duplicate IDs, broken edge targets, non-finite numbers, clock bounds, empty graph.
PASS: entered line totals, duplicate aggregation, selected fuel coefficients, reserve/self-consumption, bounded maximum, zero/missing input, solver-error propagation, search ceiling and fractional capacity.
PASS: shared supplied-input allocation, capped external supply plus selected production, real LP ingredient limits, zero supplied amount and no unnecessary conversion.
PASS: byproduct routing flattening, actual new graph link, residual conservation, transactional rejection and bounded preview search.
PASS: reproduced old maximum/Add tolerance mismatch; shared tolerance permits partial product/power extension and rejects real excess.
localization: 13 cultures, complete catalog, formatted values, protected names, percent escaping PASS
PASS: PEP-disabled construction, optional dependency, restored producers, biomass identity/purity/unlocks, dynamic miner-rate fixtures
PASS: UI scaling 720p/1080p/1440p/4K/ultrawide, manual override, inherited DPI, viewport fit, invalid preferences
resource_purity: PASS (impure inventory, all purities, unknown, shuffled ordinals)
```

These checks do not compile the Unreal/Slate integration or exercise the real game world.

## In-game reports

- The maintainer reported one built impure PEP node and one Impure node counted by the planner after the fix.
- The maintainer's follow-up screenshot shows two impure sources allocated to two planned Miner Mk.1 buildings, producing 60 limestone/min in total at the configured base rate. The maintainer clarified that only one miner was already built; a planned building count is not an existing-building count.
- After dismantling and rebuilding in the test save, the maintainer reported that the node availability list was correct. The source is based on the manually tested R2 build, with the include-order correction and a subsequent compiler-only brace/indentation fix; no additional occupancy patch was applied. After applying the compiler fix, the maintainer reported that Alpakit had finished. No build log or target list accompanied that report, so it does not establish which packaging targets passed. This is a limited manual check, not proof of complete PEP compatibility.
- No automated multiplayer, dedicated-server or complete PEP recipe-coverage test was performed here.

## Relevant manual checks

Use a PEP save, plan limestone and recalculate. Confirm that the actual impure source is counted correctly, the miner is present with the configured rate, and an already occupied source is only included when explicitly enabled. Test graph zoom, card labels, hover text and the Readable/Fit controls. Package with Alpakit for every intended target; standalone test success is not a substitute for that build.

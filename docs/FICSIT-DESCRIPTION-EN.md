# Pioneer Production Planner

**Plan your factory. Follow the flow. Build it in Satisfactory.**

Pioneer Production Planner brings production chains, power planning and a personal build checklist into the game. Set your targets, explore the graph and turn useful by-products into the next production step.

**Version 1.9.1 · UI catalogs for 13 languages · Mod reference: `SFPFactoryPlanner`**

![Planning with production targets and machine settings](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/planning.png)

## What is new in 1.9.1

- Plan maximum production and net power from your own supplied inputs. Enter the number of input lines and their rate; repeated materials are added together.
- Choose additional production or conversion recipes for a supplied material, such as making extra sulfur from iron ore and SAM. Shared input limits still apply.
- Set machine clock speeds and custom Somersloop production multipliers, including values such as 3×, 5× or 9× for compatible mods. Balance the required clock across machines, for example 340% as two machines at 170%.
- Preview and add by-product production or power branches using the remaining shared resource budget.
- Larger workspace-tab text and a locally saved UI scale selector: Automatic or 100–200%, limited to fit the available window.
- Interface catalogs for 13 languages, language-aware number formatting and native game item names where available.
- Optional Platform Expansion Program integration: mineable Raw Biomass, exclusion of disabled vanilla extraction routes and correct handling of research recipes with zero product output. PEP is not required.

## Plan around your goals

Plan several products together or work from available resource limits. Review machine counts, clock speeds, power demand and construction materials. Select alternative recipes, use the unlock filter and adjust production amplification where supported.

Transport settings include belts, lifts and pipelines, with compatible tiers discovered from the running game. Transport figures are planning estimates, not a measurement of routes you have built.

![Resources, construction costs and transport estimates](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/resources.png)

## Tune machines, overclocking and Somersloops

Open a machine card in **Machine Settings** to choose its variant, clock and production amplification. Custom multiplier overrides describe the effective output boost; they do not install Somersloops or alter a machine in the world. Actual clock and boost support depends on the machine and its mod.

Use balanced clocks to distribute the required load evenly instead of running the first machines at the selected maximum and leaving one slower remainder. Production buildings can use supported amplification; power generators can be overclocked but are not Somersloop-amplified.

![Machine overview with planned buildings, clocks and power](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/machines.png)

## Understand every production step

Follow material flows from left to right, zoom into machine cards and arrange the view to suit your factory. Recipe previews show rates for the selected step's current demand, including the machine count and clock speed.

Applying a recipe creates a manual override for that product throughout the plan and recalculates the production chain.

![Left-to-right overview of a production graph](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/graph-overview.png)

![Detailed machine card with material rates, machine count and power](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/graph-detail.png)

## Give by-products a purpose

Select a by-product in the graph or open the by-products section to explore compatible processing recipes. Preview a suggestion, then add a production branch. Compatible fuel options can also be used for a power branch.

Proposals and added processing branches are visually separated so you can distinguish the original production chain from its extensions.

![Clickable processing suggestion beside a by-product](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/byproduct-suggestions.png)

![By-product processing suggestions in the dedicated list](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/byproduct-list.png)

Added branches are changed through the by-product selection; their graph recipe dialog is for inspection. **Recalculating the main plan replaces appended branches.** Named saved plans preserve the branches they contain.

## Plan power alongside production

Choose generators and fuels, set the desired net output and reserve, or use the factory's calculated demand. Include the fuel production chain and its own consumption, and calculate the maximum possible net power for the selected constraints.

![Power planning with generator, fuel and net output settings](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/power-planning.png)

## Calculate from the inputs you actually have

For power planning, enable **Maximum from my available inputs**, add raw materials or finished fuel and enter lines × rate per minute. Choose the generator, fuel and recipe configuration, then calculate. The result shows used and remaining amounts and the most constrained input.

Inputs are treated as already delivered: their upstream extraction is not charged again. Fuel production and its own power consumption are included when needed, along with your reserve. Additional external raw materials require the separate opt-in setting and are listed separately. The maximum applies to your selected recipe configuration; it is not an exhaustive optimization over every possible recipe combination.

## Build at your own pace

The personal build list tracks partial progress and provides manual corrections, completion controls and an optional transparent HUD. HUD pages switch manually, so you decide which part stays visible.

Load or calculate a plan whenever you like. **Start the build project at the actual construction site** to capture the existing machines as a baseline. Automatic tracking then counts matching new machines within your selected area; existing machines can be included explicitly. Demolition and manual corrections let you adjust progress as the site changes.

Build progress belongs to each player, including when a plan design is shared. Machine detection counts buildings; clock and amplification settings remain instructions to configure yourself.

![Personal build list with area detection and manual progress controls](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/build-list.png)

![Build checklist HUD while constructing the factory](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/build-hud.png)

## Getting started

1. Install Pioneer Production Planner through Satisfactory Mod Manager.
2. Open the planner with your configured shortcut or enter `/sfpplanner open` in chat. Use `/sfpplanner hotkey reset` if you need to restore the default shortcut.
3. Choose your products and rates, check recipes and settings, then calculate.
4. Inspect the graph, resources and power needs. Save the plan when you are ready.
5. At your build site, start the build project and enable the HUD if wanted.

**New Project** resets the current working plan so you can start again. Named saved plans and shared plans remain available.

## Resource nodes and extraction

Review the available impure, normal and pure nodes in the extraction settings. Occupied nodes are excluded unless you enable **Include already occupied sources**. You can also limit each purity manually. Recalculate after changing these settings. An external-supply entry in the graph means the plan still needs material delivered from outside its planned extraction.

Final-product rates describe what the factory should deliver. To limit what the factory can consume instead, enable **Plan from available inputs** and enter the available materials there.

## Compatibility and support

Recipes and compatible machine data are read from the running game. The screenshots show examples from an active game. Installed mods may add other recipes and machines; they are not required for every plan. Support depends on the data exposed by each mod, and mod-provided item names may retain their original language.

For multiplayer, clients and server must use matching **1.9.1** packages. Plan designs can be shared while personal views and build progress stay with each player.

The UI follows the game language: English, German, French, Italian, Spanish (Spain), Japanese, Korean, Polish, Portuguese (Brazil), Russian, Simplified Chinese, Traditional Chinese and Ukrainian. Reopen the planner after changing language. Other mods must supply their own localized item names.

PEP support is optional and targets the production data inspected in PEP 1.1.5. Its science research progress, kiosk tasks and map systems remain controlled by PEP; they are not a separate research-planning mode. Installed mod combinations and session settings can change the available data.

Use `/sfpplanner export` when reporting missing recipes or machines. The chat message gives the generated JSON location.

Found a problem? [Open an issue](https://github.com/DerDoesewicht/PioneerProductionPlanner/issues) with the mod version, installed mods, reproduction steps and a screenshot or log where useful.

## Development

Development used AI assistance. The new logo was generated with AI. The screenshots show the in-game interface.

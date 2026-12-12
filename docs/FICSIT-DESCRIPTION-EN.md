# Pioneer Production Planner

**Plan your factory. Follow the flow. Build it in Satisfactory.**

Pioneer Production Planner brings production chains, power planning and a personal build checklist into the game. Set your targets, explore the graph and turn useful by-products into the next production step.

## 2.0.1 preview — testing in progress

**2.0.0 is published. 2.0.1 is being tested and is not presented here as a released or fully validated build.** This preview documents the updated 2.x planning workflow and the Manifold Fix 1 changes. New screenshots show the English preview interface. Remaining 1.9.1 captures are labelled as the earlier interface.

![Planning workspace and Assistant — preview](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/planning.png)

## From a production goal to a build checklist

Open **Assistant**, beside **Project Area**, for six steps:

1. **Products:** choose one or more products and their continuous output per minute.
2. **Supply:** enter the materials you can deliver, with line count and rate per line.
3. **Belts and pipes:** set the transport tiers available to your factory.
4. **Recipes and machines:** review recipes, unlocks and machine clocks.
5. **Distribution:** choose Manifold or Load Balancer.
6. **Review and calculate:** check the inputs, then calculate the plan and inspect its construction steps.

A target such as 60 iron plates/min means continuous production, not 60 plates in storage. The production assistant does not replace the separate power-planning workspace.

![Assistant: products and target rate](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/assistant-step-1.png)

[All six steps with screenshots](https://github.com/DerDoesewicht/PioneerProductionPlanner/blob/docs/2.0.1-preview/docs/SCREENSHOTS-2.0.1-DE-EN.md)

## Use the smallest suitable belt

Your selected belt tier is a maximum. Each planned belt connection uses the smallest eligible tier that can carry its required rate, also respecting the lift limit. A 50/min machine branch can use Mk.1; it does not need your fastest unlocked belt.

Supply validation checks each incoming line. Two Mk.2 inputs at **240/min each are invalid**; two at **120/min each supply 240/min total**. More capacity requires more physical lines or a higher tier. Compatible modded transport tiers are read from the runtime catalog.

![Supply: two lines at 120/min each](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/assistant-step-2.png)

## Manifold and Load Balancer are separate modes

| Mode | Input layout | What to expect |
| --- | --- | --- |
| Manifold | One continuous line with sequential splitters and a side branch to each machine | Upstream buffers need time to fill. Segment rates describe steady-state consumption. |
| Load Balancer | A 2-way/3-way splitter tree followed by independent machine feeds | Equal feed per machine within a row. Extra underclocked machines may be proposed to avoid feedback loops. |

**Example: 240 iron ore/min, eight standard smelters at 100%, Mk.2 maximum.** Manifold mode needs two separate 120/min lines with four smelters each. Each machine consumes 30/min and its branch fits Mk.1. Load Balancer mode uses a two-level binary tree for each four-machine group. A single shared 240/min belt would require at least Mk.3.

The 2.0.1 preview draws these as different topologies and removes the misleading equal-supply label from generic transport advice. It also handles tiny rounding errors at machine/line boundaries without ignoring real capacity limits.

Row layouts and clocks are construction proposals. Extra balancer machines do not automatically change saved construction costs or power totals; apply and review the proposed settings before building.

Each row has a labelled feed and output collector. Row allocation describes the required supply; it is not an automatically constructed upstream network. Pipe pressure, head lift and startup behaviour still depend on your actual build. Belt balancing does not apply to fluids.

**Manifold: one 120/min row with four smelters.**

![Manifold: sequential splitters and 30/min branches](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/manifold.png)

**Load Balancer: the same row with a two-level binary splitter tree.**

![Load Balancer: independent 30/min machine feeds](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/load-balancer.png)

## More space for the graph and build site

Collapse navigation and graph controls, or use reading mode to give the graph more room. Expand a machine group to see its construction layout, rates and belt tiers; the first row is brought into view.

![Reading mode with navigation and controls hidden](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/7b7ea1b34eb1ef0a7f878194ae7689c24c2c98fc/screenshots/2.0.1/en/graph-reading.png)

Project Area shows the game map and an editable boundary. **Show player** centres the view on the player marker without moving the saved boundary. In this capture, the cyan cross is labelled as the player position when the panel opened. **Apply** saves the drawn outline. The reported blank-map case on another player’s setup remains under investigation.

![Project Area: map, editable boundary and player position on opening](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/7b7ea1b34eb1ef0a7f878194ae7689c24c2c98fc/screenshots/2.0.1/en/project-area.png)

![Graph workspace with expanded load-balancer layout](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/graph-workspace.png)

## Plan around your goals

Plan several products together or work from available resource limits. Review machine counts, clock speeds, power demand and construction materials. Select alternative recipes, use the unlock filter and adjust production amplification where supported.

Transport settings include belts, lifts and pipelines, with compatible tiers discovered from the running game. Transport figures are planning estimates, not a measurement of routes you have built.

*Earlier interface: version 1.9.1.*

![Resources, construction costs and transport estimates](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/resources.png)

## Tune machines, overclocking and Somersloops

Open a machine card in **Machine Settings** to choose its variant, clock and production amplification. Custom multiplier overrides describe the effective output boost; they do not install Somersloops or alter a machine in the world. Actual clock and boost support depends on the machine and its mod.

Use balanced clocks to distribute the required load evenly instead of running the first machines at the selected maximum and leaving one slower remainder. Production buildings can use supported amplification; power generators can be overclocked but are not Somersloop-amplified.

*Earlier interface: version 1.9.1.*

![Machine overview with planned buildings, clocks and power](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/machines.png)

## Understand every production step

Follow material flows from left to right, zoom into machine cards and arrange the view to suit your factory. Recipe previews show rates for the selected step's current demand, including the machine count and clock speed.

Applying a recipe creates a manual override for that product throughout the plan and recalculates the production chain.

*Earlier interface: version 1.9.1.*

![Left-to-right overview of a production graph](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/graph-overview.png)

*Earlier interface: version 1.9.1.*

![Detailed machine card with material rates, machine count and power](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/graph-detail.png)

## Give by-products a purpose

Select a by-product in the graph or open the by-products section to explore compatible processing recipes. Preview a suggestion, then add a production branch. Compatible fuel options can also be used for a power branch.

Proposals and added processing branches are visually separated so you can distinguish the original production chain from its extensions.

*Earlier interface: version 1.9.1.*

![Clickable processing suggestion beside a by-product](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/byproduct-suggestions.png)

*Earlier interface: version 1.9.1.*

![By-product processing suggestions in the dedicated list](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/byproduct-list.png)

Added branches are changed through the by-product selection; their graph recipe dialog is for inspection. **Recalculating the main plan replaces appended branches.** Named saved plans preserve the branches they contain.

## Plan power alongside production

Choose generators and fuels, set the desired net output and reserve, or use the factory's calculated demand. Include the fuel production chain and its own consumption, and calculate the maximum possible net power for the selected constraints.

*Earlier interface: version 1.9.1.*

![Power planning with generator, fuel and net output settings](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/power-planning.png)

## Calculate from the inputs you actually have

For power planning, enable **Maximum from my available inputs**, add raw materials or finished fuel and enter lines × rate per minute. Choose the generator, fuel and recipe configuration, then calculate. The result shows used and remaining amounts and the most constrained input.

Inputs are treated as already delivered: their upstream extraction is not charged again. Fuel production and its own power consumption are included when needed, along with your reserve. Additional external raw materials require the separate opt-in setting and are listed separately. The maximum applies to your selected recipe configuration; it is not an exhaustive optimization over every possible recipe combination.

## Build at your own pace

The personal build list tracks partial progress and provides manual corrections, completion controls and an optional transparent HUD. HUD pages switch manually, so you decide which part stays visible.

Load or calculate a plan whenever you like. **Start the build project at the actual construction site** to capture the existing machines as a baseline. Automatic tracking then counts matching new machines within your selected area; existing machines can be included explicitly. Demolition and manual corrections let you adjust progress as the site changes.

Build progress belongs to each player, including when a plan design is shared. Machine detection counts buildings; clock and amplification settings remain instructions to configure yourself.

*Earlier interface: version 1.9.1.*

![Personal build list with area detection and manual progress controls](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/build-list.png)

*Earlier interface: version 1.9.1.*

![Build checklist HUD while constructing the factory](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/en/build-hud.png)

## Getting started

1. Install Pioneer Production Planner through Satisfactory Mod Manager.
2. Open the planner with your configured shortcut or enter `/sfpplanner open` in chat. Use `/sfpplanner hotkey reset` if you need to restore the default shortcut.
3. In the 2.x workflow, open **Assistant** and follow Products → Supply → Belts and pipes → Recipes and machines → Distribution → Review and calculate.
4. Inspect the graph, resources and power needs. Save the plan when you are ready.
5. At your build site, start the build project and enable the HUD if wanted.

**New Project** resets the current working plan so you can start again. Named saved plans and shared plans remain available.

## Resource nodes and extraction

Review the available impure, normal and pure nodes in the extraction settings. Occupied nodes are excluded unless you enable **Include already occupied sources**. You can also limit each purity manually. Recalculate after changing these settings. An external-supply entry in the graph means the plan still needs material delivered from outside its planned extraction.

Final-product rates describe what the factory should deliver. To limit what the factory can consume instead, enable **Plan from available inputs** and enter the available materials there.

## Compatibility and support

Recipes and compatible machine data are read from the running game. The screenshots show examples from an active game. Installed mods may add other recipes and machines; they are not required for every plan. Support depends on the data exposed by each mod, and mod-provided item names may retain their original language.

For multiplayer, clients and server must use matching mod versions. Plan designs can be shared while personal views and build progress stay with each player.

The UI follows the game language: English, German, French, Italian, Spanish (Spain), Japanese, Korean, Polish, Portuguese (Brazil), Russian, Simplified Chinese, Traditional Chinese and Ukrainian. Reopen the planner after changing language. New preview controls currently include German and English wording; the older UI catalogs do not guarantee complete translation of every new control. Other mods must supply their own localized item names.

PEP support is optional and targets the production data inspected in PEP 1.1.5. Its science research progress, kiosk tasks and map systems remain controlled by PEP; they are not a separate research-planning mode. Installed mod combinations and session settings can change the available data.

Use `/sfpplanner export` when reporting missing recipes or machines. The chat message gives the generated JSON location.

Found a problem? [Open an issue](https://github.com/DerDoesewicht/PioneerProductionPlanner/issues) with the mod version, installed mods, reproduction steps and a screenshot or log where useful.

## Development

Development used AI assistance. The new logo was generated with AI. The screenshots show the in-game interface.



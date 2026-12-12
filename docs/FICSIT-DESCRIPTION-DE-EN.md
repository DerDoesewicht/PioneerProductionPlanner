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

---

# Pioneer Production Planner

**Fabrik planen. Produktionswege verstehen. Direkt in Satisfactory bauen.**

Pioneer Production Planner verbindet Produktionsketten, Stromplanung und eine persönliche Bauliste direkt im Spiel. Lege deine Ziele fest, prüfe den Graphen und nutze Nebenprodukte für weitere Produktionsschritte.

## Vorschau 2.0.1 — Test läuft

**2.0.0 ist veröffentlicht. 2.0.1 wird noch getestet und wird hier nicht als veröffentlicht oder vollständig abgenommen dargestellt.** Diese Vorschau beschreibt den überarbeiteten 2.x-Ablauf und die Änderungen aus Manifold Fix 1. Die neuen Screenshots zeigen die englische Oberfläche der Vorschau. Verbleibende Aufnahmen aus 1.9.1 sind als ältere Oberfläche gekennzeichnet.

![Planung und Assistent — Vorschau, englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/planning.png)

## Vom Produktionsziel bis zur Bau-Schrittliste

Öffne **Assistent** neben **Projektbereich**. Sechs Schritte führen durch den Plan:

1. **Produkte:** ein oder mehrere Produkte und ihre laufende Ausgabemenge pro Minute wählen.
2. **Zufuhr:** lieferbare Materialien mit Leitungsanzahl und Menge je Leitung eingeben.
3. **Bänder und Rohre:** verfügbare Transportstufen für deine Fabrik festlegen.
4. **Rezepte und Maschinen:** Rezepte, Freischaltungen und Maschinentakte prüfen.
5. **Verteilung:** Manifold oder Load-Balancer wählen.
6. **Prüfen und berechnen:** Eingaben kontrollieren, Plan berechnen und Bauschritte ansehen.

60 Eisenplatten/min bedeutet laufende Produktion, nicht 60 Eisenplatten im Lager. Die Stromplanung bleibt ein eigener Arbeitsbereich.

![Assistent: Produkte und Zielmenge — englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/assistant-step-1.png)

[Alle sechs Schritte mit Screenshots](https://github.com/DerDoesewicht/PioneerProductionPlanner/blob/docs/2.0.1-preview/docs/SCREENSHOTS-2.0.1-DE-EN.md)

## Das kleinste passende Band verwenden

Die gewählte Bandstufe ist eine Obergrenze. Jede geplante Bandverbindung erhält die kleinste passende verfügbare Stufe für ihre Menge; das Lift-Limit wird ebenfalls berücksichtigt. Für einen Maschinenabzweig mit 50/min genügt Mk.1.

Die Zufuhrprüfung kontrolliert jede einzelne Eingangsleitung. Zwei Mk.2-Eingänge mit **je 240/min sind ungültig**; zwei mit **je 120/min liefern zusammen 240/min**. Für mehr Durchsatz brauchst du zusätzliche Leitungen oder eine höhere Stufe. Kompatible Mod-Transportstufen werden aus den Laufzeitdaten gelesen.

![Zufuhr: zwei Leitungen mit je 120/min — englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/assistant-step-2.png)

## Manifold und Load-Balancer sind getrennte Modi

| Modus | Aufbau der Zufuhr | Verhalten |
| --- | --- | --- |
| Manifold | Durchgehende Linie mit Verteilern nacheinander und seitlichem Maschinenabzweig | Die vorderen Puffer benötigen Füllzeit. Abschnittsmengen beschreiben den eingeschwungenen Betrieb. |
| Load-Balancer | 1:2-/1:3-Verteilerbaum mit anschließenden einzelnen Maschinenzuführungen | Gleiche Zufuhr je Maschine innerhalb einer Reihe. Zusätzliche untertaktete Maschinen können einen Baum ohne Rückführung ermöglichen. |

**Beispiel: 240 Eisenerz/min, acht normale Schmelzöfen mit 100%, höchstens Mk.2.** Im Manifold-Modus sind das zwei getrennte 120/min-Linien mit je vier Schmelzöfen. Jeder Maschinenabzweig benötigt 30/min und Mk.1. Im Load-Balancer-Modus versorgt ein zweistufiger 1:2-Baum jede Vierergruppe. Eine gemeinsame Leitung für 240/min würde mindestens Mk.3 benötigen.

Die Vorschau 2.0.1 zeichnet beide Verteilungen unterschiedlich und entfernt die irreführende pauschale Gleichverteilung aus den allgemeinen Transporthinweisen. Kleine Rundungsfehler an Maschinen-/Leitungsgrenzen erzeugen keine unnötigen Zusatzleitungen; echte Kapazitätsgrenzen gelten weiterhin.

Die dargestellten Reihen und Taktraten sind Bauvorschläge. Zusätzliche Balancer-Maschinen ändern gespeicherte Baukosten und Stromsummen nicht automatisch; vor dem Bauen die vorgeschlagenen Einstellungen übernehmen und prüfen.

Jede Reihe hat eine beschriftete Zufuhr und einen Ausgangssammler. Die Mengenaufteilung beschreibt die benötigte Versorgung; sie baut kein vorgelagertes Netz automatisch. Rohrdruck, Förderhöhe und Anlaufverhalten hängen vom tatsächlichen Aufbau ab. Band-Balancierung gilt nicht für Flüssigkeiten.

**Manifold: eine 120/min-Reihe mit vier Schmelzöfen.** Englische Oberfläche.

![Manifold: serielle Verteiler und 30/min-Abzweige](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/manifold.png)

**Load-Balancer: dieselbe Reihe mit einem zweistufigen 1:2-Baum.** Englische Oberfläche.

![Load-Balancer: unabhängige 30/min-Maschinenzuführungen](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/load-balancer.png)

## Mehr Platz für Graph und Bauplatz

Navigation und Graph-Bedienung lassen sich einklappen; der Lesemodus schafft mehr Platz. Eine aufgeklappte Maschinengruppe zeigt Aufbau, Mengen und Bandstufen. Dabei wird die erste Reihe in die Ansicht geholt.

![Lesemodus mit ausgeblendeter Navigation und Bedienung — englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/7b7ea1b34eb1ef0a7f878194ae7689c24c2c98fc/screenshots/2.0.1/en/graph-reading.png)

Der Projektbereich zeigt die Spielkarte und eine bearbeitbare Gebietsgrenze. **Show player** zentriert die Ansicht auf die Spielermarkierung; das verändert die gespeicherte Grenze nicht. Im Screenshot ist das cyanfarbene Kreuz als Position beim Öffnen markiert. Erst **Apply** speichert den gezeichneten Umriss. Der gemeldete Fall einer leeren Karte bei einem anderen Spieler wird noch untersucht.

![Projektbereich: Karte, Gebietsgrenze und Spielerposition beim Öffnen — englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/7b7ea1b34eb1ef0a7f878194ae7689c24c2c98fc/screenshots/2.0.1/en/project-area.png)

![Graph-Arbeitsbereich mit aufgeklapptem Load-Balancer — englische Oberfläche](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/66262d65ed74558ea22616f9a38410ab2bcb2394/screenshots/2.0.1/en/graph-workspace.png)

## Nach deinen Zielen planen

Plane mehrere Produkte gemeinsam oder berechne die Produktion anhand verfügbarer Ressourcen. Prüfe Maschinenanzahl, Takt, Strombedarf und Baumaterialien. Wähle alternative Rezepte, nutze den Freischaltungsfilter und passe die Produktionsverstärkung an, sofern unterstützt.

Die Transporteinstellungen umfassen Förderbänder, Lifte und Pipelines. Kompatible Stufen werden aus dem laufenden Spiel ermittelt. Die Transportangaben sind Planungsschätzungen und keine Vermessung bereits gebauter Strecken.

*Ältere Oberfläche: Version 1.9.1.*

![Ressourcen, Baukosten und Transportschätzungen](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/resources.png)

## Maschinen, Übertaktung und Somersloops einstellen

Öffne eine Maschinenkarte in den **Maschineneinstellungen**, um Variante, Takt und Produktionsverstärkung festzulegen. Ein eigener Multiplikator beschreibt den wirksamen Ausgabefaktor; er setzt keine Somersloops ein und verändert keine Maschine in der Spielwelt. Welche Einstellungen möglich sind, hängt vom Gebäude und seiner Mod ab.

Mit ausgeglichenen Taktraten verteilst du die benötigte Leistung gleichmäßig, statt die ersten Maschinen am gewählten Maximum und eine letzte Maschine langsamer laufen zu lassen. Produktionsgebäude können unterstützte Verstärkung nutzen. Stromgeneratoren lassen sich übertakten, werden aber nicht durch Somersloops verstärkt.

*Ältere Oberfläche: Version 1.9.1.*

![Maschinenübersicht mit geplanten Gebäuden, Taktraten und Strombedarf](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/machines.png)

## Jeden Produktionsschritt verstehen

Verfolge Materialflüsse von links nach rechts, vergrößere einzelne Maschinenkarten und ordne die Ansicht passend zu deiner Fabrik an. Die Rezeptvorschau zeigt Mengen für den aktuellen Bedarf des ausgewählten Schritts einschließlich Maschinenanzahl und Takt.

Ein übernommenes Rezept wird zur manuellen Vorgabe für dieses Produkt im gesamten Plan. Anschließend wird die Produktionskette neu berechnet.

*Ältere Oberfläche: Version 1.9.1.*

![Übersicht eines Produktionsgraphen von links nach rechts](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/graph-overview.png)

*Ältere Oberfläche: Version 1.9.1.*

![Maschinenkarte mit Materialmengen, Maschinenanzahl und Strombedarf](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/graph-detail.png)

## Nebenprodukte sinnvoll verwerten

Wähle ein Nebenprodukt im Graphen oder öffne den Bereich für Nebenprodukte, um passende Weiterverarbeitungsrezepte zu entdecken. Prüfe einen Vorschlag und füge anschließend einen Produktionszweig hinzu. Für kompatible Brennstoffe lassen sich auch Zweige zur Stromerzeugung ergänzen.

Vorschläge und hinzugefügte Verarbeitungszweige werden optisch getrennt dargestellt. So bleiben die ursprüngliche Produktionskette und ihre Erweiterungen erkennbar.

*Ältere Oberfläche: Version 1.9.1.*

![Anklickbarer Verarbeitungsvorschlag bei einem Nebenprodukt](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/byproduct-suggestions.png)

*Ältere Oberfläche: Version 1.9.1.*

![Verarbeitungsvorschläge in der Nebenproduktliste](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/byproduct-list.png)

Ergänzte Zweige werden über die Nebenproduktauswahl geändert; ihr Rezeptdialog im Graphen dient zur Ansicht. **Eine Neuberechnung des Hauptplans ersetzt angehängte Zweige.** Benannte gespeicherte Pläne behalten die darin enthaltenen Zweige.

## Stromversorgung mitplanen

Wähle Generatoren und Brennstoffe, lege die gewünschte Nettoleistung und Reserve fest oder übernimm den berechneten Fabrikbedarf. Berücksichtige die Brennstoffproduktion und deren Eigenverbrauch und berechne die maximal mögliche Nettoleistung unter den gewählten Bedingungen.

*Ältere Oberfläche: Version 1.9.1.*

![Stromplanung mit Generatoren, Brennstoffen und Nettoleistung](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/power-planning.png)

## Mit deinen tatsächlich verfügbaren Eingängen rechnen

Aktiviere in der Stromplanung **Maximum aus meinen verfügbaren Eingängen**, füge Rohstoffe oder fertigen Brennstoff hinzu und trage Leitungen × Menge pro Minute ein. Wähle Generator, Brennstoff und Rezeptkonfiguration und starte die Berechnung. Das Ergebnis zeigt verbrauchte Mengen, Reste und den am stärksten ausgelasteten Eingang.

Eingänge gelten als bereits geliefert: Ihre vorgelagerte Förderung wird nicht erneut berechnet. Benötigte Brennstoffproduktion, ihr Eigenverbrauch und deine Reserve werden berücksichtigt. Weitere externe Rohstoffe erfordern die gesonderte Freigabe und werden separat ausgewiesen. Das Maximum gilt für deine gewählte Rezeptkonfiguration; es ist keine vollständige Optimierung über sämtliche möglichen Rezeptkombinationen.

## Im eigenen Tempo bauen

Die persönliche Bauliste erfasst Teilfortschritte und bietet manuelle Korrekturen, Erledigt-Markierungen sowie ein optionales transparentes HUD. Die HUD-Seiten werden manuell gewechselt: Du bestimmst, welcher Abschnitt sichtbar bleibt.

Lade oder berechne deinen Plan jederzeit. **Starte das Bauprojekt erst am tatsächlichen Bauplatz**, damit die vorhandenen Maschinen als Ausgangsbestand erfasst werden. Die automatische Erkennung zählt danach passende neue Maschinen im gewählten Bereich. Vorhandene Maschinen lassen sich ausdrücklich einbeziehen. Abrisse und manuelle Korrekturen ermöglichen Anpassungen während des Baus.

Der Baufortschritt gilt pro Spieler, auch bei gemeinsam genutzten Planentwürfen. Die Erkennung zählt Gebäude; Takt und Produktionsverstärkung bleiben Einstellungen, die du selbst an den Maschinen vornehmen musst.

*Ältere Oberfläche: Version 1.9.1.*

![Persönliche Bauliste mit Bereichserkennung und manuellen Fortschrittsreglern](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/build-list.png)

*Ältere Oberfläche: Version 1.9.1.*

![Baulisten-HUD beim Aufbau der Fabrik](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/build-hud.png)

## Erste Schritte

1. Installiere Pioneer Production Planner über den Satisfactory Mod Manager.
2. Öffne den Planner mit deinem eingestellten Tastenkürzel oder mit `/sfpplanner open` im Chat. Mit `/sfpplanner hotkey reset` stellst du bei Bedarf das Standardkürzel wieder her.
3. Öffne im 2.x-Ablauf **Assistent** und folge Produkte → Zufuhr → Bänder und Rohre → Rezepte und Maschinen → Verteilung → Prüfen und berechnen.
4. Kontrolliere Graph, Ressourcen und Strombedarf. Speichere deinen Plan.
5. Starte das Bauprojekt am Bauplatz und blende bei Bedarf das HUD ein.

**Neues Projekt** setzt den aktuellen Arbeitsplan zurück. Benannte gespeicherte Pläne und gemeinsam genutzte Pläne bleiben erhalten.

## Rohstoffquellen und Förderung

Prüfe die verfügbaren unreinen, normalen und reinen Quellen in den Fördereinstellungen. Belegte Quellen sind ausgeschlossen, bis du **Bereits belegte Quellen mit einbeziehen** aktivierst. Jede Reinheit lässt sich zusätzlich manuell begrenzen. Nach Änderungen neu berechnen. Ein externer Eingang im Graphen bedeutet, dass der Plan weiterhin Material außerhalb seiner eingeplanten Förderung benötigt.

Endproduktmengen legen fest, was die Fabrik liefern soll. Um stattdessen den Verbrauch zu begrenzen, aktiviere **Aus verfügbaren Eingängen planen** und trage dort das vorhandene Material ein.

## Kompatibilität und Hilfe

Rezepte und kompatible Maschinendaten werden aus dem laufenden Spiel gelesen. Die Screenshots zeigen Beispiele aus einem laufenden Spiel. Installierte Mods können weitere Rezepte und Maschinen ergänzen; sie sind nicht für jeden Plan erforderlich. Die Unterstützung hängt von den Daten der jeweiligen Mod ab. Von Mods gelieferte Gegenstandsnamen können in ihrer ursprünglichen Sprache bleiben.

Im Mehrspielermodus müssen Clients und Server dieselbe Mod-Version verwenden. Planentwürfe können geteilt werden; persönliche Ansichten und Baufortschritte bleiben beim jeweiligen Spieler.

Die Oberfläche folgt der Spielsprache: Deutsch, Englisch, Französisch, Italienisch, Spanisch (Spanien), Japanisch, Koreanisch, Polnisch, Portugiesisch (Brasilien), Russisch, vereinfachtes und traditionelles Chinesisch sowie Ukrainisch. Öffne den Planner nach einem Sprachwechsel erneut. Neue Vorschau-Bedienelemente enthalten derzeit deutsche und englische Texte; die bisherigen Sprachkataloge garantieren keine vollständige Übersetzung aller neuen Elemente. Andere Mods müssen eigene übersetzte Gegenstandsnamen bereitstellen.

Die optionale PEP-Anbindung richtet sich nach den untersuchten Produktionsdaten aus PEP 1.1.5. Forschungsfortschritt, Kiosk-Aufgaben und Kartensysteme bleiben bei PEP; dafür gibt es keinen eigenen Forschungsplanungsmodus. Modkombinationen und Sitzungseinstellungen können die verfügbaren Daten verändern.

Bei fehlenden Rezepten oder Maschinen hilft `/sfpplanner export`. Die Chatmeldung nennt den Speicherort der erzeugten JSON-Datei.

Ein Problem gefunden? [Erstelle ein Issue](https://github.com/DerDoesewicht/PioneerProductionPlanner/issues) mit Mod-Version, installierten Mods, Schritten zur Reproduktion und nach Möglichkeit einem Screenshot oder Log.

## Entwicklung

Die Entwicklung erfolgte mit KI-Unterstützung. Das neue Logo wurde mit KI erstellt. Die Screenshots zeigen die Oberfläche im Spiel.

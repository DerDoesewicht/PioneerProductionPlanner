# Pioneer Production Planner

**Fabrik planen. Produktionswege verstehen. Direkt in Satisfactory bauen.**

Pioneer Production Planner verbindet Produktionsketten, Stromplanung und eine persönliche Bauliste direkt im Spiel. Lege deine Ziele fest, prüfe den Graphen und nutze Nebenprodukte für weitere Produktionsschritte.

**Version 1.9.1 · Oberflächenkataloge für 13 Sprachen · Mod-Referenz: `SFPFactoryPlanner`**

![Planung mit Produktzielen und Maschineneinstellungen](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/planning.png)

## Neu in 1.9.1

- Maximale Produktion und Nettoleistung aus eigenen gelieferten Eingängen berechnen. Anzahl der Leitungen und Menge pro Minute eingeben; mehrfach eingetragene Materialien werden addiert.
- Zusätzliche Herstellungs- oder Umwandlungsrezepte für einen Eingang wählen, etwa zusätzlichen Schwefel aus Eisenerz und SAM. Gemeinsame Eingangslimits gelten weiterhin.
- Maschinentakt und eigene Somersloop-Produktionsmultiplikatoren festlegen, etwa 3×, 5× oder 9× für passende Mods. Den erforderlichen Takt gleichmäßig auf Maschinen verteilen, zum Beispiel 340% als zwei Maschinen mit je 170%.
- Nebenproduktzweige für Produktion oder Strom prüfen und innerhalb des verbleibenden gemeinsamen Ressourcenbudgets ergänzen.
- Größere Schrift in den Arbeitsbereich-Tabs und lokal gespeicherte UI-Skalierung: Automatik oder 100–200%, begrenzt auf die verfügbare Fenstergröße.
- Oberflächenkataloge für 13 Sprachen, sprachabhängige Zahlenformate und native Gegenstandsnamen, soweit vorhanden.
- Optionale Unterstützung für Platform Expansion Program: abbaubare Roh-Biomass, Ausschluss deaktivierter Vanilla-Förderwege und korrekte Behandlung von Forschungsrezepten ohne Produktausgabe. PEP ist keine Pflichtabhängigkeit.

## Nach deinen Zielen planen

Plane mehrere Produkte gemeinsam oder berechne die Produktion anhand verfügbarer Ressourcen. Prüfe Maschinenanzahl, Takt, Strombedarf und Baumaterialien. Wähle alternative Rezepte, nutze den Freischaltungsfilter und passe die Produktionsverstärkung an, sofern unterstützt.

Die Transporteinstellungen umfassen Förderbänder, Lifte und Pipelines. Kompatible Stufen werden aus dem laufenden Spiel ermittelt. Die Transportangaben sind Planungsschätzungen und keine Vermessung bereits gebauter Strecken.

![Ressourcen, Baukosten und Transportschätzungen](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/resources.png)

## Maschinen, Übertaktung und Somersloops einstellen

Öffne eine Maschinenkarte in den **Maschineneinstellungen**, um Variante, Takt und Produktionsverstärkung festzulegen. Ein eigener Multiplikator beschreibt den wirksamen Ausgabefaktor; er setzt keine Somersloops ein und verändert keine Maschine in der Spielwelt. Welche Einstellungen möglich sind, hängt vom Gebäude und seiner Mod ab.

Mit ausgeglichenen Taktraten verteilst du die benötigte Leistung gleichmäßig, statt die ersten Maschinen am gewählten Maximum und eine letzte Maschine langsamer laufen zu lassen. Produktionsgebäude können unterstützte Verstärkung nutzen. Stromgeneratoren lassen sich übertakten, werden aber nicht durch Somersloops verstärkt.

![Maschinenübersicht mit geplanten Gebäuden, Taktraten und Strombedarf](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/machines.png)

## Jeden Produktionsschritt verstehen

Verfolge Materialflüsse von links nach rechts, vergrößere einzelne Maschinenkarten und ordne die Ansicht passend zu deiner Fabrik an. Die Rezeptvorschau zeigt Mengen für den aktuellen Bedarf des ausgewählten Schritts einschließlich Maschinenanzahl und Takt.

Ein übernommenes Rezept wird zur manuellen Vorgabe für dieses Produkt im gesamten Plan. Anschließend wird die Produktionskette neu berechnet.

![Übersicht eines Produktionsgraphen von links nach rechts](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/graph-overview.png)

![Maschinenkarte mit Materialmengen, Maschinenanzahl und Strombedarf](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/graph-detail.png)

## Nebenprodukte sinnvoll verwerten

Wähle ein Nebenprodukt im Graphen oder öffne den Bereich für Nebenprodukte, um passende Weiterverarbeitungsrezepte zu entdecken. Prüfe einen Vorschlag und füge anschließend einen Produktionszweig hinzu. Für kompatible Brennstoffe lassen sich auch Zweige zur Stromerzeugung ergänzen.

Vorschläge und hinzugefügte Verarbeitungszweige werden optisch getrennt dargestellt. So bleiben die ursprüngliche Produktionskette und ihre Erweiterungen erkennbar.

![Anklickbarer Verarbeitungsvorschlag bei einem Nebenprodukt](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/byproduct-suggestions.png)

![Verarbeitungsvorschläge in der Nebenproduktliste](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/byproduct-list.png)

Ergänzte Zweige werden über die Nebenproduktauswahl geändert; ihr Rezeptdialog im Graphen dient zur Ansicht. **Eine Neuberechnung des Hauptplans ersetzt angehängte Zweige.** Benannte gespeicherte Pläne behalten die darin enthaltenen Zweige.

## Stromversorgung mitplanen

Wähle Generatoren und Brennstoffe, lege die gewünschte Nettoleistung und Reserve fest oder übernimm den berechneten Fabrikbedarf. Berücksichtige die Brennstoffproduktion und deren Eigenverbrauch und berechne die maximal mögliche Nettoleistung unter den gewählten Bedingungen.

![Stromplanung mit Generatoren, Brennstoffen und Nettoleistung](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/power-planning.png)

## Mit deinen tatsächlich verfügbaren Eingängen rechnen

Aktiviere in der Stromplanung **Maximum aus meinen verfügbaren Eingängen**, füge Rohstoffe oder fertigen Brennstoff hinzu und trage Leitungen × Menge pro Minute ein. Wähle Generator, Brennstoff und Rezeptkonfiguration und starte die Berechnung. Das Ergebnis zeigt verbrauchte Mengen, Reste und den am stärksten ausgelasteten Eingang.

Eingänge gelten als bereits geliefert: Ihre vorgelagerte Förderung wird nicht erneut berechnet. Benötigte Brennstoffproduktion, ihr Eigenverbrauch und deine Reserve werden berücksichtigt. Weitere externe Rohstoffe erfordern die gesonderte Freigabe und werden separat ausgewiesen. Das Maximum gilt für deine gewählte Rezeptkonfiguration; es ist keine vollständige Optimierung über sämtliche möglichen Rezeptkombinationen.

## Im eigenen Tempo bauen

Die persönliche Bauliste erfasst Teilfortschritte und bietet manuelle Korrekturen, Erledigt-Markierungen sowie ein optionales transparentes HUD. Die HUD-Seiten werden manuell gewechselt: Du bestimmst, welcher Abschnitt sichtbar bleibt.

Lade oder berechne deinen Plan jederzeit. **Starte das Bauprojekt erst am tatsächlichen Bauplatz**, damit die vorhandenen Maschinen als Ausgangsbestand erfasst werden. Die automatische Erkennung zählt danach passende neue Maschinen im gewählten Bereich. Vorhandene Maschinen lassen sich ausdrücklich einbeziehen. Abrisse und manuelle Korrekturen ermöglichen Anpassungen während des Baus.

Der Baufortschritt gilt pro Spieler, auch bei gemeinsam genutzten Planentwürfen. Die Erkennung zählt Gebäude; Takt und Produktionsverstärkung bleiben Einstellungen, die du selbst an den Maschinen vornehmen musst.

![Persönliche Bauliste mit Bereichserkennung und manuellen Fortschrittsreglern](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/build-list.png)

![Baulisten-HUD beim Aufbau der Fabrik](https://raw.githubusercontent.com/DerDoesewicht/PioneerProductionPlanner/main/screenshots/1.9.1/de/build-hud.png)

## Erste Schritte

1. Installiere Pioneer Production Planner über den Satisfactory Mod Manager.
2. Öffne den Planner mit deinem eingestellten Tastenkürzel oder mit `/sfpplanner open` im Chat. Mit `/sfpplanner hotkey reset` stellst du bei Bedarf das Standardkürzel wieder her.
3. Wähle Produkte und Mengen, prüfe Rezepte und Einstellungen und starte die Berechnung.
4. Kontrolliere Graph, Ressourcen und Strombedarf. Speichere deinen Plan.
5. Starte das Bauprojekt am Bauplatz und blende bei Bedarf das HUD ein.

**Neues Projekt** setzt den aktuellen Arbeitsplan zurück. Benannte gespeicherte Pläne und gemeinsam genutzte Pläne bleiben erhalten.

## Rohstoffquellen und Förderung

Prüfe die verfügbaren unreinen, normalen und reinen Quellen in den Fördereinstellungen. Belegte Quellen sind ausgeschlossen, bis du **Bereits belegte Quellen mit einbeziehen** aktivierst. Jede Reinheit lässt sich zusätzlich manuell begrenzen. Nach Änderungen neu berechnen. Ein externer Eingang im Graphen bedeutet, dass der Plan weiterhin Material außerhalb seiner eingeplanten Förderung benötigt.

Endproduktmengen legen fest, was die Fabrik liefern soll. Um stattdessen den Verbrauch zu begrenzen, aktiviere **Aus verfügbaren Eingängen planen** und trage dort das vorhandene Material ein.

## Kompatibilität und Hilfe

Rezepte und kompatible Maschinendaten werden aus dem laufenden Spiel gelesen. Die Screenshots zeigen Beispiele aus einem laufenden Spiel. Installierte Mods können weitere Rezepte und Maschinen ergänzen; sie sind nicht für jeden Plan erforderlich. Die Unterstützung hängt von den Daten der jeweiligen Mod ab. Von Mods gelieferte Gegenstandsnamen können in ihrer ursprünglichen Sprache bleiben.

Im Mehrspielermodus müssen Clients und Server passende **1.9.1**-Pakete verwenden. Planentwürfe können geteilt werden; persönliche Ansichten und Baufortschritte bleiben beim jeweiligen Spieler.

Die Oberfläche folgt der Spielsprache: Deutsch, Englisch, Französisch, Italienisch, Spanisch (Spanien), Japanisch, Koreanisch, Polnisch, Portugiesisch (Brasilien), Russisch, vereinfachtes und traditionelles Chinesisch sowie Ukrainisch. Öffne den Planner nach einem Sprachwechsel erneut. Andere Mods müssen eigene übersetzte Gegenstandsnamen bereitstellen.

Die optionale PEP-Anbindung richtet sich nach den untersuchten Produktionsdaten aus PEP 1.1.5. Forschungsfortschritt, Kiosk-Aufgaben und Kartensysteme bleiben bei PEP; dafür gibt es keinen eigenen Forschungsplanungsmodus. Modkombinationen und Sitzungseinstellungen können die verfügbaren Daten verändern.

Bei fehlenden Rezepten oder Maschinen hilft `/sfpplanner export`. Die Chatmeldung nennt den Speicherort der erzeugten JSON-Datei.

Ein Problem gefunden? [Erstelle ein Issue](https://github.com/DerDoesewicht/PioneerProductionPlanner/issues) mit Mod-Version, installierten Mods, Schritten zur Reproduktion und nach Möglichkeit einem Screenshot oder Log.

## Entwicklung

Die Entwicklung erfolgte mit KI-Unterstützung. Das neue Logo wurde mit KI erstellt. Die Screenshots zeigen die Oberfläche im Spiel.

---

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

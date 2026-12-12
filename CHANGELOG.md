# Pioneer Production Planner 2.0.1 — Preview / Vorschau

Testing is still in progress. This entry is not a release announcement. / Der Test läuft noch. Dieser Eintrag ist keine Veröffentlichungsbestätigung.

## English

- Draw serial manifolds and separate 2-way/3-way load-balancer trees; switching modes replaces the input topology.
- Show independent row feeds with rates and tiers, without implying an over-capacity shared trunk.
- Stabilise rounding at integer machine/transport boundaries while preserving actual capacity constraints.
- Replace generic equal-supply wording with total rate, minimum line count and lane capacity. Focus the first row on expansion.
- Source installer accepts the manually updated 2.0.1 descriptor and writes release fields as 2.0.1; internal version remains 2.
- The cumulative package includes the six-step assistant, supply validation, smallest suitable belts, collapsible graph controls and improved local-player marker handling. The reported blank map still needs runtime confirmation.
- Added twelve supplied English preview screenshots: all six assistant steps, planning, graph workspace, manifold, load balancer, reading mode and Project Area. Existing 1.9.1 images remain labelled as historical.

## Deutsch

- Serielle Manifolds und getrennte 1:2-/1:3-Load-Balancer-Bäume zeichnen; Umschalten ersetzt die Zuführungsdarstellung.
- Eigene Reihenzuführungen mit Mengen und Stufen statt einer scheinbaren überlasteten Hauptleitung.
- Ganzzahlige Maschinen-/Transportgrenzen gegen kleine Rundungsfehler absichern; echte Kapazitätsgrenzen erhalten.
- Pauschale Gleichverteilung durch Gesamtrate, Mindestanzahl und Leitungskapazität ersetzen. Erste Reihe beim Öffnen fokussieren.
- Quellinstaller akzeptiert die manuell auf 2.0.1 geänderte Version und schreibt die Release-Felder als 2.0.1; interne Version bleibt 2.
- Das kumulative Paket enthält den sechsstufigen Assistenten, Zufuhrprüfung, kleinste passende Bänder, einklappbare Graph-Bedienung und verbesserte lokale Spielermarkierung. Die gemeldete leere Karte benötigt weiterhin einen Spieltest.
- Zwölf bereitgestellte englische Vorschau-Screenshots ergänzt: alle sechs Assistentenschritte, Planung, Graph-Arbeitsbereich, Manifold, Load-Balancer, Lesemodus und Projektbereich. Vorhandene 1.9.1-Bilder bleiben als ältere Aufnahmen gekennzeichnet.

---

# Pioneer Production Planner 1.9.1

## Deutsch

- Planung aus verfügbaren Eingängen für Produktion und Strom, einschließlich zusätzlicher gewählter Umwandlungsrezepte und gemeinsamer Materiallimits.
- Eigene Produktionsmultiplikatoren für modifizierte Somersloops sowie gleichmäßig verteilte Maschinentakte.
- Nebenprodukt-Verarbeitung als Produktions- oder Stromzweig mit gemeinsamer Budgetprüfung.
- UI-Kataloge für 13 Sprachen, native Gegenstandsnamen und lokalisierte Zahlenformate.
- Größere Arbeitsbereich-Tabs und gespeicherte UI-Skalierung mit Automatik und 100–200%.
- Optionaler PEP-Adapter für Roh-Biomass und deaktivierte Vanilla-Förderwege; Rezepte ohne Produktausgabe werden nicht als Hersteller angeboten.
- Reinheit aus dem nativen Enum lesen: RP_Inpure wird nicht mehr als Pure erkannt.
- Fördereinstellungen bleiben auch bei 0 zuweisbaren Minern erreichbar; Verfügbarkeitssteuerung für Ressourcen mit nur einer Reinheit.
- Begrenzte Graph-Beschriftungen, Tooltip mit vollständigen Raten, größerer Lesbar-Zoom und passend bemessene Transport-Beschriftungen.
- Neue deutsche und englische Screenshots für alle sieben Arbeitsbereiche und das Baulisten-HUD.
- Culture.h-Include und Unreal-Reihenfolge der Includes korrigiert.
- Compilerfehler durch missverständliche Einrückung in ApplyPlanToUI mit expliziten Schleifenklammern behoben.

## English

- Available-input planning for production and power, with selected supplemental conversion recipes and shared material limits.
- Custom output multipliers for modded Somersloops and balanced machine clocks.
- By-product production/power branches with shared-budget validation.
- UI catalogs for 13 languages, native item names and localized number formatting.
- Larger workspace tabs and saved Automatic/100–200% UI scaling.
- Optional PEP adapter for Raw Biomass and disabled vanilla extractors; zero-output recipes are not offered as producers.
- Native purity mapping prevents RP_Inpure from being counted as Pure.
- Extraction controls remain available when no miner can be allocated; availability controls support single-purity resources.
- Bounded graph labels, full-rate hover text, a larger Readable zoom and correctly sized transport label backgrounds.
- New German and English screenshots covering all seven workspaces and the build HUD.
- Fixed the Culture.h include and Unreal's matching-header-first include order.
- Fixed misleading indentation in ApplyPlanToUI with explicit loop braces.

---

# Pioneer Production Planner 1.7.0

## Deutsch

### Neu
- **Nebenprodukte verwerten:** Freie Überschüsse des aktuellen Plans können über passende freigeschaltete Rezepte weiterverarbeitet werden. Vorschläge zeigen die zusätzliche Produktion; eine optionale Vorschau berechnet Maschinen, zusätzliche Rohstoffe und Leistungsbedarf.
- **Vorschläge direkt im Graphen:** Nebenprodukt anklicken und passende Rezepte auswählen. Gestrichelte Vorschlagskarten unterscheiden Vorschläge vom aktiven Plan. „Produkt hinzufügen“ übernimmt die Verarbeitung direkt.
- **Nebenprodukte für Strom nutzen:** Bei passenden Brennstoffen führt „Strom hinzufügen“ die Planung über die Brennstoffproduktion bis zum Generator, beispielsweise Schwerölrückstand → Treibstoff → Strom. Eigenverbrauch und zusätzliche Lieferketten werden berücksichtigt.
- **Getrennte Verarbeitungsbereiche:** Hinzugefügte Zweige stehen rechts in eigenen beschrifteten Rahmen. Nach dem Hinzufügen aus dem Graph-Menü wird der neue Bereich angezeigt. Gruppierung und erweiterter Graph bleiben beim Speichern und Laden erhalten.
- **Tab 7 „Nebenprodukte“:** Alternative Listenansicht mit Suche nach Produkt, Rezept oder Zutat und manueller Seitenauswahl.
- **Pipeline-Auswahl:** Unter „Weitere Einstellungen“ stehen automatische Auswahl und konkrete verfügbare Rohrstufen zur Verfügung. Mod-Rohre wie Pioneer Pipelines Mk.5 mit 1200 m³/min werden über ihre Laufzeitdaten berücksichtigt. Die Auswahl gilt auch für Strompläne und Nebenprodukt-Verarbeitung.

### Korrekturen
- Erkennung der Pioneer-Pipelines-Ölförderpumpe 1200 ergänzt; Fördermengen berücksichtigen Gebäudedaten, Reinheit und Takt.
- Bei begrenztem Materialangebot wird auch eine kleinere machbare Verwertungsmenge geprüft. Vorhandene Produktion wird nicht vergrößert, um mehr Nebenprodukt zu erzeugen.
- Überschüsse, gemeinsame Eingangslimits und begrenzte Rohstoffquellen werden vor der Übernahme erneut geprüft. Bestehender Baufortschritt bleibt erhalten.
- Slate-Buildfehler des Graph-Menüs behoben und veraltete Mausfreigabe ersetzt.
- Neue Oberfläche auf Deutsch und Englisch.

### Hinweise
- Eine ausdrückliche Neuberechnung ersetzt hinzugefügte Verwertungszweige. Speichern und Laden erhält sie.
- Ältere Pläne bleiben ladbar. Bereits vor R3 gespeicherte Erweiterungen besitzen keine Gruppenzuordnung; für die getrennten Bereiche einmal neu berechnen und die Verarbeitung erneut hinzufügen.
- Die Stromsuche prüft bis zu acht konstante, nichtmodulare Generatorvarianten bei 100 % Takt. Sie liefert einen machbaren Vorschlag, kein garantiertes globales Maximum.
- Client und Multiplayer-Server benötigen beide **1.7.0**.

## English

### New
- **By-product processing:** Use unlocked recipes to process unused surplus from the current plan. Suggestions describe additional production; optional previews calculate machines, extra resources and power demand.
- **Suggestions directly in the graph:** Click a by-product to choose matching recipes. Dashed suggestion cards distinguish proposals from the active plan. “Add product” applies processing directly.
- **Generate power from by-products:** For compatible fuels, “Add power” plans the chain through fuel production to generators, for example Heavy Oil Residue → Fuel → Power. Self-consumption and additional supply chains are included.
- **Separate processing regions:** Added branches appear in their own labelled frames on the right. Adding from the graph menu focuses the new region. Saved plans retain the grouping and expanded graph.
- **Tab 7 “By-products”:** Alternative list view with product, recipe or ingredient search and manual pagination.
- **Pipeline selection:** “More settings” offers automatic selection and specific available pipe tiers. Modded pipes, including Pioneer Pipelines Mk.5 at 1200 m³/min, are recognized through runtime data. The selection also applies to power plans and by-product processing.

### Fixes
- Added recognition for Pioneer Pipelines Oil Extractor 1200, respecting building data, purity and clock speed.
- Processing also searches for a smaller feasible amount when materials are limited. Existing production is not expanded to create additional by-products.
- Surplus, shared input budgets and limited extraction capacities are checked again before applying an extension. Existing build progress is retained.
- Fixed the graph menu's Slate build error and replaced deprecated pointer capture handling.
- German and English interface for the new features.

### Notes
- Explicit recalculation replaces added processing branches. Saving and loading preserves them.
- Older plans remain loadable. Extensions saved before R3 have no grouping metadata; recalculate once and add processing again to obtain separate regions.
- Power search considers up to eight steady, nonmodular generator variants at 100% clock. It produces a feasible suggestion, not a guaranteed global maximum.
- Client and multiplayer server must both use **1.7.0**.


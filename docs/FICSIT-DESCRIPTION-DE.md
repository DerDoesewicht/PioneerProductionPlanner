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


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

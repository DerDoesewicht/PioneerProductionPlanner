# Building Pioneer Production Planner

## Windows / English

Use a Satisfactory modding starter project matching the game version you target. The development setup used for this update is SML 3.12.1, the Coffee Stain Unreal Engine 5.6.1 build, Visual Studio 2022 and Wwise 2025.1.6.9117. These are development prerequisites, not extra requirements for players installing a packaged mod.

1. Close Satisfactory and Unreal Editor. Back up your existing plugin sources.
2. Place this repository in `<starter-project>/Mods/GameFeatures/SFPFactoryPlanner`. Keep exactly one source copy of the plugin in the starter project. The project contains `FactoryGame.uproject`.
3. Regenerate the starter project's project files using its configured Coffee Stain engine, then build the **Development Editor** target for Windows.
4. Open the project in that editor and use **Alpakit** to package `SFPFactoryPlanner` for Windows. Select server targets only when their toolchains are installed.
5. Install the packaged output in your test game/profile. This source repository is not a ready-to-install mod ZIP. Matching packaged versions are required on multiplayer clients and servers.

PEP and Satisfactory Plus are optional runtime integrations. Do not copy their cooked packages into this source project. Test compatibility using normally installed mods in the game.

## Windows / Deutsch

Verwende ein Modding-Starterprojekt passend zur gewünschten Spielversion. Für dieses Update wurde mit SML 3.12.1, der Coffee-Stain-Version von Unreal Engine 5.6.1, Visual Studio 2022 und Wwise 2025.1.6.9117 gearbeitet.

Spiel und Editor schließen, vorhandene Quellen sichern und dieses Repository unter `Mods/GameFeatures/SFPFactoryPlanner` im Starterprojekt ablegen. Es darf nur eine Quellkopie der Mod geben. Projektdateien mit der eingerichteten CSS-Engine regenerieren, **Development Editor** bauen und anschließend im Editor mit **Alpakit** für Windows paketieren. Serverziele erfordern die jeweilige Toolchain. Erst das paketierte Ergebnis im Spiel installieren.

PEP und Satisfactory Plus bleiben optionale Spiel-Mods und werden nicht als gekochte Dateien ins Quellprojekt kopiert.

## Standalone logic tests

On Linux with g++ and Bash:

```bash
bash Tests/RUN-LINUX.sh
```

The suites exercise planner math, input limits, graph structure, localization, optional-PEP rules, UI-scale math and purity mapping. They use lightweight stubs where necessary and do **not** compile Unreal/Slate, run Alpakit, simulate the actual game world or validate multiplayer. Check the Windows build and in-game behavior separately.

# Gothic II on PlayStation 3 — Development update #1

**19 December 2026 · RGL Retro Gaming Lab / RGL AI Lab**  
Experimental port based on [OpenGothic](https://github.com/Try/OpenGothic), targeting Gothic II: Night of the Raven on PlayStation 3.

[English](#development-progress) · [Polski](#aktualizacja-po-polsku)

![Character standing beside a bookstand in the tower — RPCS3 test capture](tower.jpg)

## Development progress

Can Gothic II run on the PlayStation 3? That's the challenge we're working on. We are adapting the open-source engine to the PS3's Cell/RSX architecture rather than attempting to distribute the original PC executable.

Our current qualified development checkpoint has passed the PS3-targeted build, package installation and selected runtime checks in **RPCS3**. The original game world can be loaded in the tested scenarios, and we're working through the interactive objects, controller input, animation and memory-management systems needed for genuine gameplay.

### What we have demonstrated

| Milestone | Evidence |
| --- | --- |
| PS3-targeted executable and package | Build and package checks passed |
| Package installation and boot | Passed in RPCS3 |
| Original game world | Tested world-loading scenarios |
| Tower and bookstand interactions | Selected callbacks and motion checks passed |
| Polish reading interface | Visible in actual test capture |
| Memory management | New configurable-budget candidate builds and packages; runtime qualification is still in progress |

![Character interacting with an open book — RPCS3 test capture](book-interaction.jpg)

![Polish reading UI with controller confirmation — RPCS3 test capture](polish-book-ui.jpg)

These are genuine 1280 × 720 captures from our development tests, converted to JPEG for this article. They are not AI-generated illustrations, and they do not represent a finished game or footage from a physical PS3.

### The next engineering challenges

- Validate the separate RSX and XDR memory budgets, including allocation failure handling and longer sessions.
- Improve interaction alignment, character animation, object rendering and controller-driven gameplay.
- Expand regression testing to inventory, chests, NPCs, dialogue, combat, saving and area transitions.
- Qualify the build on original PlayStation 3 hardware.

**Current status: experimental development, not a playable release.** Physical console testing has not yet been completed. We are not claiming a frame-rate target, full story completion or hardware compatibility at this stage.

## Aktualizacja po polsku

Pracujemy nad eksperymentalnym portem Gothic II: Noc Kruka na PlayStation 3, bazując na otwartym silniku OpenGothic.

Mamy za sobą udaną kompilację i przygotowanie pakietu PS3, test instalacji i uruchomienia w RPCS3, wybrane scenariusze ładowania oryginalnego świata oraz testy interakcji z księgami i animacji. Na zrzutach widać rzeczywiste renderowanie postaci, otoczenia i polskiego interfejsu.

Obecnie rozwijamy zarządzanie pamięcią RSX/XDR, stabilność, animacje oraz obsługę interakcji padem. Kolejne etapy obejmują szersze testy ekwipunku, NPC, dialogów, walki, zapisu gry i przejść między obszarami.

**To nie jest jeszcze gotowy port.** Pokazane screeny pochodzą z RPCS3. Testy na fizycznej konsoli PS3 pozostają przed nami. Nie udostępniamy w tym wpisie kodu portu, pakietu instalacyjnego ani oryginalnych plików gry.

## Credits and project scope

This is an independent, unofficial development effort by RGL. Credit for the upstream engine belongs to the [OpenGothic contributors](https://github.com/Try/OpenGothic). Gothic II and its game content belong to their respective rights holders. A legitimate copy of Gothic II: Night of the Raven is required; original game assets are not distributed with this update.

Follow the project: [RGL AI Lab](https://github.com/RGL-Ai-Lab) · [YouTube](https://www.youtube.com/channel/UCF1jxJh6JCfRQazdSQlh79g)

[Support further development](https://patronite.pl/retrogaminglab).

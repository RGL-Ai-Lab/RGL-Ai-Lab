# RGL Overlay for PS3

**v0.9.5 — hardware-tested beta preview · Downloads pending**

A compact native VSH performance overlay for PlayStation 3, integrated with webMAN MOD. Two sizes: Standard (100%) and Compact (80%). No PC or external server is required after installation.

![Illustrated comparison of the two overlay sizes](overlay-preview.svg)

*Illustration of the design, not a screenshot or measured benchmark.*

## Hardware validation

The project has been tested on two physical PS3 consoles with 4.93 CEX / Cobra 8.5, webMAN MOD 1.47.48q Full and 1.47.50c. Installer and autonomous startup were verified on the second console. The 0.9.5 Standard build corrected viewport scaling in Gran Turismo 6; the Compact build was also compiled and deployed in the first console's custom staging configuration. The earlier overlay was demonstrated in Crysis 3. Other firmware, DEX and HEN are unqualified.

## Features

- Live CELL and RSX clocks and temperatures, GDDR3 clock, fan duty.
- Current, average and 1% low FPS **estimates from PAF callback cadence**, not independently verified RSX presentation counters.
- GDDR3 temperature repeats the RSX sensor; it is not an independent memory temperature.
- No changes to clocks or fan policy.
- Unified HD scaling, XMB and in-game layout, native L3+R3 integration.
- Public default FPS calibration: 0%.

## Planned installation

1. Choose one PKG (80% or 100%); install via Package Manager.
2. Launch RGL Overlay Setup once, confirm with X, then restart.
3. Keep webMAN FPS COUNT enabled. Allow approximately 30 seconds in stable XMB after loading.
4. Hold **L3 + R3 together a little longer than the stock overlay (around two seconds)**, then release both. Actual response depends on webMAN polling and the stable-mode gate.
5. The shortcut hides/shows a resident plugin. It does not force-unload it.

Setup backs up configuration and preserves the original webMAN overlay files. Existing custom shortcuts or startup conflicts require manual review. Updating and switching size require running Setup again and restarting. The removal option is not yet qualified on physical hardware.

> **Beta warning:** This is experimental system software. It can cause UI errors, freezes or require a restart. The widget lifecycle currently has a bounded four-generation limit; repeated XMB/game transitions may make the overlay disappear. Back up your configuration. Do not force-unload a live module. Hardware overhead has not been measured. A stable release is not claimed.

## Package status

Both 0.9.5 PKG variants have been built and checksummed. Public binaries and corresponding source are **not uploaded yet** while third-party redistribution provenance is reviewed.

## Credits

RGL AI Lab; aldostools and webMAN MOD contributors; TheRouletteBoi and the original VshFpsCounter contributors; VirtualShell contributors; PS3DK and the graphics-library contributors. [webMAN MOD license](https://github.com/aldostools/webMAN-MOD/wiki/%E2%80%A2-License). This is an independent project, not an official Sony or webMAN release.

## Polski

RGL Overlay to natywna nakładka PS3, sprawdzana na dwóch fizycznych konsolach. Odczytuje zegary i temperatury, obroty wentylatora oraz przybliżone FPS (PAF). Warianty 80% i 100%. Po jednorazowej instalacji i restarcie ma działać autonomicznie. L3+R3 należy przytrzymać dłużej niż w standardowej nakładce, około dwóch sekund. Temperatura GDDR3 powiela RSX. Wersja beta może powodować zawieszenia i wymagać restartu; nie wymuszaj wyładowania modułu. Pliki PKG i źródła nie zostały jeszcze udostępnione publicznie.

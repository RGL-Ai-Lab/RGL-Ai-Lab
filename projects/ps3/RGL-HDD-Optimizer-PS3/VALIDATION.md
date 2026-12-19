# Validation / Weryfikacja — 0.1.0

- PPU compilation, strip, SPRX linking, NPDRM SELF and PKG packaging: PASS (PSL1GHT toolchain, Linux x86-64 build host).
- Package Content ID: UP0001-RGLHD0001_00-0000000000000000. Separate title ID RGLHD0001.
- PKG transfer and installed PARAM.SFO and EBOOT.BIN byte-for-byte readback on a physical PS3: PASS.
- Native app launch, dialog, live IDENTIFY/SMART, APM SET FEATURES, restoration and persistence: NOT YET QUALIFIED. The application is installed but has not been launched on hardware. No APM change is claimed.
- The transport (LV2 616, 32-byte ATA block) is documented by PS3 Health. The SET FEATURES command is experimental on PS3; a successful ATA read on that platform is not proof of safe support for a state-changing command. A journal prevents automatic retries.
- PKG SHA-256: 7cd82cfe446f97a75bdf028a78a2c53caf13ac022e2dd6f8c8dabd75a04ad975.
- EBOOT.BIN SHA-256: e4632c935b37fff84761a78cd8e1babeadfb4b00c27024c7cbcce75cd43da03a.

PL: Kompilacja, pakowanie i instalacja z odczytem zwrotnym potwierdzone. Pierwsze uruchomienie, odczyt na żywo, zmiana APM, przywracanie i trwałość ustawienia niezweryfikowane. Publiczny projekt zawiera źródła i instrukcje, nie jest rekomendowany jako gotowy, zweryfikowany sprzętowo pakiet. Bez gwarancji zgodności i bez automatycznych prób.

## Physical trial — 19 December 2026

**PHYSICAL_LAUNCH_FAIL.** Operator reported black screen and console freeze. FTP readback after recovery: optimizer.log contains `START display initialization` then `BEGIN RGL HDD Optimizer 0.1.0`; neither pending.lock nor original.bin exists. No ATA call was reached by this path. Exact failing operation is not yet isolated (first dialog/UI is suspected). Do not rerun v0.1.0. No APM change or restoration is qualified.

## 0.1.1 and 0.1.2 — 19 December 2026

0.1.1 PHYSICAL_READ_PASS (UI, IDENTIFY, SMART, exit). 0.1.2 build and installed exact readback PASS; APM change, restoration and persistence NOT TESTED. See [0.1.2 candidate](candidate-0.1.2/README.md).

## 0.1.2 physical APM trial — 19 December 2026

PHYSICAL_APM_SET_PASS on HGST HTS721010A9E630: 128 → 254, command rc/status zero, verified fresh IDENTIFY, saved original 128, normal exit and XMB confirmed. Restoration, reboot persistence, and long-term effect remain NOT TESTED. Historical read-only and failed-launch results are preserved above.

## Reboot persistence and 0.1.3 visual update

Fresh post-restart IDENTIFY returned APM 128. PHYSICAL_APM_SET_PASS remains valid; PERSISTENCE_FAIL on this setup. 0.1.3 build and installed readback PASS, new UI not yet tested on hardware. Original profile and historical log preserved. See [0.1.3](candidate-0.1.3/README.md).

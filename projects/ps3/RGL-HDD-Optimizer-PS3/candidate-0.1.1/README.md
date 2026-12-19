# 0.1.1 — read-only hardware qualification / kwalifikacja tylko do odczytu

The 0.1.0 physical launch failed before ATA access. This candidate replaces the custom RSX/dialog implementation with ps3gfx, pinned at 047e850cff3ef438a20e95a157d777f513e65b42 (the revision used by PS3 Health upstream). The SDK build is not identical to the upstream release. Physical launch is still unverified.

The default build excludes the APM SET FEATURES path at compile time. CROSS confirms a read, CIRCLE cancels, START exits. No change of APM is possible in the distributed candidate build. The read-only ATA transport still needs hardware qualification; freezing remains possible. Do not retry after an incomplete journal. Do not enable the experimental write path before a successful physical read-only trial and independent review.

Build: obtain PSL1GHT and a sibling checkout named ps3gfx of https://github.com/lucasdaddiego/ps3gfx at the pinned revision; build its static archive with make, then run PS3DEV=/path/to/ps3dev sh build.sh in this directory. The library is MIT, Lucas Daddiego; its fonts and icons have separate OFL and Phosphor license notices included by the build. See upstream licenses. No SDK or binary assets are distributed here.

TITLE_ID RGLHD0002. PKG SHA256 3d7908d6d6c6ec3fa51c0da14be6ae41293e92272b48e618938c873c6c9b65e3. Installation readback: PARAM.SFO and license files exact; installed EBOOT is the exact local SELF plus 16 zero padding bytes. Native launch NOT TESTED. APM change NOT TESTED.

## Polski

Wersja 0.1.0 zawiesiła się przed odczytem ATA. Wariant 0.1.1 zastępuje własny renderer i systemowe okna dialogowe biblioteką ps3gfx używaną przez PS3 Health. Nie jest to identyczny build SDK. W tej kompilacji całkowicie wyłączono zmianę APM. Krzyżyk potwierdza odczyt, kółko anuluje, START kończy aplikację. Najpierw potwierdź stabilne uruchomienie, odczyt i powrót do XMB. W razie zawieszenia nie ponawiaj próby. Instalację potwierdzono odczytem zwrotnym; sam start nie został jeszcze zweryfikowany. Kod i dokumentacja mają charakter eksperymentalny.

## Physical result — 19 December 2026

PHYSICAL_READ_PASS: operator confirmed correct display and readout; durable log confirms APM 128, SMART read and EXIT complete. No ATA setting change was compiled in. Next candidate: [0.1.2](../candidate-0.1.2/README.md), experimental write mode not yet qualified.

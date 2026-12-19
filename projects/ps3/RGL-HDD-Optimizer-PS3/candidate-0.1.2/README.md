# 0.1.2 — experimental APM pilot / eksperymentalna regulacja APM

## English

0.1.1 read-only trial passed on physical PS3: UI, live IDENTIFY, SMART and normal exit. 0.1.2 retains the same ps3gfx UI and enables a single confirmed ATA SET FEATURES APM request. Write/restore mode is restricted to HGST HTS721010A9E630 for the first pilot; only read access on this model has been qualified. Other supported disks may be read but cannot be modified. The command can still freeze or be refused by LV2. Back up important data first. No automatic startup or retries.

1. Install PKG RGLHD0003 on a homebrew-capable PS3. Leave 0.1.1 installed as a read-only reference.
2. Launch RGL HDD Optimizer PS3 0.1.2 APM in XMB. CROSS reads the drive. CIRCLE or START cancels. Review SMART and APM. Write is blocked if 05/C5/C6 are nonzero or temperature is not in the conservative 1–54 C range.
3. CROSS at the proposed change (128 to 254 on the pilot drive), then CROSS at the separate risk confirmation. CIRCLE cancels without changing APM. The app writes and rereads the original profile before issuing the command once. A durable lock remains if results are uncertain. A freeze is possible even with safeguards.
4. VERIFIED APM=254 requires a successful command and fresh IDENTIFY confirming the same drive and exact requested value. Restore by relaunching while APM is 254, and confirming the saved original value. If a reboot already restores the original value, cancel the optimization prompt. Do not remove pending.lock to retry an unresolved command. Keep original.bin private and backed up before uninstalling.
5. Measure SMART 193 per power-on hour and temperature after normal use. Recheck APM after power cycles; persistence is not guaranteed. APM 254 does not guarantee that head parking stops.

## Polski

Wersja 0.1.1 przeszła fizyczny test interfejsu, odczytu IDENTIFY/SMART i zakończenia pracy. Wersja 0.1.2 zachowuje interfejs i odblokowuje jednorazowe, potwierdzane polecenie zmiany APM. Zapis ograniczono do HGST HTS721010A9E630 (zakwalifikowano tylko odczyt tego modelu). Polecenie zapisu wciąż może zostać odrzucone lub zawiesić konsolę. Zabezpiecz ważne dane. Brak autostartu i automatycznych ponowień.

1. Zainstaluj PKG RGLHD0003. Zachowaj wersję 0.1.1 jako narzędzie odczytowe.
2. Uruchom RGL HDD Optimizer PS3 0.1.2 APM. Krzyżyk odczytuje dane, kółko lub START anuluje. Zmiana jest blokowana przy niezerowych 05/C5/C6 lub temperaturze poza konserwatywnym zakresem 1–54 C.
3. Potwierdź krzyżykiem propozycję zmiany APM, następnie osobne ostrzeżenie. Kółko anuluje. Program zapisuje i sprawdza kopię wartości pierwotnej, tworzy trwałą blokadę i wysyła polecenie tylko raz.
4. VERIFIED APM=254 oznacza potwierdzenie przez świeży IDENTIFY tej samej jednostki. Aby przywrócić ustawienie, uruchom program przy APM 254 i zatwierdź zapisaną wartość. Jeżeli restart przywrócił ją sam, anuluj proponowaną optymalizację. Nie usuwaj pending.lock w celu ponowienia niepewnego polecenia. Zachowaj prywatny original.bin przed odinstalowaniem.
5. Porównuj liczbę parkowań SMART 193 na godzinę pracy oraz temperaturę. Sprawdź APM po restarcie; trwałość nie jest gwarantowana.

## Build / kompilacja

Use PSL1GHT and a sibling checkout named ps3gfx at commit 047e850cff3ef438a20e95a157d777f513e65b42 from https://github.com/lucasdaddiego/ps3gfx. Build its static archive with make, then run PS3DEV=/path/to/ps3dev sh build.sh. The build explicitly enables ENABLE_APM_WRITE. Library and font/icon attribution: Lucas Daddiego (MIT), OFL and Phosphor notices shipped in PKG. See project LICENSE and upstream licenses.

## Validation / kwalifikacja

0.1.1 PHYSICAL_READ_PASS: UI, IDENTIFY, SMART, exit confirmed by operator and durable log. 0.1.2 PPU build, PKG, FTP transfer and exact installed EBOOT/PARAM/license readback PASS. 0.1.2 launch, SET FEATURES, restoration and persistence NOT TESTED. No claim of changed APM. PKG SHA256 6c09256cbc24c2bb4be8785afb533be236b9b11510100a7c7393b95e5bf1a257. Source only; no public binary until qualification.

## Physical APM pilot result — 19 December 2026

**PHYSICAL_APM_SET_PASS** on HGST HTS721010A9E630. Operator completed the operation without problems. FTP readback of durable optimizer.log confirmed APM 128 before the command, SET FEATURES rc=0x00000000 status=0x0, fresh IDENTIFY `VERIFIED APM=254`, and `EXIT complete`. Original profile readback confirmed APM 128 saved, with no pending lock listed. Console returned to XMB. Restoration, persistence across power cycles and long-term load/unload reduction remain untested. This result is limited to the tested hardware; other configurations are not qualified.

PL: Zmiana APM 128 → 254 potwierdzona na fizycznej PS3. Zapis pierwotnej wartości 128 i powrót do XMB potwierdzone. Przywracanie ustawienia, trwałość po restarcie i rzeczywisty spadek liczby parkowań wymagają dalszej kwalifikacji.

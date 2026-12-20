# RGL HDD Optimizer PS3

> **New hardware-qualified 0.1.4 Auto (20 Dec 2026):** [Download both tested PKGs, setup and validation](release-0.1.4/README.md). Two controlled hardware restarts restored APM 254 autonomously. Initial opt-in setup required; only the documented HDD/CFW configuration is qualified. The notes below describe the historical 0.1.0 archive, not the current release.

> **Hardware warning (19 December 2026):** v0.1.0 produced a black screen and console freeze during its first physical launch. The journal reached `BEGIN` but no ATA operation marker was created. Do not run this revision on hardware. No APM change was performed by this attempt. This is a source archive, not a recommended release.

**Experimental v0.1.0 — physical SET FEATURES qualification pending.** A standalone homebrew utility for an internal SATA HDD on a PS3 capable of running homebrew. [Polski](README.pl.md).

## Purpose
Read ATA IDENTIFY and selected SMART attributes, reduce unnecessary head loading/unloading by requesting Advanced Power Management (APM) 254, and restore the exact original enabled APM level. APM 254 is a performance-oriented policy, not a guarantee that a drive stops parking. This app does not set AAM, standby timers, HPA, firmware, TRIM, SMART state or sector contents. It does write its own journal and saved settings to the PS3 filesystem.

## Installation and operation
1. Back up important saves and files. Only use on an idle console with stable power. Install the PKG from FAT32 USB or a trusted local package manager. Separate title ID: RGLHD0001.
2. Launch **RGL HDD Optimizer PS3** from Game in XMB. The first Yes/No dialog authorizes a live HDD read. No exits without applying anything.
3. Read the model, current APM, hours, load/unload count, CRC, reallocated/pending/uncorrectable sectors and temperature. No at the next question leaves settings unchanged.
4. To request 254, choose Yes then confirm the second warning. An ATA SET FEATURES (EFh, feature 05h, sector count FEh, non-data) is issued at most once. IDENTIFY is reread and the same disk identity and exact requested value must match before VERIFIED is logged.
5. Exit, use the console normally, and compare SMART 193 per power-on hour and temperature against the baseline. Restart the app after a reboot to check persistence; the drive or firmware may reset APM. There is no startup service.
6. If APM is 254 and a matching original profile exists, launch again and select restoration of that saved value. If a reboot already restored the original value, no restoration is needed; select No. Never use another disk's backup.
7. If a command freezes or cannot be verified, do not repeat it. Shut down using the console power button if required, allow filesystem checking, then inspect the journal. Keep the lock until the cause has been independently reviewed; this release has no override button.

## Safety and compatibility
Requires a compatible CFW/HEN, homebrew access to the internal drive and a valid signed IDENTIFY response, an enabled APM feature, a rotational disk and the required SMART attributes. Unsupported or incomplete data fails closed. It uses LV2 600/601/616 and the documented 32-byte LV1 ATA descriptor. IDENTIFY and SMART READ DATA are read-only; the only mutating ATA command is SET FEATURES APM. There is no raw arbitrary command input. The system can still freeze in an LV2 call: a timeout in user space cannot guarantee recovery. No claim is made about CFW/HEN variants or persistence. This experimental build is not a production HDD repair tool.

Files in /dev_hdd0/game/RGLHD0001/USRDIR:
- optimizer.log: append-only, includes baseline and verification; no disk serial printed.
- original.bin: private disk fingerprint and original APM; do not publish or copy between drives.
- pending.lock: durable incomplete-operation marker; blocks all subsequent ATA calls.
A successful return code alone is not proof of a change. On uncertainty, the lock remains. Do not remove the app while a command is running. Uninstalling the app does not restore a drive setting; restore explicitly or check the setting after a power cycle. Preserve original.bin before uninstall.

## Build
Install PSL1GHT/ps3dev with PPU GCC, RSX/GCM and sysutil libraries, sprxlinker, make_self_npdrm, sfo and pkg. Use a host CPU supported by these tools. Run `PS3DEV=/path/to/ps3dev sh build.sh`. Output is RGL-HDD-Optimizer-PS3-0.1.0.pkg. Build tools/SDK are not included. Verify SHA-256 printed by build.sh. No proprietary game data or personal drive captures are distributed.

## References
- [PS3 Health](https://github.com/lucasdaddiego/ps3-health) — public documentation and ATA transport pattern (MIT, Lucas Daddiego).
- [Linux PS3 disk driver](https://github.com/torvalds/linux/blob/master/drivers/block/ps3disk.c) — LV1 ATA descriptor documentation.
- ATA ACS SET FEATURES / APM; [hdparm](https://man7.org/linux/man-pages/man8/hdparm.8.html), -B values.
- [PSL1GHT](https://github.com/ps3dev/PSL1GHT).

License: MIT. Physical APM change and restoration remain unverified; use at your own risk.


# RGL HDD Optimizer PS3 0.1.3 — dashboard & XMB artwork

Experimental visual update of the physically tested 0.1.2 APM pilot. Same title ID RGLHD0003; preserves original.bin and optimizer.log on upgrade. The live dashboard displays APM, temperature, head parkings, power-on hours, CRC and total 05/C5/C6. Default selection is Keep current / Exit. A change still requires explicit selection and two confirmations. No automatic APM write.

## English
0.1.2 successfully set APM 128 to 254 (fresh IDENTIFY verified), but a subsequent fresh read after the reported full shutdown and restart returned 128. Persistence: FAIL on the tested console. Reapply manually if desired; automatic startup is not implemented. The long-term effect on head parking remains unmeasured.

0.1.3 build, package, installation and readback PASS. The icon is a new RGL HDD illustration adapted to the XMB 320x176 canvas. The previous log and saved original APM were preserved exactly. New dashboard runtime is not yet physically qualified. Read-only and write safety precautions in [0.1.2](../candidate-0.1.2/README.md) remain applicable.

Build: use PSL1GHT and a sibling ps3gfx checkout at 047e850cff3ef438a20e95a157d777f513e65b42. Run python3 make_icon.py (requires Pillow) before PS3DEV=/path/to/ps3dev sh build.sh. The source JPEG is provided; generated ICON0.PNG is not required in Git. Original installed PKG SHA256: 7cb7ba438b4e52ef922c0aa7e1dfc7821998f6f9ff476e7ac21d75f97b0f16b8. No public binary in this source publication.

## Polski
Wersja 0.1.3 zawiera nowy dashboard oraz ikonę XMB. Kafelki pokazują rzeczywiste parametry dysku, a domyślną opcją jest zachowanie ustawienia i wyjście. Zmiana APM wymaga wyboru i dwóch potwierdzeń. Identyfikator aplikacji pozostaje RGLHD0003; kopia ustawienia pierwotnego i log zostały zachowane. Kompilacja, pakowanie i instalacja potwierdzone. Nowy interfejs wymaga jeszcze próby na konsoli.

Test 0.1.2 wykazał, że APM 254 działa, ale po zgłoszonym pełnym wyłączeniu i ponownym uruchomieniu świeży odczyt zwrócił 128. Brak trwałości ustawienia w tym środowisku. Nie wdrożono autostartu. Skuteczność ograniczenia parkowań wymaga dłuższego pomiaru. Instrukcja i ostrzeżenia: [0.1.2](../candidate-0.1.2/README.md).

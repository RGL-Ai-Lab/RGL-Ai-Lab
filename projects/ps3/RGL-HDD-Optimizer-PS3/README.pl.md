# RGL HDD Optimizer PS3 — instrukcja

> **Nowa wersja 0.1.4 Auto (20.12.2026):** [Pobierz sprawdzone PKG i instrukcję](release-0.1.4/README.pl.md). Dwa kontrolowane restarty sprzętowe potwierdziły autonomiczne przywrócenie APM 254. Wymagana jednorazowa konfiguracja; zakres zgodności ograniczony do przetestowanego HDD i CFW. Dalszy opis dotyczy historycznej wersji 0.1.0.

> **Ostrzeżenie sprzętowe (19.12.2026):** v0.1.0 wyświetliła czarny ekran i zawiesiła konsolę przy pierwszej próbie. Log doszedł do `BEGIN`, bez znacznika operacji ATA. Nie uruchamiaj tej wersji na sprzęcie. Próba nie zmieniła APM. To archiwum kodu, nie zalecane wydanie.

**Eksperymentalna wersja 0.1.0. Zmiana APM na fizycznej konsoli nie została jeszcze zakwalifikowana.** [English](README.md).

## Zasada działania
Narzędzie odczytuje ATA IDENTIFY i wybrane liczniki SMART wewnętrznego dysku SATA. Pozwala w sposób kontrolowany zażądać APM 254 (preferencja wydajności) zamiast agresywnego oszczędzania energii. Może to ograniczyć parkowanie głowic, ale zależy od firmware dysku. Nie zmienia AAM, czasu uśpienia, HPA, firmware, TRIM, stanu SMART ani zawartości sektorów. Zapisuje tylko własne pliki konfiguracji i dziennika w systemie plików.

## Instalacja i obsługa
1. Zabezpiecz ważne zapisy i pliki. Używaj na bezczynnej konsoli, przy stabilnym zasilaniu. Zainstaluj PKG z USB FAT32 lub autoryzowanego menedżera pakietów. Identyfikator aplikacji RGLHD0001.
2. W XMB, w zakładce Gra, uruchom **RGL HDD Optimizer PS3**. Pierwsze pytanie Yes/No dotyczy świeżego odczytu dysku. No kończy bez zmiany.
3. Na ekranie zobaczysz model, APM, czas pracy, liczbę parkowań, CRC, sektory realokowane, oczekujące i niekorygowalne oraz temperaturę. No przy kolejnym pytaniu pozostawia ustawienia bez zmian.
4. Aby ustawić 254, wybierz Yes i potwierdź drugie ostrzeżenie. Jednorazowe polecenie ATA SET FEATURES (EFh, funkcja 05h, licznik sektorów FEh, bez transferu danych). Po nim następuje ponowny IDENTIFY. Dopiero zgodność tożsamości dysku i nowej wartości daje VERIFIED.
5. Wyjdź, używaj konsoli normalnie i porównaj SMART 193 w przeliczeniu na godzinę pracy oraz temperaturę z pomiarem początkowym. Po restarcie sprawdź APM ponownie: firmware może przywracać poprzednią wartość. Program nie uruchamia się automatycznie.
6. Jeśli dysk nadal ma APM 254 i istnieje pasujący zapis pierwotnej wartości, ponownie uruchom narzędzie i potwierdź przywrócenie. Gdy restart przywrócił pierwotną wartość, wybierz No. Nie używaj kopii konfiguracji innego dysku.
7. Jeżeli konsola zawiesi się lub wynik nie będzie jednoznaczny, nie ponawiaj polecenia. W razie konieczności wyłącz przyciskiem zasilania; pozwól na sprawdzenie systemu plików. Odczytaj log i zachowaj blokadę do ustalenia przyczyny. Wersja nie zawiera przycisku obchodzącego blokadę.

## Bezpieczeństwo i wymagania
CFW/HEN z możliwością uruchomienia homebrew i dostępu do wewnętrznego HDD. Wymagany poprawny IDENTIFY z sygnaturą i sumą kontrolną, aktywne APM, dysk talerzowy oraz komplet wymaganych atrybutów SMART. Brak danych, odmowa lub nieobsługiwany dysk blokują zmianę. Używane są LV2 600/601/616 i 32-bajtowy deskryptor ATA. Jedynym poleceniem zmieniającym parametr dysku jest SET FEATURES APM; nie ma możliwości wprowadzania dowolnego polecenia. Twarde zawieszenie wewnątrz LV2 pozostaje możliwe; limit czasu aplikacji nie gwarantuje odzyskania kontroli. Nie gwarantujemy zgodności z każdym CFW/HEN ani trwałości ustawienia po restarcie.

Pliki /dev_hdd0/game/RGLHD0001/USRDIR:
- optimizer.log — dziennik i wyniki, bez wypisywania numeru seryjnego;
- original.bin — prywatny identyfikator dysku i początkowa wartość APM; nie publikować ani nie przenosić na inny dysk;
- pending.lock — nieukończona operacja; blokuje kolejne wywołania ATA.
Sam kod powrotu 0 nie jest dowodem zmiany. Przy niepewnym wyniku blokada pozostaje. Nie odinstalowuj aplikacji podczas operacji. Odinstalowanie nie cofa APM, wcześniej przywróć ustawienie lub zweryfikuj je po wyłączeniu zasilania. Zachowaj original.bin przed odinstalowaniem.

## Kompilacja
Zainstaluj PSL1GHT/ps3dev (PPU GCC, RSX/GCM, sysutil, sprxlinker, make_self_npdrm, sfo, pkg) na obsługiwanym komputerze. Uruchom `PS3DEV=/sciezka/ps3dev sh build.sh`. Wynikiem jest RGL-HDD-Optimizer-PS3-0.1.0.pkg. SDK nie jest częścią repozytorium. Sprawdź SHA-256 podany przez skrypt. Nie publikujemy danych użytkownika ani oryginalnych zasobów gier.

## Źródła
[PS3 Health (MIT, Lucas Daddiego)](https://github.com/lucasdaddiego/ps3-health), [Linux ps3disk](https://github.com/torvalds/linux/blob/master/drivers/block/ps3disk.c), [hdparm](https://man7.org/linux/man-pages/man8/hdparm.8.html), [PSL1GHT](https://github.com/ps3dev/PSL1GHT).

Licencja MIT. Wersja eksperymentalna; zmiana i przywrócenie APM na fizycznej PS3 niepotwierdzone.


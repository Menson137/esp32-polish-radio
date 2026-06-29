# ESP32 Polish Radio WebServer 📻

Interaktywny odbiornik radiowy oparty na ESP32 DOIT DevKit v1. Webserver wyświetla listę polskich stacji radiowych z możliwością ich odtwarzania przez urządzenia końcowe (telefon, komputer, tablet).

## Charakterystyka

- 🎵 Wszystkie polskie stacje FM
- 📱 Responsywny interfejs
- 🌐 WebServer na ESP32
- 🔊 Dźwięk z głośników urządzenia końcowego
- ⚡ Lekki i szybki
- 🎨 Piękny UI z logotypami stacji

## Wymagane komponenty

- **ESP32 DOIT DevKit v1**
- **Zasilacz 5V/1A USB**
- **Sieć WiFi** (2.4GHz)

## Szybki start

### 1. Przygotowanie środowiska

1. Pobierz [Arduino IDE](https://www.arduino.cc/en/software)
2. W Arduino IDE, przejdź do **File → Preferences**
3. W polu "Additional Boards Manager URLs" wklej:
   ```
   https://dl.espressif.com/dl/package_esp32_index.json
   ```
4. Przejdź do **Tools → Board → Boards Manager**
5. Wyszukaj `esp32` i zainstaluj **"ESP32 by Espressif Systems"**

### 2. Instalacja bibliotek

W Arduino IDE przejdź do **Sketch → Include Library → Manage Libraries** i zainstaluj:
- (opcjonalnie) nie wymagane żadne zewnętrzne biblioteki - używamy wbudowanych

### 3. Konfiguracja ESP32

1. Połącz ESP32 do komputera kablem USB
2. W Arduino IDE: **Tools → Board** wybierz **"DOIT ESP32 DEVKIT V1"**
3. **Tools → Port** wybierz właściwy port COM
4. **Tools → Upload Speed** ustaw na **921600**

### 4. Wgranie firmware'u

1. Otwórz plik `firmware/esp32_radio_server.ino`
2. **Edytuj zmienne WiFi na górze kodu:**
   ```cpp
   const char* ssid = "TWOJA_NAZWA_SIECI";
   const char* password = "TWOJE_HASLO";
   ```
3. Kliknij **Upload** (strzałka w prawo)
4. Czekaj aż pojawi się komunikat "Hard resetting via RTS pin..."

### 5. Uzyskanie IP ESP32

1. Otwórz **Serial Monitor** (Ctrl+Shift+M)
2. Ustaw prędkość na **115200 baud**
3. Zresetuj ESP32 (przycisk RESET)
4. W monitore zobaczy IP, np: `192.168.1.100`

### 6. Otwieranie interfejsu

1. Otwórz przeglądarkę
2. Wpisz IP z kroku 5: `http://192.168.1.100`
3. Ciesz się muzyką! 🎵

## Struktura projektu

```
esp32-polish-radio/
├── firmware/
│   └── esp32_radio_server.ino          # Kod ESP32
├── web/
│   ├── index.html                      # Główna strona
│   ├── styles.css                      # Style
│   ├── script.js                       # JavaScript
│   └── stations.json                   # Lista stacji
├── README.md                           # Ten plik
└── TROUBLESHOOTING.md                  # Rozwiązywanie problemów
```

## Dostępne stacje

Projekt zawiera ponad **50 polskich stacji FM**, w tym:
- RMF FM, RMF MAXXX, RMF 24
- ZET, ZET GOLD
- Rock FM, Rock Radio
- Tok FM, Tok.fm
- PR1, PR2, PR3 (Polskie Radio)
- I wiele więcej...

## Funkcjonalności

✅ Odtwarzanie stacji radiowych
✅ Sterowanie z każdego urządzenia w sieci
✅ Responsywny design
✅ Szybkie przełączanie się między stacjami
✅ Automatyczne wyświetlanie logotypów stacji

## Rozwiązywanie problemów

Jeśli coś nie działa, przejrzyj plik [TROUBLESHOOTING.md](TROUBLESHOOTING.md)

## Licencja

MIT License - możesz go dowolnie modyfikować i używać

## Autor

Projekt stworzony dla Menson137

---

**Powodzenia w słuchaniu! 📻🎵**

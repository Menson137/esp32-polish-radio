# Troubleshooting - Rozwiązywanie Problemów 🔧

## Problem: ESP32 nie łączy się z WiFi

**Symptomy:**
- Serial Monitor pokazuje punkty (...) bez połączenia
- Komunikat "Nie udało się połączyć z WiFi"

**Rozwiązanie:**
1. Sprawdź czy SSID i hasło WiFi są **poprawnie wpisane** (uwaga na wielkość liter)
2. Upewnij się, że router emituje sieć **2.4GHz** (ESP32 nie obsługuje 5GHz)
3. Sprawdź czy hasło ma mniej niż 63 znaki
4. Zresetuj ESP32 przyciskiem RESET
5. Otwórz Serial Monitor i sprawdź komunikaty błędu

---

## Problem: Serial Monitor pokazuje śmieci zamiast tekstu

**Symptomy:**
- Nieczytelne znaki w Serial Monitor

**Rozwiązanie:**
1. Upewnij się że **baudrate jest ustawiony na 115200**
2. Sprawdź czy wybrałeś właściwy **port COM**
3. Odłącz i ponownie podłącz ESP32

---

## Problem: Strona nie ładuje się (404 Not Found)

**Symptomy:**
- Komunikat "This site can't be reached" lub 404
- Strona się nie ładuje

**Rozwiązanie:**
1. Sprawdź IP w Serial Monitor
2. Upewnij się że jesteś **w tej samej sieci WiFi** co ESP32
3. Spróbuj `http://192.168.1.1` i ręcznie wpisz IP
4. Czekaj ~2-3 sekundy po resecie ESP32 (serwer potrzebuje czasu na uruchomienie)
5. Spróbuj odświeżyć stronę (Ctrl+F5)

---

## Problem: Stacje radiowe się nie odtwarzają

**Symptomy:**
- Strona ładuje się ale audio nie gra
- Przycisk Play nic nie robi

**Rozwiązanie:**
1. **Sprawdź połączenie internetowe** - ESP32 musi mieć dostęp do Internetu
2. Otwórz konsolę przeglądarki (F12) i sprawdź błędy
3. Niektóre stacje mogą być niedostępne - spróbuj innej
4. Upewnij się że Firewall/antywirus nie blokuje połączenia
5. Spróbuj ręcznie otworzyć URL streamu w nowej karcie

---

## Problem: ESP32 się restartuje co kilka sekund

**Symptomy:**
- Serial Monitor pokazuje komunikaty restartowania
- Połączenie WiFi przerywa się

**Rozwiązanie:**
1. Sprawdź zasilanie - upewnij się że masz **stabilne 5V**
2. Użyj dobrej jakości **kabla USB** (nie wszystkie działają prawidłowo)
3. Zmniejsz długość kabla USB
4. Dodaj **kondensator 1000µF** między VCC i GND jeśli problem się powtarza
5. Sprawdź czy nie ma zwarcia na pinach

---

## Problem: Błąd podczas kompilacji

**Symptomy:**
- Arduino IDE wyświetla błędy kompilacji

**Rozwiązanie:**
1. Sprawdź czy masz zainstalowany **"ESP32 by Espressif Systems"**
2. Sprawdź czy wybrałeś **DOIT ESP32 DEVKIT V1** z listy boardów
3. Spróbuj **Sketch → Verify/Compile** bez uploadu
4. Zainstaluj ponownie bibliotekę ESP32
5. Zrestartuj Arduino IDE

---

## Problem: Nie widzę IP w Serial Monitor

**Symptomy:**
- Serial Monitor nie pokazuje IP adresu
- Pojawia się tylko "Łączenie z WiFi..." a potem nic

**Rozwiązanie:**
1. Upewnij się że **baudrate to 115200**
2. Zaznacz opcję **"Zwijaj wiersze automatycznie"** w Serial Monitor
3. Sprawdź czy **COM port jest prawidłowy** (Tools → Port)
4. Spróbuj inny port USB
5. Otwórz Device Manager (Windows) i sprawdź czy ESP32 się pojawia

---

## Problem: Niektóre stacje nie grają

**Przyczyna:**
- Streamy radiowe mogą być tymczasowo niedostępne
- Niektóre stacje wymagają specjalnych nagłówków HTTP
- Zmienily się adresy URL

**Rozwiązanie:**
1. Spróbuj innej stacji
2. Edytuj `stations.json` i aktualizuj URL
3. Sprawdź czy URL streamu jest dostępny w przeglądarce
4. Niektóre stacje mogą wymagać aktualizacji co miesiąc

---

## Problem: Strona ładuje się wolno

**Symptomy:**
- Strona HTML ładuje się długo
- Opóźnienie przy odtwarzaniu

**Rozwiązanie:**
1. ESP32 ma ograniczoną moc - to normalne
2. Spróbuj innej przeglądarki
3. Upewnij się że WiFi ma dobry zasięg
4. Zmniejsz liczbę otwartych kart w przeglądarce

---

## Problem: Pinning/zmarzniecie aplikacji

**Symptomy:**
- Strona "zawiasa" 
- Nie da się kliknąć stacji

**Rozwiązanie:**
1. Odświeź stronę (F5)
2. Otwórz nową kartę przeglądarki
3. Spróbuj innego urządzenia
4. Zresetuj ESP32

---

## Szybka diagnostyka

Kroki do szybkiego sprawdzenia systemu:

```
✓ Czy ESP32 miga (świadkiem)?
✓ Czy pojawia się w Serial Monitor?
✓ Czy pokazuje IP?
✓ Czy potrafisz otworzyć http://IP w przeglądarce?
✓ Czy strona się ładuje?
✓ Czy mogą przełączać się między stacjami?
✓ Czy audio działa?
```

Jeśli któryjś krok się nie powiódł - przejdź do sekcji wyżej.

---

## Kontakt i dodatkowa pomoc

Jeśli problem się nie rozwiązał:
1. Sprawdź GitHub Issues
2. Sprawdź Arduino Forums
3. Sprawdź Espressif ESP32 dokumentację

**Powodzenia! 🚀**

# Proof of Concept: Hardware-interrupt & Start/Stop-drukknop

Deze test demonstreert hoe een fysieke drukknop via een hardware-interrupt (`FALLING` edge) onmiddellijk de status van de robot (`GESTOPT` ↔ `ACTIEF`) omschakelt, zonder dat de hoofdregelkring geblokkeerd wordt door `delay()`.

## Aansluitschema

| Arduino Nano ESP32 | Component | Aansluiting | Functie |
| :--- | :--- | :--- | :--- |
| `D4` | Drukknop (poot 1) | `INPUT_PULLUP` | Signaalpin (standaard `HIGH`, bij indrukken `LOW`) |
| `GND` | Drukknop (poot 2) | Massa | Trekt `D4` naar `0 V` bij indrukken |
| `D10` | Status-LED (anode `+`) | Via 220 Ω–330 Ω weerstand | Visuele statusindicatie (`HIGH` = actief) |
| `GND` | Status-LED (kathode `-`) | Massa | Gemeenschappelijke massa |

## Werking & Verificatie
1. **Interne pull-up (`INPUT_PULLUP`):** Houdt pin `D4` in rust op `3,3 V` (`HIGH`), waardoor geen externe pull-upweerstand nodig is.
2. **Interrupt Service Routine (`IRAM_ATTR`):** Bij het indrukken van de knop (`HIGH` → `LOW`, `FALLING`) wordt `handleButtonInterrupt()` direct in het snelle interne RAM uitgevoerd.
3. **Software-debouncing (200 ms):** Voorkomt dat mechanisch trillen van de knopcontacten (contactdender) één druk op de knop registreert als meerdere start/stop-commando's.
4. **Verificatie:** Druk herhaaldelijk op de knop en controleer of zowel de status-LED op `D10` als de melding in de Seriële Monitor (`115200 baud`) telkens exact één keer omschakelt.

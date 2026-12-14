# Proof of Concept: 8-kanaals Analoge IR-sensorarray

Deze test controleert de uitlezing, volgorde (links naar rechts) en het contrast tussen een witte ondergrond en een zwarte lijn voor alle 8 infrarood-reflectiesensoren op 12-bit resolutie (`0–4095`).

## Aansluitschema

| Arduino Nano ESP32 | IR-sensorarray Pin | Positie op robot | Positiegewicht (PID) |
| :--- | :--- | :--- | :---: |
| `A0` | `S1` (OUT1) | Uiterst links | `-7` |
| `A1` | `S2` (OUT2) | Links-buiten | `-5` |
| `A2` | `S3` (OUT3) | Links-midden | `-3` |
| `A3` | `S4` (OUT4) | Links-centrum | `-1` |
| `A4` | `S5` (OUT5) | Rechts-centrum | `+1` |
| `A5` | `S6` (OUT6) | Rechts-midden | `+3` |
| `A6` | `S7` (OUT7) | Rechts-buiten | `+5` |
| `A7` | `S8` (OUT8) | Uiterst rechts | `+7` |
| `3V3` | `VCC` | Voeding sensorbalk | — |
| `GND` | `GND` | Gemeenschappelijke massa | — |

## Werking & Verificatie
1. **12-bit ADC-resolutie (`analogReadResolution(12)`):** Levert meetwaarden van `0` (maximale reflectie / helder wit) tot `4095` (minimale reflectie / diep zwart).
2. **Typische gemeten referentiewaarden:**
   - **Wit papier:** ca. `1350 – 2300`
   - **Zwarte lijn (tape/toner):** ca. `3800 – 4095`
3. **Controle in de Seriële Monitor (`115200 baud`):** Schuif de zwarte lijn langzaam van links (`S1`) naar rechts (`S8`) onder de sensorbalk en controleer of de piekwaarde (`~4000`) in exact dezelfde volgorde van `S1` naar `S8` verschuift.

<img width="2720" height="1530" alt="image" src="https://github.com/user-attachments/assets/4f99a226-740c-44a1-89c2-96329fe9854f" />


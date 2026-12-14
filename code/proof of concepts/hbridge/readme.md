# Proof of Concept: H-brug Motordriver (DRV8833)

Deze test valideert de PWM-snelheidsregeling en draairichting van beide DC-motoren via de **DRV8833** dubbele H-brug motordriver, los van de sensoren en PID-logica.

## Aansluitschema

| Arduino Nano ESP32 | DRV8833 Pin | Motor / Voeding | Functie |
| :--- | :--- | :--- | :--- |
| `D5` | `AIN1` | Linker motor | PWM vooruit (kanaal A1) |
| `D3` | `AIN2` | Linker motor | PWM achteruit (kanaal A2) |
| `D9` | `BIN1` | Rechter motor | PWM vooruit (kanaal B1) |
| `D7` | `BIN2` | Rechter motor | PWM achteruit (kanaal B2) |
| `3V3` | `EEP` / `SLP` | — | Sleep-pin hoog houden om driver actief te zetten (indien niet intern op board) |
| `GND` | `GND` | Batterij `-` | Gemeenschappelijke massa |
| — | `VM` / `VCC` | Batterij `+` (via schakelaar) | Motorvoeding (2× 18650 Li-ion) |
| — | `AOUT1` / `AOUT2` | Linker DC-motor | Uitgang linker aandrijfwiel |
| — | `BOUT1` / `BOUT2` | Rechter DC-motor | Uitgang rechter aandrijfwiel |

## Werking van de test
1. **Vooruit rijden (1,5 s):** Beide motoren krijgen een positieve PWM-waarde (`130` op `IN1`, `0` op `IN2`).
2. **Stilstand (1,0 s):** Alle ingangen worden op `0` gezet.
3. **Draaien op de plaats (1,5 s):** De linkermotor draait vooruit (`+130`) en de rechtermotor achteruit (`-130`), wat een bocht naar rechts simuleert.
4. **Verificatie:** Controleer of beide wielen daadwerkelijk vooruit draaien bij een positieve snelheid; draait een wiel achteruit, wissel dan de twee motordraden op `OUT1` en `OUT2` om.
+-----------------------+              +-----------------------+              +------------------+
|  Arduino Nano ESP32   |              |   DRV8833 H-Bridge    |              |   DC-Motoren     |
|                       |              |                       |              |                  |
|   D5 (PWM) -----------+------------->| AIN1            AOUT1 +------------->| Motor Links (+)  |
|   D3 (PWM) -----------+------------->| AIN2            AOUT2 +------------->| Motor Links (-)  |
|                       |              |                       |              |                  |
|   D9 (PWM) -----------+------------->| BIN1            BOUT1 +------------->| Motor Rechts (+) |
|   D7 (PWM) -----------+------------->| BIN2            BOUT2 +------------->| Motor Rechts (-) |
|                       |              |                       |              +------------------+
|  3V3 -----------------+------------->| EEP / nSLEEP          |
|  GND -----------------+------------->| GND               VCC +<-------------+ 2S 18650 (7,4 V) |
+-----------------------+              +-----------------------+              +------------------+

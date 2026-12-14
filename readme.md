# LineFollower

lege repository die je als template kan gebruiken om een eigen repository te starten voor uw linefollower project

![A description of my image](images/empty.png)

  
# Elektronisch Aansluitschema

In deze map staat het EasyEDA-ontwerp (`easyeda_linefollower_planB.json`). Hieronder de volledige pinmapping op de Arduino Nano ESP32:

| Arduino Pin | Verbonden met | Signaal / Functie |
| :--- | :--- | :--- |
| `D5` | DRV8833 `AIN1` | Linker motor vooruit (PWM) |
| `D3` | DRV8833 `AIN2` | Linker motor achteruit (PWM) |
| `D9` | DRV8833 `BIN1` | Rechter motor vooruit (PWM) |
| `D7` | DRV8833 `BIN2` | Rechter motor achteruit (PWM) |
| `A0` t/m `A7` | IR-array `S1` t/m `S8` | Analoge lijnsensoren (links = `A0`, rechts = `A7`) |
| `D4` | Drukknop naar `GND` | Optionele fysieke Start/Stop-knop (`INPUT_PULLUP`) |
| `D10` | LED (met voorschakelweerstand) | Optionele status-LED |
| `VIN` / `GND` | Voeding / DRV8833 | Gemeenschappelijke massa (`GND`) en voeding |


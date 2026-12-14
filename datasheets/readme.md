# Datasheets & Componentdocumentatie

In deze map worden de technische datasheets en referentiegegevens van de gebruikte hardwarecomponenten bijgehouden.

## Overzicht Componenten & Belangrijkste Specificaties

| Component | Belangrijkste specificaties | Gebruik in dit project |
| :--- | :--- | :--- |
| **Arduino Nano ESP32** | ESP32-S3 microcontroller (240 MHz), 3,3 V logisch niveau, 12-bit ADC (`0–4095`), ingebouwde WiFi/BLE, `VIN` 6–21 V | Hoofdbesturing, 5000 µs PID-regelkring, flash-opslag (`Preferences`) en WiFi-webserver |
| **DRV8833 Dual H-Bridge** | Voedingsspanning `2,7 V – 10,8 V`, tot `1,5 A` continu per kanaal (`2 A` piek), PWM-aansturing tot 50 kHz | Bidirectionele PWM-snelheidsregeling van de linker- (`D5`/`D3`) en rechtermotor (`D9`/`D7`) |
| **8-kanaals IR-sensorarray** | 8× analoge infrarood emitter/fototransistor-paren, optimale detectieafstand `2 – 10 mm` | Lijndetectie op `A0` t/m `A7` (genormaliseerd naar `0–1000`) |
| **18650 Li-ion batterijen (2S)** | Nominale spanning `7,4 V` (`8,4 V` volgeladen) | Voeding voor zowel de motordriver als de microcontroller (via hoofdschakelaar) |

## Aandachtspunten uit de datasheets
- **Logische spanning (3,3 V):** De Arduino Nano ESP32 werkt op **3,3 V** I/O-niveau; zorg ervoor dat de uitgangen van de IR-sensorarray niet hoger dan `3,3 V` op de analoge pinnen (`A0`–`A7`) zetten.
- **Gemeenschappelijke massa (`GND`):** De `GND` van de batterijvoeding, DRV8833, IR-sensorarray en Arduino Nano ESP32 moeten onderling verbonden zijn voor een stabiele referentie.
*Upload de gedownloade PDF-bestanden van deze componenten in deze map.*

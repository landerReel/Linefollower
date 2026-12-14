# Datasheets & Technische Specificaties

Overzicht van alle gebruikte elektronische componenten, hun technische kernparameters, datasheets en de pinout van de motordrivermodule.

## Overzicht Componenten & Datasheets

| Component | Exact type / uitvoering | Belangrijkste specificaties | Datasheet / Documentatie |
| :--- | :--- | :--- | :--- |
| **Microcontroller** | Arduino Nano ESP32 (ESP32-S3) | 3,3 V logica, dual-core Xtensa LX7 (240 MHz), 12-bit ADC, ingebouwde 2,4 GHz WiFi | [Arduino Nano ESP32 Datasheet (PDF)](https://docs.arduino.cc/resources/datasheets/ABX00083-datasheet.pdf) |
| **Motordriver** | DRV8833 Dual H-Bridge module (rode breakout) | Voeding `2,7 V – 10,8 V`, 1,5 A continu per kanaal (2 A piek), PWM-sturing | [TI DRV8833 Datasheet (PDF)](https://www.ti.com/lit/ds/symlink/drv8833.pdf) |
| **Motoren (2×)** | N20 Micro Metal Gearmotor (500 RPM) | Nominale spanning `6 V` (werkt op 7,4 V 2S), toerental `500 RPM`, metalen tandwielkast, wiel Ø `43 mm` | [N20 Micro Gearmotor Specs](https://www.pololu.com/category/60/micro-metal-gearmotors) |
| **IR-sensorarray** | 8-kanaals analoge IR-reflectiesensorarray (QTR-8A / TCRT5000-array) | Voeding `3,3 V – 5 V` (gevoed op `3,3 V`), 8 analoge uitgangen (`0 – 3,3 V`), detectieafstand `3 – 10 mm` | [Pololu QTR-8A Datasheet / Guide](https://www.pololu.com/docs/0J12) |
| **Batterijcellen (2×)** | 18650 Li-ion oplaadbare cel (2S in serie) | Nominale spanning `3,7 V` per cel (`7,4 V` in serie, `8,4 V` volgeladen), hoge ontlaadstroom | [18650 Li-ion Cell Datasheet (PDF)](https://www.imrbatteries.com/content/samsung_25R.pdf) |
| **Spanningsregelaar** | LM2596 DC-DC Step-Down (Buck) module | Ingang `4,5 V – 40 V`, uitgang regelbaar `1,25 V – 37 V` (ingesteld op **`6,5 V`** voor Nano `VIN`), max. 3 A | [TI LM2596 Datasheet (PDF)](https://www.ti.com/lit/ds/symlink/lm2596.pdf) |
| **Hoofdschakelaar** | Miniatuur tuimel-/schuifschakelaar (SPST) | 2-polig aan/uit, geplaatst in serie met de batterij en zekering (`2 A`) | [SPST Toggle Switch Specs](https://www.ckswitches.com/media/1422/t.pdf) |

---

## Pinout van de gebruikte DRV8833-module

De rode DRV8833 breakout-module op de robot heeft 12 pinnen verdeeld over twee rijen:

| Pin op DRV8833-module | Functie | Aangesloten op (deze robot) |
| :--- | :--- | :--- |
| **`VCC`** | Motorvoeding (`2,7 V – 10,8 V`) | `+7,4 V` (2S 18650 batterijpack na schakelaar & zekering) |
| **`GND`** | Gemeenschappelijke massa | `GND` (gedeeld met batterij, LM2596 en Nano ESP32) |
| **`EEP`** (of `nSLEEP`) | Slaapmodus-ingang (actief-hoog: `HIGH` = module actief) | **`3V3`** van Arduino Nano ESP32 |
| **`AIN1`** | PWM-ingang 1 voor Kanaal A (linkermotor) | **`D5`** (Arduino Nano ESP32) |
| **`AIN2`** | PWM-ingang 2 voor Kanaal A (linkermotor) | **`D3`** (Arduino Nano ESP32) |
| **`BIN1`** | PWM-ingang 1 voor Kanaal B (rechtermotor) | **`D9`** (Arduino Nano ESP32) |
| **`BIN2`** | PWM-ingang 2 voor Kanaal B (rechtermotor) | **`D7`** (Arduino Nano ESP32) |
| **`AOUT1` / `AOUT2`** | Vermogensuitgangen Kanaal A | Linker N20-motor (`+` / `-`) |
| **`BOUT1` / `BOUT2`** | Vermogensuitgangen Kanaal B | Rechter N20-motor (`+` / `-`) |
| **`ULT`** (of `nFAULT`) | Foutmelding-uitgang (open-drain, optioneel) | Niet aangesloten |

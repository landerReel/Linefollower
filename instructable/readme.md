# Instructable: Lijnvolger Robot (Plan B)

In deze bouwbeschrijving wordt stap voor stap uitgelegd hoe de lijnvolger-robot op protoboard/chassis wordt opgebouwd, bedraad, geprogrammeerd en afgesteld.

## Benodigdheden & Documentatie
- **Bill of Materials (BOM):** Zie het volledige onderdelenoverzicht in [`bill of materials`](../bill%20of%20materials/).
- **Elektronisch schema:** Zie het volledige aansluitschema en bronbestand in [`elektronisch schema`](../elektronisch%20schema/).

---

## Stap 1: Mechanische montage op het chassis
1. Monteer de twee **500 RPM DC-reductiemotoren** links en rechts op het chassis en plaats de wielen (diameter **43 mm**).
2. Bevestig het zwenkwiel achteraan zodat het chassis horizontaal en stabiel op het rijvlak rust.
3. Monteer de **8-kanaals IR-sensorbalk** vooraan op de neus van de robot, ongeveer **5 tot 8 mm** boven het rijvlak.
4. Plaats de **2S 18650 batterijhouder**, het protoboard met de **Arduino Nano ESP32**, de **DRV8833 motordriver** en de **LM2596 step-down converter** overzichtelijk op het chassis.

![Bovenaanzicht van de gemonteerde robot](foto_chassis.jpg)

---

## Stap 2: Voedingscircuit opbouwen en afstellen
> **Belangrijk voor de Arduino Nano ESP32:** De `VIN`-pin van de Nano ESP32 vereist een ingangsspanning van **minimaal 6,0 V** (aanbevolen **6,5 V – 7,0 V**) om de interne 3,3 V-spanningsregelaar stabiel te laten werken. Stel de LM2596 daarom **niet** in op 5,0 V wanneer je via `VIN` voedt.

1. Verbind de positieve pool (`+`, ca. `7,4 V` tot `8,4 V` volgeladen) van de **2S 18650 batterijhouder** in serie met de **hoofdschakelaar** en de **zekering** (`2 A`).
2. Splits de voedingslijn na de zekering in twee takken:
   - **Motortak (`7,4 V` rechtstreeks):** Verbind naar `VCC` van de **DRV8833** motordriver zodat de motoren het volledige batterijvoltage benutten.
   - **Logica-tak (via LM2596):** Verbind naar `IN+` van de **LM2596 step-down converter**.
3. **Uitgangsspanning LM2596 afregelen (vóór aansluiten op de Arduino!):**
   - Zet de hoofdschakelaar aan, meet met een multimeter op `OUT+` en `OUT-` van de LM2596 en draai aan de potmeter tot de uitgangsspanning exact **`6,5 V`** bedraagt.
   - Schakel de spanning weer uit en verbind `OUT+` (`6,5 V`) met de **`VIN`-pin** van de Arduino Nano ESP32.
4. **Gemeenschappelijke massa (`GND`):** Verbind de minpool (`-`) van de batterij, `IN-` en `OUT-` van de LM2596, `GND` van de DRV8833 en `GND` van de Arduino Nano ESP32 allemaal met elkaar.

![Detailfoto van het voedingscircuit en de bedrading](foto_voeding.jpg)

---

## Stap 3: Motoren en DRV8833 H-brug aansluiten
Verbind de stuur- en vermogenspinnen van de **DRV8833** volgens onderstaande tabel:

| Arduino Nano ESP32 | DRV8833 Pin | Bestemming / Functie |
| :--- | :--- | :--- |
| `D5` (PWM) | `AIN1` | Linkermotor vooruit (`AOUT1` → Motor Links `+`) |
| `D3` (PWM) | `AIN2` | Linkermotor achteruit (`AOUT2` → Motor Links `-`) |
| `D9` (PWM) | `BIN1` | Rechtermotor vooruit (`BOUT1` → Motor Rechts `+`) |
| `D7` (PWM) | `BIN2` | Rechtermotor achteruit (`BOUT2` → Motor Rechts `-`) |
| `3V3` | `EEP` / `nSLEEP` | Motordriver actief houden (3,3 V logica-hoog) |
| `GND` | `GND` | Gemeenschappelijke massa |

*(Draait één van de wielen bij een testrit achteruit in plaats van vooruit, wissel dan de twee motordraden op `AOUT1`/`AOUT2` of `BOUT1`/`BOUT2` om.)*

---

## Stap 4: Sensorbalk, start/stop-knop en status-LED aansluiten
1. **8-kanaals analoge IR-sensorbalk:**
   - Voed de sensorbalk via de **`3V3`**-uitgang en **`GND`** van de Arduino Nano ESP32 (zodat de analoge uitgangssignalen veilig binnen het `0 – 3,3 V` bereik van de ESP32-ADC blijven).
   - Verbind de 8 sensoruitgangen van links naar rechts met de analoge ingangen **`A0` t/m `A7`**.
2. **Start/stop-drukknop:**
   - Verbind één zijde van de drukknop met pin **`D4`** (geconfigureerd als `INPUT_PULLUP`) en de andere zijde met **`GND`**.
3. **Status-LED:**
   - Verbind pin **`D10`** via een stroombegrenzende weerstand van **`220 Ω`** met de anode (`+`) van de LED, en verbind de kathode (`-`) met **`GND`**.

| Randapparaat | Arduino Nano ESP32 Pin | Voeding / Massa |
| :--- | :--- | :--- |
| IR-sensorbalk (`S1` t/m `S8`) | `A0` t/m `A7` | `VCC` → `3V3`, `GND` → `GND` |
| Start/stop-drukknop | `D4` (`INPUT_PULLUP`) | Andere zijde knop → `GND` |
| Status-LED | `D10` → weerstand `220 Ω` | Kathode LED → `GND` |

---

## Stap 5: Code uploaden naar de Arduino Nano ESP32
1. Open het bestand `code/finaal/finaal.ino` in de **Arduino IDE**.
2. Installeer indien nodig via **Boards Manager** het pakket **Arduino ESP32 Boards** en selecteer onder **Tools → Board** het bord **Arduino Nano ESP32**.
3. Sluit de Nano ESP32 met een USB-C-datakabel aan op de computer (schakel de batterij tijdens het programmeren uit) en selecteer de juiste **COM-poort**.
4. Klik op **Upload** en wacht tot de melding `Done uploading` verschijnt.

---

## Stap 6: Kalibreren en afstellen via WiFi
1. Koppel de USB-kabel los en zet de robot op het parcours aan met de hoofdschakelaar.
2. Verbind met een smartphone met het WiFi-netwerk **`Lijnvolger-Robot`** (wachtwoord: `12345678`) en open in de browser **`http://192.168.4.1`**.
3. Tik op **KALIBREER WIT/ZWART (4s)** en beweeg de sensorbalk gedurende 4 seconden enkele keren volledig over zowel de witte ondergrond als de zwarte lijn.
4. Stel via de schuifregelaars de gewenste `basissnelheid`, `kp` en `kd` af, tik op **OPSLAAN** om de parameters permanent in het flash-geheugen te bewaren en druk op **START** (of op de fysieke knop op `D4`) om de robot te laten rijden.

![Eindresultaat van de afgewerkte lijnvolger robot](foto_eindresultaat.jpg)

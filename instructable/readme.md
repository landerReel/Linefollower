# Instructable: Lijnvolger Robot (Plan B)

In deze bouwbeschrijving wordt stap voor stap uitgelegd hoe de lijnvolger-robot op protoboard en chassis wordt opgebouwd, bedraad, geprogrammeerd en afgesteld.

## Benodigdheden & Documentatie
- **Bill of Materials (BOM):** Zie het volledige onderdelenoverzicht in [`bill of materials`](../bill%20of%20materials/).
- **Elektronisch schema:** Zie het volledige aansluitschema en bronbestand in [`technische tekeningen/elektronisch`](../technische%20tekeningen/elektronisch/).

---

## Stap 1: Mechanische montage op het chassis
1. Monteer de twee **N20 500 RPM DC-reductiemotoren** links en rechts op het chassis en plaats de wielen (diameter **43 mm**).
2. Bevestig het zwenkwiel achteraan zodat het chassis horizontaal en stabiel op het rijvlak rust.
3. Monteer de **8-kanaals analoge IR-sensorbalk** vooraan op de neus van de robot, ongeveer **5 tot 8 mm** boven het rijvlak.
4. Plaats de **2S 18650 batterijhouder**, het protoboard met de **Arduino Nano ESP32** en de **DRV8833 motordriver** overzichtelijk op het chassis.

![Bovenaanzicht van de gemonteerde robot](foto_chassis.jpg)

---

## Stap 2: Voedingscircuit opbouwen
De robot wordt gevoed door twee in serie geschakelde **18650 Li-ion cellen (2S: 7,4 V nominaal, max. 8,4 V)**. Omdat de `VIN`-ingang van de Arduino Nano ESP32 een spanningsbereik van **6 V tot 21 V** ondersteunt en de DRV8833 werkt van **2,7 V tot 10,8 V**, worden beide rechtstreeks gevoed vanuit dezelfde batterijlijn na de hoofdschakelaar en zekering.

1. Verbind de positieve pool (`+`) van de **2S 18650 batterijhouder** in serie met de **hoofdschakelaar (`SW1`)** en de **zekering (`F1`, 2 A)**.
2. Splits de positieve voedingslijn (`VBAT`, `7,4 V`) na de zekering in twee takken:
   - **Naar de Arduino Nano ESP32:** Verbind `VBAT` met de **`VIN`-pin** van de Nano ESP32.
   - **Naar de DRV8833 motordriver:** Verbind `VBAT` met de **`VCC`-pin** van de DRV8833.
3. **Gemeenschappelijke massa (`GND`):** Verbind de minpool (`−`) van de batterijhouder, `GND` van de DRV8833 en `GND` van de Arduino Nano ESP32 met elkaar.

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
   - Verbind de 8 sensoruitgangen van links naar rechts (`S1` t/m `S8`) met de analoge ingangen **`A0` t/m `A7`**.
2. **Start/stop-drukknop:**
   - Verbind één zijde van de drukknop met pin **`D4`** (geconfigureerd als `INPUT_PULLUP`) en de andere zijde met **`GND`**.
3. **Status-LED:**
   - Verbind pin **`D10`** via een stroombegrenzende weerstand van **`220 Ω`** met de anode (`+`) van de LED, en verbind de kathode (`−`) met **`GND`**.

| Randapparaat | Arduino Nano ESP32 Pin | Voeding / Massa |
| :--- | :--- | :--- |
| IR-sensorbalk (`S1` t/m `S8`) | `A0` t/m `A7` | `VCC` → `3V3`, `GND` → `GND` |
| Start/stop-drukknop | `D4` (`INPUT_PULLUP`) | Andere zijde knop → `GND` |
| Status-LED | `D10` → weerstand `220 Ω` | Kathode LED → `GND` |

---

## Stap 5: Code uploaden naar de Arduino Nano ESP32
1. Open het bestand [`code/finaal/FINAAL_dec13a.ino`](../code/finaal/FINAAL_dec13a.ino) in de **Arduino IDE**.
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

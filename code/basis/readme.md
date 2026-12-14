# Basisversie Lijnvolger (`basis.ino`)

De basisversie vormt de eerste volledig geïntegreerde lijnvolger-code waarin de motordriver (DRV8833) en de 8-kanaals analoge IR-sensorarray samenwerken. In deze fase werkt de robot nog **zonder** draadloze WiFi-interface, automatische kalibratie of PID-demping, zodat de kernlogica eenvoudig te testen en te verifiëren is.

## Werking van het algoritme

1. **Analoge sensormeting (12-bit ADC):**
   De 8 IR-sensoren (`A0` uiterst links t/m `A7` uiterst rechts) worden uitgelezen op een resolutie van `0` tot `4095`.
2. **Vaste drempeldetectie (`DREMPEL = 2900`):**
   Elke sensorwaarde wordt vergeleken met de vaste drempelwaarde `2900` (gebaseerd op de eerdere ruwe metingen op wit en zwart). Sensoren met een waarde $\ge 2900$ worden als zwarte lijn herkend.
3. **Gewogen positiebepaling (`-7` t/m `+7`):**
   De actieve sensoren krijgen symmetrische positiegewichten:
   `{-7, -5, -3, -1, +1, +3, +5, +7}`
   Het gemiddelde van de gewichten van alle actieve sensoren bepaalt de actuele afwijking (`error`) ten opzichte van het midden (`0`).
4. **Proportionele stuurregeling (P-regelaar):**
   Met de proportionele versterkingsfactor `KP = 14.0` wordt de stuurcorrectie berekend:
   $$\text{correctie} = K_p \times \text{error}$$
   - **Linker motor (`D5` / `D3`):** `BASE_SPEED + correctie`
   - **Rechter motor (`D9` / `D7`):** `BASE_SPEED - correctie`
5. **Veiligheidsstop bij lijnverlies:**
   Zodra geen enkele sensor de lijn detecteert (`activeCount == 0`), worden beide motoren direct gestopt (`0`).

## Gebruikte parameters in `basis.ino`

| Parameter | Waarde | Functie |
| :--- | :---: | :--- |
| `BASE_SPEED` | `110` | Vaste voorwaartse basissnelheid (PWM `0–255`) |
| `MAX_SPEED` | `200` | Maximale snelheidsbegrenzing per wiel |
| `KP` | `14.0` | Proportionele stuurfactor |
| `DREMPEL` | `2900` | Vaste ruwe ADC-drempelwaarde tussen wit en zwart |

## Beperkingen ten opzichte van de finale versie (`code/finaal/`)
- **Geen automatische kalibratie:** Gevoeliger voor verschillen in omgevingslicht of papiercontrast (toner vs. isolatietape).
- **Alleen P-regeling:** Mist de differentiële demping (`Kd`) bij hogere snelheden en heeft geen vaste `5000 µs` regelcyclus.
- **Geen live tuning:** Aanpassingen aan snelheid of `Kp` vereisen telkens opnieuw uploaden via USB.
- **Geen bocht-herstel:** Stopt onmiddellijk wanneer de lijn in een scherpe bocht onder de buitenste sensor verdwijnt in plaats van in de laatst bekende richting te zoeken.

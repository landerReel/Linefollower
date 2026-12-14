# Instructable: Bouw & Afstelling in 4 Stappen

## Stap 1: Mechanische montage
- Monteer de twee motoren symmetrisch op de achteras en plaats vooraan een soepel draaiend steunwiel.
- Bevestig de 8-kanaals IR-sensorbalk op ca. 4 tot 6 cm vóór de wielas en op 5 tot 10 mm hoogte boven het grondoppervlak.

## Stap 2: Bekabeling & voeding
- Sluit de motoren aan op de DRV8833 en verbind de stuursignalen met `D5`/`D3` (links) en `D9`/`D7` (rechts).
- Verbind de 8 analoge uitgangen van de sensorarray van links naar rechts op `A0` t/m `A7`.
- Plaats een fysieke aan/uit-schakelaar tussen de batterijhouder en het systeem.

## Stap 3: Deeltesten (Proof of Concepts)
- Test eerst de draairichting van beide wielen met de H-brug testcode.
- Controleer daarna de ruwe sensorwaarden op wit (~1350–2300) en zwart (~3800–4095).

## Stap 4: PID-tuning op het parcours
1. Start met een rustige `basissnelheid` (bijv. `90`–`100`) en `ki = 0`.
2. Verhoog `kp` totdat de robot scherpe bochten vlot instuurt zonder rechtdoor te schieten.
3. Verhoog `kd` om eventueel slingeren op rechte stukken te dempen.
4. Voer daarna stapsgewijs `basissnelheid` op en sla de optimale instellingen op via **OPSLAAN**.

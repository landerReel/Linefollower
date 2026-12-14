# Proof of Concept: Draadloze Communicatie (WiFi Access Point & Webserver)

Deze Proof of Concept demonstreert tweerichtingscommunicatie tussen de **Arduino Nano ESP32 (ESP32-S3)** en een smartphone zonder dat de robot met een USB-kabel verbonden is.

> **Opmerking over Bluetooth:** De Arduino Nano ESP32 (ESP32-S3) beschikt uitsluitend over Bluetooth Low Energy (BLE) en ondersteunt geen Bluetooth Classic (`BluetoothSerial`). Daarom is gekozen voor een ingebouwd **2,4 GHz WiFi Access Point met HTTP-webserver**, dat rechtstreeks via elke standaard smartphonebrowser werkt zonder extra app.

## Werking (Tweerichtingscommunicatie)
1. **ESP32 → Smartphone (Telemetrie & Status):**
   - De microcontroller zet een eigen WiFi-netwerk op (`SSID: Lijnvolger-Robot`, `IP: 192.168.4.1`).
   - De webpagina haalt via een periodieke `GET /status`-aanvraag (JSON) de actuele status (`RIJDT` / `GESTOPT` / `KALIBREREN`) en de live status van de 8 IR-sensoren op.
2. **Smartphone → ESP32 (Bediening & Live Tuning):**
   - Via de knoppen **START**, **STOP** en **KALIBREER** worden HTTP-commando's (`/start`, `/stop`, `/cal`) naar de robot gestuurd.
   - Via de schuifregelaars worden `basissnelheid`, `maximale snelheid`, `kp`, `ki`, `kd`, `drempel` en `instelpunt` live doorgestuurd via `/set?...` en met **OPSLAAN** (`/save`) permanent bewaard in het flash-geheugen (`Preferences`).

## Bestanden in deze map
- `WIRELLESCOM_dec13a.ino`: Werkende Arduino-sketch met WiFi SoftAP, ingebouwde HTML/JS-interface en tweerichtings-HTTP-endpoints.
- `test_wifi.png`: Schermafbeelding van de werkende bedieningspagina en live verbinding op smartphone.

## Testresultaat
<img width="1917" height="1078" alt="image" src="https://github.com/user-attachments/assets/36a10f46-dd28-449b-b8e8-ca4852852f46" />



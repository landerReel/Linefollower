# Proof of Concept: Draadloze Communicatie (WiFi Access Point & Webserver)

Deze test valideert de draadloze communicatie tussen een smartphone en de **Arduino Nano ESP32** via een lokaal WiFi Access Point (`WiFi.softAP`), zodat de robot zonder externe router of internetverbinding op het parcours bediend en getuned kan worden.

## Aansluitschema

| Arduino Nano ESP32 | Component | Aansluiting | Functie |
| :--- | :--- | :--- | :--- |
| Ingebouwde ESP32-S3 radio | WiFi-antenne (onboard) | Intern | Zendt het netwerk `Lijnvolger-Robot` uit op `192.168.4.1` |
| `D10` | Status-LED (anode `+`) | Via 220 Ω–330 Ω weerstand | Visuele verificatie van draadloze opdrachten |
| `GND` | Status-LED (kathode `-`) | Massa | Gemeenschappelijke massa |

## Verbindingsgegevens & Verificatie
- **Netwerknaam (SSID):** `Lijnvolger-Robot`
- **Wachtwoord:** `12345678`
- **Webadres (IP):** `http://192.168.4.1`

### Testprocedure
1. Upload `bltht.ino` en verbind een smartphone met het WiFi-netwerk `Lijnvolger-Robot`.
2. Open een browser en surf naar `http://192.168.4.1`.
3. Tik op **Schakel LED** en controleer of de LED op `D10` direct mee schakelt zonder merkbare vertraging.

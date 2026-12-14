# Gebruiksaanwijzing Lijnvolger

## 1. Code uploaden (alleen bij wijzigingen)
1. Zet de hoofdschakelaar van de batterij op **UIT**.
2. Sluit de Arduino Nano ESP32 met USB aan op de computer.
3. Open `code/finaal/finaal.ino` in Arduino IDE, kies **Arduino Nano ESP32** en klik op **Upload**.
4. Koppel de USB-kabel los.

## 2. Verbinden met de smartphone
1. Zet de batterijschakelaar op **AAN** (de robot blijft veilig stilstaan).
2. Open op je smartphone **Instellingen → WiFi** en verbind met **`Lijnvolger-Robot`** (wachtwoord: **`12345678`**). Kies bij een melding zonder internet voor *Verbinding behouden*.
3. Open de browser en ga naar **`http://192.168.4.1`**.

## 3. Kalibreren en rijden
1. Zet de sensorbalk boven het parcours en druk op **KALIBREER WIT/ZWART (4s)**.
2. Beweeg de neus van de robot gedurende 4 seconden rustig over zowel het witte papier als de zwarte lijn, totdat de status terugspringt op **`GESTOPT (gekalibreerd)`**.
3. Controleer via de 8 bolletjes bovenaan (`[L]` t/m `[R]`) of de sensoren boven de lijn groen oplichten.
4. Zet de robot met de middelste sensoren op de startlijn en druk op **▶ START**.
5. Pas eventueel snelheid of PID-waarden aan en druk op **OPSLAAN** om ze permanent te bewaren.
### kalibratie
uitleg kalibratie  

### settings
De robot rijdt stabiel met volgende parameters:  

### start/stop button
uitleg locatie + werking start/stop button

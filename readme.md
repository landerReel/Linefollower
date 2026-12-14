# LineFollower

lege repository die je als template kan gebruiken om een eigen repository te starten voor uw linefollower project

![A description of my image](images/empty.png)

  
# Linefollower Robot — 8-Sensor PID & WiFi Dashboard

Een autonome lijnvolgende robot gebouwd met een **Arduino Nano ESP32**, **DRV8833** motordriver en een **8-kanaals analoge IR-sensorarray**. De robot regelt zijn koers met een deterministische **PID-regelaar** op een vaste cyclus van **5000 µs** en is draadloos te kalibreren en te tunen via een mobiel webdashboard (`192.168.4.1`).

## Repository-overzicht
- **[bill of materials/](bill%20of%20materials/readme.md)** — Overzicht van alle gebruikte elektronische en mechanische componenten.
- **[code/proof of concepts/](code/proof%20of%20concepts/readme.md)** — Deeltesten voor de H-brug, sensoren, interrupts en draadloze communicatie.
- **[code/finaal/](code/finaal/readme.md)** — De definitieve lijnvolger-firmware (`finaal.ino`) met PID-regeling, flash-opslag en webinterface.
- **[gebruiksaanwijzing/](gebruiksaanwijzing/readme.md)** — Handleiding om de robot in te schakelen, te kalibreren en te besturen via smartphone.
- **[instructable/](instructable/readme.md)** — Stapsgewijze bouw- en afstelgids.
- **[parcours/](parcours/readme.md)** — Afdrukbare testbanen en printinstructies.
- **[technische tekeningen/](technische%20tekeningen/elektronisch/readme.md)** — Elektrische aansluittabel en mechanische opbouw.

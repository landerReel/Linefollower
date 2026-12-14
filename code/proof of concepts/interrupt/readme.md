# start/stop interrupt proof of concept
testen of we de robot razendsnel en betrouwbaar kunnen starten en stoppen met één druk op de knop.
- De Knop (De Interrupt): In plaats van dat de software de hele tijd moet controleren of de knop wordt ingedrukt, gebruiken we een hardware interrupt (op pin D22). Dit betekent: zodra je de knop indrukt, krijgt de ESP32 een stroomschokje waardoor hij letterlijk álles laat vallen waar hij op dat moment mee bezig is. Dit is super belangrijk voor een snelle line follower: als je op 'stop' drukt, moet de robot onmiddellijk remmen en niet eerst wachten tot een stukje code is afgerond.
- De RGB LED (Feedback): De LED fungeert als ons dashboard. Omdat we de motoren nog niet hebben aangesloten voor deze test, gebruiken we de lampjes om te zien of de code werkt.
<img width="2720" height="1530" alt="image" src="https://github.com/user-attachments/assets/4c0b95ca-85dc-4936-9a8e-a9fd9a3f948e" />


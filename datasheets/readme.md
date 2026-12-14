# Datasheets & Componentdocumentatie

In deze map worden de technische datasheets en referentiegegevens van de gebruikte hardwarecomponenten bijgehouden.

## Officiële Datasheets & Referentielinks

| Component | Fabrikant / Type | Belangrijkste specificaties | Officiële Datasheet / Documentatie |
| :--- | :--- | :--- | :--- |
| **Arduino Nano ESP32** | Arduino (`ABX00083` / ESP32-S3) | Dual-core Xtensa LX7 (240 MHz), 3,3 V I/O, 12-bit ADC (`0–4095`), WiFi/BLE, `VIN` 6–21 V | [Arduino Nano ESP32 Datasheet (PDF)](https://docs.arduino.cc/resources/datasheets/ABX00083-datasheet.pdf) |
| **ESP32-S3 Microcontroller** | Espressif Systems | SoC-architectuur, ADC-karakteristieken, PWM (LEDC) en WiFi-specificaties | [ESP32-S3 Series Datasheet (PDF)](https://www.espressif.com/sites/default/files/documentation/esp32-s3_datasheet_en.pdf) |
| **DRV8833 Motordriver** | Texas Instruments | Dual H-Bridge, `2,7 V – 10,8 V` motorvoeding, `1,5 A` RMS (`2 A` piek) per kanaal | [TI DRV8833 Datasheet (PDF)](https://www.ti.com/lit/ds/symlink/drv8833.pdf) |
| **8-kanaals IR-sensorarray (QTR-8A / TCRT5000)** | Pololu / Vishay | 8× analoge IR-reflectiesensoren, optimale detectieafstand `2 – 10 mm` | [Pololu QTR-8A / QTR-8RC User Guide](https://www.pololu.com/docs/0J12) • [Vishay TCRT5000 Datasheet (PDF)](https://www.vishay.com/docs/83760/tcrt5000.pdf) |
| **18650 Li-ion Cellen (2S)** | Panasonic / Samsung (typisch) | Nominale spanning `3,7 V` per cel (`7,4 V` in serie, `8,4 V` volgeladen) | [Samsung INR18650-25R Datasheet (PDF)](https://www.dnkpower.com/wp-content/uploads/2019/02/SAMSUNG-INR18650-25R-DATASHEET.pdf) |

## Belangrijke ontwerpregels uit de datasheets
1. **3,3 V I/O-limiet (Arduino Nano ESP32):** De analoge en digitale pinnen van de ESP32-S3 zijn ontworpen voor **3,3 V** en zijn niet 5 V-tolerant. Voed de 8-kanaals IR-sensorbalk daarom vanaf de `3V3`-pin van de Arduino (en niet vanaf `5V` of `VIN`).
2. **Motorvoeding & `EEP`/`SLP`-pin (DRV8833):** Volgens de TI DRV8833-datasheet staat de driver standaard in slaapstand tenzij `nSLEEP` (`EEP`/`SLP` op breakoutboards) hoog (`3,3 V`) wordt getrokken (veel breakoutboards hebben hiervoor een interne pull-upweerstand).
3. **Gemeenschappelijke massa (`GND`):** Verbind de massa van de 2S 18650-batterijhouder, de DRV8833, de IR-sensorbalk en de Arduino Nano ESP32 onderling voor een stabiele ADC-referentie.

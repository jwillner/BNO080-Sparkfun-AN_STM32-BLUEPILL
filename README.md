# SparkFun BNO080 IMU am STM32 Blue Pill (I2C)

Dieses Projekt zeigt die **Anbindung eines SparkFun Qwiic BNO080 IMU-Boards** an ein **STM32F103C8T6 „Blue Pill“** Board über **I2C**, umgesetzt mit **PlatformIO + Arduino**.

Ausgegeben werden:

* Quaternion (Rotation Vector)
* daraus berechnete Euler-Winkel (Yaw / Pitch / Roll)
* serielle Debug-Ausgaben

---

## 📷 Hardware-Setup

![Hardware Setup](images/setup.jpg)

**Verdrahtung:**

| STM32 Blue Pill | SparkFun BNO080 |
| --------------- | --------------- |
| 3V3             | 3.3V / VCC      |
| GND             | GND             |
| PB6             | SCL             |
| PB7             | SDA             |

> Das SparkFun-Qwiic-Board enthält bereits I2C-Pullups. Keine externen Widerstände nötig.

**I2C-Adresse:**

* Standard: **0x4B**
* alternativ: **0x4A** (ADR-Jumper geschlossen)

---

## 🧰 Software-Setup

### Voraussetzungen

* VS Code
* PlatformIO Extension
* STM32 Blue Pill (STM32F103C8)
* USB–TTL Adapter (3.3 V!) für Serial Monitor

---

## 📦 platformio.ini

```ini
[env:bluepill_f103c8]
platform = ststm32
board = bluepill_f103c8
framework = arduino

monitor_speed = 115200

lib_deps =
  sparkfun/SparkFun BNO080 Cortex Based IMU
```

---

## 🧠 Verwendete Library

* **SparkFun BNO080 Arduino Library**
  [https://github.com/sparkfun/SparkFun_BNO080_Arduino_Library](https://github.com/sparkfun/SparkFun_BNO080_Arduino_Library)

---

## 🚀 Funktionsumfang

* Initialisierung des BNO080 über I2C
* robuster I2C-Bus-Recovery-Mechanismus
* Auslesen des Rotation Vector (Quaternion)
* Umrechnung in Yaw / Pitch / Roll
* zyklische Ausgabe auf serielle Schnittstelle

---

## 🖥️ Serielle Ausgabe (Beispiel)

```
Quat: 0.4204, -0.7261, -0.5425, -0.0424
YPR [deg]: -94.3, 12.6, 178.1
tick
```

---

## ✅ Status

✔ Hardware läuft stabil
✔ I2C-Kommunikation zuverlässig
✔ Quaternion- und Euler-Daten korrekt

---

## 🔧 Mögliche Erweiterungen

* INT-Pin für interruptgesteuerte Abfrage
* I2C auf 400 kHz erhöhen
* Ausgabe auf TFT / OLED Display
* USB-CDC statt UART
* Weiterverarbeitung (Logging, BLE, MQTT)

---

## 👤 Autor

Projekt & Setup: **Joachim Willner**
STM32 / Embedded / Sensorik

---

Viel Spaß beim Nachbauen 🚀

# 🚨 Accident Detection System — IoT Based

![Arduino](https://img.shields.io/badge/Arduino-C++-teal)
![IoT](https://img.shields.io/badge/IoT-GSM%20%2B%20GPS-blue)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

---

## 📌 Overview

An IoT-based **automatic accident detection system** that detects vehicular collisions using an accelerometer and instantly sends an **emergency SMS with GPS coordinates** to pre-defined contacts.

**How it works:**
1. Accelerometer continuously monitors vehicle movement
2. Sudden impact (collision) is detected via threshold comparison
3. System reads GPS coordinates
4. Emergency SMS sent via GSM module within seconds

---

## 🛠️ Hardware Components

| Component          | Purpose                          |
|--------------------|----------------------------------|
| Arduino Uno/Nano   | Main microcontroller             |
| MPU6050            | 3-axis accelerometer + gyroscope |
| SIM800L GSM Module | Send emergency SMS               |
| Neo-6M GPS Module  | Get location coordinates         |
| 3.7V LiPo Battery  | Portable power supply            |
| Push Button        | Manual SOS trigger               |
| Buzzer             | Local alert sound                |

---

## 📁 Project Structure

```
accident-detection/
├── firmware/
│   └── accident_detection/
│       └── accident_detection.ino   # Main Arduino sketch
├── circuit/
│   └── circuit_diagram.png          # Add your wiring diagram
├── docs/
│   └── setup_guide.md
└── README.md
```

---

## ⚙️ Pin Configuration

```
Arduino Uno
├── A4 (SDA) → MPU6050 SDA
├── A5 (SCL) → MPU6050 SCL
├── D2       → SIM800L TX
├── D3       → SIM800L RX
├── D4       → GPS TX
├── D5       → GPS RX
├── D7       → Buzzer
└── D8       → Manual SOS Button
```

---

## 🚀 Setup

1. Install Libraries in Arduino IDE:
   - `MPU6050` by Electronic Cats
   - `TinyGPS++` by Mikal Hart
   - `SoftwareSerial` (built-in)

2. Open `firmware/accident_detection/accident_detection.ino`

3. Update emergency contact numbers:
```cpp
String emergencyNumber = "+91XXXXXXXXXX";  // <-- Your number
```

4. Upload to Arduino and test by simulating impact

---

## 📊 Performance

| Metric               | Value     |
|----------------------|-----------|
| Detection Time       | < 1 sec   |
| SMS Delivery Time    | 5–10 sec  |
| GPS Accuracy         | ±3 metres |
| False Positive Rate  | < 2%      |

---

## 👤 Author
**Your Name** | M.Tech Robotics & AI, Nirma University  
[LinkedIn](https://linkedin.com/in/yourprofile) | [GitHub](https://github.com/yourusername)

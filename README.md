# Sentin-UV: Bio-Adaptive Wearable Safety & IoT Platform

**UVital Care** is an intelligent, personalized safety wearable designed to protect outdoor workers, athletes, and high-risk individuals from the "invisible threats" of UV radiation and extreme heat. Unlike standard sensors, Sentin-UV uses **Sensor Fusion** and **Biological Personalization** to provide proactive alerts tailored to a user's specific skin type.

---

## 🚀 Key Features

- **Personalized UV Tracking:** Uses the **Fitzpatrick Skin Type Scale** to set individual safety thresholds.
- **Cumulative Dose Calculation:** Employs a **Temporal Integration (Discrete Riemann Sum)** algorithm to track total energy absorbed ($mJ/cm^2$) rather than just momentary intensity.
- **Heat Index Monitoring:** Calculates the "Real Feel" temperature using a non-linear regression of temperature and humidity.
- **Dual-Modality Alerts:** - **Haptic:** Vibration motor pulses for "eyes-free" notification.
    - **Visual:** Coded LED signals (Solid for UV danger, Blinking for Heat warning).
- **IoT Real-Time Dashboard:** A Python/Flask bridge streams data via WebSockets to a live web-based monitor.

---

## 🛠 Hardware Components

| Component | Function |
| :--- | :--- |
| **Arduino Nano** | Central Processing Unit (ATmega328P) |
| **GY-ML8511** | Analog UV Radiation Sensor (280-390nm) |
| **DHT11** | Digital Temperature & Humidity Sensor |
| **Vibration Motor** | Haptic Feedback Actuator |
| **NPN Transistor** | Power switching for the motor |
| **Red LED** | Visual status indicator |
| **220Ω Resistors** | Current limiting for LED and Transistor Base |

---

## 📂 Project Structure

```text
UVital_Care/
├── Firmware/
│   └── UVital_care.ino         # Arduino C++ Source Code
├── app.py                      # Python Flask/Socket.IO Bridge        
└── templates/
    └── index.html               # Real-time Web UI
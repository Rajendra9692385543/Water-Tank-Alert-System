# 🚰 Water Tank Alert System

A smart IoT-based water level monitoring and automatic motor control system built using NodeMCU ESP8266. It detects tank conditions, provides real-time alerts, and automates motor switching to prevent overflow and low-water situations.

---

## 📌 Overview

The Water Tank Alert System monitors water levels using dual float switches and provides alerts based on the tank's condition.

The project has evolved through two versions:

- **Version 1.0:** Water level monitoring with buzzer alerts.
- **Version 2.0:** Automatic motor ON/OFF switching using servo motors, RGB LED indicators, and an improved alert system.

It is designed to be low-cost, reliable, and expandable into a complete smart water management system.

---

# 🚀 Version 1.0 – Water Level Alert System

## ✨ Features

- 🔔 Overflow Detection Alert
- ⚠️ Low Water Level Warning
- 🔊 Buzzer-Based Notification System
- 🔁 Dual Float Switch Validation
- ⚡ Low Power and Cost Efficient
- 🔧 Simple Installation and Maintenance

## 🛠️ Hardware Used

- NodeMCU ESP8266
- Float Switch Sensors (2x)
- Passive Buzzer
- Jumper Wires
- 5V Power Adapter

## ⚙️ Working Principle

The low-level float switch detects when water falls below a minimum threshold.

The high-level float switch detects when the tank is full.

Based on the sensor inputs:

- Repeated buzzer alert → Overflow condition
- Intermittent buzzer alert → Low water level
- No sound → Normal state

## 🔌 Pin Configuration

| Component | NodeMCU Pin |
|---|---|
| LOW_FLOAT | D5 |
| HIGH_FLOAT | D6 |
| BUZZER | D7 |

## 📸 Project Images

### Tank Setup

<p align="center">
  <img src="Tank.jpg" width="450" alt="Tank Setup">
</p>

### Sensor Placement

<p align="center">
  <img src="Sensor.jpg" width="450" alt="Sensor Placement">
</p>

### Device Setup

<p align="center">
  <a href="Device%20Setup.mp4">▶️ Watch Device Setup Video</a>
</p>

---

# 🤖 Version 2.0 – Automatic Motor Switching and Alert System

Version 2.0 upgrades the original water monitoring system by introducing automatic motor switch operation using two servo motors.

Instead of only notifying users about water conditions, the system can physically operate the existing motor switch.

## ✨ New Features

### 1. 🔌 Automatic Motor ON

When the water level becomes low:

- The low-level float sensor detects the condition.
- Servo Motor 2 activates.
- The servo presses the motor ON switch.
- The servo returns to its normal position.
- The buzzer generates a low-water alert.
- The RGB LED indicates red.

### 2. ⚡ Automatic Motor OFF

When the tank reaches the overflow condition:

- The high-level float sensor detects the condition.
- Servo Motor 1 activates.
- The servo presses the motor OFF switch.
- The servo returns to its normal position.
- The buzzer generates an overflow alert.
- The RGB LED indicates green.

### 3. 🔁 Dual Float Sensor Monitoring

Two float switches continuously monitor the tank condition.

The system identifies:

- Low water level.
- Overflow condition.
- Normal tank condition.

### 4. 🌈 RGB LED Status Indicators

| LED Color | Tank Condition |
|---|---|
| 🔴 Red | Low Water Level |
| 🟢 Green | Overflow / Tank Full |
| 🔵 Blue | Normal Condition |

### 5. 🔊 Improved Buzzer Alert System

Different buzzer patterns indicate different tank conditions.

- **Low Water:** Two short buzzer sounds followed by a pause.
- **Overflow:** Repeated short buzzer sounds.
- **Normal:** Buzzer remains OFF.

### 6. ⚙️ Servo-Based Mechanical Switch Automation

Two independent servo motors are mounted on a mechanical structure to operate the existing wall switch.

- Servo 1 controls the motor OFF switch.
- Servo 2 controls the motor ON switch.
- Both servos return to their configured normal positions after pressing.
- Each servo has independent movement settings.
- Servo motors remain detached during normal operation.

### 7. 🧠 Smart Operation Control

The system uses a `pumpState` variable to remember the last completed operation.

This prevents repeated switch-pressing operations while the same water condition continues.

When the tank returns to its normal sensor state, the system resets and becomes ready for the next operation.

---

## 🛠️ Version 2.0 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| NodeMCU ESP8266 | 1 | Main controller |
| Float Switch Sensors | 2 | Water level detection |
| Servo Motors | 2 | Physical motor switch operation |
| RGB LED | 1 | System status indication |
| Passive Buzzer | 1 | Audio alerts |
| 5V, 2A Power Adapter | 1 | Power supply |
| Jumper Wires | As required | Circuit connections |
| Mechanical Mounting Structure | 1 | Servo mounting |

## 🔌 Version 2.0 Pin Configuration

| Component | NodeMCU Pin |
|---|---|
| Servo 1 – Motor OFF | D1 |
| Servo 2 – Motor ON | D2 |
| LOW_FLOAT | D5 |
| HIGH_FLOAT | D6 |
| BUZZER | D7 |
| RED LED | D0 |
| GREEN LED | D3 |
| BLUE LED | D4 |

## ⚙️ Version 2.0 Working Logic

| Tank Condition | Servo Operation | LED | Buzzer |
|---|---|---|---|
| Low Water | Servo 2 presses ON | 🔴 Red | Two short beeps |
| Overflow | Servo 1 presses OFF | 🟢 Green | Repeated short beeps |
| Normal | No switch operation | 🔵 Blue | OFF |

---

## 📸 Version 2.0 – Hardware Installation Images

### 1. Control Panel and Wiring Setup

<p align="center">
  <img src="Images/Powering_Servos.jpeg" width="450" alt="Version 2 Control Panel and Wiring">
</p>

### 2. Servo-Based Motor Switch Mechanism

<p align="center">
  <img src="Images/Servo_Mechanism.jpeg" width="450" alt="Automatic Servo Motor Switch Mechanism">
</p>

### 3. Power Supply

<p align="center">
  <img src="Images/Adapter.jpeg" width="350" alt="5V 2A Power Adapter">
</p>

---

## 💻 Source Code

### Version 1.0

Original water tank monitoring and buzzer alert code.

`Water_Tank_Alert_Code`

### Version 2.0

Automatic motor switching and alert system code.

`Codes/Water_Tank_Alert_And_SwitchAutomation_Code.ino.ino`

---

## 📦 Installation and Setup

1. Install Arduino IDE.
2. Add ESP8266 Board Manager.
3. Select NodeMCU ESP8266 as the development board.
4. Install the Servo library for Version 2.0.
5. Connect the two float switches.
6. Connect the buzzer and RGB LED.
7. Connect the servo motors for Version 2.0.
8. Configure the pins according to the pin configuration table.
9. Upload the appropriate Arduino code.
10. Test low-water, overflow, and normal operating conditions.

**Power and Electrical Safety:**

- Use an adequately rated external power supply for the servo motors.
- Do not power multiple servo motors directly from the NodeMCU 3.3V pin.
- Maintain a common ground between the controller and servo power supply.
- Ensure mains electrical connections are properly enclosed and handled by a qualified electrician.
- Use a safe, isolated switch interface for motor control.

---

## 🚀 Future Upgrades

The system can be further expanded into a complete smart water management solution.

### 📱 Mobile Control

- Manual motor control through a mobile application.
- Real-time tank status.
- Mobile notifications.

### 🌐 Web Dashboard

- Monitor tank level remotely.
- Control motor from a browser.
- View water usage data and logs.

### 📡 Wi-Fi-Based Alerts

- Push notifications for overflow.
- Low-water notifications.
- SMS or application alerts.

### 🤖 Advanced Automation

- Improved water level measurement.
- Automatic scheduling.
- Energy-efficient motor management.
- Remote monitoring and control.

---

## 🎯 Applications

- Household water tanks.
- Apartments and residential buildings.
- Shops and commercial buildings.
- Small industries.
- Farms and irrigation systems.

---

## 👨‍💻 Developer Information

**Developer:** Rajendra Das  
**Qualification:** B.Tech CSE

---

⭐ If you find this project useful, consider giving this repository a star!
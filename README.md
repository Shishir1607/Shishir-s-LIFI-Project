# 📡 Li-Fi Communication System

## 🔍 Project Overview

This project demonstrates a **Light Fidelity (Li-Fi)** communication system using **ESP32 microcontrollers**, where data is transmitted through visible light (LED) and received using a **photodiode**. The received data is processed by another ESP32 and can be streamed wirelessly (e.g., to a Bluetooth speaker).

Li-Fi offers a **low-cost, energy-efficient, and secure alternative** to traditional Wi-Fi in short-range communication.

---

## ⚡ Features

* 🔦 **LED-based transmission** of digital/analog data
* 📡 **Photodiode-based reception** with real-time decoding
* 🔗 Wireless streaming using **ESP32 (Bluetooth/Wi-Fi)**
* 🛠️ Configurable for **text, audio, or sensor data transmission**
* 🔋 Low power and simple hardware setup

---

## 🧩 Hardware Components

* 2 × **ESP32 Development Boards**
* 1 × **High Brightness LED** (transmitter)
* 1 × **Photodiode / Solar cell** (receiver)
* 1 × **Resistor** (10kΩ, for biasing photodiode)
* 1 × **Capacitor** (for noise filtering, optional)
* Breadboard + Jumper wires + Power supply

---

## 🔌 Circuit Diagram

*(Insert schematic here – can be drawn in Fritzing / KiCad / hand-drawn and uploaded as an image)*

* **Transmitter ESP32** → Drives LED (modulates light intensity)
* **Receiver ESP32** → Reads photodiode voltage → Decodes data

---

## 🖥️ Software Setup

1. **Install Arduino IDE** (or PlatformIO)
2. Add **ESP32 board support** (via Board Manager URL)
3. Install required libraries:

   * `WiFi.h`
   * `BluetoothSerial.h` (if using Bluetooth streaming)
4. Flash transmitter code on one ESP32, receiver code on the other

---

## 🚀 How It Works

1. **Encoding:** Transmitter ESP32 modulates LED intensity according to the digital signal.
2. **Propagation:** Light beam carries data across a short distance.
3. **Reception:** Photodiode converts light back into an electrical signal.
4. **Decoding:** Receiver ESP32 processes the signal and outputs data (e.g., plays audio via Bluetooth).

---

## 📂 Project Structure

```
LiFi-ESP32/
│── Transmitter/
│   └── transmitter.ino
│── Receiver/
│   └── receiver.ino
│── docs/
│   └── circuit.png
│── README.md
```


## 🔮 Future Improvements

* Support for **higher bandwidth data transfer**
* Adding **encryption for secure communication**
* Integration with **IoT devices**
* Optimized modulation techniques (e.g., OFDM, PWM)

---



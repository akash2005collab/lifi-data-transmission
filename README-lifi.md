# LiFi-Based Data Transmission System

A mini project demonstrating **Light Fidelity (LiFi)** — a wireless communication system that transmits digital data using visible light instead of radio frequency (RF) signals.

## Overview

This project implements a two-way optical communication link between two **ESP32** microcontrollers:

- **Transmitter**: Reads a text message over serial, converts it to binary, and transmits it by switching an **LED** ON/OFF (On-Off Keying).
- **Receiver**: Uses a **photodiode** to detect the light pulses, converts them back to binary, and reconstructs the original message.

## How It Works

1. A message is typed into the transmitter's serial monitor.
2. The ESP32 converts each character into 8 bits.
3. A 3-second HIGH "start pulse" syncs the receiver before data begins.
4. Each bit is sent as an LED ON (`1`) or OFF (`0`) pulse, held for a fixed duration (`BIT_DELAY`).
5. The receiver's photodiode continuously samples light intensity, compares it against a threshold, and reconstructs each byte.
6. The decoded message is printed on the receiver's serial monitor.

## Hardware Components

| Component | Qty | Purpose |
|---|---|---|
| ESP32 Dev Module | 2 | Transmitter & Receiver microcontrollers |
| LED | 1 | Optical transmitter |
| Photodiode | 1 | Optical receiver |
| Resistors (220Ω, 10kΩ) | 2–3 | Current limiting / signal stabilization |
| Breadboard | 1 | Circuit assembly |
| Jumper wires | Multiple | Connections |

## System Parameters

| Parameter | Value |
|---|---|
| Voltage | 3.3V |
| Bit Delay | 200–500 ms |
| Threshold | 500–700 (ADC reading) |
| Distance | 5–10 cm (line-of-sight) |
| Communication Type | Line-of-Sight (LOS) |

## Repository Structure

```
lifi-data-transmission/
├── transmitter/
│   └── transmitter.ino       # ESP32 transmitter code
├── receiver/
│   └── receiver.ino          # ESP32 receiver code
├── images/                   # Hardware setup photos, circuit diagrams
├── docs/
│   └── project_report.pdf    # Full mini project report
└── README.md
```

## Getting Started

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) and add ESP32 board support.
2. Wire the hardware as described in the report (LED on transmitter's GPIO 4, photodiode on receiver's GPIO 34 via ADC).
3. Upload `transmitter/transmitter.ino` to one ESP32, and `receiver/receiver.ino` to the other.
4. Open the Serial Monitor (115200 baud) on both boards.
5. Align the LED and photodiode within line-of-sight (~5–10 cm).
6. Type a message into the transmitter's Serial Monitor and press Enter — it should appear on the receiver's Serial Monitor.

## Results

The system was tested at varying distances:

| Distance | Result |
|---|---|
| 5 cm | ✅ Correct transmission |
| 10 cm | ⚠️ Partial (some bit errors) |
| 15 cm | ❌ No output |

Text, binary, and sentence data were all transmitted successfully at close range with no data loss.

## Limitations & Future Work

- Requires strict line-of-sight and close alignment between LED and photodiode
- Sensitive to ambient light interference
- Future improvements: higher-speed LEDs, PWM/OFDM modulation, optical filtering, and amplification circuits to extend range and data rate

## Documentation

📄 Full project report (theory, methodology, results, error analysis): [`docs/project_report.pdf`](docs/project_report.pdf)

## Team

- Akash R
- Harikrishnan J
- Kaviarasu R

Department of Electronics and Communication Engineering, Rajalakshmi Institute of Technology, Anna University — April 2026

## References

See the full reference list in the project report.

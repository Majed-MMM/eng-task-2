# Simulation Task – 4 DC Motors (L293D) + Servo + Ultrasonic Obstacle Avoidance

Arduino Uno simulation built in **Tinkercad Circuits**, controlling 4 DC motors through two L293D motor driver ICs on a breadboard, plus a servo motor and an HC-SR04 ultrasonic sensor for obstacle avoidance.

## 🔗 Tinkercad Circuit
[Add your Tinkercad share link here]

## 📋 Project Overview

**Part 1 — 4 DC Motor Control**
The 4 motors (front-left, back-left, front-right, back-right) are driven through two L293D ICs — one chip per side (left/right) — and run through a timed sequence:
1. Forward for 30 seconds
2. Backward for 60 seconds
3. Alternating right/left turns for 60 seconds

**Part 2 — Servo + Ultrasonic Obstacle Avoidance**
After Part 1 finishes, an HC-SR04 ultrasonic sensor continuously measures the distance ahead. If an obstacle is detected within 10 cm:
- The motors stop immediately
- A servo motor sweeps to scan for the clearest path
- The robot turns toward the open direction and resumes moving forward

## 🔌 Circuit & Pin Mapping

| Component | Arduino Pin |
|---|---|
| Left-front motor — IN1 | D7 |
| Left-front motor — IN2 | D6 |
| Left-back motor — IN1 | D8 |
| Left-back motor — IN2 | D9 |
| Right-front motor — IN1 | D10 |
| Right-front motor — IN2 | D11 |
| Right-back motor — IN1 | D12 |
| Right-back motor — IN2 | D13 |
| Servo — Signal | D4 |
| Ultrasonic — Trig | D2 |
| Ultrasonic — Echo | D3 |

Notes:
- Two L293D ICs are used, one per side, each mounted on the breadboard straddling the center gap.
- Each L293D's **Enable** pins are tied directly to the breadboard's +5V rail (always enabled — no PWM speed control needed for this task).
- Motor power and logic power (L293D pins 8 and 16) are supplied from the breadboard's +5V rail; grounds (pins 4, 5, 12, 13) are tied to the breadboard's GND rail.
- Servo and ultrasonic sensor power/ground are also supplied from the breadboard's +5V/GND rails.

## 🛠️ Components Used
- Arduino Uno
- 2× L293D Motor Driver IC
- Breadboard
- 4× DC Motor
- 1× Servo Motor
- 1× HC-SR04 Ultrasonic Distance Sensor

## 💻 Code
See [`main.ino`](./main.ino) for the full sketch. Requires the built-in `Servo.h` library only.

## ▶️ How to Run
1. Open the Tinkercad circuit (link above).
2. Click **Code** → switch to **Text** mode.
3. Paste in the contents of `main.ino`.
4. Click **Start Simulation**.
5. Part 1 runs automatically: forward → backward → alternating turns.
6. Once Part 1 finishes, drag an obstacle within 10 cm of the ultrasonic sensor to trigger the obstacle-avoidance behavior (stop, scan with servo, turn, resume).

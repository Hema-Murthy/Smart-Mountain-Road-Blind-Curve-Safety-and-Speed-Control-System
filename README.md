# Smart Mountain Road Blind-Curve Safety and Speed Control System

An integrated embedded IoT road safety prototype engineered for hazardous mountain ghats and hairpin blind curves. The system combines real-time cross-traffic collision avoidance on sharp bends with automated vehicle speed measurement and dynamic barrier intervention.

---

## System Overview

Mountain roads feature narrow lanes, steep gradients, and severe blind curves where oncoming vehicles are invisible until dangerously close. Additionally, downhill speeding significantly elevates rollover and collision risks.

This project addresses both hazards through two coordinated micro-controller subsystems:

1. **Sub-System 1 (Arduino UNO): Smart Blind Curve Warning**
   - Continuously monitors both approaches (Side A and Side B) of a hairpin turn using dual ultrasonic sensors.
   - Implements automated cross-signaling: when a vehicle is detected on one side, an immediate RED alert and audible buzzer are triggered on the opposite side to stop oncoming traffic.
   - When both sides detect vehicles simultaneously, both sides receive immediate RED and buzzer alerts to prevent head-on collisions.

2. **Sub-System 2 (ESP32): Automatic Speed Breaker & Speed Control**
   - Employs two precision-spaced ultrasonic sensors along the approach lane to measure transit time using microsecond counters.
   - Computes vehicle speed in km/h in real time and presents status on a 16x2 I2C LCD screen.
   - If a vehicle exceeds the configured safety threshold (e.g., 10 km/h), the system flags **OVERSPEED**, illuminates a red warning beacon, and activates a servo motor to deploy an automatic barrier / speed breaker.

---

## Block Diagrams

### Sub-System 1: Smart Blind Curve Warning
![Subsystem 1 Block Diagram](docs/images/subsystem1_blind_curve_block_diagram.jpg)

### Sub-System 2: Automatic Speed Breaker
![Subsystem 2 Block Diagram](docs/images/subsystem2_speed_breaker_block_diagram.jpg)

---

## System Working Flowchart

![System Working Flowchart](docs/images/system_working_flowchart.jpg)

---

## Hardware Prototype & Demonstration

| Top-Down Prototype Overview | Speed Detection & Automated Barrier |
| :---: | :---: |
| ![Complete Hardware Setup](docs/images/overview_hardware_setup.jpg) | ![Speed Detection Barrier](docs/images/speed_detection_overspeed.jpg) |
| *Full physical road layout showing dual subsystems* | *Vehicle triggering speed limit warning and servo arm* |

| Blind-Curve Traffic Signal Response | Real-Time LCD Speed Display |
| :---: | :---: |
| ![Blind Curve Hairpin Signal](docs/images/blind_curve_hairpin_signal.jpg) | ![LCD Speed Readout](docs/images/lcd_normal_speed.jpg) |
| *Active cross-signaling on hairpin curve* | *16x2 I2C LCD displaying live vehicle velocity* |

---

## Circuit Schematic

![Arduino Uno Circuit Schematic](docs/images/arduino_blind_curve_circuit.jpg)

---

## Hardware Pinout Specifications

### 1. Arduino UNO (Sub-System 1: Blind-Curve Warning)

| Component | Pin Function | Arduino UNO Pin | Description |
| :--- | :--- | :--- | :--- |
| **Ultrasonic Sensor A** | VCC / GND | 5V / GND | Power supply |
| | TRIG | Digital Pin 2 (`trigA`) | Trigger pulse output |
| | ECHO | Digital Pin 3 (`echoA`) | Echo timing input |
| **Traffic Light Module A** | RED LED | Digital Pin 4 (`redA`) | Stop indicator for Side A |
| | GREEN LED | Digital Pin 5 (`greenA`) | Proceed indicator for Side A |
| **Buzzer A** | Active Piezo (+) | Digital Pin 10 (`buzzerA`) | Audio warning for Side A |
| **Ultrasonic Sensor B** | VCC / GND | 5V / GND | Power supply |
| | TRIG | Digital Pin 6 (`trigB`) | Trigger pulse output |
| | ECHO | Digital Pin 7 (`echoB`) | Echo timing input |
| **Traffic Light Module B** | RED LED | Digital Pin 8 (`redB`) | Stop indicator for Side B |
| | GREEN LED | Digital Pin 9 (`greenB`) | Proceed indicator for Side B |
| **Buzzer B** | Active Piezo (+) | Digital Pin 11 (`buzzerB`) | Audio warning for Side B |

### 2. ESP32 (Sub-System 2: Automatic Speed Breaker)

| Component | Pin Function | ESP32 GPIO Pin | Description |
| :--- | :--- | :--- | :--- |
| **Sensor 1 (Entry)** | TRIG / ECHO | GPIO 14 / GPIO 12 | Vehicle entry detection |
| **Sensor 2 (Exit)** | TRIG / ECHO | GPIO 27 / GPIO 26 | Speed measurement trigger |
| **Status LEDs** | RED LED | GPIO 4 | Overspeed alarm |
| | YELLOW LED | GPIO 16 | Vehicle in transit |
| | GREEN LED | GPIO 17 | Normal speed / Standby |
| **Servo Motor** | Signal (PWM) | GPIO 13 | Speed breaker / barrier arm |
| **I2C 16x2 LCD** | SDA / SCL | GPIO 21 / GPIO 22 | Speed and alert display |
| **Power Source** | VCC / GND | 5V (or 7.4V battery with regulator) / GND | System power |

---

## Functional Logic

### Blind-Curve Cross-Control Logic (Arduino UNO)

- **Both Sides Clear:** Side A GREEN, Side B GREEN, Buzzers OFF.
- **Side A Detected Only (< 10 cm):** Side A GREEN (safe to pass), Side B RED + Buzzer ON (warn oncoming car).
- **Side B Detected Only (< 10 cm):** Side B GREEN (safe to pass), Side A RED + Buzzer ON (warn oncoming car).
- **Both Detected Concurrently (< 10 cm):** Side A RED + Buzzer ON, Side B RED + Buzzer ON (both halt before entering blind bend).

### Speed Calculation Algorithm (ESP32)

1. **Detection:** When a vehicle enters the range of Sensor 1 ($d_1 < 12\text{ cm}$), system logs `startTime = micros()` and illuminates the yellow status LED.
2. **Measurement:** When the vehicle triggers Sensor 2 ($d_2 < 12\text{ cm}$), elapsed time $\Delta t$ is computed:
   $$\Delta t = \frac{\text{micros}() - \text{startTime}}{1{,}000{,}000}\quad (\text{seconds})$$
3. **Speed Computation:** Using sensor separation distance ($d = 0.10\text{ m}$):
   $$v = \left(\frac{0.10\text{ m}}{\Delta t}\right) \times 3.6\quad (\text{km/h})$$
4. **Intervention:**
   - If $v \ge 10.0\text{ km/h}$: Red LED activates, LCD indicates `OVERSPEED!`, and the servo actuates to raise the speed breaker / barrier.
   - If $v < 10.0\text{ km/h}$: Green LED remains on, LCD indicates `Normal Speed`, and the barrier stays lowered.

---

## Repository Structure

```
.
├── docs/
│   └── images/
│       ├── subsystem1_blind_curve_block_diagram.jpg    # Subsystem 1 block diagram
│       ├── subsystem2_speed_breaker_block_diagram.jpg  # Subsystem 2 block diagram
│       ├── system_working_flowchart.jpg                # Full system operational flowchart
│       ├── overview_hardware_setup.jpg                 # Full project bird's eye view
│       ├── speed_detection_overspeed.jpg               # Speed detection barrier in action
│       ├── blind_curve_hairpin_signal.jpg              # Hairpin blind curve alert signal
│       ├── lcd_normal_speed.jpg                        # 16x2 LCD speed readout
│       └── arduino_blind_curve_circuit.jpg             # Complete Arduino circuit schematic
├── src/
│   ├── arduino_blind_curve/
│   │   └── arduino_blind_curve.ino                     # Source sketch for Arduino UNO
│   └── esp32_speed_control/
│       └── esp32_speed_control.ino                     # Source sketch for ESP32
├── .gitignore                                          # Git exclusion configuration
└── README.md                                           # Comprehensive documentation
```

---

## Getting Started

### Prerequisites

- [Arduino IDE](https://www.arduino.cc/en/software) (version 2.0 or higher recommended)
- **Required Libraries for ESP32:**
  - `LiquidCrystal I2C` (by Frank de Brabander)
  - `ESP32Servo` (by Kevin Harrington)

### Uploading to Arduino UNO

1. Connect your Arduino UNO board via USB.
2. Open `src/arduino_blind_curve/arduino_blind_curve.ino` in Arduino IDE.
3. Select board: **Tools > Board > Arduino AVR Boards > Arduino Uno**.
4. Select the corresponding COM port under **Tools > Port**.
5. Click **Upload**.

### Uploading to ESP32

1. Install the ESP32 board definitions in Arduino IDE if not already installed (`https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json`).
2. Open `src/esp32_speed_control/esp32_speed_control.ino`.
3. Install the required libraries (`LiquidCrystal I2C` and `ESP32Servo`) via Library Manager.
4. Select board: **Tools > Board > ESP32 Arduino > ESP32 Dev Module**.
5. Select the corresponding COM port under **Tools > Port**.
6. Click **Upload**.

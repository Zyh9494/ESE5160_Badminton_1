# Badminton Trainer — Smart Racket Hit Counter (FreeRTOS + IMU + Wi-Fi Dashboard)

A smart badminton training device embedded in a racket that detects **swings + confirmed hits** using an IMU, provides **instant feedback** (RGB LED + buzzer), and streams session metrics over **Wi-Fi** to a **Node-RED dashboard** for real-time visualization.

## Demo
- Video presentation: https://drive.google.com/file/d/13gdHr8eEfZFXVztwB7vjUEcWh-SdYJhg/view?usp=drive_link
- Node-RED dashboard: http://172.208.29.201:1880/ui/#!/1
- Node-RED flow editor: http://172.208.29.201:1880/#flow/a3f65f77a8a06324

## Highlights
- **Robust hit detection** from noisy IMU data using thresholds + timing windows + smoothing to reduce false triggers
- **FreeRTOS task architecture** with queue-based signaling for deterministic LED/buzzer feedback
- **Wi-Fi telemetry** streamed to Node-RED dashboard for remote monitoring and progress tracking
- Practical engineering pivot: moved from an unreliable custom PCB to a stable SAMW25 dev board to ensure a robust demo

## My Role (Yuhe Zhang)
- Built the core **FreeRTOS task/queue architecture** (Control/Sensor/Button/LED/Buzzer) and the session state machine
- Implemented **IMU-based swing + impact detection** and tuned filtering/gating logic for reliability
- Integrated **buzzer PWM** (PA10 via 2N3904) and **RGB LED feedback** controlled via queues
- Implemented Wi-Fi publishing of session metrics to the **Node-RED dashboard**
- Led system integration changes after hardware issues (pin remap + control-flow redesign)

## What it does
- Detects **swing + hit** events using IMU (accel + gyro)
- Each confirmed hit triggers:
  - **RGB LED** feedback (mode-coded)
  - **Buzzer** beep
- Two-button UI:
  - Toggle training/competition mode
  - Start/stop session
- Streams hit/session metrics to Node-RED in real time

## Hardware
- **Board:** SAMW25 Xplained Pro (SAMD21 + WINC1500 Wi-Fi)
- **IMU:** MPU6000 / MPU6050 (I2C)
- **LED:** RGB LED + 220Ω resistors
- **Buzzer:** AST-02308MR-R driven by **2N3904**, PWM on **PA10 (TCC)**
- **Inputs:** 2 buttons with debounce
- **Power:** USB (3.3V from SAMW25)

## Software Architecture
FreeRTOS tasks:
- `SensorTask`: reads IMU over I2C and runs swing/hit detection pipeline
- `ControlTask`: session state machine + counting logic; sends events to LED/Buzzer queues
- `ButtonTask`: debounced input → mode/session transitions
- `LedTask`: consumes queue commands to set RGB states
- `BuzzerTask`: consumes queue commands; enables PWM then auto-stops (clean beep)

Peripherals/drivers:
- ASF4 drivers for GPIO / I2C / PWM
- Custom I2C driver + `mpu6000.c/h` sensor module

## Validation & Testing
- Verified IMU link via `who_am_i` (0x68) and serial-printed raw accel/gyro to tune thresholds
- Isolated buzzer PWM test; fixed “always-on” behavior by adding auto-stop (~200 ms)
- Verified each RGB channel independently, then validated integrated behavior via queue commands + oscilloscope checks

## Repos / Code
- Firmware codebase: https://github.com/Zyh9494/ESE5160_Badminton_1

## Next Steps
- Harden OTA firmware updates (OTAU)
- Add small OLED for local stats/status
- Improve enclosure/PCB modularity and sensor alignment for durability

## Photos
![alt text](<images/IMG_4147 (1).jpg>)
![alt text](<images/IMG_4149 (1).jpg>)

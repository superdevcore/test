# ESP32S3 PID Temperature Control

This repository contains an Arduino sketch for controlling temperature using a PID algorithm on an ESP32S3 microcontroller.

## Features

- **PID Control Algorithm**: Implements Proportional-Integral-Derivative control.
- **Simulation Mode**: Includes a built-in thermal simulation to test the PID logic without hardware.
- **ESP32S3 PWM**: Uses ESP32 LEDC PWM to control a heater (compatible with older and newer Arduino Cores).

## Hardware Setup

1.  **Heater**: Connect your heater driver (MOSFET, SSR, etc.) to **GPIO 4**.
    *   This pin outputs a PWM signal (0-3.3V) to control the power.
2.  **Sensor**: Connect your temperature sensor (e.g., Thermistor voltage divider) to **GPIO 5**.
    *   *Note: The current code uses a placeholder for the sensor reading. You will need to implement the specific conversion logic for your sensor (e.g., Steinhart-Hart equation for NTC thermistors).*

## Usage

1.  Open `ESP32_PID_TempControl.ino` in the Arduino IDE.
2.  Select your board as **ESP32S3 Dev Module**.
3.  Set `simulationMode = true` to test using the Serial Plotter.
    *   Upload the code.
    *   Open **Tools > Serial Plotter** (Baud rate: 115200).
    *   You will see the `Setpoint`, `Temp`, and `PWM` graph lines adjusting as the PID controller tries to reach the target temperature.
4.  Set `simulationMode = false` for real hardware.
    *   Modify `readTemperature()` to return the actual temperature from your sensor.
    *   Tune `Kp`, `Ki`, `Kd` values for your specific hardware thermal characteristics.

## Tuning PID

-   **Kp (Proportional)**: Increases the reaction speed. Too high causes oscillation.
-   **Ki (Integral)**: Eliminates steady-state error. Too high causes overshoot.
-   **Kd (Derivative)**: Dampens oscillation and predicts future error.

## Dependencies

-   ESP32 Arduino Core (install via Board Manager).

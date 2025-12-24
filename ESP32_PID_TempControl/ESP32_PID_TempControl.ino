/*
 * ESP32S3 PID Temperature Control Example
 *
 * This sketch demonstrates a basic PID controller implementation for temperature control using an ESP32S3.
 * It includes a simulation mode to verify the logic without connecting physical hardware.
 */

#include <Arduino.h>

// --- Hardware Configuration ---
// Adjust these pins according to your actual wiring
const int PIN_HEATER = 4;      // GPIO connected to MOSFET/SSR Gate for Heater
const int PIN_SENSOR = 5;      // GPIO connected to Analog Temperature Sensor (e.g., Thermistor)

// --- PID Configuration ---
// These constants need tuning for your specific system
double Kp = 30.0;   // Proportional Gain
double Ki = 0.5;    // Integral Gain
double Kd = 10.0;   // Derivative Gain

double setPoint = 50.0;        // Target Temperature (Degrees Celsius)

// --- System Variables ---
double currentTemp = 0.0;
double pidOutput = 0.0;        // PWM duty cycle (0-255)
double error = 0.0;
double lastError = 0.0;
double integral = 0.0;

unsigned long lastTime = 0;
const int sampleTime = 100;    // Loop interval in milliseconds (10Hz)

// --- PWM Settings ---
// ESP32 LEDC PWM settings
const int pwmChannel = 0;
const int pwmFreq = 5000;      // 5 KHz
const int pwmResolution = 8;   // 8-bit resolution (0-255)

// --- Simulation Settings ---
// Set to true to run a thermal simulation instead of reading real hardware
bool simulationMode = true;
double simulatedTemp = 25.0;   // Ambient start temperature

// --- Function Prototypes ---
void setupPWM();
void writePWM(int value);
double readTemperature();

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32S3 PID Temperature Control Started");
  if (simulationMode) {
    Serial.println("Running in SIMULATION mode.");
  }

  setupPWM();

  lastTime = millis();
}

void loop() {
  unsigned long now = millis();

  // Run PID calculation at fixed time intervals
  if (now - lastTime >= sampleTime) {
    double dt = (now - lastTime) / 1000.0; // Delta time in seconds
    lastTime = now;

    // 1. Read Process Variable (Temperature)
    currentTemp = readTemperature();

    // 2. Calculate Error
    error = setPoint - currentTemp;

    // 3. Calculate Integral (with anti-windup clamping)
    integral += (error * dt);

    // Simple anti-windup: clamp integral component or stop integrating if saturated
    // Here we clamp the integral value itself relative to output limits roughly
    double maxIntegral = 255.0 / Ki;
    if (integral > maxIntegral) integral = maxIntegral;
    if (integral < -maxIntegral) integral = -maxIntegral;

    // 4. Calculate Derivative
    double derivative = (error - lastError) / dt;

    // 5. Compute PID Output
    double outputVal = (Kp * error) + (Ki * integral) + (Kd * derivative);

    // 6. Clamp Output to PWM range (0-255)
    if (outputVal > 255.0) outputVal = 255.0;
    if (outputVal < 0.0) outputVal = 0.0;

    pidOutput = outputVal;

    // 7. Apply Output
    writePWM((int)pidOutput);

    // 8. Serial Plotter / Monitor Output
    // Format: Setpoint, Input, Output
    Serial.print("Setpoint:");
    Serial.print(setPoint);
    Serial.print(" Temp:");
    Serial.print(currentTemp);
    Serial.print(" PWM:");
    Serial.println(pidOutput);

    // Update state for next iteration
    lastError = error;
  }
}

// --- Helper Functions ---

// Setup PWM depending on ESP32 Arduino Core version
void setupPWM() {
  // ESP32 Arduino Core 3.0+ uses a different API
  #if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcAttach(PIN_HEATER, pwmFreq, pwmResolution);
  #else
    ledcSetup(pwmChannel, pwmFreq, pwmResolution);
    ledcAttachPin(PIN_HEATER, pwmChannel);
  #endif
}

// Write PWM duty cycle
void writePWM(int value) {
  #if defined(ESP_ARDUINO_VERSION_MAJOR) && ESP_ARDUINO_VERSION_MAJOR >= 3
    ledcWrite(PIN_HEATER, value);
  #else
    ledcWrite(pwmChannel, value);
  #endif
}

// Read Temperature from sensor or simulation
double readTemperature() {
  if (simulationMode) {
    // Simple thermal model simulation
    // Heat gain depends on heater power
    // Heat loss depends on temp difference with ambient (25C)
    double ambient = 25.0;
    double heaterPower = pidOutput / 255.0; // 0.0 to 1.0

    // Arbitrary constants for simulation physics
    double heatingRate = 2.0; // Max degrees per second heating
    double coolingRate = 0.5; // Cooling factor

    double dt = sampleTime / 1000.0;

    simulatedTemp += (heaterPower * heatingRate * dt);
    simulatedTemp -= ((simulatedTemp - ambient) * coolingRate * dt);

    return simulatedTemp;
  } else {
    // Hardware read implementation
    // Example for a simple NTC Thermistor connected to voltage divider
    // int adcValue = analogRead(PIN_SENSOR);
    // double voltage = adcValue * (3.3 / 4095.0);
    // ... calculate temp based on beta parameter ...

    // Returning 0.0 as placeholder if not in simulation mode
    return 0.0;
  }
}

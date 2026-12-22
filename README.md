#ACC2N_AGV_0.1a — AGV Sensor System#

Department: ICE / ICT
Controller: ESP32 DevKit V1
Programming Language: Arduino C++
Simulation Platform: Wokwi

1. Project Overview

This project implements and simulates the sensor subsystem of an Automated Guided Vehicle (AGV) using an ESP32 microcontroller.

The system integrates ultrasonic distance measurement, six wheel encoder inputs and two load-cell interfaces through HX711 amplifier modules.

2. System Components

- ESP32 DevKit V1
- 2 × HC-SR04 ultrasonic sensors
- 6 × rotary encoder inputs
- 2 × HX711 load-cell amplifier modules
- Wokwi simulation environment

3. System Functions

- Front and rear obstacle-distance measurement.
- Independent pulse counting across six wheel encoder channels.
- Wheel RPM calculation.
- Dual load-cell raw data acquisition.
- JSON-formatted sensor telemetry.
- 50 Hz encoder sampling.
- 5 Hz telemetry output.

4. Simulation and Testing

The complete sensor subsystem was integrated and tested in Wokwi. The Serial Monitor displays the sensor readings and JSON telemetry.

5. Important Implementation Notes

- The encoder simulation uses a provisional 20 pulses-per-revolution assumption.
- Load-cell outputs are raw readings and have not yet been calibrated into kilograms.
- Wokwi rotary encoders simulate pulse inputs; they are not physical wheel-mounted Hall sensors.
- Ultrasonic sensors were used as the approved alternative to the specified LIDAR sensors.

6. Project Files

- "src/AGV_Sensor_System.ino" — Main ESP32 Arduino source code.
- "screenshots/" — Circuit and simulation evidence.
- "video/" — Demonstration recording or video link.

7. Conclusion

The project demonstrates an integrated ESP32-based AGV sensor subsystem capable of acquiring multiple sensor inputs and transmitting structured telemetry for further AGV control-system development.

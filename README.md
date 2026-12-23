****ACC2N_AGV_0.1a — AGV Sensor System****

**Department**: ICE / ICT

**Controller**: ESP32 DevKit V1

**Programming Language:** Arduino C++

**Simulation Platform:** Wokwi
**Wokwi simulation: https:** *//wokwi.com/projects/484040766648514561*

---

**1. Project Overview**

This project focuses on the design and simulation of the sensor subsystem of an Automated Guided Vehicle (AGV).

The system uses an ESP32 microcontroller to acquire and process data from multiple sensor interfaces.

**The implementation integrates:**

- Two ultrasonic distance sensors.
- Six independent wheel encoder inputs.
- Two load-cell interfaces using HX711 modules.

**2. System Components**

- ESP32 DevKit V1
- 2 × HC-SR04 ultrasonic sensors
- 6 × rotary encoder inputs
- 2 × HX711 modules
- Load-cell elements

**3. Key Functions**

- Front and rear distance measurement.
- Independent wheel pulse counting.
- Wheel RPM calculation.
- Dual load-cell data acquisition.
- JSON-formatted sensor telemetry.
- 50 Hz encoder sampling.
- 5 Hz telemetry output.

**4. Implementation**

The system was programmed in Arduino C++ and simulated using Wokwi. Individual sensor interfaces were tested before integration into one controller program.

**5. Project Evidence**

Circuit design, simulation screenshots and demonstration recording are included in this repository.

**6. Limitations**

- Encoder pulses per revolution use a provisional value of 20.
- Load-cell readings are raw and have not yet been calibrated into kilograms.
- The project is a simulation of the sensor subsystem, not a complete physical AGV.

**7. Conclusion**

The project demonstrates the integration of multiple AGV sensor interfaces using an ESP32 and provides a foundation for future development of the vehicle's navigation and control systems.

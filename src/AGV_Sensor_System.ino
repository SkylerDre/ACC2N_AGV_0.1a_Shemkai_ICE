
#include "HX711.h"

// =================================================
// 1. PIN CONFIGURATION
// =================================================

// Front ultrasonic
#define TRIG_FRONT 16
#define ECHO_FRONT 17

// Rear ultrasonic
#define TRIG_REAR 26
#define ECHO_REAR 27

// HX711 modules
#define HX1_DT 32
#define HX1_SCK 14

#define HX2_DT 33
#define HX2_SCK 13

// Six encoder inputs
const int encoderPins[6] = {
  18, 19, 21, 22, 23, 25
  };

  const char* wheelNames[6] = {
    "FL", "ML", "RL", "FR", "MR", "RR"
    };

    // =================================================
    // 2. ENCODER CONFIGURATION
    // =================================================

    const int PULSES_PER_REV = 20; // Provisional
    const unsigned long SAMPLE_INTERVAL = 20;
    const int WINDOW_SIZE = 50;

    volatile unsigned long intervalPulses[6] = {0};

    unsigned long pulseHistory[6][WINDOW_SIZE] = {0};

    float wheelRPM[6] = {0};

    int historyIndex = 0;

    unsigned long previousSample = 0;

    // Encoder interrupt routines
    void IRAM_ATTR encoder0() {
      intervalPulses[0]++;
      }

      void IRAM_ATTR encoder1() {
        intervalPulses[1]++;
        }

        void IRAM_ATTR encoder2() {
          intervalPulses[2]++;
          }

          void IRAM_ATTR encoder3() {
            intervalPulses[3]++;
            }

            void IRAM_ATTR encoder4() {
              intervalPulses[4]++;
              }

              void IRAM_ATTR encoder5() {
                intervalPulses[5]++;
                }

                void (*encoderISR[6])() = {
                  encoder0, encoder1, encoder2,
                    encoder3, encoder4, encoder5
                    };

                    // =================================================
                    // 3. HX711 CONFIGURATION
                    // =================================================

                    HX711 scale1;
                    HX711 scale2;

                    long loadCellRaw1 = 0;
                    long loadCellRaw2 = 0;

                    bool loadCell1Available = false;
                    bool loadCell2Available = false;

                    // =================================================
                    // 4. ULTRASONIC CONFIGURATION
                    // =================================================

                    const unsigned long ULTRASONIC_INTERVAL = 100;
                    const unsigned long ECHO_TIMEOUT_MS = 35;

                    float frontDistance = -1;
                    float rearDistance = -1;

                    bool frontDistanceValid = false;
                    bool rearDistanceValid = false;

                    unsigned long nextFrontTrigger = 0;
                    unsigned long nextRearTrigger = 0;

                    unsigned long frontTriggerAt = 0;
                    unsigned long rearTriggerAt = 0;

                    // Front echo measurement state
                    volatile uint32_t frontRise = 0;
                    volatile uint32_t frontDuration = 0;
                    volatile bool frontEchoReady = false;
                    volatile bool frontEchoArmed = false;

                    // Rear echo measurement state
                    volatile uint32_t rearRise = 0;
                    volatile uint32_t rearDuration = 0;
                    volatile bool rearEchoReady = false;
                    volatile bool rearEchoArmed = false;

                    // =================================================
                    // 5. FRONT ULTRASONIC INTERRUPT
                    // =================================================

                    void IRAM_ATTR frontEchoISR() {

                      if (!frontEchoArmed) return;

                        if (digitalRead(ECHO_FRONT) == HIGH) {

                            frontRise = micros();

                              } else if (frontRise != 0) {

                                  frontDuration = micros() - frontRise;
                                      frontEchoReady = true;
                                          frontEchoArmed = false;
                                              frontRise = 0;
                                                }
                                                }

                                                // =================================================
                                                // 6. REAR ULTRASONIC INTERRUPT
                                                // =================================================

                                                void IRAM_ATTR rearEchoISR() {

                                                  if (!rearEchoArmed) return;

                                                    if (digitalRead(ECHO_REAR) == HIGH) {

                                                        rearRise = micros();

                                                          } else if (rearRise != 0) {

                                                              rearDuration = micros() - rearRise;
                                                                  rearEchoReady = true;
                                                                      rearEchoArmed = false;
                                                                          rearRise = 0;
                                                                            }
                                                                            }

                                                                            // =================================================
                                                                            // 7. ULTRASONIC TRIGGER FUNCTIONS
                                                                            // =================================================

                                                                            void triggerFront() {

                                                                              noInterrupts();

                                                                                frontDuration = 0;
                                                                                  frontRise = 0;
                                                                                    frontEchoReady = false;
                                                                                      frontEchoArmed = true;

                                                                                        interrupts();

                                                                                          frontTriggerAt = millis();

                                                                                            digitalWrite(TRIG_FRONT, LOW);
                                                                                              delayMicroseconds(2);

                                                                                                digitalWrite(TRIG_FRONT, HIGH);
                                                                                                  delayMicroseconds(10);

                                                                                                    digitalWrite(TRIG_FRONT, LOW);
                                                                                                    }

                                                                                                    void triggerRear() {

                                                                                                      noInterrupts();

                                                                                                        rearDuration = 0;
                                                                                                          rearRise = 0;
                                                                                                            rearEchoReady = false;
                                                                                                              rearEchoArmed = true;

                                                                                                                interrupts();

                                                                                                                  rearTriggerAt = millis();

                                                                                                                    digitalWrite(TRIG_REAR, LOW);
                                                                                                                      delayMicroseconds(2);

                                                                                                                        digitalWrite(TRIG_REAR, HIGH);
                                                                                                                          delayMicroseconds(10);

                                                                                                                            digitalWrite(TRIG_REAR, LOW);
                                                                                                                            }

                                                                                                                            // =================================================
                                                                                                                            // 8. ULTRASONIC MEASUREMENT PROCESSING
                                                                                                                            // =================================================

                                                                                                                            void updateUltrasonic() {

                                                                                                                              unsigned long now = millis();

                                                                                                                                // Trigger front sensor
                                                                                                                                  if (now >= nextFrontTrigger) {

                                                                                                                                      triggerFront();

                                                                                                                                          nextFrontTrigger = now + ULTRASONIC_INTERVAL;
                                                                                                                                            }

                                                                                                                                              // Trigger rear sensor, offset from front
                                                                                                                                                if (now >= nextRearTrigger) {

                                                                                                                                                    triggerRear();

                                                                                                                                                        nextRearTrigger = now + ULTRASONIC_INTERVAL;
                                                                                                                                                          }

                                                                                                                                                            // Copy front measurement safely
                                                                                                                                                              uint32_t frontTime = 0;
                                                                                                                                                                bool frontReady = false;

                                                                                                                                                                  noInterrupts();

                                                                                                                                                                    if (frontEchoReady) {

                                                                                                                                                                        frontTime = frontDuration;
                                                                                                                                                                            frontReady = true;

                                                                                                                                                                                frontEchoReady = false;
                                                                                                                                                                                  }

                                                                                                                                                                                    interrupts();

                                                                                                                                                                                      // Process front measurement
                                                                                                                                                                                        if (frontReady && frontTime > 0) {

                                                                                                                                                                                            frontDistance = frontTime * 0.0001715;
                                                                                                                                                                                                frontDistanceValid = true;

                                                                                                                                                                                                  } else if (
                                                                                                                                                                                                      frontEchoArmed &&
                                                                                                                                                                                                          now - frontTriggerAt >= ECHO_TIMEOUT_MS
                                                                                                                                                                                                            ) {

                                                                                                                                                                                                                noInterrupts();

                                                                                                                                                                                                                    frontEchoArmed = false;
                                                                                                                                                                                                                        frontRise = 0;

                                                                                                                                                                                                                            interrupts();

                                                                                                                                                                                                                                frontDistanceValid = false;
                                                                                                                                                                                                                                    frontDistance = -1;
                                                                                                                                                                                                                                      }

                                                                                                                                                                                                                                        // Copy rear measurement safely
                                                                                                                                                                                                                                          uint32_t rearTime = 0;
                                                                                                                                                                                                                                            bool rearReady = false;

                                                                                                                                                                                                                                              noInterrupts();

                                                                                                                                                                                                                                                if (rearEchoReady) {

                                                                                                                                                                                                                                                    rearTime = rearDuration;
                                                                                                                                                                                                                                                        rearReady = true;

                                                                                                                                                                                                                                                            rearEchoReady = false;
                                                                                                                                                                                                                                                              }

                                                                                                                                                                                                                                                                interrupts();

                                                                                                                                                                                                                                             

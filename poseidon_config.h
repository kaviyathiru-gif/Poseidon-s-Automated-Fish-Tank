#ifndef POSEIDON_CONFIG_H
#define POSEIDON_CONFIG_H

// ============================================================
// Poseidon's Automated Fish Tank — Hardware Pinout & Thresholds
// ============================================================

// Sensors
constexpr uint8_t PIN_TEMP_ONEWIRE = 2;   // DS18B20 waterproof probe
constexpr uint8_t PIN_TRIG         = 4;   // HC-SR04 water-level sensor
constexpr uint8_t PIN_ECHO         = 5;
constexpr uint8_t PIN_PH_ANALOG    = A0;  // Analog pH sensor module
constexpr uint8_t PIN_TURBIDITY    = A1;  // Analog turbidity sensor

// Actuators (Active-LOW 4-channel relay board; adjust if Active-HIGH)
constexpr uint8_t PIN_RELAY_HEATER = 6;
constexpr uint8_t PIN_RELAY_COOLER = 7;
constexpr uint8_t PIN_RELAY_PUMP   = 8;
constexpr uint8_t PIN_RELAY_FILTER = 9;

// Auto-Feeder & Lighting
constexpr uint8_t PIN_SERVO_FEEDER = 10;
constexpr uint8_t PIN_LED_PWM      = 11;
constexpr uint8_t PIN_BUZZER       = 12;

// Safe Operating Ranges
constexpr float TARGET_TEMP_C       = 25.0f;
constexpr float TEMP_LOW_HYST_C     = 1.0f;
constexpr float TEMP_HIGH_HYST_C    = 1.5f;
constexpr float PH_MIN_SAFE         = 6.5f;
constexpr float PH_MAX_SAFE         = 7.8f;
constexpr uint8_t TANK_HEIGHT_CM    = 40;
constexpr uint8_t MIN_LEVEL_PCT     = 78;
constexpr uint8_t REFILL_STOP_PCT   = 94;
constexpr float MAX_TURBIDITY_NTU   = 14.0f;

constexpr unsigned long FEED_INTERVAL_MS = 43200000UL; // 12 hours
constexpr unsigned long TELEMETRY_MS     = 2000UL;

#endif // POSEIDON_CONFIG_H

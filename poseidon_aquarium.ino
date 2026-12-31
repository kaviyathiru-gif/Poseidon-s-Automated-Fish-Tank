/*
 * Poseidon's Automated Fish Tank — Embedded Control Firmware
 * ----------------------------------------------------------
 * Closed-loop aquarium automation reading temperature, pH,
 * ultrasonic water level, and turbidity to control heater,
 * cooling fan, top-off pump, filter, LED lighting, and feeder.
 */

#include <Arduino.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Servo.h>
#include "poseidon_config.h"

OneWire oneWire(PIN_TEMP_ONEWIRE);
DallasTemperature tempSensor(&oneWire);
Servo feederServo;

bool heaterOn = false;
bool coolerOn = false;
bool pumpOn   = false;
bool filterOn = true;

unsigned long lastTelemetryAt = 0;
unsigned long lastFeedAt = 0;

void setRelay(uint8_t pin, bool on) {
  // Active-LOW relay logic
  digitalWrite(pin, on ? LOW : HIGH);
}

uint8_t readWaterLevelPct() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long dur = pulseIn(PIN_ECHO, HIGH, 24000UL);
  if (dur == 0) return 0;
  float distCm = dur * 0.0343f / 2.0f;
  float filledCm = constrain(TANK_HEIGHT_CM - distCm, 0.0f, static_cast<float>(TANK_HEIGHT_CM));
  return static_cast<uint8_t>((filledCm / TANK_HEIGHT_CM) * 100.0f);
}

float readPhValue() {
  int raw = analogRead(PIN_PH_ANALOG);
  float voltage = raw * (5.0f / 1023.0f);
  // Standard linear calibration (adjust offset with buffer solutions)
  return 7.0f + ((2.5f - voltage) / 0.18f);
}

float readTurbidityNtu() {
  int raw = analogRead(PIN_TURBIDITY);
  float voltage = raw * (5.0f / 1023.0f);
  if (voltage >= 4.2f) return 4.0f;
  return constrain((4.2f - voltage) * 18.0f, 4.0f, 100.0f);
}

void dispenseFood() {
  feederServo.write(110);
  delay(450);
  feederServo.write(10);
  delay(300);
}

void setup() {
  Serial.begin(9600);
  tempSensor.begin();

  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  pinMode(PIN_RELAY_HEATER, OUTPUT);
  pinMode(PIN_RELAY_COOLER, OUTPUT);
  pinMode(PIN_RELAY_PUMP, OUTPUT);
  pinMode(PIN_RELAY_FILTER, OUTPUT);
  pinMode(PIN_LED_PWM, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  setRelay(PIN_RELAY_HEATER, false);
  setRelay(PIN_RELAY_COOLER, false);
  setRelay(PIN_RELAY_PUMP, false);
  setRelay(PIN_RELAY_FILTER, true);
  analogWrite(PIN_LED_PWM, 220);

  feederServo.attach(PIN_SERVO_FEEDER);
  feederServo.write(10);
  lastFeedAt = millis();

  Serial.println("POSEIDON:READY");
}

void loop() {
  tempSensor.requestTemperatures();
  float tempC       = tempSensor.getTempCByIndex(0);
  uint8_t levelPct  = readWaterLevelPct();
  float ph          = readPhValue();
  float turbidity   = readTurbidityNtu();

  // Closed-loop temperature control with hysteresis
  if (tempC > -10.0f) {
    if (tempC < TARGET_TEMP_C - TEMP_LOW_HYST_C) {
      heaterOn = true;
      coolerOn = false;
    } else if (heaterOn && tempC >= TARGET_TEMP_C) {
      heaterOn = false;
    }

    if (tempC > TARGET_TEMP_C + TEMP_HIGH_HYST_C) {
      coolerOn = true;
      heaterOn = false;
    } else if (coolerOn && tempC <= TARGET_TEMP_C + 0.3f) {
      coolerOn = false;
    }
  }

  // Water level top-off control
  if (levelPct < MIN_LEVEL_PCT) {
    pumpOn = true;
  } else if (pumpOn && levelPct >= REFILL_STOP_PCT) {
    pumpOn = false;
  }

  // Keep filter running; buzzer alert on pH drift
  filterOn = true;
  bool phAlert = (ph < PH_MIN_SAFE || ph > PH_MAX_SAFE);
  digitalWrite(PIN_BUZZER, phAlert ? HIGH : LOW);

  setRelay(PIN_RELAY_HEATER, heaterOn);
  setRelay(PIN_RELAY_COOLER, coolerOn);
  setRelay(PIN_RELAY_PUMP, pumpOn);
  setRelay(PIN_RELAY_FILTER, filterOn);

  // Scheduled feeding
  if (millis() - lastFeedAt >= FEED_INTERVAL_MS) {
    lastFeedAt = millis();
    dispenseFood();
    Serial.println("EVENT:AUTO_FEED");
  }

  if (millis() - lastTelemetryAt >= TELEMETRY_MS) {
    lastTelemetryAt = millis();
    Serial.print("TEMP:"); Serial.print(tempC, 1);
    Serial.print("|PH:"); Serial.print(ph, 2);
    Serial.print("|LVL:"); Serial.print(levelPct);
    Serial.print("|NTU:"); Serial.print(turbidity, 1);
    Serial.print("|HTR:"); Serial.print(heaterOn ? 1 : 0);
    Serial.print("|CLR:"); Serial.print(coolerOn ? 1 : 0);
    Serial.print("|PMP:"); Serial.println(pumpOn ? 1 : 0);
  }
}

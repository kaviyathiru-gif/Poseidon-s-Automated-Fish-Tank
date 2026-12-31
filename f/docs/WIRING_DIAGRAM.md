# Wiring Diagram — Poseidon's Automated Fish Tank

| Module | Signal Type | Arduino Uno Pin | Notes |
| --- | --- | --- | --- |
| DS18B20 Temperature Probe | OneWire | `D2` | Add 4.7k pull-up resistor to 5V |
| HC-SR04 Ultrasonic | TRIG / ECHO | `D4` / `D5` | Mount above waterline facing down |
| Analog pH Probe | Analog | `A0` | Calibrate with pH 4.0 & 7.0 buffers |
| Turbidity Sensor | Analog | `A1` | Keep board dry; submerge tip only |
| Relay CH1 (Heater) | Digital | `D6` | Active-LOW relay |
| Relay CH2 (Cooling Fan) | Digital | `D7` | Active-LOW relay |
| Relay CH3 (Top-Off Pump) | Digital | `D8` | Active-LOW relay |
| Relay CH4 (Filter / Aerator) | Digital | `D9` | Active-LOW relay |
| SG90 Feeder Servo | PWM | `D10` | Rotates drum over water |
| LED Strip (MOSFET) | PWM | `D11` | Supports Day / Twilight / Night |
| Active Buzzer | Digital | `D12` | Alerts on pH drift |

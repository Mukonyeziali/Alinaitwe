# Circuit Diagram Documentation

## Overview

This document provides a complete guide to the smart dustbin circuit, mapping all components to their Arduino pins and explaining the electrical connections.

## Component List

### Power Supply
- **18650 Lithium Battery** (3.7V nominal, 2400-3000mAh)
- **Battery Holder** (2x 18650 configuration - 7.4V nominal)
- **TP4056 Charging Module** (for battery charging via micro-USB)
- **5V Voltage Regulator (AMS1117-5.0)** (converts 7.4V to 5V for Arduino)
- **3.3V Voltage Regulator (AMS1117-3.3)** (for Bluetooth module)

### Main Controller
- **Arduino Uno/Mega** (microcontroller)
- **USB Serial Connection** (for programming and debugging)

### Sensors
- **3x HC-SR04 Ultrasonic Sensors**
  - Front sensor (obstacle detection ahead)
  - Left sensor (left side obstacle detection)
  - Right sensor (right side obstacle detection)

### Communication
- **HC-05 Bluetooth Module** (wireless control and data logging)

### Motor Control
- **L298N Motor Driver Module** (2-channel PWM motor controller)
- **2x DC Motors** (3-6V, ~300RPM, for movement)
- **1x Servo Motor** (optional, for lid/collection mechanism)

### Power Distribution
- **Breadboard** (for prototyping connections)
- **Resistors** (various, for voltage division and current limiting)
- **Capacitors** (for power supply stabilization)
- **Diodes** (protection circuits)

---

## Pin Configuration

### Arduino Pin Assignments

```
ULTRASONIC SENSORS (HC-SR04)
═══════════════════════════════════════════
Front Sensor:
  ├─ VCC     → 5V
  ├─ GND     → GND
  ├─ TRIG    → Pin 2
  └─ ECHO    → Pin 3

Left Sensor:
  ├─ VCC     → 5V
  ├─ GND     → GND
  ├─ TRIG    → Pin 4
  └─ ECHO    → Pin 5

Right Sensor:
  ├─ VCC     → 5V
  ├─ GND     → GND
  ├─ TRIG    → Pin 6
  └─ ECHO    → Pin 7

MOTOR CONTROL (L298N Driver)
═══════════════════════════════════════════
Motor A (Left Motor):
  ├─ IN1     → Pin 11 (Direction Control)
  ├─ IN2     → Pin 9  (PWM Speed Control, 0-255)
  ├─ OUT1    → Motor -
  └─ OUT2    → Motor +

Motor B (Right Motor):
  ├─ IN3     → Pin 10 (PWM Speed Control, 0-255)
  ├─ IN4     → Pin 12 (Direction Control)
  ├─ OUT3    → Motor -
  └─ OUT4    → Motor +

BLUETOOTH MODULE (HC-05)
═══════════════════════════════════════════
  ├─ VCC     → 3.3V (via regulator)
  ├─ GND     → GND
  ├─ TX      → Pin 0 (RX on Arduino)
  ├─ RX      → Pin 1 (TX on Arduino with voltage divider)
  ├─ KEY     → GND (or floating for AT mode)
  └─ STATE   → Digital read (optional)

POWER DISTRIBUTION
═══════════════════════════════════════════
Arduino:
  ├─ VCC     → 5V (from AMS1117 regulator)
  ├─ GND     → GND (common ground)
  └─ IOREF   → 5V

L298N Driver:
  ├─ +5V     → 5V (from regulator)
  ├─ GND     → GND
  ├─ +12V    → Battery+ (for motor power)
  └─ GND     → Battery- (common ground)

Ultrasonic Sensors:
  ├─ VCC     → 5V
  └─ GND     → GND

HC-05 Bluetooth:
  ├─ VCC     → 3.3V (via AMS1117-3.3 regulator)
  └─ GND     → GND
```

---

## Breadboard Layout

### Power Section (Left Side)
```
┌─────────────────────────────────────┐
│ Battery (7.4V)                      │
│ 18650 x2 in series                  │
│                                     │
│ ├─ TP4056 Charging Module           │
│ │  (micro-USB input)                │
│ │                                   │
│ ├─ AMS1117-5.0 (5V regulator)       │
│ │  ├─ IN  → Battery+                │
│ │  ├─ GND → Battery-                │
│ │  └─ OUT → 5V rail                 │
│ │                                   │
│ └─ AMS1117-3.3 (3.3V regulator)     │
│    ├─ IN  → 5V rail                 │
│    ├─ GND → GND rail                │
│    └─ OUT → 3.3V rail               │
└─────────────────────────────────────┘
```

### Arduino & Sensors Section (Center)
```
┌─────────────────────────────────────┐
│ Arduino Uno                         │
│ ┌──────────────────────────────┐   │
│ │ Digital Pins:                │   │
│ │  Pin 2  ─→ Front Sensor TRIG │   │
│ │  Pin 3  ─→ Front Sensor ECHO │   │
│ │  Pin 4  ─→ Left Sensor TRIG  │   │
│ │  Pin 5  ─→ Left Sensor ECHO  │   │
│ │  Pin 6  ─→ Right Sensor TRIG │   │
│ │  Pin 7  ─→ Right Sensor ECHO │   │
│ │  Pin 9  ─→ L298N IN2 (PWM)   │   │
│ │  Pin 10 ─→ L298N IN3 (PWM)   │   │
│ │  Pin 11 ─→ L298N IN1         │   │
│ │  Pin 12 ─→ L298N IN4         │   │
│ │                              │   │
│ │ Serial Pins (HW UART):       │   │
│ │  Pin 0 (RX) ─→ HC-05 TX      │   │
│ │  Pin 1 (TX) ─→ HC-05 RX      │   │
│ │                              │   │
│ │ Power:                       │   │
│ │  5V   ─→ 5V rail             │   │
│ │  GND  ─→ GND rail            │   │
│ └──────────────────────────────┘   │
└─────────────────────────────────────┘
```

### Motor & Bluetooth Section (Right Side)
```
┌─────────────────────────────────────┐
│ L298N Motor Driver                  │
│ ┌──────────────────────────────┐   │
│ │ Motor A (Left):              │   │
│ │  IN1 ← Arduino Pin 11        │   │
│ │  IN2 ← Arduino Pin 9  (PWM)  │   │
│ │  OUT1, OUT2 → Motor conn.    │   │
│ │                              │   │
│ │ Motor B (Right):             │   │
│ │  IN3 ← Arduino Pin 10 (PWM)  │   │
│ │  IN4 ← Arduino Pin 12        │   │
│ │  OUT3, OUT4 → Motor conn.    │   │
│ │                              │   │
│ │ Power:                       │   │
│ │  +5V  ← from regulator       │   │
│ │  +12V ← Battery (motor power)│   │
│ │  GND  ← common ground        │   │
│ └──────────────────────────────┘   │
│                                     │
│ HC-05 Bluetooth Module              │
│ ┌──────────────────────────────┐   │
│ │  VCC ← 3.3V (from reg.)      │   │
│ │  GND ← GND                   │   │
│ │  RX  ← Arduino Pin 1 (TX)    │   │
│ │  TX  ← Arduino Pin 0 (RX)    │   │
│ │  KEY ← GND (optional)        │   │
│ │  STATE ← Not connected       │   │
│ └──────────────────────────────┘   │
└─────────────────────────────────────┘
```

---

## Electrical Specifications

### Power Budget
```
Component               Current Draw
─────────────────────────────────────
Arduino Uno            ~50mA (idle)
Ultrasonic Sensors     ~15mA each (×3 = 45mA)
L298N Controller       ~20mA (idle)
DC Motors (2x)         ~300mA each (running)
HC-05 Bluetooth        ~20mA
─────────────────────────────────────
Peak Current           ~1000mA+ (motors at full speed)
Idle Current           ~200mA
Battery Duration       ~2-4 hours (at 2400mAh capacity)
```

### Voltage Requirements
```
Component              Voltage    Notes
─────────────────────────────────────
Arduino Uno           5V         Via AMS1117 regulator
HC-SR04 Sensors       5V         Powered from 5V rail
L298N Driver          5V logic   12V motor power
DC Motors             3-12V      Nominally 6-9V
HC-05 Bluetooth       3.3V       CRITICAL: Must use regulator
Battery              7.4V        (2× 18650 in series)
```

### Cable Recommendations
```
Power Cables           AWG 18-20  (1mm² section)
Signal Cables          AWG 22-24  (0.5mm² section)
Sensor Connections     Twisted    (for noise immunity)
Motor Connections      Shielded   (if noise issues occur)
```

---

## Connection Steps (Assembly Order)

### Step 1: Power Distribution
1. Connect battery holder to TP4056 charging module
2. Connect TP4056 output to AMS1117-5.0 input
3. Connect AMS1117-5.0 output to 5V rail on breadboard
4. Connect AMS1117-3.3 (input from 5V, output to 3.3V rail)
5. Establish common ground between all components

### Step 2: Arduino Connection
1. Connect Arduino 5V pin to 5V breadboard rail
2. Connect Arduino GND pin to GND breadboard rail
3. Verify no shorts before powering on

### Step 3: Sensor Connections
1. Connect HC-SR04 front sensor to pins 2 & 3
2. Connect HC-SR04 left sensor to pins 4 & 5
3. Connect HC-SR04 right sensor to pins 6 & 7
4. Verify each sensor gets 5V and GND

### Step 4: Motor Driver Setup
1. Connect L298N IN1 to Arduino pin 11
2. Connect L298N IN2 to Arduino pin 9 (PWM capable)
3. Connect L298N IN3 to Arduino pin 10 (PWM capable)
4. Connect L298N IN4 to Arduino pin 12
5. Connect motors to OUT1/OUT2 and OUT3/OUT4

### Step 5: Bluetooth Module
1. Connect HC-05 VCC to 3.3V rail (with regulator)
2. Connect HC-05 GND to common ground
3. Connect HC-05 RX to Arduino pin 1 (TX)
4. Connect HC-05 TX to Arduino pin 0 (RX)
5. Use voltage divider if needed for RX line (optional)

### Step 6: Testing
1. Power on system via battery
2. Check all voltage rails with multimeter
3. Verify sensor responses via serial monitor
4. Test motor responses with commands

---

## Troubleshooting

### Power Issues
| Issue | Cause | Solution |
|-------|-------|----------|
| Arduino not powering on | Battery dead/not connected | Check battery voltage (should be ~7.4V) |
| Brownout reset | Insufficient current | Use thicker power cables, add capacitors |
| Regulator hot | Excessive current draw | Check for shorts, reduce motor speed |

### Sensor Issues
| Issue | Cause | Solution |
|-------|-------|----------|
| No distance readings | Sensor not powered | Check 5V connection to sensor |
| Wrong distances | Speed of sound temp compensation | Calibrate in config.h |
| Inconsistent readings | EMI from motors | Add ferrite core on motor cables |

### Motor Issues
| Issue | Cause | Solution |
|-------|-------|----------|
| Motor won't start | PWM pin not set | Check Arduino pin 9/10 PWM output |
| Motors spin backwards | Direction pins reversed | Swap IN1/IN2 or IN3/IN4 connections |
| Uneven speed | Motor imbalance | Adjust PWM values in code |

### Bluetooth Issues
| Issue | Cause | Solution |
|-------|-------|----------|
| HC-05 not responding | Wrong voltage (5V instead of 3.3V) | Verify regulator output |
| AT commands not working | Not in AT mode | Connect KEY pin to 3.3V during power-on |
| Serial corruption | Baud rate mismatch | Verify 9600 baud in config |

---

## Schematic Notes

### Voltage Divider for HC-05 RX (Optional but Recommended)
```
Arduino TX (5V) ───[1kΩ]───┬─── HC-05 RX (3.3V max)
                           │
                         [2kΩ]
                           │
                          GND
```

This divides 5V down to ~3.3V to protect the HC-05 RX pin.

### Motor Protection Diodes (Recommended)
```
Each motor should have a flyback diode:

Motor + ────┬─── OUT (L298N)
             │
            ⎺∣⎺  1N4007 diode (cathode to Motor+)
             │
Motor - ────┴─── GND
```

This protects the L298N from back-EMF spikes when motors decelerate.

### Capacitor Values for Power Stability
```
AMS1117 Output (5V rail):
  ├─ 10µF electrolytic (bulk)
  └─ 0.1µF ceramic (bypass)

L298N Power Input:
  ├─ 100µF electrolytic (bulk)
  └─ 0.1µF ceramic (bypass)

Arduino Power:
  └─ 0.1µF ceramic (bypass near VCC/GND)
```

---

## Safety Warnings

⚠️ **High Current Risk**: Motors can draw >500mA each. Always:
- Use appropriate gauge cables
- Install proper fuses on battery (3-5A recommended)
- Don't touch motor connections while powered
- Keep battery away from metal objects

⚠️ **Lithium Battery Safety**: 18650 batteries are hazardous if mishandled:
- Use proper battery holders with protection
- Never short circuit positive and negative terminals
- Don't expose to heat or moisture
- Dispose of properly if damaged

⚠️ **Voltage Regulator Heat**: AMS1117 can get hot under load:
- Use heatsinks if drawing >500mA
- Ensure good airflow
- Keep away from flammable materials

---

## Future Upgrades

### Camera Integration
```
- USB Webcam or Pi Camera Module
- Pin: USB port or SPI/I2C interface
- For obstacle mapping and visual guidance
```

### LIDAR Integration
```
- LIDAR module (e.g., RPLidar A1)
- Pin: UART serial connection
- For more accurate distance mapping
```

### Wheel Encoders
```
- Optical or Hall effect encoders on wheels
- Pins: Digital input pins (interrupt capable)
- For odometry and distance tracking
```

### Additional Power Monitoring
```
- INA219 Power Monitor IC
- Pin: I2C (SDA/SCL)
- For battery voltage and current monitoring
```

---

## Version History

| Version | Date | Changes |
|---------|------|---------|
| 1.0 | 2024-11-24 | Initial circuit diagram documentation |


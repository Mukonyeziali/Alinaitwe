# Hardware Setup Guide

## Components Required

### Electronic Components

| Component | Quantity | Specifications | Notes |
|-----------|----------|-----------------|-------|
| Microcontroller | 1 | Arduino Uno/Mega or ESP32 | Requires ≥6 GPIO + PWM pins |
| Ultrasonic Sensor (HC-SR04) | 3 | 5V, DC 5mA | For front, left, right |
| DC Motor | 2 | 3-12V, 0.5-1A | For left and right wheels |
| Motor Driver | 1 | L298N or similar | Supports PWM control |
| Capacitor | 2 | 0.1µF ceramic | For sensor power supply |
| Capacitor | 1 | 100µF electrolytic | For motor power stabilization |
| Resistor | 2 | 1kΩ | Optional: Voltage divider if needed |
| USB Cable | 1 | For MCU programming | |
| Battery Pack | 1 | 6-12V | Suitable for motors |
| Breadboard/PCB | 1 | For prototyping | |
| Jumper Wires | ~40 | 22AWG | Male-to-male and female-to-male |
| Power Supply | 1 | 9V @ 2A | For motor driver and MCU |

### Mechanical Components

- Chassis (robot car chassis or custom)
- Wheels (2 or 4) with appropriate tires
- Wheel encoders (optional, for odometry)
- Mounting brackets for sensors
- Motors mount with gearbox (optional)

## Circuit Schematic

### Power Distribution

```
┌─ Battery Pack (9V)
│
├─► Voltage Regulator (7805) ─► Arduino (5V)
│
└─► Motor Driver (L298N) ─► Motors
```

### Connections Diagram

```
ARDUINO UNO              ULTRASONIC SENSOR (HC-SR04)
┌─────────────────┐      ┌──────────────┐
│  D2  (GPIO)  ├─┼─────►│Trigger (Front)│
│  D3  (GPIO)  ├─┼─────◄│Echo   (Front)│
│  D4  (GPIO)  ├─┼─────►│Trigger (Left) │
│  D5  (GPIO)  ├─┼─────◄│Echo   (Left)  │
│  D6  (GPIO)  ├─┼─────►│Trigger (Right)│
│  D7  (GPIO)  ├─┼─────◄│Echo   (Right) │
│  D9  (PWM)   ├─┼─────►│Motor Left PWM  │
│  D10 (PWM)   ├─┼─────►│Motor Right PWM │
│  D11 (GPIO)  ├─┼─────►│Motor Direction │
│  D12 (GPIO)  ├─┼─────►│Motor Direction │
│  GND         ├─┼─────────────────┬────► GND
│  5V          ├─┼─────────────────┬────► VCC
└─────────────┘      └──────────────┘

MOTOR DRIVER (L298N)
┌──────────────────┐
│ IN1 ◄─── D11     │
│ IN2 ◄─── D12     │
│ ENA ◄─── D9      │
│ ENB ◄─── D10     │
│ OUT1 ──► Motor L │
│ OUT2 ──► Motor L │
│ OUT3 ──► Motor R │
│ OUT4 ──► Motor R │
│ GND ◄─── Arduino │
│ +12V ◄─ Battery  │
└──────────────────┘
```

## Detailed Pin Configuration

### Arduino Pin Assignments

#### Digital Pins (GPIO)
| Pin | Function | Component |
|-----|----------|-----------|
| 2 | Ultrasonic Trigger | Front Sensor |
| 3 | Ultrasonic Echo | Front Sensor |
| 4 | Ultrasonic Trigger | Left Sensor |
| 5 | Ultrasonic Echo | Left Sensor |
| 6 | Ultrasonic Trigger | Right Sensor |
| 7 | Ultrasonic Echo | Right Sensor |
| 11 | Motor Direction | Left Motor |
| 12 | Motor Direction | Right Motor |

#### PWM Pins (Analog Output)
| Pin | Function | Component | Frequency |
|-----|----------|-----------|-----------|
| 9 | Motor Speed Control | Left Motor | ~980 Hz |
| 10 | Motor Speed Control | Right Motor | ~490 Hz |

#### Power & Ground
| Pin | Function |
|-----|----------|
| 5V | Logic Power |
| GND | Ground Reference |

## Step-by-Step Wiring Guide

### 1. Power Distribution Setup

```
Battery (+) ─────[Voltage Regulator 7805]───► Arduino 5V
          └─────────────────────────────────► L298N +12V
Battery (-) ───────────────────────────────► GND (All)
```

**Precaution**: Add 100µF capacitor across battery terminals for noise filtering

### 2. Ultrasonic Sensor Connections

For each HC-SR04 sensor (3 total):

```
Sensor VCC ────► +5V (Arduino)
Sensor GND ────► GND (Arduino)
Sensor TRIG ───► Digital Pin (2, 4, or 6)
Sensor ECHO ───► Digital Pin (3, 5, or 7)

Add 0.1µF capacitor between VCC and GND on each sensor
```

**Mounting**:
- Front: 0° (straight ahead)
- Left: -90° (90° left)
- Right: +90° (90° right)

Height: 5-10cm above ground for optimal detection

### 3. Motor Driver (L298N) Connections

```
Arduino D11 ──► L298N IN1 (Left Motor Direction)
Arduino D12 ──► L298N IN2 (Right Motor Direction)
Arduino D9 ───► L298N ENA (Left Motor Speed/PWM)
Arduino D10 ──► L298N ENB (Right Motor Speed/PWM)
Arduino GND ──► L298N GND
Battery +12V ─► L298N +12V
Battery GND ──► L298N GND

Motor Left (1) ──► L298N OUT1
Motor Left (2) ──► L298N OUT2
Motor Right (1) ─► L298N OUT3
Motor Right (2) ─► L298N OUT4
```

### 4. Motor Connections

```
Left Motor:
   Terminal 1 ──► L298N OUT1
   Terminal 2 ──► L298N OUT2

Right Motor:
   Terminal 1 ──► L298N OUT3
   Terminal 2 ──► L298N OUT4

Wheels attached to motor shafts via gearbox (if used)
```

## Signal Logic

### Motor Direction Control

```
IN1 | IN2 | Action
----|-----|--------
 1  |  0  | Forward
 0  |  1  | Backward
 0  |  0  | Stop (Free)
 1  |  1  | Brake (Dynamic)
```

### PWM Speed Control

```
PWM Value | Duty Cycle | Motor Speed
----------|------------|-------------
    0     |     0%     |    Stop
   127    |    50%     |   Half Speed
   200    |    78%     |   Full+ Speed
   255    |   100%     |   Maximum
```

## Breadboard Layout (Prototype)

```
POWER DISTRIBUTION RAIL
[+5V] ═════════════════════════════ [GND]
  ║                                  ║
  ║                                  ║
[Arduino] ───────────────────────── [GND]
  │
  ├─ D2  ──┐
  ├─ D3  ──┤─► Ultrasonic Front
  ├─ D4  ──┐
  ├─ D5  ──┤─► Ultrasonic Left
  ├─ D6  ──┐
  ├─ D7  ──┤─► Ultrasonic Right
  ├─ D9  ──┤
  ├─ D10 ──┤─► Motor Driver (PWM)
  ├─ D11 ──┤
  ├─ D12 ──┤─► Motor Driver (Dir)
  └─ GND ─┘
```

## Soldering Guidelines (PCB Version)

1. **Component Placement**: Follow schematic layout
2. **Trace Width**: Minimum 0.25mm for logic, 0.5mm for power
3. **Via Size**: 0.3mm hole diameter
4. **Clearance**: 0.254mm minimum trace-to-trace
5. **Power Planes**: Use ground plane for noise reduction
6. **Decoupling**: 0.1µF capacitor near each IC power pin

## Assembly Instructions

### Phase 1: Breadboard Prototype
1. Insert Arduino on breadboard
2. Connect power distribution
3. Add motor driver IC
4. Connect one sensor first
5. Upload code and test
6. Add remaining sensors
7. Connect motors
8. Test complete system

### Phase 2: PCB Assembly (if fabricating)
1. Solder passive components (resistors, capacitors)
2. Solder IC headers/sockets
3. Solder connector headers
4. Install Arduino (if using shield)
5. Inspect for bridges and shorts
6. Test each section before integration

### Phase 3: Mechanical Assembly
1. Mount motors on chassis
2. Attach wheels
3. Position microcontroller
4. Mount sensor brackets
5. Route wiring neatly
6. Add cable management
7. Final mechanical check

## Testing Checklist

### Electrical Tests
- [ ] Power supply voltage correct (5V, 12V as needed)
- [ ] No shorts between power and ground
- [ ] Arduino powers up and responds to serial
- [ ] Motor driver receives signal
- [ ] Motors run with proper polarity
- [ ] Sensors respond to obstacles

### Functional Tests
- [ ] Sensors read distances correctly
- [ ] Motor speed varies with PWM
- [ ] Turning moves occur as expected
- [ ] Emergency stop works
- [ ] State machine transitions properly

### Integration Tests
- [ ] System starts and initializes
- [ ] Obstacle detection triggers avoidance
- [ ] Avoidance maneuver executes
- [ ] System recovers from obstacles
- [ ] No unintended resets

## Troubleshooting Connection Issues

### Sensors Not Detected
- Check power supply (5V on VCC)
- Verify pin assignments in config.h
- Test with simple sensor reading sketch
- Check for loose connections

### Motors Not Responding
- Verify PWM pins are active
- Check motor driver input signals
- Test motor directly with battery
- Check for blown driver IC

### Inconsistent Behavior
- Add decoupling capacitors near ICs
- Check for loose connections
- Verify power supply stability
- Separate sensor and motor power if possible

## Power Consumption

| Component | Current | Notes |
|-----------|---------|-------|
| Arduino Uno | ~50mA | Microcontroller |
| Ultrasonic Sensor | ~5mA | Per sensor |
| Motor (idle) | ~50mA | Per motor |
| Motor (running) | ~500mA | Per motor at max speed |
| **Total (idle)** | ~75mA | Minimal operation |
| **Total (moving)** | ~1.1A | Both motors at 50% speed |

**Battery Recommendation**: 2000mAh+ battery for 1+ hour runtime

## Safety Considerations

⚠️ **Electrical Safety**:
1. Disconnect battery before wiring changes
2. Use fuses (1A) on power distribution
3. Check polarity before power-up
4. Keep liquids away from electronics
5. Ensure proper ventilation for components

⚠️ **Mechanical Safety**:
1. Use guards around motors
2. Keep fingers clear of moving parts
3. Secure all mechanical assemblies
4. Test in controlled environment first

---

**Document Version**: 1.0
**Last Updated**: November 24, 2025

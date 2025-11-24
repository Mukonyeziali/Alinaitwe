# Obstacle Avoidance Algorithm Documentation

## Overview

The obstacle avoidance system uses a priority-based decision-making algorithm combined with a finite state machine for robust autonomous navigation. This document details the technical implementation.

## Algorithm Architecture

### Three-Layer Architecture

```
┌─────────────────────────────────────┐
│     Sensor Input Layer              │
│  (Ultrasonic Distance Readings)     │
└────────────┬────────────────────────┘
             │
┌────────────▼────────────────────────┐
│  Processing & Classification Layer   │
│  (Obstacle Detection & Typing)      │
└────────────┬────────────────────────┘
             │
┌────────────▼────────────────────────┐
│   Decision & Action Layer            │
│  (Movement Command Generation)       │
└─────────────────────────────────────┘
```

## Layer 1: Sensor Input

### Reading Acquisition
```
1. Send trigger pulse (10µs)
2. Measure echo pulse duration
3. Calculate distance = duration × speed_of_sound / 2
4. Filter with 3-sample average to reduce noise
```

### Validation
- **Range Check**: 2cm ≤ distance ≤ 400cm
- **Timeout Check**: Echo must return within 30ms
- **Error Handling**: Treat invalid readings as obstacles

### Update Rate
- **Frequency**: 20Hz (50ms intervals)
- **Latency**: ~60ms per complete sensor cycle
- **Total System Response**: ~100ms from obstacle entry to avoidance action

## Layer 2: Classification

### Obstacle Classification Logic

```
if distance < CRITICAL_THRESHOLD (15cm):
    → OBSTACLE_CRITICAL
    → Action: STOP immediately

else if distance < WARNING_THRESHOLD (30cm):
    → OBSTACLE_FRONT
    → Action: Initiate avoidance maneuver

else if distance > WARNING_THRESHOLD:
    → OBSTACLE_NONE
    → Action: Continue forward movement
```

### Multi-Sensor Classification

When multiple sensors are active:
```
Front < Critical: STOP (highest priority)
Front < Warning + Side Clear: TURN toward clear direction
Front < Warning + All sides blocked: REVERSE
Front > Warning: CONTINUE
```

## Layer 3: Decision Making

### Avoidance Decision Tree

```
┌─ Obstacle Detected? ──No──→ Continue Forward
│
└─ Yes
   │
   ├─ Critical Distance? ──Yes──→ STOP immediately
   │
   └─ No (Warning Distance)
      │
      ├─ Left Distance Available? ──Yes──→ Check if > SAFE_TURN
      │  │                                  ├─ Yes → TURN LEFT
      │  │                                  └─ No → Check right
      │  │
      │  └─ No
      │
      └─ Right Distance Available? ──Yes──→ Check if > SAFE_TURN
                                           ├─ Yes → TURN RIGHT
                                           └─ No → REVERSE
```

### Mathematical Decision Model

For each direction, calculate a safety score:

```
safety_score(direction) = distance(direction) - SAFE_TURN_DISTANCE
```

Then:
```
best_direction = argmax(safety_score)
if best_direction_score < 0:
    reverse()
else:
    turn(best_direction)
```

## State Machine Integration

### State Flow During Obstacle Avoidance

```
MOVING
  ↓ [Obstacle Detected]
AVOIDING
  ├─ Execute turn toward clear space
  ├─ Update sensors continuously
  ├─ Re-evaluate path safety
  │
  ├─ [Timeout after 5s] → MOVING (assume clear)
  └─ [Path Clear] → MOVING
```

### Avoidance Timeout Protection

If avoidance takes longer than 5 seconds, system assumes obstacle has passed and resumes movement. This prevents infinite loops.

## Performance Characteristics

### Detection Latency
- Sensor reading: ~60ms
- Processing: ~5ms
- Motor command: ~10ms
- **Total**: ~75ms from obstacle entry to motor change

### Minimum Obstacle Size
- **Detectable**: Objects reflecting ultrasonic waves
- **Non-detectable**: Soft obstacles (carpet), angled surfaces
- **False Positive Rate**: ~5% (varies with environment)

### Response Distance
At movement speed of ~0.2 m/s and 100ms total latency:
- **Minimum reaction distance**: ~20cm
- **Effective detection buffer**: 30cm warning threshold provides ~150ms advance warning

### Processing Power
- **CPU Load**: <5% on Arduino at 20Hz update
- **Memory Usage**: ~500 bytes for system state
- **Power Consumption**: <50mA (sensor + processing)

## Sensor Fusion Strategy

### Three-Sensor Configuration

```
        Front Sensor
             ▲
             │ 0°
             │
    Left◄────●────►Right
    -90°     │    +90°

Priority: FRONT > LEFT & RIGHT
```

### Decision Priority
1. **Front Sensor (Highest)**: Primary collision prevention
2. **Left & Right Sensors**: Avoidance direction selection
3. **Sensor Fusion**: Weighted averaging for reliability

### Handling Sensor Failures
```
if sensor_fails:
    error_count++
    treat as obstacle (safe assumption)

if error_count > 5:
    enter ERROR state
    motor stop
```

## Distance Threshold Configuration

### Recommended Settings by Scenario

#### Conservative (Safe, Slow Navigation)
```
CRITICAL_DISTANCE = 10cm
WARNING_DISTANCE = 40cm
SAFE_TURN = 35cm
Movement Speed = 150 (PWM)
```

#### Balanced (Default)
```
CRITICAL_DISTANCE = 15cm
WARNING_DISTANCE = 30cm
SAFE_TURN = 25cm
Movement Speed = 180 (PWM)
```

#### Aggressive (Fast, Open Spaces)
```
CRITICAL_DISTANCE = 20cm
WARNING_DISTANCE = 25cm
SAFE_TURN = 20cm
Movement Speed = 220 (PWM)
```

## Algorithm Pseudocode

```
function main_control_loop():
    while system_running:
        // Update sensors
        front_dist = read_front_sensor()
        left_dist = read_left_sensor()
        right_dist = read_right_sensor()

        // Classify obstacles
        if front_dist < CRITICAL:
            state = STOPPED
            motor_stop()

        else if front_dist < WARNING:
            state = AVOIDING

            // Choose best direction
            if left_dist > right_dist and left_dist > SAFE_TURN:
                turn_left(45°)
            else if right_dist > SAFE_TURN:
                turn_right(45°)
            else if left_dist > SAFE_TURN:
                turn_left(45°)
            else:
                reverse()

        else:
            state = MOVING
            motor_forward()

        sleep(UPDATE_INTERVAL)
```

## Calibration Process

### Step 1: Distance Calibration
```
1. Place object at known distances (10cm, 20cm, 30cm, etc.)
2. Read sensor values
3. Plot actual vs. measured
4. Adjust ULTRASONIC_SPEED_CM_US constant if needed
```

### Step 2: Threshold Tuning
```
1. Set WARNING_DISTANCE to measured distance where turning starts
2. Set CRITICAL_DISTANCE to safe stop distance (based on speed)
3. Set SAFE_TURN to minimum safe turning distance
```

### Step 3: Motor Speed Calibration
```
1. Measure distance traveled in 1000ms at speed=200
2. Calculate SPEED_TO_DISTANCE_RATIO = distance / 10
3. Measure degrees turned in known time
4. Calculate TURN_TIME_PER_DEGREE_MS
```

## Failure Modes & Recovery

### Sensor Failure
```
Symptom: Constant obstacle detection
Recovery: Error counter → ERROR state → Reset
```

### Motor Failure
```
Symptom: No movement despite commands
Recovery: Manual reset via emergency stop
```

### Deadlock (Surrounded by Obstacles)
```
Symptom: Continuous avoidance without progress
Recovery: Timeout mechanism → Resume forward after 5s
```

## Extensions & Improvements

### Potential Enhancements
1. **Weighted Distance Averaging**: Weight recent readings higher
2. **Predictive Avoidance**: Anticipate obstacle based on movement vector
3. **Multi-path Evaluation**: Compare multiple escape routes
4. **Learning**: Remember successful paths
5. **LIDAR Integration**: Better environmental mapping

### Integration Points
- Motor speed adjustment based on obstacle proximity
- Waste collection trigger when destination reached
- Path memory for repeated navigation
- Cloud connectivity for telemetry

## References

- HC-SR04 Ultrasonic Sensor Datasheet
- Motion Planning in Robotics (Lavalle, 2006)
- Real-time Obstacle Avoidance Algorithms (Borenstein & Koren, 1991)

---

**Document Version**: 1.0
**Last Updated**: November 24, 2025

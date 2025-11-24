# Smart Dustbin with Obstacle Avoidance System

## Overview

Alinaitwe is an autonomous smart dustbin project that implements a sophisticated obstacle avoidance system. The dustbin can navigate autonomously while detecting and avoiding obstacles in its path using ultrasonic sensors and a state machine-based control architecture.

## Key Features

- **Real-time Obstacle Detection**: Multiple ultrasonic sensors (front, left, right) for comprehensive obstacle detection
- **Intelligent Avoidance Algorithm**: Priority-based decision making for safe navigation
- **State Machine Control**: Robust finite state machine for managing system states
- **Motor Control**: DC motor control with PWM speed adjustment
- **Safety Features**:
  - Critical distance threshold for immediate stops
  - Warning distance triggers for obstacle avoidance
  - Emergency stop functionality
  - Sensor error detection and recovery
- **Configurable Parameters**: Adjustable thresholds, speeds, and timing parameters

## System Architecture

### Directory Structure

```
Alinaitwe/
├── firmware/
│   ├── obstacle-avoidance/         # Core obstacle avoidance system
│   │   ├── obstacle_detector.h/.c  # Obstacle detection algorithm
│   │   └── state_machine.h/.c      # Finite state machine
│   ├── sensor-drivers/             # Sensor interface drivers
│   │   └── ultrasonic_sensor.h/.c  # HC-SR04 ultrasonic sensor
│   ├── motor-control/              # Motor control module
│   │   └── motor_controller.h/.c   # DC motor control
│   └── main/                       # Main application
│       ├── dustbin_main.h/.c       # System integration
│       ├── dustbin_sketch.ino      # Arduino sketch
│       └── config.h                # Configuration parameters
├── tests/                          # Test code
├── docs/                           # Documentation
└── README.md                       # This file
```

## Hardware Requirements

### Microcontroller
- Arduino Uno/Mega, ESP32, or compatible MCU with:
  - Minimum 10 GPIO pins
  - PWM capability on at least 2 pins
  - Serial communication (for debugging)

### Sensors
- **HC-SR04 Ultrasonic Sensors** (×3 recommended)
  - Front-facing: Primary obstacle detection
  - Left-facing: Lateral obstacle detection
  - Right-facing: Lateral obstacle detection

### Actuators
- **DC Motors** (×2 for differential drive)
  - Motor Driver: L298N or similar (supports PWM control)
  - Power Supply: Suitable for motor current requirements

### Power
- Battery pack (suitable voltage for motors and MCU)
- Voltage regulator for MCU (if needed)

## Pin Configuration (Default Arduino)

| Component | Pin |
|-----------|-----|
| Front Ultrasonic Trigger | 2 |
| Front Ultrasonic Echo | 3 |
| Left Ultrasonic Trigger | 4 |
| Left Ultrasonic Echo | 5 |
| Right Ultrasonic Trigger | 6 |
| Right Ultrasonic Echo | 7 |
| Left Motor PWM | 9 |
| Right Motor PWM | 10 |
| Left Motor Direction | 11 |
| Right Motor Direction | 12 |

**Note**: These can be modified in `config.h`

## Installation

### Prerequisites
- Arduino IDE (for Arduino boards) or PlatformIO
- C/C++ compiler

### Setup Steps

1. **Clone or copy the repository** to your project directory

2. **Configure hardware pins** in `firmware/main/config.h`:
   ```c
   #define FRONT_TRIGGER_PIN   2    // Adjust for your setup
   #define FRONT_ECHO_PIN      3
   // ... other pins ...
   ```

3. **Adjust thresholds** in `config.h`:
   ```c
   #define CRITICAL_DISTANCE_CM    15.0f   // Stop distance
   #define WARNING_DISTANCE_CM     30.0f   // Start avoiding
   #define SAFE_TURNING_DISTANCE_CM 25.0f  // Check while turning
   ```

4. **Configure motor speed**:
   ```c
   #define DEFAULT_MOVEMENT_SPEED  180     // 0-255 PWM
   ```

5. **Open Arduino IDE**:
   - Load `firmware/main/dustbin_sketch.ino`
   - Select your board and COM port
   - Include other source files in the sketch directory
   - Upload to your microcontroller

## System States

The system operates using a finite state machine with the following states:

| State | Description |
|-------|-------------|
| **IDLE** | System waiting for start command, motors stopped |
| **MOVING** | Moving forward, actively monitoring obstacles |
| **AVOIDING** | Detected obstacle, executing avoidance maneuver |
| **TURNING** | Turning to change direction |
| **REVERSING** | Moving backward |
| **STOPPED** | Emergency stop active |
| **ERROR** | System error detected |

### State Transitions

```
IDLE --[START]--> MOVING
MOVING --[OBSTACLE]--> AVOIDING
AVOIDING --[CLEAR]--> MOVING
ANY --[E-STOP]--> STOPPED
STOPPED --[RESUME]--> MOVING
ANY --[ERROR]--> ERROR
ERROR --[RESUME]--> IDLE
```

## Obstacle Avoidance Algorithm

### Decision Making Process

1. **Update Sensors**: Read all ultrasonic sensor inputs
2. **Classify Obstacles**:
   - **Critical** (< 15cm): Immediate stop required
   - **Warning** (< 30cm): Begin avoidance maneuver
   - **Safe** (> 30cm): Continue normal movement

3. **Choose Avoidance Direction**:
   - Compare left and right distances
   - Turn toward the wider opening
   - Prioritize safety by checking side sensors

4. **Execute Maneuver**:
   - Turn left/right based on available space
   - If no safe direction: Stop and reverse
   - Resume forward movement when path clears

### Distance Thresholds

```
|<----- CRITICAL (15cm) ----->|<------ WARNING (30cm) ------>|
        STOP ZONE                    AVOIDANCE ZONE                SAFE ZONE
```

## API Usage

### Basic Operation

```c
// Initialize system
SmartDustbin dustbin;
dustbin_init(&dustbin);

// Configure thresholds (optional)
dustbin_configure_thresholds(&dustbin, 15.0f, 30.0f, 25.0f);

// Set speed (0-255)
dustbin_set_speed(&dustbin, 180);

// Main loop
void loop() {
    dustbin_update(&dustbin);      // Update system state
    dustbin_start(&dustbin);       // Start movement
    dustbin_stop(&dustbin);        // Stop movement
    dustbin_emergency_stop(&dustbin); // Emergency stop
}

// Check status
if (dustbin_is_running(&dustbin)) {
    // System is actively moving
}

// Get data
ObstacleData data = dustbin_get_obstacle_data(&dustbin);
SystemState state = dustbin_get_state(&dustbin);
```

### Serial Commands (from Arduino Sketch)

| Command | Action |
|---------|--------|
| `s` | Start autonomous movement |
| `x` | Stop autonomous movement |
| `e` | Emergency stop |
| `r` | Reset system |
| `c` | Display current obstacle data |
| `t` | Set distance thresholds |
| `h` | Display help menu |

## Configuration

All tunable parameters are in `firmware/main/config.h`:

### Sensor Configuration
```c
#define CRITICAL_DISTANCE_CM        15.0f
#define WARNING_DISTANCE_CM         30.0f
#define SAFE_TURNING_DISTANCE_CM    25.0f
#define SENSOR_UPDATE_INTERVAL_MS   50
```

### Motor Configuration
```c
#define DEFAULT_MOVEMENT_SPEED      180     // 0-255 PWM
#define DEFAULT_TURN_ANGLE          45      // Degrees
#define REVERSE_DURATION_MS         1000    // Milliseconds
```

### Tuning Tips

1. **Too many false stops?** Increase `WARNING_DISTANCE_CM` gradually
2. **Not avoiding soon enough?** Decrease `WARNING_DISTANCE_CM`
3. **Motors not moving?** Check `DEFAULT_MOVEMENT_SPEED` (try 200-220)
4. **Slow response?** Decrease `SENSOR_UPDATE_INTERVAL_MS` (minimum 30ms)

## Calibration

### Motor Calibration
1. Measure actual movement distance at speed 200 for 1000ms
2. Adjust `SPEED_TO_DISTANCE_RATIO` in config.h
3. Test turning: measure degrees turned for known duration
4. Adjust `TURN_TIME_PER_DEGREE_MS`

### Sensor Calibration
1. Place sensor 10cm from known obstacle
2. Note reading - should be near 10cm
3. Adjust sensor angle or electronics if readings are off
4. Test range: readings should fail beyond ~400cm

## Troubleshooting

### Dustbin Not Moving
- **Check**: Motor power supply, GPIO pin configuration, PWM pin capability
- **Solution**: Verify pins in config.h, test motor directly with digitalWrite

### Erratic Obstacle Detection
- **Check**: Sensor wiring, power supply, interference from other electronics
- **Solution**: Add capacitor (0.1µF) near sensor power, increase sample count

### Constant Obstacles Detected When Path Clear
- **Check**: Sensor mounting angle, thresholds too low
- **Solution**: Adjust sensor mounting, increase `WARNING_DISTANCE_CM`

### State Machine Stuck
- **Check**: Sensor failures, timeout settings
- **Solution**: Check error count, review sensor readings via serial output

## Testing

### Unit Testing
Test individual modules in isolation:
```bash
# Test sensor driver
# Compile with GENERIC_PLATFORM flag for simulation
gcc -DGENERIC_PLATFORM sensor_drivers/ultrasonic_sensor.c -o test_sensor
```

### System Testing
1. Power up system without motors attached (safety)
2. Monitor serial output for sensor readings
3. Verify state transitions
4. Test with obstacles at various distances

## Performance Metrics

- **Update Frequency**: 20Hz (50ms updates)
- **Sensor Response Time**: ~60ms per reading (HC-SR04)
- **Obstacle Detection Range**: 2-400cm
- **Speed Range**: 0-255 (PWM)
- **Turn Angle**: Configurable (default 45°)

## Safety Considerations

⚠️ **Important Safety Notes:**
1. Always start in open space with obstacles far away
2. Test emergency stop functionality before autonomous operation
3. Monitor system operation closely during initial testing
4. Implement additional safety mechanisms (e.g., bumpers, tether) as needed
5. Never leave system running unattended
6. Ensure all connections are secure to prevent short circuits

## Future Enhancements

- [ ] LIDAR integration for better obstacle mapping
- [ ] Path memory for learning navigation paths
- [ ] Wheel encoder feedback for odometry
- [ ] Cloud connectivity for remote monitoring
- [ ] Machine learning for behavior optimization
- [ ] Waste level detection integration
- [ ] Adaptive speed control based on obstacles
- [ ] WiFi/Bluetooth remote control

## Contributing

Contributions are welcome! Please:
1. Test thoroughly before submitting
2. Document your changes
3. Follow the existing code style
4. Include unit tests for new features

## License

[Specify your license here]

## Authors

**Smart Dustbin Development Team**

## Support

For issues, questions, or suggestions:
1. Check the troubleshooting section
2. Review config.h for parameter tuning
3. Monitor serial output for debugging information
4. Open an issue with detailed description and test results

---

**Last Updated**: November 24, 2025
**Version**: 1.0.0

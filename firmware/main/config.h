#ifndef CONFIG_H
#define CONFIG_H

/**
 * @file config.h
 * @brief Configuration Parameters for Smart Dustbin
 *
 * This file contains all tunable parameters for the obstacle avoidance
 * system, sensor calibration, and motor control.
 */

/* ===== SENSOR CONFIGURATION ===== */

// Ultrasonic Sensor Update Rate
#define SENSOR_UPDATE_INTERVAL_MS   50      // Update every 50ms (20Hz)
#define SENSOR_SAMPLE_COUNT         3       // Average 3 readings for filtering

// Distance Thresholds (in centimeters)
#define CRITICAL_DISTANCE_CM        15.0f   // Stop if obstacle < 15cm
#define WARNING_DISTANCE_CM         30.0f   // Start avoiding if obstacle < 30cm
#define SAFE_TURNING_DISTANCE_CM    25.0f   // Check this distance while turning

// Sensor Timeout
#define SENSOR_TIMEOUT_US           30000   // 30ms timeout for echo pulse

// Ultrasonic Sensor Valid Range
#define SENSOR_MIN_DISTANCE_CM      2.0f    // HC-SR04 minimum
#define SENSOR_MAX_DISTANCE_CM      400.0f  // HC-SR04 maximum

/* ===== MOTOR CONFIGURATION ===== */

// Movement Speed Settings (0-255 PWM)
#define DEFAULT_MOVEMENT_SPEED      180     // Default speed: ~71% duty cycle
#define MIN_MOVEMENT_SPEED          100     // Minimum operable speed
#define MAX_MOVEMENT_SPEED          255     // Maximum speed (full power)

// Turning Configuration
#define DEFAULT_TURN_ANGLE          45      // Turn 45 degrees when avoiding
#define LEFT_TURN_ANGLE             -45     // Negative = left
#define RIGHT_TURN_ANGLE            45      // Positive = right

// Motor Timing (milliseconds)
#define REVERSE_DURATION_MS         1000    // Duration of backward movement
#define TURN_DURATION_MS            500     // Duration of turn at given angle

/* ===== STATE MACHINE CONFIGURATION ===== */

// Update Rate
#define STATE_MACHINE_UPDATE_MS     50      // 50ms update interval

// Timeouts
#define AVOIDANCE_TIMEOUT_MS        5000    // Exit avoidance state after 5 seconds
#define ERROR_RECOVERY_TIMEOUT_MS   3000    // Auto-recover from error after 3 seconds
#define SENSOR_ERROR_THRESHOLD      5       // Number of consecutive sensor errors

/* ===== SYSTEM CONFIGURATION ===== */

// Power Management
#define BATTERY_CHECK_INTERVAL_MS   1000    // Check battery every 1 second
#define LOW_BATTERY_THRESHOLD       10      // Alert if battery < 10%

// Communication
#define SERIAL_BAUD_RATE            9600    // Serial communication speed
#define DEBUG_MODE                  1       // Enable debug output (1=enabled, 0=disabled)

// Hardware Pins (Arduino Configuration)
#define FRONT_TRIGGER_PIN           2
#define FRONT_ECHO_PIN              3
#define LEFT_TRIGGER_PIN            4
#define LEFT_ECHO_PIN               5
#define RIGHT_TRIGGER_PIN           6
#define RIGHT_ECHO_PIN              7

#define MOTOR_LEFT_PWM              9
#define MOTOR_RIGHT_PWM             10
#define MOTOR_LEFT_DIR              11
#define MOTOR_RIGHT_DIR             12

/* ===== OPTIONAL FEATURES ===== */

// Enable specific sensors
#define ENABLE_FRONT_SENSOR         1
#define ENABLE_LEFT_SENSOR          1
#define ENABLE_RIGHT_SENSOR         1

// Enable features
#define ENABLE_OBSTACLE_LOGGING     1       // Log obstacle detection events
#define ENABLE_DIAGNOSTICS          1       // Enable diagnostic output
#define ENABLE_AUTO_RECOVERY        1       // Auto-recover from errors

/* ===== CALIBRATION PARAMETERS ===== */

// Speed Calibration (adjust based on motor performance)
#define SPEED_TO_DISTANCE_RATIO     0.1f    // cm/ms at speed 200
#define TURN_TIME_PER_DEGREE_MS     5.0f    // ms per degree of turn

// Sensor Calibration
#define ULTRASONIC_SPEED_CM_US      0.0343f // Speed of sound in cm/microsecond
#define SENSOR_TRIGGER_PULSE_US     10      // Trigger pulse width in microseconds

#endif // CONFIG_H

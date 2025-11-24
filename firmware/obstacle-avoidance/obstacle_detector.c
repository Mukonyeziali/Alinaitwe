#include "obstacle_detector.h"
#include <math.h>

#ifdef ARDUINO
#include <Arduino.h>
#define GET_TIME_MS() millis()
#else
#include <time.h>
#define GET_TIME_MS() (clock() * 1000 / CLOCKS_PER_SEC)
#endif

/**
 * Obstacle Avoidance Algorithm:
 * 1. Continuously read all sensor inputs
 * 2. Classify obstacles based on distance thresholds
 * 3. Execute appropriate avoidance maneuver
 * 4. Resume original movement when path is clear
 */

void obstacle_system_init(ObstacleAvoidanceSystem* system,
                          UltrasonicSensor* front_sensor,
                          UltrasonicSensor* left_sensor,
                          UltrasonicSensor* right_sensor,
                          MotorController* motor) {
    if (!system) return;

    system->front_sensor = front_sensor;
    system->left_sensor = left_sensor;
    system->right_sensor = right_sensor;
    system->motor_controller = motor;

    // Default configuration
    system->critical_distance_cm = 15.0f;      // 15cm - STOP immediately
    system->warning_distance_cm = 30.0f;       // 30cm - START turning
    system->safe_turning_distance_cm = 25.0f;  // 25cm - Check while turning
    system->movement_speed = 180;              // PWM: 0-255
    system->turn_angle = 45;                   // 45 degree turns

    // Initialize obstacle data
    system->obstacle_data.front_distance_cm = 999.0f;
    system->obstacle_data.left_distance_cm = 999.0f;
    system->obstacle_data.right_distance_cm = 999.0f;
    system->obstacle_data.detected_obstacle = OBSTACLE_NONE;
    system->obstacle_data.last_update_ms = GET_TIME_MS();
}

void obstacle_system_update(ObstacleAvoidanceSystem* system) {
    if (!system) return;

    // Update front sensor
    if (system->front_sensor) {
        system->obstacle_data.front_distance_cm =
            ultrasonic_get_filtered_distance(system->front_sensor, 3);
    }

    // Update left sensor (if available)
    if (system->left_sensor) {
        system->obstacle_data.left_distance_cm =
            ultrasonic_get_filtered_distance(system->left_sensor, 3);
    }

    // Update right sensor (if available)
    if (system->right_sensor) {
        system->obstacle_data.right_distance_cm =
            ultrasonic_get_filtered_distance(system->right_sensor, 3);
    }

    system->obstacle_data.last_update_ms = GET_TIME_MS();

    // Classify obstacles
    if (system->obstacle_data.front_distance_cm < 0) {
        // Sensor error - default to obstacle detected
        system->obstacle_data.detected_obstacle = OBSTACLE_FRONT;
    } else if (system->obstacle_data.front_distance_cm <= system->critical_distance_cm) {
        // Critical distance - immediate stop required
        system->obstacle_data.detected_obstacle = OBSTACLE_CRITICAL;
    } else if (system->obstacle_data.front_distance_cm <= system->warning_distance_cm) {
        // Warning distance - avoidance needed
        system->obstacle_data.detected_obstacle = OBSTACLE_FRONT;
    } else {
        system->obstacle_data.detected_obstacle = OBSTACLE_NONE;
    }
}

ObstacleType obstacle_system_get_obstacle_type(ObstacleAvoidanceSystem* system) {
    if (!system) return OBSTACLE_NONE;
    return system->obstacle_data.detected_obstacle;
}

/**
 * Obstacle Avoidance Algorithm Implementation
 *
 * Priority-based decision making:
 * 1. If critical distance: STOP immediately
 * 2. If front obstacle: Find safest direction to turn
 * 3. Check left and right distances
 * 4. Turn toward the wider opening
 * 5. Resume movement once path is clear
 */
bool obstacle_system_avoid(ObstacleAvoidanceSystem* system) {
    if (!system || !system->motor_controller) return false;

    ObstacleType obstacle = system->obstacle_data.detected_obstacle;

    // Critical priority: Stop if object too close
    if (obstacle == OBSTACLE_CRITICAL) {
        motor_stop(system->motor_controller);
        return true;
    }

    // If no obstacle, no avoidance needed
    if (obstacle == OBSTACLE_NONE) {
        return false;
    }

    // Obstacle detected - need to avoid
    if (obstacle == OBSTACLE_FRONT) {
        // Decision logic: Which direction is safer?
        float left_dist = system->obstacle_data.left_distance_cm;
        float right_dist = system->obstacle_data.right_distance_cm;

        // Validate sensor readings
        if (left_dist < 0) left_dist = 0;
        if (right_dist < 0) right_dist = 0;

        // Choose turning direction based on available space
        if (left_dist > right_dist && left_dist > system->safe_turning_distance_cm) {
            // Left is safer - turn left
            motor_turn(system->motor_controller, -45, system->movement_speed);
            return true;
        } else if (right_dist > system->safe_turning_distance_cm) {
            // Right is safe - turn right
            motor_turn(system->motor_controller, 45, system->movement_speed);
            return true;
        } else if (left_dist > system->safe_turning_distance_cm) {
            // Both are similar, but left is available - turn left
            motor_turn(system->motor_controller, -45, system->movement_speed);
            return true;
        } else {
            // Neither side is safe - stop and reverse
            motor_stop(system->motor_controller);
            #ifdef ARDUINO
            delay(500);
            #endif
            motor_move(system->motor_controller, MOTOR_BACKWARD, system->movement_speed);
            #ifdef ARDUINO
            delay(1000);
            #endif
            motor_stop(system->motor_controller);
            return true;
        }
    }

    return false;
}

bool obstacle_system_is_path_safe(ObstacleAvoidanceSystem* system) {
    if (!system) return false;

    // Path is safe if front distance is beyond warning threshold
    return (system->obstacle_data.front_distance_cm > system->warning_distance_cm ||
            system->obstacle_data.front_distance_cm < 0);  // Negative = sensor error, assume safe
}

ObstacleData obstacle_system_get_data(ObstacleAvoidanceSystem* system) {
    ObstacleData empty = {0};
    if (!system) return empty;
    return system->obstacle_data;
}

void obstacle_system_set_thresholds(ObstacleAvoidanceSystem* system,
                                    float critical_cm,
                                    float warning_cm,
                                    float safe_turn_cm) {
    if (!system) return;

    // Validate and set thresholds (critical < warning < safe_turn)
    if (critical_cm > 0 && warning_cm > critical_cm) {
        system->critical_distance_cm = critical_cm;
    }
    if (warning_cm > 0 && warning_cm < safe_turn_cm) {
        system->warning_distance_cm = warning_cm;
    }
    if (safe_turn_cm > 0) {
        system->safe_turning_distance_cm = safe_turn_cm;
    }
}

void obstacle_system_reset(ObstacleAvoidanceSystem* system) {
    if (!system) return;

    if (system->motor_controller) {
        motor_stop(system->motor_controller);
    }

    system->obstacle_data.detected_obstacle = OBSTACLE_NONE;
    system->obstacle_data.front_distance_cm = 999.0f;
    system->obstacle_data.left_distance_cm = 999.0f;
    system->obstacle_data.right_distance_cm = 999.0f;
    system->obstacle_data.last_update_ms = GET_TIME_MS();
}

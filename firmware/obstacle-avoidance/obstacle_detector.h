#ifndef OBSTACLE_DETECTOR_H
#define OBSTACLE_DETECTOR_H

#include "../sensor-drivers/ultrasonic_sensor.h"
#include "../motor-control/motor_controller.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @file obstacle_detector.h
 * @brief Obstacle Detection and Avoidance System
 *
 * This module implements the core logic for detecting obstacles
 * and commanding the dustbin to avoid them autonomously.
 */

typedef enum {
    OBSTACLE_NONE,
    OBSTACLE_FRONT,
    OBSTACLE_LEFT,
    OBSTACLE_RIGHT,
    OBSTACLE_CRITICAL
} ObstacleType;

typedef struct {
    float front_distance_cm;
    float left_distance_cm;
    float right_distance_cm;
    ObstacleType detected_obstacle;
    uint32_t last_update_ms;
} ObstacleData;

typedef struct {
    UltrasonicSensor* front_sensor;
    UltrasonicSensor* left_sensor;
    UltrasonicSensor* right_sensor;
    MotorController* motor_controller;
    ObstacleData obstacle_data;

    // Configuration parameters
    float critical_distance_cm;      // Stop if obstacle closer than this
    float warning_distance_cm;       // Start turning if obstacle closer than this
    float safe_turning_distance_cm;  // Distance to check while turning
    uint8_t movement_speed;
    uint8_t turn_angle;
} ObstacleAvoidanceSystem;

/**
 * Initialize obstacle avoidance system
 * @param system: Pointer to avoidance system structure
 * @param front_sensor: Pointer to front ultrasonic sensor
 * @param left_sensor: Pointer to left ultrasonic sensor (optional)
 * @param right_sensor: Pointer to right ultrasonic sensor (optional)
 * @param motor: Pointer to motor controller
 */
void obstacle_system_init(ObstacleAvoidanceSystem* system,
                          UltrasonicSensor* front_sensor,
                          UltrasonicSensor* left_sensor,
                          UltrasonicSensor* right_sensor,
                          MotorController* motor);

/**
 * Update obstacle detection readings
 * @param system: Pointer to avoidance system
 */
void obstacle_system_update(ObstacleAvoidanceSystem* system);

/**
 * Get detected obstacle type
 * @param system: Pointer to avoidance system
 * @return Type of obstacle detected
 */
ObstacleType obstacle_system_get_obstacle_type(ObstacleAvoidanceSystem* system);

/**
 * Execute avoidance maneuver
 * @param system: Pointer to avoidance system
 * @return true if successful avoidance executed
 */
bool obstacle_system_avoid(ObstacleAvoidanceSystem* system);

/**
 * Check if path ahead is safe
 * @param system: Pointer to avoidance system
 * @return true if safe to move forward
 */
bool obstacle_system_is_path_safe(ObstacleAvoidanceSystem* system);

/**
 * Get latest obstacle data
 * @param system: Pointer to avoidance system
 * @return Current obstacle data
 */
ObstacleData obstacle_system_get_data(ObstacleAvoidanceSystem* system);

/**
 * Configure distance thresholds
 * @param system: Pointer to avoidance system
 * @param critical_cm: Critical distance
 * @param warning_cm: Warning distance
 * @param safe_turn_cm: Safe turning distance
 */
void obstacle_system_set_thresholds(ObstacleAvoidanceSystem* system,
                                    float critical_cm,
                                    float warning_cm,
                                    float safe_turn_cm);

/**
 * Reset system to idle state
 * @param system: Pointer to avoidance system
 */
void obstacle_system_reset(ObstacleAvoidanceSystem* system);

#endif // OBSTACLE_DETECTOR_H

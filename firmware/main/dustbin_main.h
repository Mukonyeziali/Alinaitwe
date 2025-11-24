#ifndef DUSTBIN_MAIN_H
#define DUSTBIN_MAIN_H

#include "../obstacle-avoidance/obstacle_detector.h"
#include "../obstacle-avoidance/state_machine.h"
#include <stdint.h>
#include <stdbool.h>

/**
 * @file dustbin_main.h
 * @brief Smart Dustbin Main Control Module
 *
 * Integrates obstacle avoidance, state machine, sensors, and motors
 * into a cohesive autonomous dustbin system.
 */

typedef struct {
    // Sensor configurations
    UltrasonicSensor front_sensor;
    UltrasonicSensor left_sensor;
    UltrasonicSensor right_sensor;

    // Motor configuration
    MotorController motors;

    // Core systems
    ObstacleAvoidanceSystem obstacle_system;
    StateMachine state_machine;

    // System status
    bool initialized;
    uint32_t runtime_ms;
    uint32_t last_update_ms;
    uint32_t update_interval_ms;
    uint8_t sensor_error_count;
} SmartDustbin;

/**
 * Initialize the smart dustbin system
 * @param dustbin: Pointer to dustbin structure
 * @return true if initialization successful
 */
bool dustbin_init(SmartDustbin* dustbin);

/**
 * Update dustbin system (call in main loop)
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_update(SmartDustbin* dustbin);

/**
 * Start autonomous movement
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_start(SmartDustbin* dustbin);

/**
 * Stop autonomous movement
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_stop(SmartDustbin* dustbin);

/**
 * Emergency stop (immediate motor shutdown)
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_emergency_stop(SmartDustbin* dustbin);

/**
 * Check if system is running
 * @param dustbin: Pointer to dustbin structure
 * @return true if system is active
 */
bool dustbin_is_running(SmartDustbin* dustbin);

/**
 * Get current system state
 * @param dustbin: Pointer to dustbin structure
 * @return Current state
 */
SystemState dustbin_get_state(SmartDustbin* dustbin);

/**
 * Get current obstacle data
 * @param dustbin: Pointer to dustbin structure
 * @return Obstacle data structure
 */
ObstacleData dustbin_get_obstacle_data(SmartDustbin* dustbin);

/**
 * Configure obstacle detection thresholds
 * @param dustbin: Pointer to dustbin structure
 * @param critical_cm: Critical distance threshold
 * @param warning_cm: Warning distance threshold
 * @param safe_turn_cm: Safe turning distance
 */
void dustbin_configure_thresholds(SmartDustbin* dustbin,
                                   float critical_cm,
                                   float warning_cm,
                                   float safe_turn_cm);

/**
 * Set movement speed
 * @param dustbin: Pointer to dustbin structure
 * @param speed: Speed value (0-255)
 */
void dustbin_set_speed(SmartDustbin* dustbin, uint8_t speed);

/**
 * Get diagnostic information
 * @param dustbin: Pointer to dustbin structure
 * @return Runtime duration in milliseconds
 */
uint32_t dustbin_get_runtime(SmartDustbin* dustbin);

/**
 * Reset system to idle state
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_reset(SmartDustbin* dustbin);

/**
 * Print system status (for debugging)
 * @param dustbin: Pointer to dustbin structure
 */
void dustbin_print_status(SmartDustbin* dustbin);

#endif // DUSTBIN_MAIN_H

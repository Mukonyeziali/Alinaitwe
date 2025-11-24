#ifndef CALIBRATION_H
#define CALIBRATION_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file calibration.h
 * @brief Calibration Utilities for Smart Dustbin
 *
 * Provides functions for calibrating sensors and motors
 * without manual intervention.
 */

typedef struct {
    float distance_cm;
    float cm_per_ms;
    uint8_t pwm_value;
    uint32_t test_duration_ms;
} SpeedCalibration;

typedef struct {
    int16_t angle_degrees;
    float time_per_degree_ms;
    uint32_t actual_time_ms;
    int16_t actual_angle_degrees;
    float calibration_factor;
} TurningCalibration;

typedef struct {
    float distance_cm;
    float measured_distance_cm;
    float error_percent;
} SensorCalibration;

/**
 * Calibrate ultrasonic sensor
 * @param trigger_pin: Sensor trigger pin
 * @param echo_pin: Sensor echo pin
 * @param known_distance_cm: Known reference distance
 * @return Measured distance (should match known_distance_cm)
 */
float calibrate_ultrasonic_sensor(uint8_t trigger_pin, uint8_t echo_pin,
                                  float known_distance_cm);

/**
 * Measure speed at given PWM value
 * @param speed: PWM speed (0-255)
 * @param test_duration_ms: How long to run test
 * @return Calibration data with measured cm/ms
 */
SpeedCalibration measure_motor_speed(uint8_t speed, uint32_t test_duration_ms);

/**
 * Measure turning time for angle
 * @param angle_degrees: Target turning angle
 * @param speed: Motor PWM speed
 * @return Calibration data with measured time
 */
TurningCalibration measure_turning_time(int16_t angle_degrees, uint8_t speed);

/**
 * Auto-calibrate speed across range
 * @param speeds: Array of speed values to test
 * @param num_speeds: Number of speeds
 * @param calibrations: Output array for results
 * @return Number of successful calibrations
 */
uint8_t auto_calibrate_speeds(const uint8_t* speeds, uint8_t num_speeds,
                             SpeedCalibration* calibrations);

/**
 * Calculate optimal SPEED_TO_DISTANCE_RATIO
 * @param calibrations: Array of calibration results
 * @param num_calibrations: Number of calibration points
 * @return Suggested ratio value
 */
float calculate_optimal_speed_ratio(const SpeedCalibration* calibrations,
                                   uint8_t num_calibrations);

/**
 * Calculate optimal TURN_TIME_PER_DEGREE_MS
 * @param calibrations: Array of turning calibrations
 * @param num_calibrations: Number of calibration points
 * @return Suggested ratio value
 */
float calculate_optimal_turn_ratio(const TurningCalibration* calibrations,
                                  uint8_t num_calibrations);

/**
 * Validate sensor accuracy
 * @param trigger_pin: Sensor trigger pin
 * @param echo_pin: Sensor echo pin
 * @param test_distances: Array of test distances
 * @param num_tests: Number of test points
 * @return Average error percentage
 */
float validate_sensor_accuracy(uint8_t trigger_pin, uint8_t echo_pin,
                              const float* test_distances, uint8_t num_tests);

/**
 * Auto-level motor speeds (make both motors move at same speed)
 * @param left_pwm: Left motor PWM pin
 * @param right_pwm: Right motor PWM pin
 * @param left_dir: Left motor direction pin
 * @param right_dir: Right motor direction pin
 * @return Left speed adjustment factor (multiply to balance)
 */
float auto_level_motor_speeds(uint8_t left_pwm, uint8_t right_pwm,
                             uint8_t left_dir, uint8_t right_dir);

/**
 * Print calibration results
 * @param calib: Calibration data structure
 * @param type: 0=speed, 1=turning, 2=sensor
 */
void print_calibration_results(void* calib, uint8_t type);

/**
 * Generate recommended config values
 * Prints suggested values to Serial
 */
void generate_recommended_config(void);

#endif // CALIBRATION_H

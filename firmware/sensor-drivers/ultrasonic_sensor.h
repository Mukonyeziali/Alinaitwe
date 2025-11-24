#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file ultrasonic_sensor.h
 * @brief HC-SR04 Ultrasonic Sensor Driver
 *
 * This module provides interface for reading distance from HC-SR04
 * ultrasonic sensors used for obstacle detection.
 */

typedef struct {
    uint8_t trigger_pin;
    uint8_t echo_pin;
    float last_distance_cm;
    uint32_t timeout_us;
} UltrasonicSensor;

/**
 * Initialize ultrasonic sensor
 * @param sensor: Pointer to sensor structure
 * @param trigger_pin: GPIO pin for trigger signal
 * @param echo_pin: GPIO pin for echo signal
 */
void ultrasonic_init(UltrasonicSensor* sensor, uint8_t trigger_pin, uint8_t echo_pin);

/**
 * Read distance from sensor
 * @param sensor: Pointer to sensor structure
 * @return Distance in centimeters
 */
float ultrasonic_read_distance(UltrasonicSensor* sensor);

/**
 * Check if object is within critical distance
 * @param sensor: Pointer to sensor structure
 * @param threshold_cm: Critical distance threshold in cm
 * @return true if object is too close
 */
bool ultrasonic_is_obstacle_detected(UltrasonicSensor* sensor, float threshold_cm);

/**
 * Get filtered distance reading (averaged over multiple samples)
 * @param sensor: Pointer to sensor structure
 * @param num_samples: Number of samples to average
 * @return Averaged distance in centimeters
 */
float ultrasonic_get_filtered_distance(UltrasonicSensor* sensor, uint8_t num_samples);

#endif // ULTRASONIC_SENSOR_H

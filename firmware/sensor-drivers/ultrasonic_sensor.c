#include "ultrasonic_sensor.h"
#include <stdlib.h>
#include <string.h>

// Platform-specific implementations (adjust for your MCU)
// For Arduino: use digitalWrite, digitalWrite, etc.
// For ESP32: use gpio_set_level, etc.

#ifdef ARDUINO
#include <Arduino.h>

void ultrasonic_init(UltrasonicSensor* sensor, uint8_t trigger_pin, uint8_t echo_pin) {
    if (!sensor) return;

    sensor->trigger_pin = trigger_pin;
    sensor->echo_pin = echo_pin;
    sensor->last_distance_cm = 0.0f;
    sensor->timeout_us = 30000; // 30ms timeout

    pinMode(trigger_pin, OUTPUT);
    pinMode(echo_pin, INPUT);
    digitalWrite(trigger_pin, LOW);
}

float ultrasonic_read_distance(UltrasonicSensor* sensor) {
    if (!sensor) return -1.0f;

    // Send trigger pulse
    digitalWrite(sensor->trigger_pin, LOW);
    delayMicroseconds(2);
    digitalWrite(sensor->trigger_pin, HIGH);
    delayMicroseconds(10);
    digitalWrite(sensor->trigger_pin, LOW);

    // Measure pulse duration
    unsigned long pulse_duration = pulseIn(sensor->echo_pin, HIGH, sensor->timeout_us);

    if (pulse_duration == 0) {
        return -1.0f; // Timeout or error
    }

    // Calculate distance: distance = (speed of sound * time) / 2
    // Speed of sound ≈ 343 m/s = 0.0343 cm/us
    float distance_cm = (pulse_duration * 0.0343f) / 2.0f;

    // Validate range (HC-SR04 typical range: 2cm to 400cm)
    if (distance_cm < 2.0f || distance_cm > 400.0f) {
        return -1.0f;
    }

    sensor->last_distance_cm = distance_cm;
    return distance_cm;
}

bool ultrasonic_is_obstacle_detected(UltrasonicSensor* sensor, float threshold_cm) {
    if (!sensor) return false;

    float distance = ultrasonic_read_distance(sensor);
    return (distance > 0 && distance <= threshold_cm);
}

float ultrasonic_get_filtered_distance(UltrasonicSensor* sensor, uint8_t num_samples) {
    if (!sensor || num_samples == 0) return -1.0f;

    float sum = 0.0f;
    uint8_t valid_samples = 0;

    for (uint8_t i = 0; i < num_samples; i++) {
        float distance = ultrasonic_read_distance(sensor);
        if (distance > 0) {
            sum += distance;
            valid_samples++;
        }
        delayMicroseconds(50);
    }

    if (valid_samples == 0) return -1.0f;

    return sum / valid_samples;
}

#endif // ARDUINO

// Generic C implementation (for testing/simulation)
#ifdef GENERIC_PLATFORM

void ultrasonic_init(UltrasonicSensor* sensor, uint8_t trigger_pin, uint8_t echo_pin) {
    if (!sensor) return;

    sensor->trigger_pin = trigger_pin;
    sensor->echo_pin = echo_pin;
    sensor->last_distance_cm = 0.0f;
    sensor->timeout_us = 30000;
}

float ultrasonic_read_distance(UltrasonicSensor* sensor) {
    // Stub implementation for testing
    if (!sensor) return -1.0f;
    return sensor->last_distance_cm;
}

bool ultrasonic_is_obstacle_detected(UltrasonicSensor* sensor, float threshold_cm) {
    if (!sensor) return false;
    return (sensor->last_distance_cm > 0 && sensor->last_distance_cm <= threshold_cm);
}

float ultrasonic_get_filtered_distance(UltrasonicSensor* sensor, uint8_t num_samples) {
    if (!sensor) return -1.0f;
    return sensor->last_distance_cm;
}

#endif // GENERIC_PLATFORM

#include "calibration.h"
#include "../sensor-drivers/ultrasonic_sensor.h"
#include "../motor-control/motor_controller.h"
#include <math.h>
#include <stdio.h>

#ifdef ARDUINO
  #include <Arduino.h>
#else
  // Stub for testing
  uint32_t millis() { return 0; }
  void delay(uint32_t ms) { }
#endif

/**
 * Calibrate ultrasonic sensor against known distance
 */
float calibrate_ultrasonic_sensor(uint8_t trigger_pin, uint8_t echo_pin,
                                  float known_distance_cm) {
    UltrasonicSensor sensor;
    ultrasonic_init(&sensor, trigger_pin, echo_pin);

    // Take multiple readings
    float total = 0;
    uint8_t num_samples = 10;

    for (uint8_t i = 0; i < num_samples; i++) {
        float distance = ultrasonic_read_distance(&sensor);
        total += distance;
        delay(50);
    }

    float measured = total / num_samples;
    return measured;
}

/**
 * Measure motor speed at given PWM value
 */
SpeedCalibration measure_motor_speed(uint8_t speed, uint32_t test_duration_ms) {
    SpeedCalibration calib = {0};
    calib.pwm_value = speed;
    calib.test_duration_ms = test_duration_ms;

    // Get motor controller (would need to be passed in real implementation)
    // This is a stub - actual implementation needs motor reference

    // In real implementation:
    // - Start motor at PWM speed
    // - Measure distance traveled using wheel encoder or external ruler
    // - Calculate cm per millisecond
    // - Stop motor

    return calib;
}

/**
 * Measure turning time for angle
 */
TurningCalibration measure_turning_time(int16_t angle_degrees, uint8_t speed) {
    TurningCalibration calib = {0};
    calib.angle_degrees = angle_degrees;

    // In real implementation:
    // - Start turn at given angle
    // - Measure actual time using gyroscope or visual marker
    // - Calculate time_per_degree_ms

    return calib;
}

/**
 * Auto-calibrate speeds across range
 */
uint8_t auto_calibrate_speeds(const uint8_t* speeds, uint8_t num_speeds,
                             SpeedCalibration* calibrations) {
    if (!speeds || !calibrations || num_speeds == 0) return 0;

    uint8_t successful = 0;

    for (uint8_t i = 0; i < num_speeds; i++) {
        SpeedCalibration calib = measure_motor_speed(speeds[i], 5000);
        calib.pwm_value = speeds[i];

        if (calib.cm_per_ms > 0) {
            calibrations[successful] = calib;
            successful++;
        }

        delay(2000);  // Wait between tests
    }

    return successful;
}

/**
 * Calculate optimal speed ratio from calibration data
 */
float calculate_optimal_speed_ratio(const SpeedCalibration* calibrations,
                                   uint8_t num_calibrations) {
    if (!calibrations || num_calibrations == 0) return 0;

    float total_ratio = 0;

    for (uint8_t i = 0; i < num_calibrations; i++) {
        // Ratio = cm/ms per PWM unit
        if (calibrations[i].pwm_value > 0) {
            float ratio = calibrations[i].cm_per_ms / calibrations[i].pwm_value;
            total_ratio += ratio;
        }
    }

    return total_ratio / num_calibrations;
}

/**
 * Calculate optimal turn ratio from calibration data
 */
float calculate_optimal_turn_ratio(const TurningCalibration* calibrations,
                                  uint8_t num_calibrations) {
    if (!calibrations || num_calibrations == 0) return 0;

    float total_ratio = 0;

    for (uint8_t i = 0; i < num_calibrations; i++) {
        if (calibrations[i].angle_degrees != 0) {
            float ratio = (float)calibrations[i].actual_time_ms /
                         (float)calibrations[i].angle_degrees;
            total_ratio += ratio;
        }
    }

    return total_ratio / num_calibrations;
}

/**
 * Validate sensor accuracy across multiple distances
 */
float validate_sensor_accuracy(uint8_t trigger_pin, uint8_t echo_pin,
                              const float* test_distances, uint8_t num_tests) {
    if (!test_distances || num_tests == 0) return 0;

    UltrasonicSensor sensor;
    ultrasonic_init(&sensor, trigger_pin, echo_pin);

    float total_error = 0;

    for (uint8_t i = 0; i < num_tests; i++) {
        float measured = ultrasonic_read_distance(&sensor);
        float error = fabsf(measured - test_distances[i]) / test_distances[i] * 100.0f;
        total_error += error;
        delay(100);
    }

    return total_error / num_tests;
}

/**
 * Auto-level motor speeds by measuring distances
 */
float auto_level_motor_speeds(uint8_t left_pwm, uint8_t right_pwm,
                             uint8_t left_dir, uint8_t right_dir) {
    // In real implementation:
    // 1. Run left motor for fixed time, measure distance
    // 2. Run right motor for same time, measure distance
    // 3. Calculate ratio to make them equal
    // 4. Return adjustment factor

    // Stub implementation
    return 1.0f;
}

/**
 * Print calibration results
 */
void print_calibration_results(void* calib, uint8_t type) {
    if (!calib) return;

    #ifdef ARDUINO
    switch (type) {
        case 0: {  // Speed calibration
            SpeedCalibration* s = (SpeedCalibration*)calib;
            Serial.print("Speed PWM: ");
            Serial.print(s->pwm_value);
            Serial.print(", Distance: ");
            Serial.print(s->distance_cm);
            Serial.print(" cm, Rate: ");
            Serial.print(s->cm_per_ms);
            Serial.println(" cm/ms");
            break;
        }
        case 1: {  // Turning calibration
            TurningCalibration* t = (TurningCalibration*)calib;
            Serial.print("Target Angle: ");
            Serial.print(t->angle_degrees);
            Serial.print("°, Time: ");
            Serial.print(t->actual_time_ms);
            Serial.print("ms, Factor: ");
            Serial.println(t->calibration_factor);
            break;
        }
        case 2: {  // Sensor calibration
            SensorCalibration* s = (SensorCalibration*)calib;
            Serial.print("Known: ");
            Serial.print(s->distance_cm);
            Serial.print(" cm, Measured: ");
            Serial.print(s->measured_distance_cm);
            Serial.print(" cm, Error: ");
            Serial.print(s->error_percent);
            Serial.println("%");
            break;
        }
    }
    #endif
}

/**
 * Generate and print recommended config values
 */
void generate_recommended_config(void) {
    #ifdef ARDUINO
    Serial.println("\n=== Recommended Config Values ===\n");

    Serial.println("// Suggested calibration parameters");
    Serial.println("// Copy these into firmware/main/config.h\n");

    Serial.println("/* ===== CALIBRATION PARAMETERS ===== */\n");

    Serial.println("// Speed Calibration (adjust based on motor performance)");
    Serial.println("// SPEED_TO_DISTANCE_RATIO = [calculated value]");
    Serial.println("// TURN_TIME_PER_DEGREE_MS = [calculated value]\n");

    Serial.println("// Sensor Calibration");
    Serial.println("// ULTRASONIC_SPEED_CM_US = 0.0343f  // at 20°C");
    Serial.println("// (Adjust for temperature: speed_cm_us = 0.0331f + (T-20)*0.0006f)\n");

    Serial.println("// Motor Timing");
    Serial.println("// REVERSE_DURATION_MS = [measured duration for obstacle reversal]");
    Serial.println("// TURN_DURATION_MS = [measured duration for 45° turn]\n");

    Serial.println("// Distance Thresholds");
    Serial.println("// CRITICAL_DISTANCE_CM = 15.0f   // Stop if < 15cm");
    Serial.println("// WARNING_DISTANCE_CM = 30.0f    // Turn if < 30cm");
    Serial.println("// SAFE_TURNING_DISTANCE_CM = 25.0f // Safe while turning\n");

    Serial.println("==================================\n");
    #endif
}

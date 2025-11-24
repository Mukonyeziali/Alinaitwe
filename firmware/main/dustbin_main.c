#include "dustbin_main.h"
#include <stdio.h>
#include <string.h>

#ifdef ARDUINO
#include <Arduino.h>
#define GET_TIME_MS() millis()
#define PRINT_SERIAL Serial.print
#define PRINTLN_SERIAL Serial.println
#else
#include <time.h>
#define GET_TIME_MS() (clock() * 1000 / CLOCKS_PER_SEC)
#define PRINT_SERIAL printf
#define PRINTLN_SERIAL printf
#endif

/**
 * Hardware Configuration
 * Adjust these pin assignments based on your specific hardware setup
 */

// Ultrasonic Sensor Pins (HC-SR04)
#define FRONT_TRIGGER_PIN   2
#define FRONT_ECHO_PIN      3
#define LEFT_TRIGGER_PIN    4
#define LEFT_ECHO_PIN       5
#define RIGHT_TRIGGER_PIN   6
#define RIGHT_ECHO_PIN      7

// Motor Control Pins (L298N Motor Driver)
#define MOTOR_LEFT_PWM      9
#define MOTOR_RIGHT_PWM     10
#define MOTOR_LEFT_DIR      11
#define MOTOR_RIGHT_DIR     12

bool dustbin_init(SmartDustbin* dustbin) {
    if (!dustbin) return false;

    memset(dustbin, 0, sizeof(SmartDustbin));

    // Initialize sensors
    ultrasonic_init(&dustbin->front_sensor, FRONT_TRIGGER_PIN, FRONT_ECHO_PIN);
    ultrasonic_init(&dustbin->left_sensor, LEFT_TRIGGER_PIN, LEFT_ECHO_PIN);
    ultrasonic_init(&dustbin->right_sensor, RIGHT_TRIGGER_PIN, RIGHT_ECHO_PIN);

    // Initialize motors
    motor_init(&dustbin->motors,
               MOTOR_LEFT_PWM, MOTOR_RIGHT_PWM,
               MOTOR_LEFT_DIR, MOTOR_RIGHT_DIR);

    // Initialize obstacle avoidance system
    obstacle_system_init(&dustbin->obstacle_system,
                        &dustbin->front_sensor,
                        &dustbin->left_sensor,
                        &dustbin->right_sensor,
                        &dustbin->motors);

    // Initialize state machine
    state_machine_init(&dustbin->state_machine, &dustbin->obstacle_system);

    // System configuration
    dustbin->initialized = true;
    dustbin->runtime_ms = 0;
    dustbin->last_update_ms = GET_TIME_MS();
    dustbin->update_interval_ms = 50;  // 50ms update interval (20Hz)
    dustbin->sensor_error_count = 0;

    return true;
}

void dustbin_update(SmartDustbin* dustbin) {
    if (!dustbin || !dustbin->initialized) return;

    uint32_t current_time = GET_TIME_MS();

    // Check if enough time has passed for update
    if (current_time - dustbin->last_update_ms < dustbin->update_interval_ms) {
        return;
    }

    dustbin->runtime_ms = current_time;
    dustbin->last_update_ms = current_time;

    // Update state machine (which updates sensors and processes events)
    state_machine_update(&dustbin->state_machine);

    // Monitor for sensor errors
    if (dustbin->obstacle_system.obstacle_data.front_distance_cm < 0) {
        dustbin->sensor_error_count++;
        if (dustbin->sensor_error_count > 5) {
            state_machine_process_event(&dustbin->state_machine, EVENT_SENSOR_ERROR);
            dustbin->sensor_error_count = 0;
        }
    } else {
        dustbin->sensor_error_count = 0;
    }
}

void dustbin_start(SmartDustbin* dustbin) {
    if (!dustbin || !dustbin->initialized) return;
    state_machine_start(&dustbin->state_machine);
}

void dustbin_stop(SmartDustbin* dustbin) {
    if (!dustbin || !dustbin->initialized) return;
    state_machine_stop(&dustbin->state_machine);
}

void dustbin_emergency_stop(SmartDustbin* dustbin) {
    if (!dustbin || !dustbin->initialized) return;
    if (dustbin->motors.is_moving) {
        motor_stop(&dustbin->motors);
    }
    state_machine_process_event(&dustbin->state_machine, EVENT_EMERGENCY_STOP);
}

bool dustbin_is_running(SmartDustbin* dustbin) {
    if (!dustbin) return false;
    return state_machine_is_moving(&dustbin->state_machine);
}

SystemState dustbin_get_state(SmartDustbin* dustbin) {
    if (!dustbin) return STATE_IDLE;
    return state_machine_get_state(&dustbin->state_machine);
}

ObstacleData dustbin_get_obstacle_data(SmartDustbin* dustbin) {
    ObstacleData empty = {0};
    if (!dustbin) return empty;
    return obstacle_system_get_data(&dustbin->obstacle_system);
}

void dustbin_configure_thresholds(SmartDustbin* dustbin,
                                   float critical_cm,
                                   float warning_cm,
                                   float safe_turn_cm) {
    if (!dustbin) return;
    obstacle_system_set_thresholds(&dustbin->obstacle_system,
                                  critical_cm,
                                  warning_cm,
                                  safe_turn_cm);
}

void dustbin_set_speed(SmartDustbin* dustbin, uint8_t speed) {
    if (!dustbin || speed > 255) return;
    dustbin->obstacle_system.movement_speed = speed;
}

uint32_t dustbin_get_runtime(SmartDustbin* dustbin) {
    if (!dustbin) return 0;
    return dustbin->runtime_ms;
}

void dustbin_reset(SmartDustbin* dustbin) {
    if (!dustbin) return;
    state_machine_reset(&dustbin->state_machine);
    dustbin->sensor_error_count = 0;
    dustbin->runtime_ms = 0;
}

void dustbin_print_status(SmartDustbin* dustbin) {
    if (!dustbin) return;

#ifdef ARDUINO
    Serial.println("\n=== Smart Dustbin Status ===");
    Serial.print("State: ");
    Serial.println(state_machine_get_state_name(dustbin->state_machine.current_state));
    Serial.print("Running: ");
    Serial.println(dustbin_is_running(dustbin) ? "Yes" : "No");
    Serial.print("Runtime: ");
    Serial.print(dustbin->runtime_ms);
    Serial.println("ms");

    Serial.println("\n--- Obstacle Data ---");
    Serial.print("Front Distance: ");
    Serial.print(dustbin->obstacle_system.obstacle_data.front_distance_cm);
    Serial.println("cm");
    Serial.print("Left Distance: ");
    Serial.print(dustbin->obstacle_system.obstacle_data.left_distance_cm);
    Serial.println("cm");
    Serial.print("Right Distance: ");
    Serial.print(dustbin->obstacle_system.obstacle_data.right_distance_cm);
    Serial.println("cm");
    Serial.print("Obstacle Type: ");
    switch (dustbin->obstacle_system.obstacle_data.detected_obstacle) {
        case OBSTACLE_NONE:     Serial.println("NONE"); break;
        case OBSTACLE_FRONT:    Serial.println("FRONT"); break;
        case OBSTACLE_LEFT:     Serial.println("LEFT"); break;
        case OBSTACLE_RIGHT:    Serial.println("RIGHT"); break;
        case OBSTACLE_CRITICAL: Serial.println("CRITICAL"); break;
        default:                Serial.println("UNKNOWN");
    }

    Serial.println("\n--- Motor Status ---");
    Serial.print("Speed: ");
    Serial.println(dustbin->motors.current_speed);
    Serial.print("Direction: ");
    switch (dustbin->motors.current_direction) {
        case MOTOR_FORWARD:  Serial.println("FORWARD"); break;
        case MOTOR_BACKWARD: Serial.println("BACKWARD"); break;
        case MOTOR_LEFT:     Serial.println("LEFT"); break;
        case MOTOR_RIGHT:    Serial.println("RIGHT"); break;
        case MOTOR_STOP:     Serial.println("STOP"); break;
        default:             Serial.println("UNKNOWN");
    }
    Serial.print("Sensor Errors: ");
    Serial.println(dustbin->sensor_error_count);
    Serial.println("============================\n");
#endif
}

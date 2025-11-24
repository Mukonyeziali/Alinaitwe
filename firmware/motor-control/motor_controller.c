#include "motor_controller.h"

#ifdef ARDUINO
#include <Arduino.h>

void motor_init(MotorController* controller, uint8_t pwm_left, uint8_t pwm_right,
                uint8_t dir_left, uint8_t dir_right) {
    if (!controller) return;

    controller->pwm_pin_left = pwm_left;
    controller->pwm_pin_right = pwm_right;
    controller->dir_pin_left = dir_left;
    controller->dir_pin_right = dir_right;
    controller->current_speed = 0;
    controller->current_direction = MOTOR_STOP;
    controller->is_moving = false;

    // Setup pins
    pinMode(pwm_left, OUTPUT);
    pinMode(pwm_right, OUTPUT);
    pinMode(dir_left, OUTPUT);
    pinMode(dir_right, OUTPUT);

    // Initialize to stopped state
    analogWrite(pwm_left, 0);
    analogWrite(pwm_right, 0);
    digitalWrite(dir_left, LOW);
    digitalWrite(dir_right, LOW);
}

void motor_move(MotorController* controller, MotorDirection direction, uint8_t speed) {
    if (!controller || speed > 255) return;

    controller->current_direction = direction;
    controller->current_speed = speed;

    switch (direction) {
        case MOTOR_FORWARD:
            digitalWrite(controller->dir_pin_left, HIGH);
            digitalWrite(controller->dir_pin_right, HIGH);
            analogWrite(controller->pwm_pin_left, speed);
            analogWrite(controller->pwm_pin_right, speed);
            controller->is_moving = true;
            break;

        case MOTOR_BACKWARD:
            digitalWrite(controller->dir_pin_left, LOW);
            digitalWrite(controller->dir_pin_right, LOW);
            analogWrite(controller->pwm_pin_left, speed);
            analogWrite(controller->pwm_pin_right, speed);
            controller->is_moving = true;
            break;

        case MOTOR_LEFT:
            // Left motor slow/stop, right motor forward
            digitalWrite(controller->dir_pin_left, HIGH);
            digitalWrite(controller->dir_pin_right, HIGH);
            analogWrite(controller->pwm_pin_left, speed / 2);
            analogWrite(controller->pwm_pin_right, speed);
            controller->is_moving = true;
            break;

        case MOTOR_RIGHT:
            // Right motor slow/stop, left motor forward
            digitalWrite(controller->dir_pin_left, HIGH);
            digitalWrite(controller->dir_pin_right, HIGH);
            analogWrite(controller->pwm_pin_left, speed);
            analogWrite(controller->pwm_pin_right, speed / 2);
            controller->is_moving = true;
            break;

        case MOTOR_STOP:
            motor_stop(controller);
            break;

        default:
            break;
    }
}

void motor_stop(MotorController* controller) {
    if (!controller) return;

    analogWrite(controller->pwm_pin_left, 0);
    analogWrite(controller->pwm_pin_right, 0);
    controller->current_speed = 0;
    controller->current_direction = MOTOR_STOP;
    controller->is_moving = false;
}

void motor_turn(MotorController* controller, int16_t angle_degrees, uint8_t speed) {
    if (!controller || speed > 255) return;

    if (angle_degrees > 0) {
        // Turn right
        motor_move(controller, MOTOR_RIGHT, speed);
    } else if (angle_degrees < 0) {
        // Turn left
        motor_move(controller, MOTOR_LEFT, speed);
    } else {
        // Stop if angle is 0
        motor_stop(controller);
    }

    // Calculate turn duration based on angle (simplified)
    // For 90 degrees at speed 200: approximately 500ms
    unsigned long turn_duration = (abs(angle_degrees) * 5) / (speed / 40);
    delay(turn_duration);
    motor_stop(controller);
}

void motor_move_forward(MotorController* controller, float distance_cm, uint8_t speed) {
    if (!controller || speed > 255) return;

    motor_move(controller, MOTOR_FORWARD, speed);

    // Calculate movement duration based on distance and speed
    // Simplified calculation: adjust based on your motor characteristics
    // For 100cm at speed 200: approximately 2000ms
    unsigned long move_duration = (distance_cm * 1000) / (speed / 100);
    delay(move_duration);
    motor_stop(controller);
}

uint8_t motor_get_speed(MotorController* controller) {
    if (!controller) return 0;
    return controller->current_speed;
}

MotorDirection motor_get_direction(MotorController* controller) {
    if (!controller) return MOTOR_STOP;
    return controller->current_direction;
}

bool motor_is_moving(MotorController* controller) {
    if (!controller) return false;
    return controller->is_moving;
}

#endif // ARDUINO

// Generic C implementation (for testing)
#ifdef GENERIC_PLATFORM

void motor_init(MotorController* controller, uint8_t pwm_left, uint8_t pwm_right,
                uint8_t dir_left, uint8_t dir_right) {
    if (!controller) return;
    controller->pwm_pin_left = pwm_left;
    controller->pwm_pin_right = pwm_right;
    controller->dir_pin_left = dir_left;
    controller->dir_pin_right = dir_right;
    controller->current_speed = 0;
    controller->current_direction = MOTOR_STOP;
    controller->is_moving = false;
}

void motor_move(MotorController* controller, MotorDirection direction, uint8_t speed) {
    if (!controller || speed > 255) return;
    controller->current_direction = direction;
    controller->current_speed = speed;
    controller->is_moving = (direction != MOTOR_STOP);
}

void motor_stop(MotorController* controller) {
    if (!controller) return;
    controller->current_speed = 0;
    controller->current_direction = MOTOR_STOP;
    controller->is_moving = false;
}

void motor_turn(MotorController* controller, int16_t angle_degrees, uint8_t speed) {
    if (!controller) return;
    if (angle_degrees > 0) {
        motor_move(controller, MOTOR_RIGHT, speed);
    } else if (angle_degrees < 0) {
        motor_move(controller, MOTOR_LEFT, speed);
    } else {
        motor_stop(controller);
    }
}

void motor_move_forward(MotorController* controller, float distance_cm, uint8_t speed) {
    if (!controller) return;
    motor_move(controller, MOTOR_FORWARD, speed);
}

uint8_t motor_get_speed(MotorController* controller) {
    return controller ? controller->current_speed : 0;
}

MotorDirection motor_get_direction(MotorController* controller) {
    return controller ? controller->current_direction : MOTOR_STOP;
}

bool motor_is_moving(MotorController* controller) {
    return controller ? controller->is_moving : false;
}

#endif // GENERIC_PLATFORM

#ifndef MOTOR_CONTROLLER_H
#define MOTOR_CONTROLLER_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file motor_controller.h
 * @brief Motor Control Module for Smart Dustbin Movement
 *
 * This module provides interface for controlling DC motors
 * used for moving the dustbin autonomously.
 */

typedef enum {
    MOTOR_FORWARD,
    MOTOR_BACKWARD,
    MOTOR_LEFT,
    MOTOR_RIGHT,
    MOTOR_STOP
} MotorDirection;

typedef struct {
    uint8_t pwm_pin_left;
    uint8_t pwm_pin_right;
    uint8_t dir_pin_left;
    uint8_t dir_pin_right;
    uint8_t current_speed; // 0-255
    MotorDirection current_direction;
    bool is_moving;
} MotorController;

/**
 * Initialize motor controller
 * @param controller: Pointer to motor controller structure
 * @param pwm_left: PWM pin for left motor
 * @param pwm_right: PWM pin for right motor
 * @param dir_left: Direction pin for left motor
 * @param dir_right: Direction pin for right motor
 */
void motor_init(MotorController* controller, uint8_t pwm_left, uint8_t pwm_right,
                uint8_t dir_left, uint8_t dir_right);

/**
 * Move motor in specified direction at given speed
 * @param controller: Pointer to motor controller
 * @param direction: Direction to move
 * @param speed: Speed value (0-255)
 */
void motor_move(MotorController* controller, MotorDirection direction, uint8_t speed);

/**
 * Stop all motors
 * @param controller: Pointer to motor controller
 */
void motor_stop(MotorController* controller);

/**
 * Execute turn with specified angle
 * @param controller: Pointer to motor controller
 * @param angle_degrees: Turn angle (positive = right, negative = left)
 * @param speed: Speed for turn
 */
void motor_turn(MotorController* controller, int16_t angle_degrees, uint8_t speed);

/**
 * Execute forward movement for specified distance
 * @param controller: Pointer to motor controller
 * @param distance_cm: Distance to move in centimeters
 * @param speed: Movement speed (0-255)
 */
void motor_move_forward(MotorController* controller, float distance_cm, uint8_t speed);

/**
 * Get current speed
 * @param controller: Pointer to motor controller
 * @return Current speed (0-255)
 */
uint8_t motor_get_speed(MotorController* controller);

/**
 * Get current direction
 * @param controller: Pointer to motor controller
 * @return Current direction
 */
MotorDirection motor_get_direction(MotorController* controller);

/**
 * Check if motors are moving
 * @param controller: Pointer to motor controller
 * @return true if moving
 */
bool motor_is_moving(MotorController* controller);

#endif // MOTOR_CONTROLLER_H

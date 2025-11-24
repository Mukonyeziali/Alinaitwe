/**
 * Motor Unit Test Sketch
 *
 * Tests motor control for:
 * - Direction control (forward, backward, left, right)
 * - Speed control (PWM 0-255)
 * - Motor balance (both motors move at same speed)
 * - Turning accuracy
 *
 * Run this sketch independently to verify motor hardware
 */

#include "../main/config.h"
#include "../motor-control/motor_controller.h"

MotorController motors;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n=== Motor Control Test Suite ===");
    Serial.println("Testing DC motor control");
    Serial.println("==================================\n");

    // Initialize motor controller
    motor_init(&motors, MOTOR_LEFT_PWM, MOTOR_RIGHT_PWM,
               MOTOR_LEFT_DIR, MOTOR_RIGHT_DIR);

    Serial.println("Motor controller initialized");
    Serial.println("WARNING: Make sure dustbin is clear of obstacles!");
    Serial.println("=====================================\n");

    print_motor_menu();
}

void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        handle_motor_command(cmd);
    }
    delay(100);
}

void print_motor_menu() {
    Serial.println("\n--- Motor Test Menu ---");
    Serial.println("1. Test direction control");
    Serial.println("2. Test speed control");
    Serial.println("3. Test motor balance");
    Serial.println("4. Test turning");
    Serial.println("5. Continuous movement test");
    Serial.println("6. Emergency stop test");
    Serial.println("7. Back to main menu");
    Serial.println("-----------------------");
    Serial.print("Enter choice (1-7): ");
}

void handle_motor_command(char cmd) {
    switch (cmd) {
        case '1':
            test_direction_control();
            break;
        case '2':
            test_speed_control();
            break;
        case '3':
            test_motor_balance();
            break;
        case '4':
            test_turning();
            break;
        case '5':
            continuous_movement_test();
            break;
        case '6':
            emergency_stop_test();
            break;
        case '7':
            return;
        case '\n':
        case '\r':
            break;
        default:
            Serial.println("Invalid option");
            print_motor_menu();
    }
    print_motor_menu();
}

/**
 * Test all directions
 */
void test_direction_control() {
    Serial.println("\n=== Direction Control Test ===");
    Serial.println("Testing all movement directions (3 sec each)\n");

    // Forward
    Serial.println(">> FORWARD");
    motor_move(&motors, MOTOR_FORWARD, 180);
    delay(3000);
    motor_stop(&motors);
    delay(500);

    // Backward
    Serial.println(">> BACKWARD");
    motor_move(&motors, MOTOR_BACKWARD, 180);
    delay(3000);
    motor_stop(&motors);
    delay(500);

    // Left
    Serial.println(">> LEFT TURN");
    motor_move(&motors, MOTOR_LEFT, 180);
    delay(3000);
    motor_stop(&motors);
    delay(500);

    // Right
    Serial.println(">> RIGHT TURN");
    motor_move(&motors, MOTOR_RIGHT, 180);
    delay(3000);
    motor_stop(&motors);
    delay(500);

    // Stop
    Serial.println(">> STOP");
    motor_stop(&motors);
    delay(1000);

    Serial.println("Direction test completed\n");
}

/**
 * Test speed control at different PWM values
 */
void test_speed_control() {
    Serial.println("\n=== Speed Control Test ===");
    Serial.println("Testing different motor speeds (5 sec each)\n");

    uint8_t speeds[] = {50, 100, 150, 200, 255};
    uint8_t num_speeds = 5;

    for (uint8_t i = 0; i < num_speeds; i++) {
        uint8_t speed = speeds[i];

        Serial.print("Testing speed ");
        Serial.print(speed);
        Serial.println("/255 (5 seconds)");

        motor_move(&motors, MOTOR_FORWARD, speed);
        delay(5000);
        motor_stop(&motors);

        Serial.print("  Distance traveled: ___ cm (measure with ruler)");
        Serial.print("  Actual speed: ");
        Serial.print((float)speed / 255.0 * 100.0, 1);
        Serial.println("%\n");

        delay(1000);
    }

    Serial.println("Speed test completed\n");
}

/**
 * Test motor balance (both motors should move at same speed)
 */
void test_motor_balance() {
    Serial.println("\n=== Motor Balance Test ===");
    Serial.println("Moving forward to check if motors are balanced");
    Serial.println("Motor should move straight without drifting\n");

    Serial.println("Starting forward movement (10 seconds)");
    motor_move(&motors, MOTOR_FORWARD, 180);
    delay(10000);
    motor_stop(&motors);

    Serial.println("\nDid the dustbin move straight? (y/n)");
    while (!Serial.available());
    char response = Serial.read();

    if (response == 'n' || response == 'N') {
        Serial.println("\nMotor balance adjustment needed!");
        Serial.println("The faster motor should be reduced in speed");
        Serial.println("Adjust PWM pins 9 and 10 values or motor mechanical alignment\n");
    } else {
        Serial.println("\nMotors are well balanced!\n");
    }
}

/**
 * Test turning accuracy
 */
void test_turning() {
    Serial.println("\n=== Turning Test ===");
    Serial.println("Test 90-degree turns\n");

    // Place marker at current position
    Serial.println("Mark current position on the floor");
    Serial.println("Press Enter to continue");
    while (!Serial.available());
    Serial.read();

    // Right 90 degree turn
    Serial.println("Executing 90-degree RIGHT turn");
    motor_turn(&motors, 90, 180);
    delay(500 * 90 / 45);  // Approximate time
    motor_stop(&motors);

    Serial.println("Did the dustbin rotate ~90 degrees? (y/n)");
    while (!Serial.available());
    char response = Serial.read();

    if (response == 'n' || response == 'N') {
        Serial.println("Adjust TURN_TIME_PER_DEGREE_MS in config.h");
    }

    // Left 90 degree turn
    Serial.println("\nExecuting 90-degree LEFT turn");
    motor_turn(&motors, -90, 180);
    delay(500 * 90 / 45);  // Approximate time
    motor_stop(&motors);

    Serial.println("Back to original position? (y/n)");
    while (!Serial.available());
    Serial.read();

    Serial.println("\nTurning test completed\n");
}

/**
 * Continuous movement test (30 seconds)
 */
void continuous_movement_test() {
    Serial.println("\n=== Continuous Movement Test ===");
    Serial.println("Running for 30 seconds with obstacle detection simulation\n");

    uint32_t start_time = millis();
    uint32_t duration = 30000;  // 30 seconds
    bool moving = true;

    while (millis() - start_time < duration) {
        if (moving) {
            Serial.println("Moving forward...");
            motor_move(&motors, MOTOR_FORWARD, 180);
            delay(5000);
        } else {
            Serial.println("Avoiding obstacle...");
            motor_stop(&motors);
            delay(1000);
            motor_move(&motors, MOTOR_BACKWARD, 180);
            delay(2000);
            motor_stop(&motors);
            motor_move(&motors, MOTOR_RIGHT, 180);
            delay(2000);
            motor_stop(&motors);
        }

        moving = !moving;

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    motor_stop(&motors);
    Serial.println("\nContinuous test completed\n");
}

/**
 * Emergency stop test
 */
void emergency_stop_test() {
    Serial.println("\n=== Emergency Stop Test ===");
    Serial.println("Motor starts, then emergency stop is triggered\n");

    Serial.println("Starting motors at full speed");
    motor_move(&motors, MOTOR_FORWARD, 255);
    delay(3000);

    Serial.println("EMERGENCY STOP!");
    motor_stop(&motors);

    Serial.println("Motors should be off now (verify physically)");
    Serial.println("Press Enter to continue");
    while (!Serial.available());
    Serial.read();

    Serial.println("Emergency stop test completed\n");
}

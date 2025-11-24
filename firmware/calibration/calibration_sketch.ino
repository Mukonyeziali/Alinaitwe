/**
 * Smart Dustbin Calibration Sketch
 *
 * This sketch provides interactive calibration tools for:
 * 1. Ultrasonic sensor distance readings
 * 2. Motor speed and direction
 * 3. Motor turning angles
 * 4. System thresholds
 *
 * Upload this sketch to calibrate your hardware before running
 * the main dustbin_sketch.ino
 */

#include "../main/config.h"
#include "../sensor-drivers/ultrasonic_sensor.h"
#include "../motor-control/motor_controller.h"

// Calibration structures
UltrasonicSensor front_sensor, left_sensor, right_sensor;
MotorController motors;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n=== Smart Dustbin Calibration Tool ===");
    Serial.println("This tool helps you calibrate sensors and motors");
    Serial.println("=====================================\n");

    // Initialize sensors
    ultrasonic_init(&front_sensor, FRONT_TRIGGER_PIN, FRONT_ECHO_PIN);
    ultrasonic_init(&left_sensor, LEFT_TRIGGER_PIN, LEFT_ECHO_PIN);
    ultrasonic_init(&right_sensor, RIGHT_TRIGGER_PIN, RIGHT_ECHO_PIN);

    // Initialize motor controller
    motor_init(&motors, MOTOR_LEFT_PWM, MOTOR_RIGHT_PWM,
               MOTOR_LEFT_DIR, MOTOR_RIGHT_DIR);

    print_menu();
}

void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        handle_command(cmd);
    }
    delay(100);
}

/**
 * Print main menu
 */
void print_menu() {
    Serial.println("\n--- Calibration Menu ---");
    Serial.println("1. Test ultrasonic sensors");
    Serial.println("2. Test motor movement");
    Serial.println("3. Calibrate motor speed");
    Serial.println("4. Calibrate turning angle");
    Serial.println("5. Set distance thresholds");
    Serial.println("6. System info");
    Serial.println("7. Exit calibration");
    Serial.println("------------------------");
    Serial.print("Enter choice (1-7): ");
}

/**
 * Handle menu commands
 */
void handle_command(char cmd) {
    switch (cmd) {
        case '1':
            test_ultrasonic_sensors();
            break;
        case '2':
            test_motor_movement();
            break;
        case '3':
            calibrate_motor_speed();
            break;
        case '4':
            calibrate_turning_angle();
            break;
        case '5':
            set_distance_thresholds();
            break;
        case '6':
            print_system_info();
            break;
        case '7':
            Serial.println("Exiting calibration. Upload dustbin_sketch.ino to continue.");
            while (1) {
                delay(1000);  // Halt
            }
            break;
        case '\n':
        case '\r':
            // Ignore newlines
            break;
        default:
            Serial.print("Invalid option: ");
            Serial.println(cmd);
            print_menu();
            break;
    }
}

/**
 * Test all ultrasonic sensors
 */
void test_ultrasonic_sensors() {
    Serial.println("\n=== Ultrasonic Sensor Test ===");
    Serial.println("Place objects at various distances and observe readings");
    Serial.println("Press Ctrl+C to stop test\n");

    uint32_t start_time = millis();
    uint32_t duration = 30000;  // Run for 30 seconds

    while (millis() - start_time < duration) {
        float front_dist = ultrasonic_read_distance(&front_sensor);
        float left_dist = ultrasonic_read_distance(&left_sensor);
        float right_dist = ultrasonic_read_distance(&right_sensor);

        Serial.print("Front: ");
        Serial.print(front_dist);
        Serial.print(" cm | Left: ");
        Serial.print(left_dist);
        Serial.print(" cm | Right: ");
        Serial.print(right_dist);
        Serial.println(" cm");

        delay(500);

        if (Serial.available() > 0) {
            Serial.read();  // Clear buffer
            break;
        }
    }

    Serial.println("\nSensor test complete");
    print_menu();
}

/**
 * Test motor movement directions
 */
void test_motor_movement() {
    Serial.println("\n=== Motor Movement Test ===");
    Serial.println("Testing basic motor movements (5 seconds each)");
    Serial.println("Make sure the area around dustbin is clear!\n");

    uint32_t test_duration = 5000;
    uint8_t speed = 180;  // Medium speed

    // Test Forward
    Serial.println(">> Testing FORWARD movement...");
    motor_move(&motors, MOTOR_FORWARD, speed);
    delay(test_duration);
    motor_stop(&motors);
    delay(500);

    // Test Backward
    Serial.println(">> Testing BACKWARD movement...");
    motor_move(&motors, MOTOR_BACKWARD, speed);
    delay(test_duration);
    motor_stop(&motors);
    delay(500);

    // Test Left turn
    Serial.println(">> Testing LEFT turn...");
    motor_move(&motors, MOTOR_LEFT, speed);
    delay(test_duration);
    motor_stop(&motors);
    delay(500);

    // Test Right turn
    Serial.println(">> Testing RIGHT turn...");
    motor_move(&motors, MOTOR_RIGHT, speed);
    delay(test_duration);
    motor_stop(&motors);
    delay(500);

    // Test Stop
    Serial.println(">> Testing STOP (motors should be off)...");
    motor_stop(&motors);
    delay(1000);

    Serial.println("\nMotor test complete");
    print_menu();
}

/**
 * Calibrate motor speed at different PWM values
 */
void calibrate_motor_speed() {
    Serial.println("\n=== Motor Speed Calibration ===");
    Serial.println("Testing motor speed at different PWM values");
    Serial.println("Measure distance traveled in 5 seconds");
    Serial.println("Clear area around dustbin!\n");

    uint8_t speeds[] = {100, 150, 180, 200, 220, 255};
    uint32_t test_duration = 5000;

    for (int i = 0; i < 6; i++) {
        uint8_t speed = speeds[i];

        Serial.print("Testing speed ");
        Serial.print(speed);
        Serial.println("/255 for 5 seconds...");
        Serial.println("Measure distance traveled (cm):");

        motor_move(&motors, MOTOR_FORWARD, speed);
        delay(test_duration);
        motor_stop(&motors);

        Serial.print("Distance traveled: ");
        Serial.println(" cm (enter value and press Enter)");

        // Wait for user input
        while (!Serial.available());
        char input[10];
        int idx = 0;
        while (Serial.available()) {
            char c = Serial.read();
            if (c == '\n' || c == '\r') break;
            if (isDigit(c)) {
                input[idx++] = c;
            }
        }
        input[idx] = '\0';

        float distance = atof(input);
        float cm_per_ms = (distance > 0) ? (distance / test_duration) : 0;

        Serial.print("Speed ");
        Serial.print(speed);
        Serial.print(": ");
        Serial.print(cm_per_ms);
        Serial.println(" cm/ms");

        Serial.println("Update SPEED_TO_DISTANCE_RATIO in config.h if needed\n");
        delay(1000);
    }

    print_menu();
}

/**
 * Calibrate motor turning angle
 */
void calibrate_turning_angle() {
    Serial.println("\n=== Motor Turning Angle Calibration ===");
    Serial.println("This helps calibrate the turning angle accuracy");
    Serial.println("Clear area around dustbin!\n");

    Serial.println("Testing 90-degree turn...");
    Serial.println("Press Enter to start 90-degree right turn");

    while (!Serial.available());
    Serial.read();

    motor_turn(&motors, 90, 180);
    delay(500 * 90 / 45);  // Approximate time based on config
    motor_stop(&motors);

    Serial.println("Mark where dustbin is now pointing");
    Serial.println("Original heading should be at 90 degrees from this point");
    Serial.println("Does it align? (y/n)");

    while (!Serial.available());
    char response = Serial.read();

    if (response == 'n' || response == 'N') {
        Serial.println("Adjust TURN_TIME_PER_DEGREE_MS in config.h");
        Serial.println("Increase if turn is less than 90 degrees");
        Serial.println("Decrease if turn is more than 90 degrees");
    } else {
        Serial.println("Turning calibration OK!");
    }

    print_menu();
}

/**
 * Set distance thresholds
 */
void set_distance_thresholds() {
    Serial.println("\n=== Set Distance Thresholds ===");
    Serial.println("Current thresholds from config.h:");
    Serial.print("  Critical: ");
    Serial.print(CRITICAL_DISTANCE_CM);
    Serial.println(" cm (immediate stop)");
    Serial.print("  Warning: ");
    Serial.print(WARNING_DISTANCE_CM);
    Serial.println(" cm (start turning)");
    Serial.print("  Safe Turn: ");
    Serial.print(SAFE_TURNING_DISTANCE_CM);
    Serial.println(" cm (safe while turning)");

    Serial.println("\nTo change, edit config.h and recompile");
    Serial.println("Values should follow: Critical < Warning < Safe Turn\n");

    print_menu();
}

/**
 * Print system information
 */
void print_system_info() {
    Serial.println("\n=== System Information ===");

    Serial.println("\nSensor Configuration:");
    Serial.print("  Front Sensor: Trigger=");
    Serial.print(FRONT_TRIGGER_PIN);
    Serial.print(", Echo=");
    Serial.println(FRONT_ECHO_PIN);

    Serial.print("  Left Sensor:  Trigger=");
    Serial.print(LEFT_TRIGGER_PIN);
    Serial.print(", Echo=");
    Serial.println(LEFT_ECHO_PIN);

    Serial.print("  Right Sensor: Trigger=");
    Serial.print(RIGHT_TRIGGER_PIN);
    Serial.print(", Echo=");
    Serial.println(RIGHT_ECHO_PIN);

    Serial.println("\nMotor Configuration:");
    Serial.print("  Left Motor:  PWM=");
    Serial.print(MOTOR_LEFT_PWM);
    Serial.print(", Dir=");
    Serial.println(MOTOR_LEFT_DIR);

    Serial.print("  Right Motor: PWM=");
    Serial.print(MOTOR_RIGHT_PWM);
    Serial.print(", Dir=");
    Serial.println(MOTOR_RIGHT_DIR);

    Serial.println("\nOperation Parameters:");
    Serial.print("  Default Speed: ");
    Serial.println(DEFAULT_MOVEMENT_SPEED);

    Serial.print("  Turn Angle: ");
    Serial.println(DEFAULT_TURN_ANGLE);

    Serial.print("  Sensor Update Rate: ");
    Serial.print(SENSOR_UPDATE_INTERVAL_MS);
    Serial.println(" ms");

    Serial.println("\nDistance Thresholds:");
    Serial.print("  Critical: ");
    Serial.print(CRITICAL_DISTANCE_CM);
    Serial.println(" cm");

    Serial.print("  Warning: ");
    Serial.print(WARNING_DISTANCE_CM);
    Serial.println(" cm");

    Serial.print("  Safe Turn: ");
    Serial.print(SAFE_TURNING_DISTANCE_CM);
    Serial.println(" cm");

    Serial.println("\nCalibration Constants:");
    Serial.print("  Speed/Distance Ratio: ");
    Serial.println(SPEED_TO_DISTANCE_RATIO);

    Serial.print("  Turn Time/Degree: ");
    Serial.println(TURN_TIME_PER_DEGREE_MS);

    Serial.print("  Sound Speed: ");
    Serial.println(ULTRASONIC_SPEED_CM_US);

    print_menu();
}

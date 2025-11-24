/**
 * Smart Dustbin with Obstacle Avoidance
 *
 * Main Arduino sketch demonstrating the integrated obstacle avoidance system
 * for the autonomous smart dustbin.
 *
 * This sketch initializes all sensors, motors, and the state machine,
 * then runs a continuous loop updating the system and handling movement.
 */

#include "dustbin_main.h"
#include "config.h"

// Global dustbin instance
SmartDustbin dustbin;
uint32_t last_status_print = 0;

void setup() {
    // Initialize serial communication for debugging
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n=== Smart Dustbin Initialization ===");

    // Initialize dustbin system
    if (!dustbin_init(&dustbin)) {
        Serial.println("ERROR: Failed to initialize dustbin system");
        while (1) {
            // Halt on initialization failure
            delay(1000);
        }
    }

    // Configure obstacle detection thresholds
    dustbin_configure_thresholds(&dustbin,
                                 CRITICAL_DISTANCE_CM,
                                 WARNING_DISTANCE_CM,
                                 SAFE_TURNING_DISTANCE_CM);

    // Set movement speed
    dustbin_set_speed(&dustbin, DEFAULT_MOVEMENT_SPEED);

    Serial.println("Dustbin system initialized successfully");
    Serial.println("Type 's' to start, 'x' to stop, 'r' to reset");
    Serial.println("====================================\n");
}

void loop() {
    // Update the dustbin system (main control loop)
    dustbin_update(&dustbin);

    // Handle serial commands for testing
    if (Serial.available() > 0) {
        char command = Serial.read();
        handle_serial_command(command);
    }

    // Print status periodically
    uint32_t current_time = millis();
    if (current_time - last_status_print > 2000) {
        last_status_print = current_time;
        dustbin_print_status(&dustbin);
    }
}

/**
 * Handle serial commands for system control
 */
void handle_serial_command(char cmd) {
    switch (cmd) {
        case 's':
        case 'S':
            Serial.println("Starting autonomous movement...");
            dustbin_start(&dustbin);
            break;

        case 'x':
        case 'X':
            Serial.println("Stopping autonomous movement...");
            dustbin_stop(&dustbin);
            break;

        case 'e':
        case 'E':
            Serial.println("EMERGENCY STOP!");
            dustbin_emergency_stop(&dustbin);
            break;

        case 'r':
        case 'R':
            Serial.println("Resetting system...");
            dustbin_reset(&dustbin);
            break;

        case 'c':
        case 'C':
            Serial.println("Current obstacle data:");
            print_obstacle_data();
            break;

        case 't':
        case 'T':
            Serial.println("Enter new critical distance (cm): ");
            // Read value from serial and update thresholds
            break;

        case 'h':
        case 'H':
            print_help();
            break;

        default:
            if (cmd == '\n' || cmd == '\r') {
                // Ignore newlines
                break;
            }
            Serial.print("Unknown command: ");
            Serial.println(cmd);
            print_help();
            break;
    }
}

/**
 * Print obstacle data to serial
 */
void print_obstacle_data() {
    ObstacleData data = dustbin_get_obstacle_data(&dustbin);

    Serial.print("  Front: ");
    Serial.print(data.front_distance_cm);
    Serial.println(" cm");

    Serial.print("  Left:  ");
    Serial.print(data.left_distance_cm);
    Serial.println(" cm");

    Serial.print("  Right: ");
    Serial.print(data.right_distance_cm);
    Serial.println(" cm");

    Serial.print("  Obstacle Type: ");
    switch (data.detected_obstacle) {
        case OBSTACLE_NONE:     Serial.println("NONE"); break;
        case OBSTACLE_FRONT:    Serial.println("FRONT"); break;
        case OBSTACLE_LEFT:     Serial.println("LEFT"); break;
        case OBSTACLE_RIGHT:    Serial.println("RIGHT"); break;
        case OBSTACLE_CRITICAL: Serial.println("CRITICAL"); break;
        default:                Serial.println("UNKNOWN");
    }
}

/**
 * Print command help menu
 */
void print_help() {
    Serial.println("\n=== Smart Dustbin Commands ===");
    Serial.println("s - Start autonomous movement");
    Serial.println("x - Stop autonomous movement");
    Serial.println("e - Emergency stop");
    Serial.println("r - Reset system");
    Serial.println("c - Show current obstacle data");
    Serial.println("t - Set distance thresholds");
    Serial.println("h - Show this help menu");
    Serial.println("==============================\n");
}

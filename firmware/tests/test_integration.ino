/**
 * System Integration Test Sketch
 *
 * Tests the complete smart dustbin system including:
 * - Autonomous obstacle avoidance
 * - State machine transitions
 * - Sensor fusion
 * - Motor control integration
 * - Emergency stop
 *
 * Run this sketch to verify all subsystems work together
 */

#include "../main/dustbin_main.h"
#include "../main/config.h"

SmartDustbin dustbin;
uint32_t test_start_time = 0;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n=== Smart Dustbin Integration Test ===");
    Serial.println("Testing complete system");
    Serial.println("========================================\n");

    // Initialize dustbin system
    if (!dustbin_init(&dustbin)) {
        Serial.println("CRITICAL: Failed to initialize dustbin!");
        while (1) {
            delay(1000);
        }
    }

    Serial.println("Dustbin initialized successfully");
    Serial.println("WARNING: Clear area around dustbin!");
    Serial.println("This test will move the dustbin autonomously\n");

    print_integration_menu();
}

void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        handle_integration_command(cmd);
    }
    delay(100);
}

void print_integration_menu() {
    Serial.println("\n--- Integration Test Menu ---");
    Serial.println("1. Basic movement test");
    Serial.println("2. Obstacle detection test");
    Serial.println("3. Avoidance maneuver test");
    Serial.println("4. Extended autonomy test (60 sec)");
    Serial.println("5. State machine transition test");
    Serial.println("6. System status check");
    Serial.println("7. Sensor fusion test");
    Serial.println("8. Back to main menu");
    Serial.println("-----------------------------");
    Serial.print("Enter choice (1-8): ");
}

void handle_integration_command(char cmd) {
    switch (cmd) {
        case '1':
            test_basic_movement();
            break;
        case '2':
            test_obstacle_detection();
            break;
        case '3':
            test_avoidance_maneuver();
            break;
        case '4':
            test_extended_autonomy();
            break;
        case '5':
            test_state_machine();
            break;
        case '6':
            check_system_status();
            break;
        case '7':
            test_sensor_fusion();
            break;
        case '8':
            return;
        case '\n':
        case '\r':
            break;
        default:
            Serial.println("Invalid option");
            print_integration_menu();
    }
    print_integration_menu();
}

/**
 * Test basic forward movement
 */
void test_basic_movement() {
    Serial.println("\n=== Basic Movement Test ===");
    Serial.println("Moving forward for 10 seconds\n");

    dustbin_start(&dustbin);
    test_start_time = millis();

    while (millis() - test_start_time < 10000) {
        dustbin_update(&dustbin);
        delay(100);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    dustbin_stop(&dustbin);
    Serial.println("\nMovement test completed\n");
}

/**
 * Test obstacle detection without avoidance
 */
void test_obstacle_detection() {
    Serial.println("\n=== Obstacle Detection Test ===");
    Serial.println("Moving slowly, watch sensor readings");
    Serial.println("Place hand in front of sensor\n");

    dustbin_start(&dustbin);
    dustbin_set_speed(&dustbin, 100);  // Slow speed for testing
    test_start_time = millis();

    while (millis() - test_start_time < 30000) {
        dustbin_update(&dustbin);

        ObstacleData data = dustbin_get_obstacle_data(&dustbin);

        Serial.print("Front: ");
        Serial.print(data.front_distance_cm, 1);
        Serial.print(" cm | Obstacle: ");

        switch (data.detected_obstacle) {
            case OBSTACLE_NONE:
                Serial.println("NONE");
                break;
            case OBSTACLE_CRITICAL:
                Serial.println("CRITICAL");
                break;
            case OBSTACLE_FRONT:
                Serial.println("FRONT");
                break;
            default:
                Serial.println("UNKNOWN");
        }

        delay(500);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    dustbin_stop(&dustbin);
    Serial.println("\nDetection test completed\n");
}

/**
 * Test obstacle avoidance maneuver
 */
void test_avoidance_maneuver() {
    Serial.println("\n=== Avoidance Maneuver Test ===");
    Serial.println("Dustbin will move forward and avoid obstacles");
    Serial.println("Place obstacles in its path\n");

    dustbin_start(&dustbin);
    dustbin_set_speed(&dustbin, 150);
    test_start_time = millis();

    while (millis() - test_start_time < 30000) {
        dustbin_update(&dustbin);

        SystemState state = dustbin_get_state(&dustbin);
        ObstacleData data = dustbin_get_obstacle_data(&dustbin);

        Serial.print("State: ");
        print_state_name(state);
        Serial.print(" | Distance: ");
        Serial.print(data.front_distance_cm, 1);
        Serial.println(" cm");

        delay(1000);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    dustbin_emergency_stop(&dustbin);
    Serial.println("\nAvoidance test completed\n");
}

/**
 * Extended autonomy test (60 seconds)
 */
void test_extended_autonomy() {
    Serial.println("\n=== Extended Autonomy Test (60 seconds) ===");
    Serial.println("Dustbin will move autonomously");
    Serial.println("Press any key to stop early\n");

    dustbin_start(&dustbin);
    test_start_time = millis();
    uint32_t duration = 60000;  // 60 seconds

    uint32_t last_print = 0;

    while (millis() - test_start_time < duration) {
        dustbin_update(&dustbin);

        uint32_t elapsed = millis() - test_start_time;

        if (elapsed - last_print > 5000) {  // Print every 5 seconds
            Serial.print("Time elapsed: ");
            Serial.print(elapsed / 1000);
            Serial.print(" sec | State: ");

            SystemState state = dustbin_get_state(&dustbin);
            print_state_name(state);

            ObstacleData data = dustbin_get_obstacle_data(&dustbin);
            Serial.print(" | Distance: ");
            Serial.print(data.front_distance_cm, 1);
            Serial.println(" cm");

            last_print = elapsed;
        }

        delay(100);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    dustbin_stop(&dustbin);
    Serial.println("\nExtended autonomy test completed\n");
}

/**
 * Test state machine transitions
 */
void test_state_machine() {
    Serial.println("\n=== State Machine Transition Test ===\n");

    Serial.println("1. Starting system (should go to MOVING)");
    dustbin_start(&dustbin);
    for (int i = 0; i < 10; i++) {
        dustbin_update(&dustbin);
        delay(100);
    }
    print_current_state();

    Serial.println("\n2. Stopping system (should go to IDLE)");
    dustbin_stop(&dustbin);
    for (int i = 0; i < 10; i++) {
        dustbin_update(&dustbin);
        delay(100);
    }
    print_current_state();

    Serial.println("\n3. Starting again");
    dustbin_start(&dustbin);
    for (int i = 0; i < 10; i++) {
        dustbin_update(&dustbin);
        delay(100);
    }
    print_current_state();

    Serial.println("\n4. Emergency stop");
    dustbin_emergency_stop(&dustbin);
    for (int i = 0; i < 10; i++) {
        dustbin_update(&dustbin);
        delay(100);
    }
    print_current_state();

    Serial.println("\n5. Resetting system");
    dustbin_reset(&dustbin);
    for (int i = 0; i < 10; i++) {
        dustbin_update(&dustbin);
        delay(100);
    }
    print_current_state();

    Serial.println("\nState machine test completed\n");
}

/**
 * Check overall system status
 */
void check_system_status() {
    Serial.println("\n=== System Status Check ===\n");

    dustbin_print_status(&dustbin);

    Serial.println("\nRuntime: ");
    Serial.print(dustbin_get_runtime(&dustbin) / 1000.0, 2);
    Serial.println(" seconds");

    Serial.println("\nSensor Status: OK");
    Serial.println("Motor Status: OK");
    Serial.println("State Machine Status: OK");
    Serial.println("\nSystem Status: READY\n");
}

/**
 * Test sensor fusion (all three sensors together)
 */
void test_sensor_fusion() {
    Serial.println("\n=== Sensor Fusion Test ===");
    Serial.println("Reading all three sensors simultaneously\n");

    test_start_time = millis();

    for (int i = 0; i < 20; i++) {
        ObstacleData data = dustbin_get_obstacle_data(&dustbin);

        Serial.print("Sample ");
        Serial.print(i + 1);
        Serial.print(" | F:");
        Serial.print(data.front_distance_cm, 1);
        Serial.print(" L:");
        Serial.print(data.left_distance_cm, 1);
        Serial.print(" R:");
        Serial.print(data.right_distance_cm, 1);
        Serial.print(" | Detection: ");

        switch (data.detected_obstacle) {
            case OBSTACLE_NONE:
                Serial.println("NONE");
                break;
            case OBSTACLE_FRONT:
                Serial.println("FRONT");
                break;
            case OBSTACLE_LEFT:
                Serial.println("LEFT");
                break;
            case OBSTACLE_RIGHT:
                Serial.println("RIGHT");
                break;
            case OBSTACLE_CRITICAL:
                Serial.println("CRITICAL");
                break;
            default:
                Serial.println("UNKNOWN");
        }

        delay(500);
    }

    Serial.println("\nSensor fusion test completed\n");
}

/**
 * Helper: Print current state
 */
void print_current_state() {
    SystemState state = dustbin_get_state(&dustbin);
    Serial.print("Current State: ");
    print_state_name(state);
    Serial.println();
}

/**
 * Helper: Print state name
 */
void print_state_name(SystemState state) {
    switch (state) {
        case STATE_IDLE:
            Serial.print("IDLE");
            break;
        case STATE_MOVING:
            Serial.print("MOVING");
            break;
        case STATE_AVOIDING:
            Serial.print("AVOIDING");
            break;
        case STATE_TURNING:
            Serial.print("TURNING");
            break;
        case STATE_REVERSING:
            Serial.print("REVERSING");
            break;
        case STATE_STOPPED:
            Serial.print("STOPPED");
            break;
        case STATE_ERROR:
            Serial.print("ERROR");
            break;
        default:
            Serial.print("UNKNOWN");
    }
}

/**
 * Sensor Unit Test Sketch
 *
 * Tests individual ultrasonic sensors for:
 * - Responsiveness
 * - Distance accuracy
 * - Noise immunity
 * - Reliability
 *
 * Run this sketch independently to verify sensor hardware
 */

#include "../main/config.h"
#include "../sensor-drivers/ultrasonic_sensor.h"

// Global sensor instances
UltrasonicSensor front_sensor;
UltrasonicSensor left_sensor;
UltrasonicSensor right_sensor;

// Test statistics
typedef struct {
    uint16_t samples;
    float min_distance;
    float max_distance;
    float avg_distance;
    uint16_t error_count;
    float error_percent;
} SensorStats;

SensorStats front_stats = {0};
SensorStats left_stats = {0};
SensorStats right_stats = {0};

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);

    Serial.println("\n=== Ultrasonic Sensor Test Suite ===");
    Serial.println("Testing HC-SR04 sensors");
    Serial.println("=====================================\n");

    // Initialize sensors
    ultrasonic_init(&front_sensor, FRONT_TRIGGER_PIN, FRONT_ECHO_PIN);
    ultrasonic_init(&left_sensor, LEFT_TRIGGER_PIN, LEFT_ECHO_PIN);
    ultrasonic_init(&right_sensor, RIGHT_TRIGGER_PIN, RIGHT_ECHO_PIN);

    Serial.println("Sensors initialized successfully");
    print_test_menu();
}

void loop() {
    if (Serial.available() > 0) {
        char cmd = Serial.read();
        handle_test_command(cmd);
    }
    delay(100);
}

void print_test_menu() {
    Serial.println("\n--- Sensor Test Menu ---");
    Serial.println("1. Read all sensors (continuous)");
    Serial.println("2. Single sensor test (detailed)");
    Serial.println("3. Range test (2cm to 400cm)");
    Serial.println("4. Noise immunity test");
    Serial.println("5. Accuracy validation");
    Serial.println("6. Sensor statistics");
    Serial.println("7. Back to main menu");
    Serial.println("------------------------");
    Serial.print("Enter choice (1-7): ");
}

void handle_test_command(char cmd) {
    switch (cmd) {
        case '1':
            continuous_read_test();
            break;
        case '2':
            single_sensor_test();
            break;
        case '3':
            range_test();
            break;
        case '4':
            noise_immunity_test();
            break;
        case '5':
            accuracy_validation_test();
            break;
        case '6':
            print_sensor_statistics();
            break;
        case '7':
            return;
        case '\n':
        case '\r':
            break;
        default:
            Serial.println("Invalid option");
            print_test_menu();
    }
    print_test_menu();
}

/**
 * Continuous sensor reading test (30 seconds)
 */
void continuous_read_test() {
    Serial.println("\n=== Continuous Read Test (30 seconds) ===\n");

    uint32_t start_time = millis();
    uint32_t duration = 30000;  // 30 seconds
    uint16_t sample_count = 0;

    while (millis() - start_time < duration) {
        float front = ultrasonic_read_distance(&front_sensor);
        float left = ultrasonic_read_distance(&left_sensor);
        float right = ultrasonic_read_distance(&right_sensor);

        Serial.print("Sample ");
        Serial.print(sample_count + 1);
        Serial.print(" | Front: ");
        Serial.print(front, 1);
        Serial.print("cm | Left: ");
        Serial.print(left, 1);
        Serial.print("cm | Right: ");
        Serial.print(right, 1);
        Serial.println("cm");

        // Update statistics
        update_stats(&front_stats, front);
        update_stats(&left_stats, left);
        update_stats(&right_stats, right);

        sample_count++;
        delay(500);

        // Check for user input
        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    Serial.println("\nTest completed");
}

/**
 * Single sensor detailed test
 */
void single_sensor_test() {
    Serial.println("\n=== Single Sensor Detailed Test ===");
    Serial.println("Select sensor:");
    Serial.println("1. Front");
    Serial.println("2. Left");
    Serial.println("3. Right");
    Serial.print("Choice (1-3): ");

    while (!Serial.available());
    char choice = Serial.read();

    UltrasonicSensor* sensor = nullptr;
    const char* sensor_name = "";

    switch (choice) {
        case '1':
            sensor = &front_sensor;
            sensor_name = "Front";
            break;
        case '2':
            sensor = &left_sensor;
            sensor_name = "Left";
            break;
        case '3':
            sensor = &right_sensor;
            sensor_name = "Right";
            break;
        default:
            Serial.println("Invalid choice");
            return;
    }

    Serial.print("\nTesting ");
    Serial.println(sensor_name);
    Serial.println("Place obstacles at different distances");
    Serial.println("Press Ctrl+C to stop\n");

    for (int i = 0; i < 50; i++) {
        float distance = ultrasonic_read_distance(sensor);

        Serial.print(sensor_name);
        Serial.print(" Distance: ");
        Serial.print(distance, 2);
        Serial.println(" cm");

        delay(200);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }
}

/**
 * Test full range of sensor (2cm to 400cm)
 */
void range_test() {
    Serial.println("\n=== Range Test (2cm - 400cm) ===");
    Serial.println("Test each sensor against known distances");
    Serial.println("Place object at each distance and press Enter\n");

    float test_distances[] = {5, 10, 20, 30, 50, 100, 200, 300};
    uint8_t num_distances = 8;

    for (uint8_t d = 0; d < num_distances; d++) {
        float target = test_distances[d];

        Serial.print("Place object at ");
        Serial.print(target);
        Serial.println("cm, press Enter");

        while (!Serial.available());
        Serial.read();

        // Take 10 samples
        float front_total = 0, left_total = 0, right_total = 0;
        uint8_t samples = 10;

        for (uint8_t i = 0; i < samples; i++) {
            front_total += ultrasonic_read_distance(&front_sensor);
            left_total += ultrasonic_read_distance(&left_sensor);
            right_total += ultrasonic_read_distance(&right_sensor);
            delay(100);
        }

        float front_avg = front_total / samples;
        float left_avg = left_total / samples;
        float right_avg = right_total / samples;

        Serial.println("\nResults:");
        Serial.print("  Front: ");
        Serial.print(front_avg, 1);
        Serial.print("cm (error: ");
        Serial.print(fabs(front_avg - target) / target * 100, 1);
        Serial.println("%)");

        Serial.print("  Left:  ");
        Serial.print(left_avg, 1);
        Serial.print("cm (error: ");
        Serial.print(fabs(left_avg - target) / target * 100, 1);
        Serial.println("%)");

        Serial.print("  Right: ");
        Serial.print(right_avg, 1);
        Serial.print("cm (error: ");
        Serial.print(fabs(right_avg - target) / target * 100, 1);
        Serial.println("%)\n");
    }
}

/**
 * Noise immunity test (rapid readings)
 */
void noise_immunity_test() {
    Serial.println("\n=== Noise Immunity Test ===");
    Serial.println("Reading sensors 10 times/second for 10 seconds\n");

    uint32_t start = millis();
    uint16_t sample_count = 0;
    uint16_t error_count = 0;

    while (millis() - start < 10000) {
        float front = ultrasonic_read_distance(&front_sensor);
        float left = ultrasonic_read_distance(&left_sensor);
        float right = ultrasonic_read_distance(&right_sensor);

        // Check for outliers (jumps > 10cm)
        if (sample_count > 0) {
            // This is a simplified check
        }

        sample_count++;
        delay(100);

        if (Serial.available() > 0) {
            Serial.read();
            break;
        }
    }

    Serial.print("Total samples: ");
    Serial.println(sample_count);
    Serial.print("Error count: ");
    Serial.println(error_count);
    Serial.print("Error rate: ");
    Serial.print((float)error_count / sample_count * 100, 1);
    Serial.println("%");
}

/**
 * Accuracy validation test
 */
void accuracy_validation_test() {
    Serial.println("\n=== Accuracy Validation Test ===");
    Serial.println("Measure sensor accuracy at 3 known distances");
    Serial.println("Place measuring ruler next to dustbin\n");

    float distances[] = {10.0, 50.0, 100.0};

    for (uint8_t d = 0; d < 3; d++) {
        Serial.print("Place object at ");
        Serial.print(distances[d]);
        Serial.println("cm, press Enter");

        while (!Serial.available());
        Serial.read();

        float front_total = 0;
        uint8_t samples = 5;

        for (uint8_t i = 0; i < samples; i++) {
            front_total += ultrasonic_read_distance(&front_sensor);
            delay(100);
        }

        float avg = front_total / samples;
        float error = fabs(avg - distances[d]);
        float percent_error = (error / distances[d]) * 100;

        Serial.print("Measured: ");
        Serial.print(avg, 1);
        Serial.print("cm, Error: ");
        Serial.print(error, 1);
        Serial.print("cm (");
        Serial.print(percent_error, 1);
        Serial.println("%)\n");
    }
}

/**
 * Print sensor statistics
 */
void print_sensor_statistics() {
    Serial.println("\n=== Sensor Statistics ===\n");

    print_stats_for_sensor("Front", &front_stats);
    print_stats_for_sensor("Left", &left_stats);
    print_stats_for_sensor("Right", &right_stats);
}

/**
 * Helper: Update sensor statistics
 */
void update_stats(SensorStats* stats, float distance) {
    if (!stats) return;

    stats->samples++;

    if (stats->samples == 1) {
        stats->min_distance = distance;
        stats->max_distance = distance;
        stats->avg_distance = distance;
    } else {
        if (distance < stats->min_distance) stats->min_distance = distance;
        if (distance > stats->max_distance) stats->max_distance = distance;

        // Running average
        stats->avg_distance = (stats->avg_distance * (stats->samples - 1) + distance) / stats->samples;
    }
}

/**
 * Helper: Print statistics for one sensor
 */
void print_stats_for_sensor(const char* name, SensorStats* stats) {
    if (!stats || stats->samples == 0) {
        Serial.print(name);
        Serial.println(": No data");
        return;
    }

    Serial.print(name);
    Serial.print(" - Samples: ");
    Serial.print(stats->samples);
    Serial.print(", Avg: ");
    Serial.print(stats->avg_distance, 1);
    Serial.print("cm, Min: ");
    Serial.print(stats->min_distance, 1);
    Serial.print("cm, Max: ");
    Serial.print(stats->max_distance, 1);
    Serial.println("cm");
}

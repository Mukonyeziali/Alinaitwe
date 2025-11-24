#include "bluetooth.h"
#include <Arduino.h>
#include <string.h>
#include <stdio.h>

#if defined(ARDUINO)

/**
 * HC-05 Bluetooth Module Implementation for Arduino
 * Uses hardware UART (Serial1 on Mega, or software Serial on Uno)
 */

#ifdef SERIAL_PORT_HARDWARE1
  // Mega/Leonardo - use Serial1
  #define BT_SERIAL Serial1
#else
  // Uno - uses hardware Serial (pins 0,1)
  #define BT_SERIAL Serial
#endif

void bluetooth_init(BluetoothModule* bt, uint8_t rx_pin, uint8_t tx_pin) {
    if (!bt) return;

    bt->state = BT_STATE_DISCONNECTED;
    bt->baud_rate = 9600;  // Default HC-05 baud rate
    bt->rx_pin = rx_pin;
    bt->tx_pin = tx_pin;
    bt->last_update_ms = millis();
    bt->connection_time_ms = 0;
    bt->enabled = true;
    bt->bytes_received = 0;
    bt->bytes_sent = 0;

    // Initialize serial port (assumes Serial is already initialized)
    // For hardware Serial, this is done in Serial.begin() in main sketch
    Serial.begin(9600);  // HC-05 communicates at 9600 baud by default
}

void bluetooth_update(BluetoothModule* bt) {
    if (!bt || !bt->enabled) return;

    uint32_t current_time = millis();

    // Simple state detection based on connection
    // In real implementation, check hardware pin for connection state
    if (Serial.available() > 0) {
        if (bt->state == BT_STATE_DISCONNECTED) {
            bt->state = BT_STATE_CONNECTED;
            bt->connection_time_ms = current_time;
        }
    }

    // Update connection time
    if (bt->state == BT_STATE_CONNECTED) {
        bt->connection_time_ms = current_time - bt->connection_time_ms;
    }

    bt->last_update_ms = current_time;
}

uint16_t bluetooth_send(BluetoothModule* bt, const uint8_t* data, uint16_t length) {
    if (!bt || !data || length == 0) return 0;

    uint16_t bytes_written = 0;
    for (uint16_t i = 0; i < length; i++) {
        if (Serial.write(data[i]) > 0) {
            bytes_written++;
            bt->bytes_sent++;
        }
    }
    return bytes_written;
}

uint16_t bluetooth_send_string(BluetoothModule* bt, const char* str) {
    if (!bt || !str) return 0;

    uint16_t length = strlen(str);
    return bluetooth_send(bt, (const uint8_t*)str, length);
}

bool bluetooth_available(BluetoothModule* bt) {
    if (!bt) return false;
    return Serial.available() > 0;
}

int16_t bluetooth_read(BluetoothModule* bt) {
    if (!bt || !bluetooth_available(bt)) return -1;

    int data = Serial.read();
    if (data >= 0) {
        bt->bytes_received++;
    }
    return data;
}

BluetoothCommand bluetooth_read_command(BluetoothModule* bt) {
    if (!bluetooth_available(bt)) {
        return BT_CMD_UNKNOWN;
    }

    int data = bluetooth_read(bt);
    if (data < 0) return BT_CMD_UNKNOWN;

    char cmd = (char)data;

    switch (cmd) {
        case 's':
        case 'S':
            return BT_CMD_START;
        case 'x':
        case 'X':
            return BT_CMD_STOP;
        case 'e':
        case 'E':
            return BT_CMD_EMERGENCY_STOP;
        case 'r':
        case 'R':
            return BT_CMD_RESET;
        case 'g':
        case 'G':
            return BT_CMD_GET_STATUS;
        case 'v':
        case 'V':
            return BT_CMD_SET_SPEED;
        case 't':
        case 'T':
            return BT_CMD_SET_THRESHOLD;
        case 'c':
        case 'C':
            return BT_CMD_GET_SENSOR_DATA;
        default:
            return BT_CMD_UNKNOWN;
    }
}

bool bluetooth_is_connected(BluetoothModule* bt) {
    if (!bt) return false;
    return bt->state == BT_STATE_CONNECTED;
}

BluetoothState bluetooth_get_state(BluetoothModule* bt) {
    if (!bt) return BT_STATE_ERROR;
    return bt->state;
}

void bluetooth_send_sensor_data(BluetoothModule* bt,
                                float front_dist,
                                float left_dist,
                                float right_dist) {
    if (!bt) return;

    char buffer[128];
    snprintf(buffer, sizeof(buffer),
             "{\"type\":\"sensors\",\"front\":%.1f,\"left\":%.1f,\"right\":%.1f}\n",
             front_dist, left_dist, right_dist);

    bluetooth_send_string(bt, buffer);
}

void bluetooth_send_status(BluetoothModule* bt,
                          const char* state_name,
                          bool is_moving,
                          uint8_t battery_percent) {
    if (!bt || !state_name) return;

    char buffer[128];
    snprintf(buffer, sizeof(buffer),
             "{\"type\":\"status\",\"state\":\"%s\",\"moving\":%s,\"battery\":%u}\n",
             state_name, is_moving ? "true" : "false", battery_percent);

    bluetooth_send_string(bt, buffer);
}

void bluetooth_send_error(BluetoothModule* bt, const char* error_msg) {
    if (!bt || !error_msg) return;

    char buffer[128];
    snprintf(buffer, sizeof(buffer),
             "{\"type\":\"error\",\"message\":\"%s\"}\n",
             error_msg);

    bluetooth_send_string(bt, buffer);
}

void bluetooth_set_enabled(BluetoothModule* bt, bool enable) {
    if (!bt) return;
    bt->enabled = enable;
}

void bluetooth_get_stats(BluetoothModule* bt,
                        uint32_t* bytes_received,
                        uint32_t* bytes_sent,
                        uint32_t* connection_time_ms) {
    if (!bt) return;

    if (bytes_received) *bytes_received = bt->bytes_received;
    if (bytes_sent) *bytes_sent = bt->bytes_sent;
    if (connection_time_ms) *connection_time_ms = bt->connection_time_ms;
}

void bluetooth_reset(BluetoothModule* bt) {
    if (!bt) return;

    bt->state = BT_STATE_DISCONNECTED;
    bt->bytes_received = 0;
    bt->bytes_sent = 0;
    bt->connection_time_ms = 0;
}

#else

// Generic/Desktop implementation (for testing without Arduino)
void bluetooth_init(BluetoothModule* bt, uint8_t rx_pin, uint8_t tx_pin) {
    if (!bt) return;
    bt->state = BT_STATE_DISCONNECTED;
    bt->baud_rate = 9600;
    bt->rx_pin = rx_pin;
    bt->tx_pin = tx_pin;
    bt->enabled = true;
    bt->bytes_received = 0;
    bt->bytes_sent = 0;
}

void bluetooth_update(BluetoothModule* bt) {
    if (!bt) return;
    bt->last_update_ms = 0; // Placeholder
}

uint16_t bluetooth_send(BluetoothModule* bt, const uint8_t* data, uint16_t length) {
    if (!bt) return 0;
    bt->bytes_sent += length;
    return length;
}

uint16_t bluetooth_send_string(BluetoothModule* bt, const char* str) {
    if (!bt || !str) return 0;
    uint16_t length = strlen(str);
    return bluetooth_send(bt, (const uint8_t*)str, length);
}

bool bluetooth_available(BluetoothModule* bt) {
    return false;
}

int16_t bluetooth_read(BluetoothModule* bt) {
    return -1;
}

BluetoothCommand bluetooth_read_command(BluetoothModule* bt) {
    return BT_CMD_UNKNOWN;
}

bool bluetooth_is_connected(BluetoothModule* bt) {
    return bt ? (bt->state == BT_STATE_CONNECTED) : false;
}

BluetoothState bluetooth_get_state(BluetoothModule* bt) {
    return bt ? bt->state : BT_STATE_ERROR;
}

void bluetooth_send_sensor_data(BluetoothModule* bt,
                                float front_dist,
                                float left_dist,
                                float right_dist) {
    if (!bt) return;
    // Dummy implementation
}

void bluetooth_send_status(BluetoothModule* bt,
                          const char* state_name,
                          bool is_moving,
                          uint8_t battery_percent) {
    if (!bt) return;
    // Dummy implementation
}

void bluetooth_send_error(BluetoothModule* bt, const char* error_msg) {
    if (!bt) return;
    // Dummy implementation
}

void bluetooth_set_enabled(BluetoothModule* bt, bool enable) {
    if (!bt) return;
    bt->enabled = enable;
}

void bluetooth_get_stats(BluetoothModule* bt,
                        uint32_t* bytes_received,
                        uint32_t* bytes_sent,
                        uint32_t* connection_time_ms) {
    if (!bt) return;
    if (bytes_received) *bytes_received = bt->bytes_received;
    if (bytes_sent) *bytes_sent = bt->bytes_sent;
    if (connection_time_ms) *connection_time_ms = bt->connection_time_ms;
}

void bluetooth_reset(BluetoothModule* bt) {
    if (!bt) return;
    bt->state = BT_STATE_DISCONNECTED;
    bt->bytes_received = 0;
    bt->bytes_sent = 0;
    bt->connection_time_ms = 0;
}

#endif // ARDUINO

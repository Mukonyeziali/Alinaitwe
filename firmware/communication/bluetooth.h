#ifndef BLUETOOTH_H
#define BLUETOOTH_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file bluetooth.h
 * @brief HC-05 Bluetooth Module Communication Interface
 *
 * Provides wireless communication with mobile devices and remote controllers
 * for the autonomous smart dustbin system.
 */

typedef enum {
    BT_STATE_DISCONNECTED,
    BT_STATE_CONNECTING,
    BT_STATE_CONNECTED,
    BT_STATE_ERROR
} BluetoothState;

typedef enum {
    BT_CMD_START,          // 's' - Start movement
    BT_CMD_STOP,           // 'x' - Stop movement
    BT_CMD_EMERGENCY_STOP, // 'e' - Emergency stop
    BT_CMD_RESET,          // 'r' - Reset system
    BT_CMD_GET_STATUS,     // 'g' - Get system status
    BT_CMD_SET_SPEED,      // 'v' - Set movement speed (0-255)
    BT_CMD_SET_THRESHOLD,  // 't' - Set distance threshold
    BT_CMD_GET_SENSOR_DATA,// 'c' - Get sensor data
    BT_CMD_UNKNOWN
} BluetoothCommand;

typedef struct {
    BluetoothState state;
    uint32_t baud_rate;
    uint8_t rx_pin;
    uint8_t tx_pin;
    uint32_t last_update_ms;
    uint32_t connection_time_ms;
    bool enabled;
    uint32_t bytes_received;
    uint32_t bytes_sent;
} BluetoothModule;

/**
 * Initialize Bluetooth module
 * @param bt: Pointer to Bluetooth module structure
 * @param rx_pin: RX pin (Arduino RX)
 * @param tx_pin: TX pin (Arduino TX)
 */
void bluetooth_init(BluetoothModule* bt, uint8_t rx_pin, uint8_t tx_pin);

/**
 * Update Bluetooth module (call in main loop)
 * @param bt: Pointer to Bluetooth module
 */
void bluetooth_update(BluetoothModule* bt);

/**
 * Send data via Bluetooth
 * @param bt: Pointer to Bluetooth module
 * @param data: Pointer to data buffer
 * @param length: Length of data in bytes
 * @return Number of bytes sent
 */
uint16_t bluetooth_send(BluetoothModule* bt, const uint8_t* data, uint16_t length);

/**
 * Send string via Bluetooth
 * @param bt: Pointer to Bluetooth module
 * @param str: Null-terminated string to send
 * @return Number of bytes sent
 */
uint16_t bluetooth_send_string(BluetoothModule* bt, const char* str);

/**
 * Check if data is available
 * @param bt: Pointer to Bluetooth module
 * @return true if data is available to read
 */
bool bluetooth_available(BluetoothModule* bt);

/**
 * Read single byte from Bluetooth
 * @param bt: Pointer to Bluetooth module
 * @return Data byte, or -1 if no data available
 */
int16_t bluetooth_read(BluetoothModule* bt);

/**
 * Read command from Bluetooth
 * @param bt: Pointer to Bluetooth module
 * @return Parsed command type
 */
BluetoothCommand bluetooth_read_command(BluetoothModule* bt);

/**
 * Check if connected
 * @param bt: Pointer to Bluetooth module
 * @return true if Bluetooth is connected
 */
bool bluetooth_is_connected(BluetoothModule* bt);

/**
 * Get current state
 * @param bt: Pointer to Bluetooth module
 * @return Current Bluetooth state
 */
BluetoothState bluetooth_get_state(BluetoothModule* bt);

/**
 * Send sensor data (JSON format)
 * @param bt: Pointer to Bluetooth module
 * @param front_dist: Front distance in cm
 * @param left_dist: Left distance in cm
 * @param right_dist: Right distance in cm
 */
void bluetooth_send_sensor_data(BluetoothModule* bt,
                                float front_dist,
                                float left_dist,
                                float right_dist);

/**
 * Send status update (JSON format)
 * @param bt: Pointer to Bluetooth module
 * @param state_name: Current system state
 * @param is_moving: Movement status
 * @param battery_percent: Battery percentage (0-100)
 */
void bluetooth_send_status(BluetoothModule* bt,
                          const char* state_name,
                          bool is_moving,
                          uint8_t battery_percent);

/**
 * Send error message
 * @param bt: Pointer to Bluetooth module
 * @param error_msg: Error message to send
 */
void bluetooth_send_error(BluetoothModule* bt, const char* error_msg);

/**
 * Enable/disable Bluetooth
 * @param bt: Pointer to Bluetooth module
 * @param enable: true to enable, false to disable
 */
void bluetooth_set_enabled(BluetoothModule* bt, bool enable);

/**
 * Get statistics
 * @param bt: Pointer to Bluetooth module
 * @param bytes_received: Pointer to receive byte count
 * @param bytes_sent: Pointer to send byte count
 * @param connection_time_ms: Pointer to connection duration
 */
void bluetooth_get_stats(BluetoothModule* bt,
                        uint32_t* bytes_received,
                        uint32_t* bytes_sent,
                        uint32_t* connection_time_ms);

/**
 * Reset Bluetooth module
 * @param bt: Pointer to Bluetooth module
 */
void bluetooth_reset(BluetoothModule* bt);

#endif // BLUETOOTH_H

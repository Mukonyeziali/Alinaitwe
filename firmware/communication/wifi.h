#ifndef WIFI_H
#define WIFI_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @file wifi.h
 * @brief WiFi Communication Interface (ESP8266/ESP32)
 *
 * Provides WiFi connectivity for the smart dustbin system,
 * enabling remote monitoring and control over network.
 */

typedef enum {
    WIFI_STATE_OFF,
    WIFI_STATE_SCANNING,
    WIFI_STATE_CONNECTING,
    WIFI_STATE_CONNECTED,
    WIFI_STATE_ERROR
} WiFiState;

typedef enum {
    WIFI_MODE_STATION,      // Connect to existing network
    WIFI_MODE_SOFT_AP,      // Create own access point
    WIFI_MODE_STATION_AP    // Both modes
} WiFiMode;

typedef struct {
    char ssid[32];
    char password[64];
    uint8_t signal_strength;  // 0-100 RSSI converted to percentage
    uint32_t ip_address;      // IPv4 in network byte order
} WiFiNetwork;

typedef struct {
    WiFiState state;
    WiFiMode mode;
    WiFiNetwork current_network;
    uint16_t server_port;
    bool enabled;
    uint32_t last_update_ms;
    uint32_t connection_time_ms;
    uint32_t bytes_received;
    uint32_t bytes_sent;
    uint8_t reconnect_attempts;
} WiFiModule;

/**
 * Initialize WiFi module
 * @param wifi: Pointer to WiFi module structure
 * @param mode: WiFi mode (Station/AP/Both)
 */
void wifi_init(WiFiModule* wifi, WiFiMode mode);

/**
 * Connect to network
 * @param wifi: Pointer to WiFi module
 * @param ssid: Network SSID
 * @param password: Network password
 * @return true if connection initiated
 */
bool wifi_connect(WiFiModule* wifi, const char* ssid, const char* password);

/**
 * Disconnect from network
 * @param wifi: Pointer to WiFi module
 * @return true if disconnection successful
 */
bool wifi_disconnect(WiFiModule* wifi);

/**
 * Create soft access point
 * @param wifi: Pointer to WiFi module
 * @param ssid: Access point SSID
 * @param password: Access point password
 * @return true if AP created
 */
bool wifi_create_ap(WiFiModule* wifi, const char* ssid, const char* password);

/**
 * Scan for available networks
 * @param wifi: Pointer to WiFi module
 * @param networks: Pointer to array of networks
 * @param max_networks: Maximum networks to find
 * @return Number of networks found
 */
uint8_t wifi_scan_networks(WiFiModule* wifi, WiFiNetwork* networks, uint8_t max_networks);

/**
 * Update WiFi module (call in main loop)
 * @param wifi: Pointer to WiFi module
 */
void wifi_update(WiFiModule* wifi);

/**
 * Check connection status
 * @param wifi: Pointer to WiFi module
 * @return true if connected
 */
bool wifi_is_connected(WiFiModule* wifi);

/**
 * Get current state
 * @param wifi: Pointer to WiFi module
 * @return Current WiFi state
 */
WiFiState wifi_get_state(WiFiModule* wifi);

/**
 * Get signal strength
 * @param wifi: Pointer to WiFi module
 * @return Signal strength (0-100)
 */
uint8_t wifi_get_signal_strength(WiFiModule* wifi);

/**
 * Get IP address
 * @param wifi: Pointer to WiFi module
 * @return IPv4 address as 32-bit integer
 */
uint32_t wifi_get_ip_address(WiFiModule* wifi);

/**
 * Start WebSocket server
 * @param wifi: Pointer to WiFi module
 * @param port: Server port
 * @return true if server started
 */
bool wifi_start_server(WiFiModule* wifi, uint16_t port);

/**
 * Stop WebSocket server
 * @param wifi: Pointer to WiFi module
 */
void wifi_stop_server(WiFiModule* wifi);

/**
 * Send data over WiFi
 * @param wifi: Pointer to WiFi module
 * @param data: Pointer to data buffer
 * @param length: Length of data
 * @return Bytes sent
 */
uint16_t wifi_send(WiFiModule* wifi, const uint8_t* data, uint16_t length);

/**
 * Send JSON status
 * @param wifi: Pointer to WiFi module
 * @param state_name: System state
 * @param is_moving: Movement status
 * @param battery_percent: Battery level
 */
void wifi_send_status(WiFiModule* wifi,
                      const char* state_name,
                      bool is_moving,
                      uint8_t battery_percent);

/**
 * Send sensor data over WiFi
 * @param wifi: Pointer to WiFi module
 * @param front_dist: Front distance
 * @param left_dist: Left distance
 * @param right_dist: Right distance
 */
void wifi_send_sensor_data(WiFiModule* wifi,
                          float front_dist,
                          float left_dist,
                          float right_dist);

/**
 * Enable/disable WiFi
 * @param wifi: Pointer to WiFi module
 * @param enable: true to enable
 */
void wifi_set_enabled(WiFiModule* wifi, bool enable);

/**
 * Get statistics
 * @param wifi: Pointer to WiFi module
 * @param bytes_received: Pointer to receive byte count
 * @param bytes_sent: Pointer to send byte count
 * @param connection_time_ms: Pointer to connection duration
 */
void wifi_get_stats(WiFiModule* wifi,
                   uint32_t* bytes_received,
                   uint32_t* bytes_sent,
                   uint32_t* connection_time_ms);

/**
 * Reset WiFi module
 * @param wifi: Pointer to WiFi module
 */
void wifi_reset(WiFiModule* wifi);

#endif // WIFI_H

/**
 * WifiManager.h
 *
 * Manages WiFi connectivity for the ESP32 device.
 * Handles connection, reconnection, and status monitoring.
 */

#ifndef WIFI_MANAGER_H
#define WIFI_MANAGER_H

#include <Arduino.h>
#include <WiFi.h>
#include "config.h"

class WifiManager {
public:
    /**
     * Constructor
     */
    WifiManager();

    /**
     * Initialize WiFi module
     * @return true if initialization successful
     */
    bool begin();

    /**
     * Connect to WiFi network
     * @param ssid WiFi network name
     * @param password WiFi password
     * @param timeoutMs Connection timeout in milliseconds
     * @return true if connected successfully
     */
    bool connect(const char* ssid, const char* password, uint32_t timeoutMs = WIFI_TIMEOUT_MS);

    /**
     * Check WiFi connection status and auto-reconnect if enabled
     * Call this regularly in the main loop
     */
    void checkConnection();

    /**
     * Disconnect from WiFi
     */
    void disconnect();

    /**
     * Check if WiFi is connected
     * @return true if connected
     */
    bool isConnected();

    /**
     * Get current WiFi RSSI (signal strength)
     * @return RSSI value in dBm
     */
    int getRSSI();

    /**
     * Get local IP address
     * @return IP address as String
     */
    String getLocalIP();

    /**
     * Get WiFi MAC address
     * @return MAC address as String
     */
    String getMacAddress();

    /**
     * Get connected SSID
     * @return SSID as String
     */
    String getSSID();

    /**
     * Get WiFi status as string for debugging
     * @return Status description
     */
    String getStatusString();

    /**
     * Enable or disable auto-reconnect
     * @param enable true to enable auto-reconnect
     */
    void setAutoReconnect(bool enable);

    /**
     * Set hostname for the device
     * @param hostname Device hostname
     */
    void setHostname(const char* hostname);

private:
    bool _autoReconnect;
    uint32_t _lastReconnectAttempt;
    uint32_t _reconnectInterval;
    uint8_t _retryCount;
    const char* _ssid;
    const char* _password;

    /**
     * Internal reconnection handler
     */
    void _handleReconnect();

    /**
     * Print connection info to serial
     */
    void _printConnectionInfo();
};

#endif // WIFI_MANAGER_H

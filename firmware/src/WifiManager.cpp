/**
 * WifiManager.cpp
 *
 * Implementation of WiFi management functionality.
 */

#include "WifiManager.h"

/**
 * Constructor
 */
WifiManager::WifiManager() {
    _autoReconnect = ENABLE_WIFI_AUTO_RECONNECT;
    _lastReconnectAttempt = 0;
    _reconnectInterval = WIFI_RECONNECT_INTERVAL;
    _retryCount = 0;
    _ssid = nullptr;
    _password = nullptr;
}

/**
 * Initialize WiFi module
 */
bool WifiManager::begin() {
    DEBUG_PRINTLN("╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║    WiFi Manager Initialization        ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    // Set WiFi mode to station (client)
    WiFi.mode(WIFI_STA);

    // Disable auto-reconnect initially (we'll handle it manually)
    WiFi.setAutoReconnect(false);

    // Set hostname
    WiFi.setHostname(DEVICE_NAME);

    DEBUG_PRINTLN("✓ WiFi module initialized");
    DEBUG_PRINTF("✓ Device Name: %s\n", DEVICE_NAME);
    DEBUG_PRINTF("✓ MAC Address: %s\n", WiFi.macAddress().c_str());

    return true;
}

/**
 * Connect to WiFi network
 */
bool WifiManager::connect(const char* ssid, const char* password, uint32_t timeoutMs) {
    _ssid = ssid;
    _password = password;

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║      Connecting to WiFi Network       ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("SSID: %s\n", ssid);

    // Disconnect if already connected
    if (WiFi.status() == WL_CONNECTED) {
        DEBUG_PRINTLN("Disconnecting from current network...");
        WiFi.disconnect();
        delay(100);
    }

    // Begin connection
    WiFi.begin(ssid, password);

    // Wait for connection with timeout
    uint32_t startTime = millis();
    uint8_t dots = 0;

    DEBUG_PRINT("Connecting");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        DEBUG_PRINT(".");
        dots++;

        if (dots % 10 == 0) {
            DEBUG_PRINTLN();
            DEBUG_PRINT("Still connecting");
        }

        // Check timeout
        if (millis() - startTime > timeoutMs) {
            DEBUG_PRINTLN("\n✗ WiFi connection timeout!");
            return false;
        }
    }

    DEBUG_PRINTLN();
    DEBUG_PRINTLN("✓ WiFi connected successfully!");

    _printConnectionInfo();
    _retryCount = 0; // Reset retry count on successful connection

    return true;
}

/**
 * Check WiFi connection and auto-reconnect if needed
 */
void WifiManager::checkConnection() {
    // If not auto-reconnect, just return
    if (!_autoReconnect) {
        return;
    }

    // If connected, reset retry count and return
    if (WiFi.status() == WL_CONNECTED) {
        if (_retryCount > 0) {
            DEBUG_PRINTLN("✓ WiFi reconnected successfully!");
            _retryCount = 0;
        }
        return;
    }

    // Connection lost - attempt reconnection
    uint32_t currentTime = millis();

    // Check if it's time to retry
    if (currentTime - _lastReconnectAttempt >= _reconnectInterval) {
        _lastReconnectAttempt = currentTime;
        _handleReconnect();
    }
}

/**
 * Handle WiFi reconnection
 */
void WifiManager::_handleReconnect() {
    _retryCount++;

    DEBUG_PRINTLN("\n⚠ WiFi connection lost!");
    DEBUG_PRINTF("Reconnection attempt #%d of %d\n", _retryCount, WIFI_MAX_RETRIES);

    if (_retryCount > WIFI_MAX_RETRIES) {
        DEBUG_PRINTLN("✗ Maximum reconnection attempts reached!");
        DEBUG_PRINTLN("Please check your WiFi network and restart the device.");
        // Could trigger a system reset here if desired
        // ESP.restart();
        return;
    }

    // Attempt reconnection
    WiFi.disconnect();
    delay(100);
    WiFi.begin(_ssid, _password);

    // Wait a bit for connection
    uint32_t startTime = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - startTime < 10000)) {
        delay(500);
        DEBUG_PRINT(".");
    }

    if (WiFi.status() == WL_CONNECTED) {
        DEBUG_PRINTLN("\n✓ Reconnected successfully!");
        _printConnectionInfo();
        _retryCount = 0;
    } else {
        DEBUG_PRINTLN("\n✗ Reconnection failed. Will retry...");
    }
}

/**
 * Disconnect from WiFi
 */
void WifiManager::disconnect() {
    DEBUG_PRINTLN("Disconnecting from WiFi...");
    WiFi.disconnect();
}

/**
 * Check if WiFi is connected
 */
bool WifiManager::isConnected() {
    return (WiFi.status() == WL_CONNECTED);
}

/**
 * Get WiFi signal strength (RSSI)
 */
int WifiManager::getRSSI() {
    return WiFi.RSSI();
}

/**
 * Get local IP address
 */
String WifiManager::getLocalIP() {
    return WiFi.localIP().toString();
}

/**
 * Get MAC address
 */
String WifiManager::getMacAddress() {
    return WiFi.macAddress();
}

/**
 * Get connected SSID
 */
String WifiManager::getSSID() {
    return WiFi.SSID();
}

/**
 * Get WiFi status as string
 */
String WifiManager::getStatusString() {
    switch (WiFi.status()) {
        case WL_IDLE_STATUS:
            return "Idle";
        case WL_NO_SSID_AVAIL:
            return "No SSID Available";
        case WL_SCAN_COMPLETED:
            return "Scan Completed";
        case WL_CONNECTED:
            return "Connected";
        case WL_CONNECT_FAILED:
            return "Connection Failed";
        case WL_CONNECTION_LOST:
            return "Connection Lost";
        case WL_DISCONNECTED:
            return "Disconnected";
        default:
            return "Unknown";
    }
}

/**
 * Enable/disable auto-reconnect
 */
void WifiManager::setAutoReconnect(bool enable) {
    _autoReconnect = enable;
    DEBUG_PRINTF("Auto-reconnect %s\n", enable ? "enabled" : "disabled");
}

/**
 * Set device hostname
 */
void WifiManager::setHostname(const char* hostname) {
    WiFi.setHostname(hostname);
    DEBUG_PRINTF("Hostname set to: %s\n", hostname);
}

/**
 * Print connection information
 */
void WifiManager::_printConnectionInfo() {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║     WiFi Connection Information       ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("SSID:       %s\n", WiFi.SSID().c_str());
    DEBUG_PRINTF("IP Address: %s\n", WiFi.localIP().toString().c_str());
    DEBUG_PRINTF("Gateway:    %s\n", WiFi.gatewayIP().toString().c_str());
    DEBUG_PRINTF("Subnet:     %s\n", WiFi.subnetMask().toString().c_str());
    DEBUG_PRINTF("DNS:        %s\n", WiFi.dnsIP().toString().c_str());
    DEBUG_PRINTF("RSSI:       %d dBm\n", WiFi.RSSI());
    DEBUG_PRINTF("Channel:    %d\n", WiFi.channel());
    DEBUG_PRINTF("MAC:        %s\n", WiFi.macAddress().c_str());
    DEBUG_PRINTLN("═══════════════════════════════════════");
}

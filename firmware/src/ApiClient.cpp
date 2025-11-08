/**
 * ApiClient.cpp
 *
 * Implementation of HTTP API client functionality.
 */

#include "ApiClient.h"

/**
 * Constructor
 */
ApiClient::ApiClient() {
    _apiHost = "";
    _lastError = "";
    _timeout = HTTP_TIMEOUT_MS;
    _retryEnabled = ENABLE_API_RETRY;
    _retryCount = API_RETRY_COUNT;

    // Initialize last response
    _lastResponse.status = AUTH_UNKNOWN;
    _lastResponse.name = "";
    _lastResponse.message = "";
    _lastResponse.department = "";
    _lastResponse.httpCode = 0;
}

/**
 * Initialize API client
 */
bool ApiClient::begin(const char* apiHost) {
    _apiHost = String(apiHost);

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║      API Client Initialization        ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("API Host: %s\n", _apiHost.c_str());
    DEBUG_PRINTF("Timeout:  %d ms\n", _timeout);
    DEBUG_PRINTF("Retry:    %s (max %d attempts)\n",
                 _retryEnabled ? "Enabled" : "Disabled",
                 _retryCount);
    DEBUG_PRINTLN("═══════════════════════════════════════");

    return true;
}

/**
 * Check tag authorization (simplified)
 */
AuthStatus ApiClient::checkTag(const String& uid) {
    AuthResponse response = checkIn(uid, ENTRY_POINT, DEVICE_NAME);
    return response.status;
}

/**
 * Check-in with full parameters
 */
AuthResponse ApiClient::checkIn(const String& uid, const String& entryPoint, const String& deviceId) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║      Sending Check-In Request         ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("UID:         %s\n", uid.c_str());
    DEBUG_PRINTF("Entry Point: %s\n", entryPoint.c_str());
    DEBUG_PRINTF("Device ID:   %s\n", deviceId.c_str());

    // Create JSON payload
    String payload = _createCheckInPayload(uid, entryPoint, deviceId);

    DEBUG_PRINTLN("\nRequest Payload:");
    DEBUG_PRINTLN(payload);

    // Make HTTP request
    String responsePayload;
    int httpCode;

    if (_retryEnabled) {
        httpCode = _retryRequest(API_ENDPOINT_CHECKIN, payload, responsePayload);
    } else {
        httpCode = _makePostRequest(API_ENDPOINT_CHECKIN, payload, responsePayload);
    }

    // Parse response
    AuthResponse response = _parseResponse(responsePayload, httpCode);

    // Store last response
    _lastResponse = response;

    // Print response details
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║         Server Response               ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("HTTP Code: %d\n", httpCode);
    DEBUG_PRINTF("Status:    %s\n", response.status == AUTH_GRANTED ? "GRANTED" :
                                      response.status == AUTH_DENIED ? "DENIED" :
                                      response.status == AUTH_ERROR ? "ERROR" :
                                      response.status == AUTH_TIMEOUT ? "TIMEOUT" : "UNKNOWN");
    DEBUG_PRINTF("Name:      %s\n", response.name.c_str());
    DEBUG_PRINTF("Message:   %s\n", response.message.c_str());
    if (response.department.length() > 0) {
        DEBUG_PRINTF("Department: %s\n", response.department.c_str());
    }
    DEBUG_PRINTLN("═══════════════════════════════════════");

    return response;
}

/**
 * Check-out
 */
AuthStatus ApiClient::checkOut(const String& uid) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║      Sending Check-Out Request        ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("UID: %s\n", uid.c_str());

    // Create simple JSON payload
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    doc["uid"] = uid;

    String payload;
    serializeJson(doc, payload);

    // Make HTTP request
    String responsePayload;
    int httpCode = _makePostRequest(API_ENDPOINT_CHECKOUT, payload, responsePayload);

    // Parse response
    AuthResponse response = _parseResponse(responsePayload, httpCode);
    _lastResponse = response;

    return response.status;
}

/**
 * Ping server health endpoint
 */
bool ApiClient::pingServer() {
    DEBUG_PRINTLN("Pinging server health endpoint...");

    HTTPClient http;
    String url = _apiHost + String(API_ENDPOINT_HEALTH);

    http.begin(url);
    http.setTimeout(_timeout);

    int httpCode = http.GET();

    http.end();

    if (httpCode == 200) {
        DEBUG_PRINTLN("✓ Server is healthy");
        return true;
    } else {
        DEBUG_PRINTF("✗ Server health check failed (HTTP %d)\n", httpCode);
        return false;
    }
}

/**
 * Get last response
 */
AuthResponse ApiClient::getLastResponse() {
    return _lastResponse;
}

/**
 * Get last HTTP code
 */
uint16_t ApiClient::getLastHttpCode() {
    return _lastResponse.httpCode;
}

/**
 * Get last error
 */
String ApiClient::getLastError() {
    return _lastError;
}

/**
 * Set timeout
 */
void ApiClient::setTimeout(uint32_t timeoutMs) {
    _timeout = timeoutMs;
    DEBUG_PRINTF("API timeout set to %d ms\n", timeoutMs);
}

/**
 * Enable/disable retry
 */
void ApiClient::setRetryEnabled(bool enable) {
    _retryEnabled = enable;
    DEBUG_PRINTF("API retry %s\n", enable ? "enabled" : "disabled");
}

/**
 * Set retry count
 */
void ApiClient::setRetryCount(uint8_t retries) {
    _retryCount = retries;
    DEBUG_PRINTF("API retry count set to %d\n", retries);
}

/**
 * Make POST request
 */
int ApiClient::_makePostRequest(const String& endpoint, const String& jsonPayload, String& responsePayload) {
    HTTPClient http;

    // Build full URL
    String url = _apiHost + endpoint;

    DEBUG_PRINTF("POST %s\n", url.c_str());

    // Begin HTTP connection
    http.begin(url);

    // Set timeout
    http.setTimeout(_timeout);

    // Add headers
    http.addHeader("Content-Type", "application/json");
    http.addHeader("User-Agent", String("ESP32-RFID/") + String(FIRMWARE_VERSION));

    // Send POST request
    int httpCode = http.POST(jsonPayload);

    // Get response payload
    if (httpCode > 0) {
        responsePayload = http.getString();
        DEBUG_PRINTF("Response: %s\n", responsePayload.c_str());
    } else {
        _lastError = http.errorToString(httpCode);
        DEBUG_PRINTF("HTTP Error: %s\n", _lastError.c_str());
        responsePayload = "";
    }

    // Clean up
    http.end();

    return httpCode;
}

/**
 * Parse authentication response
 */
AuthResponse ApiClient::_parseResponse(const String& jsonString, uint16_t httpCode) {
    AuthResponse response;
    response.httpCode = httpCode;

    // Handle HTTP errors
    if (httpCode < 0) {
        response.status = AUTH_TIMEOUT;
        response.message = "Connection timeout";
        response.name = "Unknown";
        return response;
    }

    if (httpCode != 200 && httpCode != 403 && httpCode != 404) {
        response.status = AUTH_ERROR;
        response.message = "Server error";
        response.name = "Unknown";
        return response;
    }

    // Parse JSON
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;
    DeserializationError error = deserializeJson(doc, jsonString);

    if (error) {
        DEBUG_PRINTF("JSON parsing failed: %s\n", error.c_str());
        response.status = AUTH_ERROR;
        response.message = "Invalid server response";
        response.name = "Unknown";
        return response;
    }

    // Extract status
    const char* status = doc["status"] | "unknown";
    response.message = doc["message"] | "";
    response.name = doc["name"] | "Unknown";
    response.department = doc["department"] | "";

    // Determine auth status
    if (strcmp(status, "authorized") == 0) {
        response.status = AUTH_GRANTED;
    } else if (strcmp(status, "denied") == 0) {
        response.status = AUTH_DENIED;
    } else {
        response.status = AUTH_ERROR;
    }

    return response;
}

/**
 * Create check-in JSON payload
 */
String ApiClient::_createCheckInPayload(const String& uid, const String& entryPoint, const String& deviceId) {
    StaticJsonDocument<JSON_BUFFER_SIZE> doc;

    doc["uid"] = uid;
    doc["entryPoint"] = entryPoint;
    doc["deviceId"] = deviceId;

    String payload;
    serializeJson(doc, payload);

    return payload;
}

/**
 * Retry request logic
 */
int ApiClient::_retryRequest(const String& endpoint, const String& payload, String& response) {
    int httpCode = -1;

    for (uint8_t attempt = 0; attempt <= _retryCount; attempt++) {
        if (attempt > 0) {
            DEBUG_PRINTF("Retry attempt %d of %d...\n", attempt, _retryCount);
            delay(API_RETRY_DELAY);
        }

        httpCode = _makePostRequest(endpoint, payload, response);

        // If successful, break
        if (httpCode == 200 || httpCode == 403 || httpCode == 404) {
            break;
        }

        // If last attempt, give up
        if (attempt == _retryCount) {
            DEBUG_PRINTLN("✗ All retry attempts failed");
        }
    }

    return httpCode;
}

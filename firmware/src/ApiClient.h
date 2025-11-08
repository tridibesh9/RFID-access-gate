/**
 * ApiClient.h
 *
 * Handles HTTP communication with the backend server.
 * Sends check-in requests and processes authentication responses.
 */

#ifndef API_CLIENT_H
#define API_CLIENT_H

#include <Arduino.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

// Response structure
struct AuthResponse {
    AuthStatus status;
    String name;
    String message;
    String department;
    uint16_t httpCode;
};

class ApiClient {
public:
    /**
     * Constructor
     */
    ApiClient();

    /**
     * Initialize API client
     * @param apiHost Server host URL (e.g., "http://192.168.1.10:8080")
     * @return true if initialization successful
     */
    bool begin(const char* apiHost);

    /**
     * Check if a tag is authorized (main check-in function)
     * @param uid RFID tag UID
     * @return Authentication status
     */
    AuthStatus checkTag(const String& uid);

    /**
     * Check-in with additional parameters
     * @param uid RFID tag UID
     * @param entryPoint Entry point identifier
     * @param deviceId Device identifier
     * @return Full authentication response
     */
    AuthResponse checkIn(const String& uid, const String& entryPoint = ENTRY_POINT, const String& deviceId = DEVICE_NAME);

    /**
     * Check-out (optional)
     * @param uid RFID tag UID
     * @return Authentication status
     */
    AuthStatus checkOut(const String& uid);

    /**
     * Ping server health endpoint
     * @return true if server is reachable and healthy
     */
    bool pingServer();

    /**
     * Get last response
     * @return Last authentication response
     */
    AuthResponse getLastResponse();

    /**
     * Get last HTTP status code
     * @return HTTP status code
     */
    uint16_t getLastHttpCode();

    /**
     * Get last error message
     * @return Error message string
     */
    String getLastError();

    /**
     * Set API timeout
     * @param timeoutMs Timeout in milliseconds
     */
    void setTimeout(uint32_t timeoutMs);

    /**
     * Enable or disable retry on failure
     * @param enable true to enable retries
     */
    void setRetryEnabled(bool enable);

    /**
     * Set number of retry attempts
     * @param retries Number of retries
     */
    void setRetryCount(uint8_t retries);

private:
    String _apiHost;
    String _lastError;
    AuthResponse _lastResponse;
    uint32_t _timeout;
    bool _retryEnabled;
    uint8_t _retryCount;

    /**
     * Make HTTP POST request
     * @param endpoint API endpoint path
     * @param jsonPayload JSON payload string
     * @return HTTP response code
     */
    int _makePostRequest(const String& endpoint, const String& jsonPayload, String& responsePayload);

    /**
     * Parse authentication response JSON
     * @param jsonString JSON response string
     * @return Parsed authentication response
     */
    AuthResponse _parseResponse(const String& jsonString, uint16_t httpCode);

    /**
     * Create JSON request payload
     * @param uid RFID tag UID
     * @param entryPoint Entry point identifier
     * @param deviceId Device identifier
     * @return JSON string
     */
    String _createCheckInPayload(const String& uid, const String& entryPoint, const String& deviceId);

    /**
     * Retry logic wrapper for HTTP requests
     * @param endpoint API endpoint
     * @param payload JSON payload
     * @param response Response payload
     * @return HTTP code
     */
    int _retryRequest(const String& endpoint, const String& payload, String& response);
};

#endif // API_CLIENT_H

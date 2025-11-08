/**
 * =====================================================
 * RFID Gate Authentication System - Configuration File
 * =====================================================
 *
 * This file contains all hardware pin definitions, network settings,
 * and system configuration parameters.
 *
 * IMPORTANT: Update the following before uploading:
 * 1. WiFi credentials (WIFI_SSID and WIFI_PASS)
 * 2. Server API host (API_HOST) - use your server's IP address
 * 3. Hardware pin assignments (if different from defaults)
 */

#ifndef CONFIG_H
#define CONFIG_H

// =====================================================
// FIRMWARE VERSION
// =====================================================
#define FIRMWARE_VERSION "1.0.0"
#define DEVICE_NAME "ESP32_RFID_GATE_001"

// =====================================================
// NETWORK CONFIGURATION
// =====================================================

// WiFi credentials
// IMPORTANT: Replace these with your actual WiFi credentials
const char* WIFI_SSID = "YourWiFiNetworkName";
const char* WIFI_PASS = "YourWiFiPassword";

// WiFi connection settings
#define WIFI_TIMEOUT_MS 20000           // WiFi connection timeout (20 seconds)
#define WIFI_RECONNECT_INTERVAL 30000   // Reconnection check interval (30 seconds)
#define WIFI_MAX_RETRIES 3              // Maximum WiFi connection retries

// =====================================================
// SERVER API CONFIGURATION
// =====================================================

// API server host
// IMPORTANT: Replace this IP with your server's actual IP address
// To find your server IP:
//   - Windows: Open CMD and type "ipconfig"
//   - Linux/Mac: Open terminal and type "ifconfig" or "ip a"
// Example: "http://192.168.1.100:8080"
const char* API_HOST = "http://192.168.1.10:8080";

// API endpoints
const char* API_ENDPOINT_CHECKIN = "/api/check-in";
const char* API_ENDPOINT_CHECKOUT = "/api/check-out";
const char* API_ENDPOINT_HEALTH = "/api/health";

// HTTP settings
#define HTTP_TIMEOUT_MS 5000            // HTTP request timeout (5 seconds)
#define API_RETRY_COUNT 2               // Number of API retry attempts
#define API_RETRY_DELAY 1000            // Delay between retries (1 second)

// Entry point identifier (sent to server)
const char* ENTRY_POINT = "MainGate";

// =====================================================
// HARDWARE PIN DEFINITIONS - MFRC522 RFID Reader
// =====================================================
// SPI connection for MFRC522
#define RFID_SDA_PIN    21    // SDA (SS/CS) - Chip Select
#define RFID_SCK_PIN    18    // SCK - Serial Clock
#define RFID_MOSI_PIN   23    // MOSI - Master Out Slave In
#define RFID_MISO_PIN   19    // MISO - Master In Slave Out
#define RFID_RST_PIN    22    // RST - Reset

// RFID reader settings
#define RFID_SCAN_INTERVAL 100          // RFID scan interval in ms
#define RFID_DEBOUNCE_TIME 2000         // Debounce time to prevent double reads (ms)

// =====================================================
// HARDWARE PIN DEFINITIONS - Servo Motor (Gate)
// =====================================================
#define SERVO_PIN       13    // PWM pin for servo motor

// Servo angles (adjust based on your physical gate setup)
#define GATE_CLOSED_ANGLE   0     // Angle when gate is closed (0-180)
#define GATE_OPEN_ANGLE     90    // Angle when gate is open (0-180)

// Gate timing
#define GATE_OPEN_DURATION  5000  // How long gate stays open (5 seconds)
#define GATE_MOVE_DELAY     15    // Delay for smooth servo movement (ms)

// =====================================================
// HARDWARE PIN DEFINITIONS - Feedback (LEDs & Buzzer)
// =====================================================

// LED pins
#define LED_RED_PIN     25    // Red LED (access denied / error)
#define LED_GREEN_PIN   26    // Green LED (access granted)
#define LED_BLUE_PIN    27    // Blue LED (idle / waiting)

// Buzzer pin
#define BUZZER_PIN      14    // Active buzzer or piezo speaker

// LED/Buzzer patterns
#define LED_IDLE_BLINK_INTERVAL     2000  // Idle blue LED blink interval (ms)
#define LED_SUCCESS_DURATION        3000  // Green LED on duration (ms)
#define LED_DENIED_FLASH_COUNT      5     // Number of red LED flashes
#define LED_DENIED_FLASH_INTERVAL   200   // Red LED flash interval (ms)

#define BUZZER_SUCCESS_BEEPS        2     // Number of success beeps
#define BUZZER_SUCCESS_TONE         1000  // Success beep frequency (Hz)
#define BUZZER_SUCCESS_DURATION     100   // Success beep duration (ms)
#define BUZZER_SUCCESS_INTERVAL     150   // Interval between success beeps (ms)

#define BUZZER_DENIED_BEEPS         1     // Number of denied beeps
#define BUZZER_DENIED_TONE          200   // Denied beep frequency (Hz)
#define BUZZER_DENIED_DURATION      500   // Denied beep duration (ms)

#define BUZZER_ERROR_TONE           300   // Error beep frequency (Hz)
#define BUZZER_ERROR_DURATION       200   // Error beep duration (ms)

// =====================================================
// OPTIONAL HARDWARE - LCD Display (I2C)
// =====================================================
// Uncomment to enable LCD display support
// #define ENABLE_LCD_DISPLAY

#ifdef ENABLE_LCD_DISPLAY
    #define LCD_I2C_ADDRESS 0x27      // I2C address (0x27 or 0x3F)
    #define LCD_COLUMNS     16        // Number of LCD columns
    #define LCD_ROWS        2         // Number of LCD rows
    #define LCD_SDA_PIN     21        // I2C SDA pin
    #define LCD_SCL_PIN     22        // I2C SCL pin
#endif

// =====================================================
// SYSTEM FEATURES
// =====================================================

// Enable/disable features
#define ENABLE_SERIAL_DEBUG     true   // Enable serial debug output
#define ENABLE_WIFI_AUTO_RECONNECT true // Auto-reconnect WiFi if connection lost
#define ENABLE_API_RETRY        true   // Retry API calls on failure
#define ENABLE_OFFLINE_MODE     false  // Allow offline operation with local cache
#define ENABLE_OTA_UPDATES      false  // Enable Over-The-Air firmware updates
#define ENABLE_WATCHDOG         true   // Enable watchdog timer for crash recovery

// Serial baud rate
#define SERIAL_BAUD_RATE    115200

// Watchdog timeout (seconds)
#define WATCHDOG_TIMEOUT_SEC    30

// =====================================================
// OFFLINE MODE SETTINGS (if ENABLE_OFFLINE_MODE = true)
// =====================================================
#ifdef ENABLE_OFFLINE_MODE
    #define OFFLINE_CACHE_SIZE      50      // Maximum cached UIDs
    #define OFFLINE_CACHE_EXPIRY    3600000 // Cache expiry time (1 hour in ms)
#endif

// =====================================================
// ADVANCED SETTINGS
// =====================================================

// Anti-passback (prevent same card from being scanned twice in a row)
#define ENABLE_ANTI_PASSBACK    true
#define ANTI_PASSBACK_TIMEOUT   60000   // Timeout in ms (1 minute)

// Power saving
#define ENABLE_POWER_SAVING     false
#define POWER_SAVE_TIMEOUT      300000  // Enter power save after inactivity (5 min)

// Memory management
#define JSON_BUFFER_SIZE        512     // JSON document buffer size

// =====================================================
// DEBUG MACROS
// =====================================================
#if ENABLE_SERIAL_DEBUG
    #define DEBUG_PRINT(x)      Serial.print(x)
    #define DEBUG_PRINTLN(x)    Serial.println(x)
    #define DEBUG_PRINTF(...)   Serial.printf(__VA_ARGS__)
#else
    #define DEBUG_PRINT(x)
    #define DEBUG_PRINTLN(x)
    #define DEBUG_PRINTF(...)
#endif

// =====================================================
// SYSTEM STATES
// =====================================================
enum SystemState {
    STATE_INITIALIZING,     // System is starting up
    STATE_CONNECTING_WIFI,  // Connecting to WiFi
    STATE_IDLE,             // Ready and waiting for card
    STATE_READING_CARD,     // Card detected, reading UID
    STATE_AUTHENTICATING,   // Sending request to server
    STATE_ACCESS_GRANTED,   // Access granted, opening gate
    STATE_ACCESS_DENIED,    // Access denied, showing error
    STATE_ERROR,            // System error
    STATE_OFFLINE           // Offline mode (if enabled)
};

// Authentication status
enum AuthStatus {
    AUTH_UNKNOWN,           // Not yet checked
    AUTH_GRANTED,           // Access granted
    AUTH_DENIED,            // Access denied
    AUTH_ERROR,             // Communication error
    AUTH_TIMEOUT            // Request timeout
};

// =====================================================
// VALIDATION
// =====================================================
// Compile-time checks to ensure valid configuration

#if GATE_CLOSED_ANGLE < 0 || GATE_CLOSED_ANGLE > 180
    #error "GATE_CLOSED_ANGLE must be between 0 and 180"
#endif

#if GATE_OPEN_ANGLE < 0 || GATE_OPEN_ANGLE > 180
    #error "GATE_OPEN_ANGLE must be between 0 and 180"
#endif

#if WIFI_TIMEOUT_MS < 5000
    #error "WIFI_TIMEOUT_MS should be at least 5000ms"
#endif

#if HTTP_TIMEOUT_MS < 1000
    #error "HTTP_TIMEOUT_MS should be at least 1000ms"
#endif

#endif // CONFIG_H

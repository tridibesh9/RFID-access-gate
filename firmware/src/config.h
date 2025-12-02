#ifndef CONFIG_H
#define CONFIG_H

// =====================================================
// NETWORK CONFIGURATION
// =====================================================
// ⚠️ REPLACE WITH YOUR WIFI ⚠️
const char* WIFI_SSID = "YOUR_WIFI_NAME"; 
const char* WIFI_PASS = "YOUR_WIFI_PASSWORD";

// ⚠️ REPLACE WITH YOUR COMPUTER'S IP (Keep the :8080) ⚠️
const char* API_HOST = "http://192.168.1.X:8080"; 

// API endpoints
const char* API_ENDPOINT_CHECKIN = "/api/check-in";
const char* API_ENDPOINT_HEALTH = "/api/health";
const char* DEVICE_NAME = "ESP32_GATE_001";
const char* ENTRY_POINT = "MainGate";

// =====================================================
// HARDWARE PIN DEFINITIONS (Updated for Right-Side Wiring)
// =====================================================

// RFID Reader (Right Side Pins)
#define RFID_SDA_PIN    5     // D5
#define RFID_SCK_PIN    18    // D18
#define RFID_MOSI_PIN   23    // D23
#define RFID_MISO_PIN   19    // D19
#define RFID_RST_PIN    22    // D22

// Feedback (Matches your Traffic Light Test)
#define LED_RED_PIN     21    // Red LED (D21)
#define LED_GREEN_PIN   4     // Green LED (D4)
#define BUZZER_PIN      2     // Buzzer (D2)

// System Settings
#define SERIAL_BAUD_RATE    115200
#define RFID_DEBOUNCE_TIME  2000    // 2 seconds between scans
#define ACCESS_DELAY_TIME   3000    // Keep Green Light on for 3 seconds

// Auth Status Enum
enum AuthStatus {
    AUTH_UNKNOWN,
    AUTH_GRANTED,
    AUTH_DENIED,
    AUTH_ERROR
};

#endif // CONFIG_H
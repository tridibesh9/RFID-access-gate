/**
 * =====================================================
 * RFID Gate Authentication System - Main Firmware
 * =====================================================
 *
 * ESP32-based RFID gate controller that communicates
 * with a Node.js backend server for authentication.
 *
 * Features:
 * - WiFi connectivity with auto-reconnect
 * - MFRC522 RFID reader integration
 * - HTTP API communication
 * - Servo motor gate control
 * - Visual and audio feedback
 * - State machine architecture
 *
 * @author Your Name
 * @version 1.0.0
 * @date 2024
 */

#include <Arduino.h>

// Include configuration
#include "config.h"

// Include all module headers
#include "WifiManager.h"
#include "RfidReader.h"
#include "ApiClient.h"
#include "GateController.h"
#include "FeedbackController.h"

// =====================================================
// GLOBAL INSTANCES
// =====================================================
WifiManager wifiManager;
RfidReader rfidReader;
ApiClient apiClient;
GateController gateController;
FeedbackController feedback;

// =====================================================
// SYSTEM STATE
// =====================================================
SystemState currentState = STATE_INITIALIZING;
String lastScannedUid = "";
uint32_t lastScanTime = 0;

// =====================================================
// FUNCTION PROTOTYPES
// =====================================================
void printBanner();
void initializeSystem();
void handleIdleState();
void handleCardScanned(const String& uid);
void handleAccessGranted(const AuthResponse& response);
void handleAccessDenied(const AuthResponse& response);
void handleError(const String& error);

#if ENABLE_WATCHDOG
    #include "esp_task_wdt.h"
    #define WDT_TIMEOUT WATCHDOG_TIMEOUT_SEC
#endif

// =====================================================
// SETUP FUNCTION
// =====================================================
void setup() {
    // Initialize serial communication
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);  // Wait for serial to stabilize

    // Print startup banner
    printBanner();

    // Initialize watchdog timer
    #if ENABLE_WATCHDOG
        DEBUG_PRINTLN("Enabling watchdog timer...");
        esp_task_wdt_init(WDT_TIMEOUT, true);
        esp_task_wdt_add(NULL);
        DEBUG_PRINTF("✓ Watchdog enabled (%d seconds)\n", WDT_TIMEOUT);
    #endif

    // Initialize all modules
    initializeSystem();

    // System ready
    currentState = STATE_IDLE;
    feedback.showIdleState();

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║   SYSTEM READY - Waiting for Cards   ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝\n");
}

// =====================================================
// MAIN LOOP
// =====================================================
void loop() {
    // Reset watchdog timer
    #if ENABLE_WATCHDOG
        esp_task_wdt_reset();
    #endif

    // Check WiFi connection (auto-reconnect if enabled)
    wifiManager.checkConnection();

    // Main state machine
    switch (currentState) {
        case STATE_IDLE:
            handleIdleState();
            break;

        case STATE_ERROR:
            // In error state, try to recover
            delay(5000);
            currentState = STATE_IDLE;
            feedback.showIdleState();
            break;

        default:
            currentState = STATE_IDLE;
            break;
    }

    // Small delay to prevent tight loop
    delay(50);
}

// =====================================================
// INITIALIZATION
// =====================================================
void initializeSystem() {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║      System Initialization            ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝\n");

    // 1. Initialize Feedback Controller (do this first for status indication)
    DEBUG_PRINTLN("1️⃣  Initializing Feedback Controller...");
    if (!feedback.begin()) {
        DEBUG_PRINTLN("✗ Failed to initialize feedback controller!");
        // Continue anyway, as this is not critical
    }

    // Show connecting state
    currentState = STATE_CONNECTING_WIFI;
    feedback.showConnecting();

    // 2. Initialize WiFi Manager
    DEBUG_PRINTLN("\n2️⃣  Initializing WiFi Manager...");
    if (!wifiManager.begin()) {
        DEBUG_PRINTLN("✗ Failed to initialize WiFi!");
        handleError("WiFi initialization failed");
        return;
    }

    // 3. Connect to WiFi
    DEBUG_PRINTLN("\n3️⃣  Connecting to WiFi...");
    if (!wifiManager.connect(WIFI_SSID, WIFI_PASS)) {
        DEBUG_PRINTLN("✗ Failed to connect to WiFi!");
        DEBUG_PRINTLN("Please check your WiFi credentials in config.h");
        handleError("WiFi connection failed");
        return;
    }

    // 4. Initialize API Client
    DEBUG_PRINTLN("\n4️⃣  Initializing API Client...");
    if (!apiClient.begin(API_HOST)) {
        DEBUG_PRINTLN("✗ Failed to initialize API client!");
        handleError("API client initialization failed");
        return;
    }

    // 5. Test server connectivity
    DEBUG_PRINTLN("\n5️⃣  Testing Server Connection...");
    if (!apiClient.pingServer()) {
        DEBUG_PRINTLN("⚠️  Server health check failed!");
        DEBUG_PRINTLN("Please ensure the server is running and accessible.");
        DEBUG_PRINTF("Server URL: %s%s\n", API_HOST, API_ENDPOINT_HEALTH);
        // Continue anyway - server might be temporarily unavailable
    } else {
        DEBUG_PRINTLN("✓ Server is reachable and healthy");
    }

    // 6. Initialize RFID Reader
    DEBUG_PRINTLN("\n6️⃣  Initializing RFID Reader...");
    if (!rfidReader.begin()) {
        DEBUG_PRINTLN("✗ Failed to initialize RFID reader!");
        DEBUG_PRINTLN("Please check your wiring and connections.");
        handleError("RFID reader initialization failed");
        return;
    }

    // 7. Initialize Gate Controller
    DEBUG_PRINTLN("\n7️⃣  Initializing Gate Controller...");
    if (!gateController.begin()) {
        DEBUG_PRINTLN("✗ Failed to initialize gate controller!");
        handleError("Gate controller initialization failed");
        return;
    }

    // 8. Test all components (optional)
    DEBUG_PRINTLN("\n8️⃣  Running System Tests...");

    // Test feedback
    DEBUG_PRINTLN("Testing feedback system...");
    feedback.testFeedback();

    // Test gate (optional - comment out if you don't want the gate to move during startup)
    // DEBUG_PRINTLN("Testing gate movement...");
    // gateController.testGate();

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║  ✓ All Systems Initialized            ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
}

// =====================================================
// STATE HANDLERS
// =====================================================

/**
 * Handle idle state - waiting for RFID card
 */
void handleIdleState() {
    // Check for new RFID card
    if (rfidReader.checkForTag()) {
        String uid = rfidReader.getTagUid();

        // Check if this is a different card or enough time has passed
        if (uid != lastScannedUid || (millis() - lastScanTime > RFID_DEBOUNCE_TIME)) {
            lastScannedUid = uid;
            lastScanTime = millis();

            // Handle the scanned card
            handleCardScanned(uid);
        } else {
            DEBUG_PRINTLN("Card debounced (same card scanned too quickly)");
        }
    }
}

/**
 * Handle card scanned event
 */
void handleCardScanned(const String& uid) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║          Card Scanned                 ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("UID: %s\n", uid.c_str());

    // Show card detected feedback
    feedback.showCardDetected();

    // Check WiFi connection
    if (!wifiManager.isConnected()) {
        DEBUG_PRINTLN("✗ No WiFi connection! Cannot authenticate.");
        handleError("No WiFi connection");
        return;
    }

    // Change state to authenticating
    currentState = STATE_AUTHENTICATING;
    feedback.showAuthenticating();

    // Send authentication request to server
    DEBUG_PRINTLN("Sending authentication request to server...");
    AuthResponse response = apiClient.checkIn(uid, ENTRY_POINT, DEVICE_NAME);

    // Handle response based on status
    if (response.status == AUTH_GRANTED) {
        currentState = STATE_ACCESS_GRANTED;
        handleAccessGranted(response);
    } else {
        currentState = STATE_ACCESS_DENIED;
        handleAccessDenied(response);
    }

    // Return to idle state
    currentState = STATE_IDLE;
    feedback.showIdleState();
}

/**
 * Handle access granted
 */
void handleAccessGranted(const AuthResponse& response) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║        ✓ ACCESS GRANTED               ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("Welcome, %s!\n", response.name.c_str());
    if (response.department.length() > 0) {
        DEBUG_PRINTF("Department: %s\n", response.department.c_str());
    }
    DEBUG_PRINTLN("═══════════════════════════════════════");

    // Show access granted feedback
    feedback.showAccessGranted();

    // Open the gate
    DEBUG_PRINTLN("Opening gate...");
    gateController.openGate(true);  // true = smooth movement

    // Keep gate open for configured duration
    DEBUG_PRINTF("Gate will remain open for %d ms\n", GATE_OPEN_DURATION);
    delay(GATE_OPEN_DURATION);

    // Close the gate
    DEBUG_PRINTLN("Closing gate...");
    gateController.closeGate(true);

    DEBUG_PRINTLN("Access sequence complete\n");
}

/**
 * Handle access denied
 */
void handleAccessDenied(const AuthResponse& response) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║        ✗ ACCESS DENIED                ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("Reason: %s\n", response.message.c_str());

    if (response.name != "Unknown") {
        DEBUG_PRINTF("User: %s\n", response.name.c_str());
    }

    DEBUG_PRINTLN("═══════════════════════════════════════");

    // Show access denied feedback
    feedback.showAccessDenied();

    // Keep denied feedback for 2 seconds
    delay(2000);

    DEBUG_PRINTLN("Access denied sequence complete\n");
}

/**
 * Handle system error
 */
void handleError(const String& error) {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║          ⚠️  SYSTEM ERROR              ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");
    DEBUG_PRINTF("Error: %s\n", error.c_str());
    DEBUG_PRINTLN("═══════════════════════════════════════");

    currentState = STATE_ERROR;
    feedback.showError();

    // In error state, wait and retry
    delay(3000);
}

/**
 * Print startup banner
 */
void printBanner() {
    Serial.println("\n\n");
    Serial.println("╔═══════════════════════════════════════════════════════════╗");
    Serial.println("║                                                           ║");
    Serial.println("║        RFID GATE AUTHENTICATION SYSTEM                    ║");
    Serial.println("║        ESP32 Firmware                                     ║");
    Serial.println("║                                                           ║");
    Serial.println("╚═══════════════════════════════════════════════════════════╝");
    Serial.println();
    Serial.printf(" Firmware Version: %s\n", FIRMWARE_VERSION);
    Serial.printf(" Device Name:      %s\n", DEVICE_NAME);
    Serial.printf(" Compile Date:     %s %s\n", __DATE__, __TIME__);
    Serial.println();
    Serial.println("═════════════════════════════════════════════════════════════");
    Serial.println();
}

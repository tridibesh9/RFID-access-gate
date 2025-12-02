#include <Arduino.h>
#include "config.h"
#include "WifiManager.h"
#include "RfidReader.h"
#include "ApiClient.h"

// Initialize Modules
WifiManager wifiManager;
RfidReader rfidReader;
ApiClient apiClient;

void setup() {
    Serial.begin(SERIAL_BAUD_RATE);
    delay(1000);
    Serial.println("\n\n--- RFID GATE SYSTEM STARTING ---");

    // 1. Setup LEDs & Buzzer (Traffic Light Mode)
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);
    
    // Default State: Locked (Red ON, Green OFF)
    digitalWrite(LED_RED_PIN, HIGH);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    // 2. Connect to WiFi
    Serial.println("Connecting to WiFi...");
    wifiManager.begin();
    if (!wifiManager.connect(WIFI_SSID, WIFI_PASS)) {
        Serial.println("❌ WiFi Failed! Check credentials.");
        // Flash Red fast to show error
        while(1) { 
            digitalWrite(LED_RED_PIN, !digitalRead(LED_RED_PIN)); 
            delay(200); 
        }
    }

    // 3. Initialize API & RFID
    apiClient.begin(API_HOST);
    
    Serial.println("Initializing RFID...");
    if (!rfidReader.begin()) {
        Serial.println("❌ RFID Failed! Check wiring.");
        while(1); // Stop here if hardware fails
    }
    
    Serial.println("✅ SYSTEM READY. Scan a card!");
}

void loop() {
    wifiManager.checkConnection();

    // 1. Check for Card
    if (rfidReader.checkForTag()) {
        String uid = rfidReader.getTagUid();
        Serial.print("💳 Card Detected: ");
        Serial.println(uid);

        // beep to acknowledge scan
        digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW);

        // 2. Check with Server
        Serial.println("Verifying with server...");
        AuthResponse response = apiClient.checkIn(uid, ENTRY_POINT, DEVICE_NAME);

        // 3. Handle Response
        if (response.status == AUTH_GRANTED) {
            Serial.println("🔓 ACCESS GRANTED: " + response.name);
            
            // Success Routine
            digitalWrite(LED_RED_PIN, LOW);    // Red OFF
            digitalWrite(LED_GREEN_PIN, HIGH); // Green ON
            
            // Double Beep
            digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW);
            delay(100);
            digitalWrite(BUZZER_PIN, HIGH); delay(100); digitalWrite(BUZZER_PIN, LOW);

            // Wait (Door Open time)
            delay(ACCESS_DELAY_TIME);

            // Reset to Locked
            digitalWrite(LED_GREEN_PIN, LOW);
            digitalWrite(LED_RED_PIN, HIGH);
            
        } else {
            Serial.println("🔒 ACCESS DENIED: " + response.message);
            
            // Denied Routine (Flash Red)
            for(int i=0; i<3; i++) {
                digitalWrite(LED_RED_PIN, LOW); delay(200);
                digitalWrite(LED_RED_PIN, HIGH); delay(200);
                // Long Buzz
                digitalWrite(BUZZER_PIN, HIGH); delay(500); digitalWrite(BUZZER_PIN, LOW);
            }
        }
        
        Serial.println("--- Ready for next card ---");
    }
    
    delay(50); // Small delay for stability
}
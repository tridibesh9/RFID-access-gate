/* * FINAL RFID GATE SYSTEM (No-Servo Version)
 * Configured for "Right-Side" Wiring
 */

#include <SPI.h>
#include <MFRC522.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>

// ==========================================
// 1. CONFIGURATION (EDIT THIS!)
// ==========================================
const char* WIFI_SSID = "BSNL FTTH@JAYANTA-2.4G";      // <--- CHANGE THIS
const char* WIFI_PASS = "Sarkar@2843";  // <--- CHANGE THIS

// Your Server IP (Keep the http:// and :8080)
// Example: "http://192.168.1.5:8080"
const String SERVER_URL = "http://192.168.1.10:8080/api/check-in"; 

const char* DEVICE_ID = "ESP32_GATE_01";
const char* ENTRY_POINT = "MainGate";

// ==========================================
// 2. PIN DEFINITIONS (Your Right-Side Wiring)
// ==========================================
#define SS_PIN  5   // SDA
#define RST_PIN 22  // RST

// LEDs & Buzzer
#define RED_PIN 21
#define GREEN_PIN 4
#define BUZZER_PIN 2

// ==========================================
// 3. GLOBAL OBJECTS
// ==========================================
MFRC522 rfid(SS_PIN, RST_PIN);

// ==========================================
// 4. SETUP
// ==========================================
void setup() {
  Serial.begin(115200);
  while (!Serial); // Wait for serial
  
  // --- Init Hardware ---
  SPI.begin(); 
  rfid.PCD_Init(); 
  pinMode(RED_PIN, OUTPUT);
  pinMode(GREEN_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  
  // Default State: Locked (Red ON)
  digitalWrite(RED_PIN, HIGH);
  digitalWrite(GREEN_PIN, LOW);

  Serial.println("\n\n--- STARTING RFID GATE ---");
  Serial.println("Target Server: " + SERVER_URL);

  // --- Init WiFi ---
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  
  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retry++;
    if (retry > 20) {
      Serial.println("\n❌ WiFi Failed! Check Name/Password.");
      flashRed(5); // Error Signal
      break; 
    }
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi Connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    beep(1); // Ready Signal
  }
}

// ==========================================
// 5. MAIN LOOP
// ==========================================
void loop() {
  // Check WiFi Connection
  if (WiFi.status() != WL_CONNECTED) {
    // If WiFi drops, just flash Red and try to reconnect silently
    digitalWrite(RED_PIN, LOW); delay(100); digitalWrite(RED_PIN, HIGH); delay(100);
    return;
  }

  // Look for new cards
  if (!rfid.PICC_IsNewCardPresent()) return;
  if (!rfid.PICC_ReadCardSerial()) return;

  // --- Card Detected! ---
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    uid += (rfid.uid.uidByte[i] < 0x10 ? "0" : "");
    uid += String(rfid.uid.uidByte[i], HEX);
    if (i < rfid.uid.size - 1) uid += " ";
  }
  uid.toUpperCase();

  Serial.print("💳 Scanned UID: ");
  Serial.println(uid);
  
  // Feedback: "Processing" (Blue LED is buzzer pin, so it might chirp)
  digitalWrite(BUZZER_PIN, HIGH); delay(50); digitalWrite(BUZZER_PIN, LOW);

  // Send to Server
  checkAccess(uid);

  // Halt PICC (Stop reading same card)
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}

// ==========================================
// 6. HELPER FUNCTIONS
// ==========================================

void checkAccess(String uid) {
  HTTPClient http;
  
  // Prepare JSON Data
  // {"uid": "C7 B1 1A 29", "entryPoint": "MainGate", "deviceId": "ESP32_GATE_01"}
  StaticJsonDocument<200> doc;
  doc["uid"] = uid;
  doc["entryPoint"] = ENTRY_POINT;
  doc["deviceId"] = DEVICE_ID;
  String requestBody;
  serializeJson(doc, requestBody);

  // Send POST Request
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/json");
  int httpResponseCode = http.POST(requestBody);

  // Handle Response
  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Server Response: " + response);
    
    // Parse Response
    StaticJsonDocument<200> responseDoc;
    deserializeJson(responseDoc, response);
    const char* status = responseDoc["status"];
    const char* name = responseDoc["name"];

    if (String(status) == "authorized") {
      accessGranted(name);
    } else {
      accessDenied();
    }
  } else {
    Serial.print("Error on sending POST: ");
    Serial.println(httpResponseCode);
    flashRed(3); // Server Error Signal
  }
  
  http.end();
}

void accessGranted(String name) {
  Serial.println("🔓 ACCESS GRANTED: " + String(name));
  
  digitalWrite(RED_PIN, LOW);
  digitalWrite(GREEN_PIN, HIGH);
  
  // Happy Beep
  beep(2); 

  delay(3000); // Keep door open for 3 seconds

  // Reset
  digitalWrite(GREEN_PIN, LOW);
  digitalWrite(RED_PIN, HIGH);
}

void accessDenied() {
  Serial.println("🔒 ACCESS DENIED");
  
  // Flash Red and Angry Buzz
  for (int i=0; i<3; i++) {
    digitalWrite(RED_PIN, LOW); delay(100);
    digitalWrite(RED_PIN, HIGH); delay(100);
    digitalWrite(BUZZER_PIN, HIGH); delay(200); digitalWrite(BUZZER_PIN, LOW);
  }
}

void beep(int times) {
  for (int i=0; i<times; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    delay(100);
  }
}

void flashRed(int times) {
  for (int i=0; i<times; i++) {
    digitalWrite(RED_PIN, LOW); delay(100);
    digitalWrite(RED_PIN, HIGH); delay(100);
  }
}
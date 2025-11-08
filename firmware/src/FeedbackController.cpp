/**
 * FeedbackController.cpp
 *
 * Implementation of feedback control functionality.
 */

#include "FeedbackController.h"

/**
 * Constructor
 */
FeedbackController::FeedbackController() {
    _brightness = 255;
    _lastBlinkTime = 0;
    _blinkState = false;
    _isInitialized = false;
}

/**
 * Initialize feedback controller
 */
bool FeedbackController::begin() {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║   Feedback Controller Initialization  ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    // Configure LED pins as outputs
    pinMode(LED_RED_PIN, OUTPUT);
    pinMode(LED_GREEN_PIN, OUTPUT);
    pinMode(LED_BLUE_PIN, OUTPUT);
    pinMode(BUZZER_PIN, OUTPUT);

    // Turn off all LEDs
    digitalWrite(LED_RED_PIN, LOW);
    digitalWrite(LED_GREEN_PIN, LOW);
    digitalWrite(LED_BLUE_PIN, LOW);
    digitalWrite(BUZZER_PIN, LOW);

    DEBUG_PRINTLN("LED Pin Configuration:");
    DEBUG_PRINTF("  Red LED:   Pin %d\n", LED_RED_PIN);
    DEBUG_PRINTF("  Green LED: Pin %d\n", LED_GREEN_PIN);
    DEBUG_PRINTF("  Blue LED:  Pin %d\n", LED_BLUE_PIN);
    DEBUG_PRINTF("  Buzzer:    Pin %d\n", BUZZER_PIN);
    DEBUG_PRINTLN("═══════════════════════════════════════");

    _isInitialized = true;

    return true;
}

/**
 * Show idle state
 */
void FeedbackController::showIdleState() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Idle State");

    // Turn off red and green, turn on blue
    _setColor(0, 0, _brightness);
}

/**
 * Show connecting state
 */
void FeedbackController::showConnecting() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Connecting...");

    // Fast blinking blue LED
    _blinkLed(LED_BLUE_PIN, 5, 200);
}

/**
 * Show card detected
 */
void FeedbackController::showCardDetected() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Card Detected");

    // Solid blue LED
    _setColor(0, 0, _brightness);

    // Short beep to acknowledge card detection
    playTone(800, 50);
}

/**
 * Show access granted
 */
void FeedbackController::showAccessGranted() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Access Granted!");

    // Turn on green LED
    _setColor(0, _brightness, 0);

    // Play success beeps
    _playSuccessBeeps();
}

/**
 * Show access denied
 */
void FeedbackController::showAccessDenied() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Access Denied!");

    // Flash red LED
    _blinkLed(LED_RED_PIN, LED_DENIED_FLASH_COUNT, LED_DENIED_FLASH_INTERVAL);

    // Play denied beep
    _playDeniedBeep();

    // Leave red LED on
    _setColor(_brightness, 0, 0);
}

/**
 * Show error state
 */
void FeedbackController::showError() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Error!");

    // Solid red LED
    _setColor(_brightness, 0, 0);

    // Play error beeps
    _playErrorBeep();
}

/**
 * Show authenticating state
 */
void FeedbackController::showAuthenticating() {
    if (!_isInitialized) return;

    DEBUG_PRINTLN("Feedback: Authenticating...");

    // Alternate between blue and green
    for (int i = 0; i < 3; i++) {
        _setColor(0, 0, _brightness);  // Blue
        delay(200);
        _setColor(0, _brightness, 0);  // Green
        delay(200);
    }

    _setColor(0, 0, _brightness);  // End on blue
}

/**
 * Turn off all feedback
 */
void FeedbackController::allOff() {
    if (!_isInitialized) return;

    _setColor(0, 0, 0);
    digitalWrite(BUZZER_PIN, LOW);
}

/**
 * Update (for non-blocking animations)
 */
void FeedbackController::update() {
    // Can be used for non-blocking pulsing effects
    // For now, this is a placeholder for future enhancements
}

/**
 * Test feedback
 */
bool FeedbackController::testFeedback() {
    if (!_isInitialized) {
        DEBUG_PRINTLN("✗ Feedback controller not initialized!");
        return false;
    }

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║        Feedback System Test           ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    // Test red LED
    DEBUG_PRINTLN("Testing RED LED...");
    _ledOn(LED_RED_PIN, _brightness);
    delay(500);
    _ledOff(LED_RED_PIN);
    delay(200);

    // Test green LED
    DEBUG_PRINTLN("Testing GREEN LED...");
    _ledOn(LED_GREEN_PIN, _brightness);
    delay(500);
    _ledOff(LED_GREEN_PIN);
    delay(200);

    // Test blue LED
    DEBUG_PRINTLN("Testing BLUE LED...");
    _ledOn(LED_BLUE_PIN, _brightness);
    delay(500);
    _ledOff(LED_BLUE_PIN);
    delay(200);

    // Test buzzer
    DEBUG_PRINTLN("Testing BUZZER...");
    playTone(1000, 200);
    delay(200);
    playTone(1500, 200);
    delay(200);

    // Test patterns
    DEBUG_PRINTLN("Testing Access Granted pattern...");
    showAccessGranted();
    delay(1000);

    DEBUG_PRINTLN("Testing Access Denied pattern...");
    showAccessDenied();
    delay(1000);

    // Return to idle
    showIdleState();

    DEBUG_PRINTLN("✓ Feedback test complete");
    DEBUG_PRINTLN("═══════════════════════════════════════");

    return true;
}

/**
 * Play custom tone
 */
void FeedbackController::playTone(uint16_t frequency, uint16_t duration) {
    if (!_isInitialized) return;

    // Use ledcWriteTone for ESP32
    ledcAttachPin(BUZZER_PIN, 0);
    ledcWriteTone(0, frequency);
    delay(duration);
    ledcWriteTone(0, 0);
    ledcDetachPin(BUZZER_PIN);
}

/**
 * Set brightness
 */
void FeedbackController::setBrightness(uint8_t brightness) {
    _brightness = brightness;
    DEBUG_PRINTF("LED brightness set to %d\n", brightness);
}

/**
 * Set RGB color
 */
void FeedbackController::_setColor(uint8_t red, uint8_t green, uint8_t blue) {
    // For digital LEDs (non-PWM), we just turn them on/off
    digitalWrite(LED_RED_PIN, red > 0 ? HIGH : LOW);
    digitalWrite(LED_GREEN_PIN, green > 0 ? HIGH : LOW);
    digitalWrite(LED_BLUE_PIN, blue > 0 ? HIGH : LOW);

    // If you're using PWM-capable pins, uncomment these lines:
    // analogWrite(LED_RED_PIN, red);
    // analogWrite(LED_GREEN_PIN, green);
    // analogWrite(LED_BLUE_PIN, blue);
}

/**
 * Turn on LED
 */
void FeedbackController::_ledOn(uint8_t pin, uint8_t brightness) {
    digitalWrite(pin, HIGH);
    // For PWM: analogWrite(pin, brightness);
}

/**
 * Turn off LED
 */
void FeedbackController::_ledOff(uint8_t pin) {
    digitalWrite(pin, LOW);
}

/**
 * Play success beeps
 */
void FeedbackController::_playSuccessBeeps() {
    for (int i = 0; i < BUZZER_SUCCESS_BEEPS; i++) {
        playTone(BUZZER_SUCCESS_TONE, BUZZER_SUCCESS_DURATION);
        delay(BUZZER_SUCCESS_INTERVAL);
    }
}

/**
 * Play denied beep
 */
void FeedbackController::_playDeniedBeep() {
    for (int i = 0; i < BUZZER_DENIED_BEEPS; i++) {
        playTone(BUZZER_DENIED_TONE, BUZZER_DENIED_DURATION);
    }
}

/**
 * Play error beep
 */
void FeedbackController::_playErrorBeep() {
    playTone(BUZZER_ERROR_TONE, BUZZER_ERROR_DURATION);
    delay(100);
    playTone(BUZZER_ERROR_TONE, BUZZER_ERROR_DURATION);
}

/**
 * Blink LED
 */
void FeedbackController::_blinkLed(uint8_t pin, uint8_t count, uint16_t interval) {
    // Turn off all LEDs first
    allOff();

    for (uint8_t i = 0; i < count; i++) {
        _ledOn(pin, _brightness);
        delay(interval);
        _ledOff(pin);
        delay(interval);
    }
}

/**
 * FeedbackController.h
 *
 * Controls visual and audio feedback (LEDs and buzzer).
 * Provides user feedback for different system states.
 */

#ifndef FEEDBACK_CONTROLLER_H
#define FEEDBACK_CONTROLLER_H

#include <Arduino.h>
#include "config.h"

class FeedbackController {
public:
    /**
     * Constructor
     */
    FeedbackController();

    /**
     * Initialize feedback controller
     * @return true if initialization successful
     */
    bool begin();

    /**
     * Show idle state (blue LED pulsing)
     */
    void showIdleState();

    /**
     * Show WiFi connecting state (blue LED blinking fast)
     */
    void showConnecting();

    /**
     * Show card detected state (blue LED solid)
     */
    void showCardDetected();

    /**
     * Show access granted feedback (green LED + success beeps)
     */
    void showAccessGranted();

    /**
     * Show access denied feedback (red LED flashing + error beep)
     */
    void showAccessDenied();

    /**
     * Show error state (red LED + error beeps)
     */
    void showError();

    /**
     * Show authenticating state (blue/green alternating)
     */
    void showAuthenticating();

    /**
     * Turn off all feedback
     */
    void allOff();

    /**
     * Update non-blocking feedback (call this in loop for animations)
     */
    void update();

    /**
     * Test all feedback components
     * @return true if test successful
     */
    bool testFeedback();

    /**
     * Play a custom tone
     * @param frequency Frequency in Hz
     * @param duration Duration in milliseconds
     */
    void playTone(uint16_t frequency, uint16_t duration);

    /**
     * Set LED brightness (0-255)
     * @param brightness Brightness level
     */
    void setBrightness(uint8_t brightness);

private:
    uint8_t _brightness;
    uint32_t _lastBlinkTime;
    bool _blinkState;
    bool _isInitialized;

    /**
     * Set RGB LED color
     * @param red Red intensity (0-255)
     * @param green Green intensity (0-255)
     * @param blue Blue intensity (0-255)
     */
    void _setColor(uint8_t red, uint8_t green, uint8_t blue);

    /**
     * Turn on specific LED
     * @param pin LED pin number
     * @param brightness Brightness (0-255)
     */
    void _ledOn(uint8_t pin, uint8_t brightness = 255);

    /**
     * Turn off specific LED
     * @param pin LED pin number
     */
    void _ledOff(uint8_t pin);

    /**
     * Play success beep pattern
     */
    void _playSuccessBeeps();

    /**
     * Play denied beep pattern
     */
    void _playDeniedBeep();

    /**
     * Play error beep pattern
     */
    void _playErrorBeep();

    /**
     * Blink LED
     * @param pin LED pin
     * @param count Number of blinks
     * @param interval Interval between blinks (ms)
     */
    void _blinkLed(uint8_t pin, uint8_t count, uint16_t interval);
};

#endif // FEEDBACK_CONTROLLER_H

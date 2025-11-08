/**
 * GateController.h
 *
 * Controls the servo motor for gate operation.
 * Handles smooth opening and closing of the gate.
 */

#ifndef GATE_CONTROLLER_H
#define GATE_CONTROLLER_H

#include <Arduino.h>
#include <ESP32Servo.h>
#include "config.h"

// Gate states
enum GateState {
    GATE_STATE_CLOSED,
    GATE_STATE_OPENING,
    GATE_STATE_OPEN,
    GATE_STATE_CLOSING
};

class GateController {
public:
    /**
     * Constructor
     */
    GateController();

    /**
     * Initialize gate controller
     * @return true if initialization successful
     */
    bool begin();

    /**
     * Open the gate
     * @param smooth If true, open smoothly (slower). If false, open immediately.
     */
    void openGate(bool smooth = true);

    /**
     * Close the gate
     * @param smooth If true, close smoothly (slower). If false, close immediately.
     */
    void closeGate(bool smooth = true);

    /**
     * Check if gate is fully open
     * @return true if gate is open
     */
    bool isOpen();

    /**
     * Check if gate is fully closed
     * @return true if gate is closed
     */
    bool isClosed();

    /**
     * Get current gate state
     * @return Current gate state
     */
    GateState getState();

    /**
     * Get current gate angle
     * @return Current servo angle (0-180)
     */
    uint8_t getCurrentAngle();

    /**
     * Set gate to specific angle
     * @param angle Target angle (0-180)
     * @param smooth If true, move smoothly
     */
    void setAngle(uint8_t angle, bool smooth = true);

    /**
     * Emergency stop - immediately halt gate movement
     */
    void emergencyStop();

    /**
     * Test gate movement (open and close once)
     * @return true if test successful
     */
    bool testGate();

private:
    Servo _servo;
    GateState _state;
    uint8_t _currentAngle;
    uint8_t _openAngle;
    uint8_t _closedAngle;
    bool _isInitialized;

    /**
     * Move servo smoothly from current angle to target angle
     * @param targetAngle Target angle
     */
    void _moveSmooth(uint8_t targetAngle);

    /**
     * Move servo immediately to target angle
     * @param targetAngle Target angle
     */
    void _moveImmediate(uint8_t targetAngle);

    /**
     * Update gate state based on current angle
     */
    void _updateState();
};

#endif // GATE_CONTROLLER_H

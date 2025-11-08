/**
 * GateController.cpp
 *
 * Implementation of gate control functionality.
 */

#include "GateController.h"

/**
 * Constructor
 */
GateController::GateController() {
    _state = GATE_STATE_CLOSED;
    _currentAngle = GATE_CLOSED_ANGLE;
    _openAngle = GATE_OPEN_ANGLE;
    _closedAngle = GATE_CLOSED_ANGLE;
    _isInitialized = false;
}

/**
 * Initialize gate controller
 */
bool GateController::begin() {
    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║     Gate Controller Initialization    ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    // Set allowed servo frequency range (50Hz is standard for servos)
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    ESP32PWM::allocateTimer(2);
    ESP32PWM::allocateTimer(3);

    // Attach servo to pin
    _servo.setPeriodHertz(50);  // Standard 50Hz servo
    _servo.attach(SERVO_PIN, 500, 2400);  // Min/Max pulse width in microseconds

    if (!_servo.attached()) {
        DEBUG_PRINTLN("✗ Failed to attach servo!");
        return false;
    }

    DEBUG_PRINTF("✓ Servo attached to pin %d\n", SERVO_PIN);

    // Set initial position (closed)
    _servo.write(_closedAngle);
    _currentAngle = _closedAngle;
    _state = GATE_STATE_CLOSED;

    DEBUG_PRINTLN("\nGate Configuration:");
    DEBUG_PRINTF("  Closed Angle: %d°\n", _closedAngle);
    DEBUG_PRINTF("  Open Angle:   %d°\n", _openAngle);
    DEBUG_PRINTF("  Current:      %d° (Closed)\n", _currentAngle);
    DEBUG_PRINTLN("═══════════════════════════════════════");

    _isInitialized = true;

    // Small delay to let servo settle
    delay(500);

    return true;
}

/**
 * Open the gate
 */
void GateController::openGate(bool smooth) {
    if (!_isInitialized) {
        DEBUG_PRINTLN("✗ Gate controller not initialized!");
        return;
    }

    if (_state == GATE_STATE_OPEN) {
        DEBUG_PRINTLN("Gate is already open");
        return;
    }

    DEBUG_PRINTLN("\n▶ Opening gate...");
    _state = GATE_STATE_OPENING;

    if (smooth) {
        _moveSmooth(_openAngle);
    } else {
        _moveImmediate(_openAngle);
    }

    _state = GATE_STATE_OPEN;
    DEBUG_PRINTLN("✓ Gate opened");
}

/**
 * Close the gate
 */
void GateController::closeGate(bool smooth) {
    if (!_isInitialized) {
        DEBUG_PRINTLN("✗ Gate controller not initialized!");
        return;
    }

    if (_state == GATE_STATE_CLOSED) {
        DEBUG_PRINTLN("Gate is already closed");
        return;
    }

    DEBUG_PRINTLN("\n▶ Closing gate...");
    _state = GATE_STATE_CLOSING;

    if (smooth) {
        _moveSmooth(_closedAngle);
    } else {
        _moveImmediate(_closedAngle);
    }

    _state = GATE_STATE_CLOSED;
    DEBUG_PRINTLN("✓ Gate closed");
}

/**
 * Check if gate is open
 */
bool GateController::isOpen() {
    return (_state == GATE_STATE_OPEN);
}

/**
 * Check if gate is closed
 */
bool GateController::isClosed() {
    return (_state == GATE_STATE_CLOSED);
}

/**
 * Get gate state
 */
GateState GateController::getState() {
    return _state;
}

/**
 * Get current angle
 */
uint8_t GateController::getCurrentAngle() {
    return _currentAngle;
}

/**
 * Set specific angle
 */
void GateController::setAngle(uint8_t angle, bool smooth) {
    if (!_isInitialized) {
        DEBUG_PRINTLN("✗ Gate controller not initialized!");
        return;
    }

    // Constrain angle to valid range
    angle = constrain(angle, 0, 180);

    DEBUG_PRINTF("Setting gate angle to %d°\n", angle);

    if (smooth) {
        _moveSmooth(angle);
    } else {
        _moveImmediate(angle);
    }

    _updateState();
}

/**
 * Emergency stop
 */
void GateController::emergencyStop() {
    DEBUG_PRINTLN("\n⚠ EMERGENCY STOP - Gate halted!");

    // Immediately stop at current position
    _servo.write(_currentAngle);

    // Update state based on current position
    _updateState();
}

/**
 * Test gate
 */
bool GateController::testGate() {
    if (!_isInitialized) {
        DEBUG_PRINTLN("✗ Gate controller not initialized!");
        return false;
    }

    DEBUG_PRINTLN("\n╔═══════════════════════════════════════╗");
    DEBUG_PRINTLN("║          Gate Movement Test           ║");
    DEBUG_PRINTLN("╚═══════════════════════════════════════╝");

    DEBUG_PRINTLN("Testing gate movement...");

    // Start from closed position
    closeGate(false);
    delay(1000);

    // Open gate
    DEBUG_PRINTLN("Opening gate...");
    openGate(true);
    delay(2000);

    // Close gate
    DEBUG_PRINTLN("Closing gate...");
    closeGate(true);
    delay(1000);

    DEBUG_PRINTLN("✓ Gate test complete");
    DEBUG_PRINTLN("═══════════════════════════════════════");

    return true;
}

/**
 * Move servo smoothly
 */
void GateController::_moveSmooth(uint8_t targetAngle) {
    // Determine direction
    int8_t step = (_currentAngle < targetAngle) ? 1 : -1;

    // Move one degree at a time
    while (_currentAngle != targetAngle) {
        _currentAngle += step;
        _servo.write(_currentAngle);
        delay(GATE_MOVE_DELAY);  // Delay for smooth movement
    }

    _currentAngle = targetAngle;
}

/**
 * Move servo immediately
 */
void GateController::_moveImmediate(uint8_t targetAngle) {
    _servo.write(targetAngle);
    _currentAngle = targetAngle;

    // Small delay to let servo reach position
    delay(500);
}

/**
 * Update state based on angle
 */
void GateController::_updateState() {
    if (_currentAngle == _closedAngle) {
        _state = GATE_STATE_CLOSED;
    } else if (_currentAngle == _openAngle) {
        _state = GATE_STATE_OPEN;
    } else if (_currentAngle > _closedAngle && _currentAngle < _openAngle) {
        // Somewhere in between - determine based on direction
        if (abs(_currentAngle - _openAngle) < abs(_currentAngle - _closedAngle)) {
            _state = GATE_STATE_OPENING;
        } else {
            _state = GATE_STATE_CLOSING;
        }
    }
}

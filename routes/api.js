/**
 * API Routes
 *
 * Main API routes for ESP32 device communication.
 * These endpoints are called by the RFID reader hardware.
 */

const express = require('express');
const router = express.Router();

// Import controllers
const { checkInController, checkOutController } = require('../controllers/authController');

/**
 * @route   POST /api/check-in
 * @desc    Check-in endpoint for RFID authentication
 * @access  Public (called by ESP32 device)
 * @body    { uid: "C7 B1 1A 29", entryPoint: "MainGate", deviceId: "ESP32_001" }
 * @returns { status: "authorized", name: "John Doe", ... }
 */
router.post('/check-in', checkInController);

/**
 * @route   POST /api/check-out
 * @desc    Check-out endpoint (optional - for exit tracking)
 * @access  Public (called by ESP32 device)
 * @body    { uid: "C7 B1 1A 29" }
 * @returns { status: "success", message: "Check-out successful" }
 */
router.post('/check-out', checkOutController);

/**
 * @route   GET /api/health
 * @desc    Health check endpoint
 * @access  Public
 * @returns { status: "ok", timestamp: "..." }
 */
router.get('/health', (req, res) => {
  res.status(200).json({
    status: 'ok',
    message: 'RFID Gate Authentication Server is running',
    timestamp: new Date().toISOString(),
    uptime: process.uptime()
  });
});

module.exports = router;

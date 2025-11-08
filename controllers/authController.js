/**
 * Authentication Controller
 *
 * Handles the core business logic for RFID gate authentication.
 * This controller processes check-in requests from ESP32 devices.
 */

const User = require('../models/User');
const VisitLog = require('../models/VisitLog');
const CurrentVisitor = require('../models/CurrentVisitor');

/**
 * Check-in Controller
 *
 * Main endpoint called by ESP32 when an RFID card is scanned.
 * Validates the user, logs the visit, and updates current visitors.
 *
 * @route POST /api/check-in
 * @param {Object} req - Express request object
 * @param {Object} req.body - Request body
 * @param {string} req.body.uid - RFID card UID (e.g., "C7 B1 1A 29")
 * @param {string} [req.body.entryPoint] - Optional entry point identifier
 * @param {string} [req.body.deviceId] - Optional ESP32 device identifier
 * @param {Object} res - Express response object
 * @returns {Object} JSON response with authorization status
 */
const checkInController = async (req, res) => {
  try {
    // Step 1: Extract and validate UID from request body
    const { uid, entryPoint = 'MainGate', deviceId } = req.body;

    // Validate that UID is provided
    if (!uid) {
      return res.status(400).json({
        status: 'error',
        message: 'UID is required'
      });
    }

    // Normalize UID (uppercase, trim whitespace)
    const normalizedUID = uid.toUpperCase().trim();

    console.log(`🔍 Check-in attempt - UID: ${normalizedUID}, Entry Point: ${entryPoint}`);

    // Step 2: Find user by UID in the database
    const user = await User.findByUID(normalizedUID);

    // Step 3: Handle case where user is not found
    if (!user) {
      console.log(`❌ Access denied - User not found: ${normalizedUID}`);

      // Log the unauthorized attempt
      await VisitLog.create({
        uid: normalizedUID,
        name: 'Unknown User',
        status: 'denied',
        denialReason: 'user_not_found',
        entryPoint,
        deviceId,
        timestamp: new Date()
      });

      // Return 404 Not Found response
      return res.status(404).json({
        status: 'denied',
        message: 'Access denied - User not found',
        reason: 'user_not_found'
      });
    }

    // Step 4: Check if user status allows access
    if (user.status !== 'active') {
      console.log(`❌ Access denied - User ${user.name} has status: ${user.status}`);

      // Determine denial reason
      let denialReason = 'inactive';
      if (user.status === 'suspended') {
        denialReason = 'suspended';
      } else if (user.status === 'expired') {
        denialReason = 'expired';
      }

      // Log the denied attempt
      await VisitLog.create({
        uid: normalizedUID,
        name: user.name,
        status: 'denied',
        denialReason,
        entryPoint,
        department: user.department,
        userId: user._id,
        deviceId,
        timestamp: new Date()
      });

      // Return 403 Forbidden response
      return res.status(403).json({
        status: 'denied',
        message: `Access denied - Account is ${user.status}`,
        reason: denialReason,
        name: user.name
      });
    }

    // Step 5: User is authorized - Process successful check-in
    console.log(`✅ Access authorized - Welcome ${user.name}!`);

    // Log the successful visit
    const visitLog = await VisitLog.create({
      uid: normalizedUID,
      name: user.name,
      status: 'authorized',
      entryPoint,
      department: user.department,
      userId: user._id,
      deviceId,
      timestamp: new Date()
    });

    // Update current visitors collection (upsert: add if doesn't exist, update if exists)
    const currentVisitor = await CurrentVisitor.findOneAndUpdate(
      { uid: normalizedUID }, // Find by UID
      {
        uid: normalizedUID,
        name: user.name,
        entryTime: new Date(),
        entryPoint,
        department: user.department,
        userId: user._id,
        lastUpdated: new Date(),
        isInside: true
      },
      {
        upsert: true, // Create if doesn't exist
        new: true,    // Return the updated document
        setDefaultsOnInsert: true
      }
    );

    // Return 200 OK success response
    return res.status(200).json({
      status: 'authorized',
      message: 'Access granted',
      name: user.name,
      department: user.department,
      uid: normalizedUID,
      timestamp: visitLog.timestamp
    });

  } catch (error) {
    // Handle any unexpected errors
    console.error('❌ Error in check-in controller:', error);

    return res.status(500).json({
      status: 'error',
      message: 'Internal server error',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Check-out Controller (Optional)
 *
 * Endpoint for tracking when users exit the facility.
 *
 * @route POST /api/check-out
 * @param {Object} req - Express request object
 * @param {Object} req.body - Request body
 * @param {string} req.body.uid - RFID card UID
 * @param {Object} res - Express response object
 * @returns {Object} JSON response
 */
const checkOutController = async (req, res) => {
  try {
    const { uid } = req.body;

    if (!uid) {
      return res.status(400).json({
        status: 'error',
        message: 'UID is required'
      });
    }

    const normalizedUID = uid.toUpperCase().trim();

    console.log(`👋 Check-out attempt - UID: ${normalizedUID}`);

    // Find the user
    const user = await User.findByUID(normalizedUID);

    if (!user) {
      return res.status(404).json({
        status: 'error',
        message: 'User not found'
      });
    }

    // Check if user is currently inside
    const isInside = await CurrentVisitor.isUserInside(normalizedUID);

    if (!isInside) {
      return res.status(400).json({
        status: 'error',
        message: 'User is not currently checked in'
      });
    }

    // Remove from current visitors or mark as checked out
    await CurrentVisitor.findOneAndDelete({ uid: normalizedUID });

    console.log(`✅ Check-out successful - Goodbye ${user.name}!`);

    return res.status(200).json({
      status: 'success',
      message: 'Check-out successful',
      name: user.name,
      timestamp: new Date()
    });

  } catch (error) {
    console.error('❌ Error in check-out controller:', error);

    return res.status(500).json({
      status: 'error',
      message: 'Internal server error',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

module.exports = {
  checkInController,
  checkOutController
};

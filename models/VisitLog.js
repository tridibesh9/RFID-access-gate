/**
 * Visit Log Model
 *
 * Records all gate access attempts (both authorized and denied).
 * This provides an audit trail for security and monitoring purposes.
 */

const mongoose = require('mongoose');

const visitLogSchema = new mongoose.Schema({
  // RFID card UID
  uid: {
    type: String,
    required: [true, 'UID is required'],
    trim: true,
    uppercase: true,
    index: true // Index for faster queries
  },

  // User's name (captured at the time of the visit)
  name: {
    type: String,
    required: [true, 'Name is required'],
    trim: true
  },

  // Timestamp of the access attempt
  timestamp: {
    type: Date,
    default: Date.now,
    index: true // Index for faster date-based queries
  },

  // Access status: authorized or denied
  status: {
    type: String,
    required: [true, 'Status is required'],
    enum: {
      values: ['authorized', 'denied'],
      message: 'Status must be either authorized or denied'
    },
    index: true // Index for filtering by status
  },

  // Entry point where the access was attempted
  entryPoint: {
    type: String,
    default: 'MainGate',
    trim: true
  },

  // Reason for denial (if applicable)
  denialReason: {
    type: String,
    enum: ['user_not_found', 'suspended', 'expired', 'inactive', 'other'],
    default: null
  },

  // User's department at the time of visit
  department: {
    type: String,
    trim: true
  },

  // Reference to the User document (if user exists)
  userId: {
    type: mongoose.Schema.Types.ObjectId,
    ref: 'User',
    default: null
  },

  // Device information (ESP32 device ID or location)
  deviceId: {
    type: String,
    trim: true
  },

  // Additional metadata
  metadata: {
    type: Map,
    of: String
  }
}, {
  timestamps: false // We're using our own timestamp field
});

// Compound index for efficient querying by date range and status
visitLogSchema.index({ timestamp: -1, status: 1 });

// Compound index for user-specific logs
visitLogSchema.index({ uid: 1, timestamp: -1 });

// Compound index for entry point analytics
visitLogSchema.index({ entryPoint: 1, timestamp: -1 });

// Static method to get logs for a specific date range
visitLogSchema.statics.getLogsByDateRange = function(startDate, endDate) {
  return this.find({
    timestamp: {
      $gte: startDate,
      $lte: endDate
    }
  }).sort({ timestamp: -1 });
};

// Static method to get logs for a specific UID
visitLogSchema.statics.getLogsByUID = function(uid, limit = 50) {
  return this.find({ uid: uid.toUpperCase().trim() })
    .sort({ timestamp: -1 })
    .limit(limit);
};

// Static method to get denied access attempts
visitLogSchema.statics.getDeniedAttempts = function(limit = 100) {
  return this.find({ status: 'denied' })
    .sort({ timestamp: -1 })
    .limit(limit);
};

// Static method to get today's logs
visitLogSchema.statics.getTodayLogs = function() {
  const startOfDay = new Date();
  startOfDay.setHours(0, 0, 0, 0);

  const endOfDay = new Date();
  endOfDay.setHours(23, 59, 59, 999);

  return this.find({
    timestamp: {
      $gte: startOfDay,
      $lte: endOfDay
    }
  }).sort({ timestamp: -1 });
};

// Static method to get visit statistics
visitLogSchema.statics.getStatistics = async function(startDate, endDate) {
  return this.aggregate([
    {
      $match: {
        timestamp: {
          $gte: startDate,
          $lte: endDate
        }
      }
    },
    {
      $group: {
        _id: '$status',
        count: { $sum: 1 }
      }
    }
  ]);
};

const VisitLog = mongoose.model('VisitLog', visitLogSchema);

module.exports = VisitLog;

/**
 * Current Visitor Model
 *
 * Tracks users who are currently inside the facility.
 * This collection maintains a real-time view of who is present.
 * Entries are added when users check in and can be removed when they check out.
 */

const mongoose = require('mongoose');

const currentVisitorSchema = new mongoose.Schema({
  // RFID card UID (unique - only one entry per user)
  uid: {
    type: String,
    required: [true, 'UID is required'],
    unique: true,
    trim: true,
    uppercase: true,
    index: true // Index for faster queries
  },

  // User's name
  name: {
    type: String,
    required: [true, 'Name is required'],
    trim: true
  },

  // Entry time (when the user checked in)
  entryTime: {
    type: Date,
    default: Date.now,
    index: true // Index for time-based queries
  },

  // Entry point where the user entered
  entryPoint: {
    type: String,
    default: 'MainGate',
    trim: true
  },

  // User's department
  department: {
    type: String,
    trim: true
  },

  // Reference to the User document
  userId: {
    type: mongoose.Schema.Types.ObjectId,
    ref: 'User',
    required: true
  },

  // Last updated timestamp (for tracking stale entries)
  lastUpdated: {
    type: Date,
    default: Date.now
  },

  // Flag to indicate if this is a checkout or checkin
  // Can be extended for entry/exit tracking
  isInside: {
    type: Boolean,
    default: true
  },

  // Additional metadata
  metadata: {
    type: Map,
    of: String
  }
}, {
  timestamps: true // Automatically manage createdAt and updatedAt
});

// Index for filtering by entry time
currentVisitorSchema.index({ entryTime: -1 });

// Index for filtering by department
currentVisitorSchema.index({ department: 1 });

// Compound index for entry point analytics
currentVisitorSchema.index({ entryPoint: 1, entryTime: -1 });

// Virtual property to calculate duration inside
currentVisitorSchema.virtual('durationInside').get(function() {
  return Date.now() - this.entryTime.getTime();
});

// Static method to get all current visitors
currentVisitorSchema.statics.getAllVisitors = function() {
  return this.find({ isInside: true })
    .sort({ entryTime: -1 })
    .populate('userId', 'name uid department status');
};

// Static method to get visitor count
currentVisitorSchema.statics.getVisitorCount = function() {
  return this.countDocuments({ isInside: true });
};

// Static method to get visitors by department
currentVisitorSchema.statics.getVisitorsByDepartment = function(department) {
  return this.find({
    department: department,
    isInside: true
  }).sort({ entryTime: -1 });
};

// Static method to check if a user is currently inside
currentVisitorSchema.statics.isUserInside = async function(uid) {
  if (!uid) {
    return false;
  }
  const visitor = await this.findOne({
    uid: uid.toUpperCase().trim(),
    isInside: true
  });
  return !!visitor;
};

// Static method to mark visitor as exited
currentVisitorSchema.statics.checkOut = async function(uid) {
  return this.findOneAndUpdate(
    { uid: uid.toUpperCase().trim() },
    {
      isInside: false,
      lastUpdated: Date.now()
    },
    { new: true }
  );
};

// Static method to clean up old entries (visitors who might have left but didn't check out)
currentVisitorSchema.statics.cleanupStaleEntries = async function(hoursThreshold = 24) {
  const thresholdTime = new Date(Date.now() - (hoursThreshold * 60 * 60 * 1000));
  return this.deleteMany({
    entryTime: { $lt: thresholdTime },
    isInside: true
  });
};

// Instance method to calculate time spent inside (in minutes)
currentVisitorSchema.methods.getTimeInside = function() {
  const durationMs = Date.now() - this.entryTime.getTime();
  return Math.floor(durationMs / (1000 * 60)); // Convert to minutes
};

const CurrentVisitor = mongoose.model('CurrentVisitor', currentVisitorSchema);

module.exports = CurrentVisitor;

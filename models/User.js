/**
 * User Model
 *
 * Represents a user in the RFID gate authentication system.
 * Each user has a unique RFID UID and can have different statuses
 * (active, suspended, expired) that determine their access rights.
 */

const mongoose = require('mongoose');

const userSchema = new mongoose.Schema({
  // User's full name
  name: {
    type: String,
    required: [true, 'Name is required'],
    trim: true,
    minlength: [2, 'Name must be at least 2 characters long'],
    maxlength: [100, 'Name cannot exceed 100 characters']
  },

  // RFID card UID (unique identifier)
  uid: {
    type: String,
    required: [true, 'UID is required'],
    unique: true,
    trim: true,
    uppercase: true, // Store UIDs in uppercase for consistency
    index: true, // Index for faster queries
    validate: {
      validator: function(v) {
        // Validate UID format (e.g., "C7 B1 1A 29" or "C7B11A29")
        return /^[0-9A-F\s]+$/.test(v);
      },
      message: 'UID must contain only hexadecimal characters and spaces'
    }
  },

  // User's current status
  status: {
    type: String,
    required: [true, 'Status is required'],
    enum: {
      values: ['active', 'suspended', 'expired'],
      message: 'Status must be either active, suspended, or expired'
    },
    default: 'active'
  },

  // Department or group the user belongs to
  department: {
    type: String,
    trim: true,
    maxlength: [50, 'Department name cannot exceed 50 characters']
  },

  // Email (optional, for notifications)
  email: {
    type: String,
    trim: true,
    lowercase: true,
    match: [/^\w+([\.-]?\w+)*@\w+([\.-]?\w+)*(\.\w{2,3})+$/, 'Please provide a valid email']
  },

  // Phone number (optional)
  phone: {
    type: String,
    trim: true
  },

  // Account creation date
  createdAt: {
    type: Date,
    default: Date.now
  },

  // Last updated date
  updatedAt: {
    type: Date,
    default: Date.now
  },

  // Additional notes or remarks
  notes: {
    type: String,
    maxlength: [500, 'Notes cannot exceed 500 characters']
  }
}, {
  timestamps: true // Automatically manage createdAt and updatedAt
});

// Index for faster queries on status
userSchema.index({ status: 1 });

// Index for faster queries on department
userSchema.index({ department: 1 });

// Virtual property to check if user is authorized
userSchema.virtual('isAuthorized').get(function() {
  return this.status === 'active';
});

// Pre-save middleware to normalize UID format
userSchema.pre('save', function(next) {
  if (this.isModified('uid')) {
    // Normalize UID format (uppercase, with spaces)
    this.uid = this.uid.toUpperCase().trim();
  }
  next();
});

// Instance method to check if user can access
userSchema.methods.canAccess = function() {
  return this.status === 'active';
};

// Static method to find user by UID
userSchema.statics.findByUID = function(uid) {
  return this.findOne({ uid: uid.toUpperCase().trim() });
};

const User = mongoose.model('User', userSchema);

module.exports = User;

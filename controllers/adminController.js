/**
 * Admin Controller
 *
 * Provides administrative endpoints for managing users, viewing logs,
 * and monitoring the system. These endpoints are intended for admin
 * dashboard or management interfaces.
 */

const User = require('../models/User');
const VisitLog = require('../models/VisitLog');
const CurrentVisitor = require('../models/CurrentVisitor');

/**
 * ============================================
 * USER MANAGEMENT ENDPOINTS
 * ============================================
 */

/**
 * Get all users
 * @route GET /api/admin/users
 */
const getAllUsers = async (req, res) => {
  try {
    const { status, department, search, page = 1, limit = 50 } = req.query;

    // Build filter object
    const filter = {};

    if (status) {
      filter.status = status;
    }

    if (department) {
      filter.department = department;
    }

    if (search) {
      filter.$or = [
        { name: { $regex: search, $options: 'i' } },
        { uid: { $regex: search, $options: 'i' } },
        { email: { $regex: search, $options: 'i' } }
      ];
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Get users with pagination
    const users = await User.find(filter)
      .sort({ createdAt: -1 })
      .limit(parseInt(limit))
      .skip(skip)
      .select('-__v');

    // Get total count for pagination
    const total = await User.countDocuments(filter);

    res.status(200).json({
      status: 'success',
      data: {
        users,
        pagination: {
          total,
          page: parseInt(page),
          limit: parseInt(limit),
          pages: Math.ceil(total / limit)
        }
      }
    });

  } catch (error) {
    console.error('Error fetching users:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch users',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Get user by ID
 * @route GET /api/admin/users/:id
 */
const getUserById = async (req, res) => {
  try {
    const user = await User.findById(req.params.id);

    if (!user) {
      return res.status(404).json({
        status: 'error',
        message: 'User not found'
      });
    }

    // Get user's recent visit history
    const recentVisits = await VisitLog.find({ userId: user._id })
      .sort({ timestamp: -1 })
      .limit(10);

    // Check if user is currently inside (only if UID exists)
    const isInside = user.uid ? await CurrentVisitor.isUserInside(user.uid) : false;

    res.status(200).json({
      status: 'success',
      data: {
        user,
        recentVisits,
        isCurrentlyInside: isInside
      }
    });

  } catch (error) {
    console.error('Error fetching user:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch user',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Create new user
 * @route POST /api/admin/users
 */
const createUser = async (req, res) => {
  try {
    const { name, uid, status, department, email, phone, notes } = req.body;

    // Validate required fields
    if (!name || !uid) {
      return res.status(400).json({
        status: 'error',
        message: 'Name and UID are required'
      });
    }

    // Check if UID already exists
    const existingUser = await User.findOne({ uid: uid.toUpperCase().trim() });
    if (existingUser) {
      return res.status(409).json({
        status: 'error',
        message: 'User with this UID already exists'
      });
    }

    // Create new user
    const user = await User.create({
      name,
      uid,
      status: status || 'active',
      department,
      email,
      phone,
      notes
    });

    console.log(`✅ New user created: ${user.name} (${user.uid})`);

    res.status(201).json({
      status: 'success',
      message: 'User created successfully',
      data: { user }
    });

  } catch (error) {
    console.error('Error creating user:', error);

    // Handle validation errors
    if (error.name === 'ValidationError') {
      return res.status(400).json({
        status: 'error',
        message: 'Validation failed',
        errors: Object.values(error.errors).map(err => err.message)
      });
    }

    res.status(500).json({
      status: 'error',
      message: 'Failed to create user',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Update user
 * @route PUT /api/admin/users/:id
 */
const updateUser = async (req, res) => {
  try {
    const { name, uid, status, department, email, phone, notes } = req.body;

    // Find user
    const user = await User.findById(req.params.id);

    if (!user) {
      return res.status(404).json({
        status: 'error',
        message: 'User not found'
      });
    }

    // Check if new UID conflicts with existing user
    if (uid && uid !== user.uid) {
      const existingUser = await User.findOne({ uid: uid.toUpperCase().trim() });
      if (existingUser && existingUser._id.toString() !== user._id.toString()) {
        return res.status(409).json({
          status: 'error',
          message: 'Another user with this UID already exists'
        });
      }
    }

    // Update fields
    if (name) user.name = name;
    if (uid) user.uid = uid;
    if (status) user.status = status;
    if (department !== undefined) user.department = department;
    if (email !== undefined) user.email = email;
    if (phone !== undefined) user.phone = phone;
    if (notes !== undefined) user.notes = notes;

    await user.save();

    console.log(`✅ User updated: ${user.name} (${user.uid})`);

    res.status(200).json({
      status: 'success',
      message: 'User updated successfully',
      data: { user }
    });

  } catch (error) {
    console.error('Error updating user:', error);

    if (error.name === 'ValidationError') {
      return res.status(400).json({
        status: 'error',
        message: 'Validation failed',
        errors: Object.values(error.errors).map(err => err.message)
      });
    }

    res.status(500).json({
      status: 'error',
      message: 'Failed to update user',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Delete user
 * @route DELETE /api/admin/users/:id
 */
const deleteUser = async (req, res) => {
  try {
    const user = await User.findById(req.params.id);

    if (!user) {
      return res.status(404).json({
        status: 'error',
        message: 'User not found'
      });
    }

    // Remove from current visitors if present
    await CurrentVisitor.findOneAndDelete({ uid: user.uid });

    // Delete user
    await User.findByIdAndDelete(req.params.id);

    console.log(`🗑️  User deleted: ${user.name} (${user.uid})`);

    res.status(200).json({
      status: 'success',
      message: 'User deleted successfully'
    });

  } catch (error) {
    console.error('Error deleting user:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to delete user',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * ============================================
 * VISIT LOG ENDPOINTS
 * ============================================
 */

/**
 * Get all visit logs
 * @route GET /api/admin/logs
 */
const getVisitLogs = async (req, res) => {
  try {
    const {
      status,
      uid,
      entryPoint,
      startDate,
      endDate,
      page = 1,
      limit = 100
    } = req.query;

    // Build filter object
    const filter = {};

    if (status) {
      filter.status = status;
    }

    if (uid) {
      filter.uid = uid.toUpperCase().trim();
    }

    if (entryPoint) {
      filter.entryPoint = entryPoint;
    }

    if (startDate || endDate) {
      filter.timestamp = {};
      if (startDate) {
        filter.timestamp.$gte = new Date(startDate);
      }
      if (endDate) {
        filter.timestamp.$lte = new Date(endDate);
      }
    }

    // Calculate pagination
    const skip = (page - 1) * limit;

    // Get logs with pagination
    const logs = await VisitLog.find(filter)
      .sort({ timestamp: -1 })
      .limit(parseInt(limit))
      .skip(skip)
      .populate('userId', 'name department status');

    // Get total count
    const total = await VisitLog.countDocuments(filter);

    res.status(200).json({
      status: 'success',
      data: {
        logs,
        pagination: {
          total,
          page: parseInt(page),
          limit: parseInt(limit),
          pages: Math.ceil(total / limit)
        }
      }
    });

  } catch (error) {
    console.error('Error fetching logs:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch logs',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Get today's visit logs
 * @route GET /api/admin/logs/today
 */
const getTodayLogs = async (req, res) => {
  try {
    const logs = await VisitLog.getTodayLogs();

    res.status(200).json({
      status: 'success',
      data: {
        logs,
        count: logs.length
      }
    });

  } catch (error) {
    console.error('Error fetching today\'s logs:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch today\'s logs',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Get denied access attempts
 * @route GET /api/admin/logs/denied
 */
const getDeniedAttempts = async (req, res) => {
  try {
    const { limit = 100 } = req.query;

    const logs = await VisitLog.getDeniedAttempts(parseInt(limit));

    res.status(200).json({
      status: 'success',
      data: {
        logs,
        count: logs.length
      }
    });

  } catch (error) {
    console.error('Error fetching denied attempts:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch denied attempts',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * ============================================
 * CURRENT VISITORS ENDPOINTS
 * ============================================
 */

/**
 * Get all current visitors
 * @route GET /api/admin/visitors/current
 */
const getCurrentVisitors = async (req, res) => {
  try {
    const { department } = req.query;

    let visitors;

    if (department) {
      visitors = await CurrentVisitor.getVisitorsByDepartment(department);
    } else {
      visitors = await CurrentVisitor.getAllVisitors();
    }

    // Get count
    const count = await CurrentVisitor.getVisitorCount();

    res.status(200).json({
      status: 'success',
      data: {
        visitors,
        count
      }
    });

  } catch (error) {
    console.error('Error fetching current visitors:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch current visitors',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Get visitor count
 * @route GET /api/admin/visitors/count
 */
const getVisitorCount = async (req, res) => {
  try {
    const count = await CurrentVisitor.getVisitorCount();

    res.status(200).json({
      status: 'success',
      data: { count }
    });

  } catch (error) {
    console.error('Error fetching visitor count:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch visitor count',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * ============================================
 * STATISTICS & ANALYTICS ENDPOINTS
 * ============================================
 */

/**
 * Get dashboard statistics
 * @route GET /api/admin/stats/dashboard
 */
const getDashboardStats = async (req, res) => {
  try {
    // Get current visitor count
    const currentVisitorCount = await CurrentVisitor.getVisitorCount();

    // Get total users
    const totalUsers = await User.countDocuments();
    const activeUsers = await User.countDocuments({ status: 'active' });
    const suspendedUsers = await User.countDocuments({ status: 'suspended' });

    // Get today's logs
    const todayLogs = await VisitLog.getTodayLogs();
    const todayAuthorized = todayLogs.filter(log => log.status === 'authorized').length;
    const todayDenied = todayLogs.filter(log => log.status === 'denied').length;

    // Get this week's statistics
    const weekStart = new Date();
    weekStart.setDate(weekStart.getDate() - 7);
    weekStart.setHours(0, 0, 0, 0);

    const weekLogs = await VisitLog.find({
      timestamp: { $gte: weekStart }
    });

    const weekAuthorized = weekLogs.filter(log => log.status === 'authorized').length;
    const weekDenied = weekLogs.filter(log => log.status === 'denied').length;

    // Recent denied attempts (last 10)
    const recentDenied = await VisitLog.getDeniedAttempts(10);

    res.status(200).json({
      status: 'success',
      data: {
        currentVisitors: currentVisitorCount,
        users: {
          total: totalUsers,
          active: activeUsers,
          suspended: suspendedUsers
        },
        today: {
          total: todayLogs.length,
          authorized: todayAuthorized,
          denied: todayDenied
        },
        week: {
          total: weekLogs.length,
          authorized: weekAuthorized,
          denied: weekDenied
        },
        recentDenied
      }
    });

  } catch (error) {
    console.error('Error fetching dashboard stats:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch dashboard statistics',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

/**
 * Get visit statistics by date range
 * @route GET /api/admin/stats/visits
 */
const getVisitStats = async (req, res) => {
  try {
    const { startDate, endDate } = req.query;

    if (!startDate || !endDate) {
      return res.status(400).json({
        status: 'error',
        message: 'Start date and end date are required'
      });
    }

    const start = new Date(startDate);
    const end = new Date(endDate);

    const statistics = await VisitLog.getStatistics(start, end);

    // Get logs grouped by entry point
    const entryPointStats = await VisitLog.aggregate([
      {
        $match: {
          timestamp: { $gte: start, $lte: end }
        }
      },
      {
        $group: {
          _id: '$entryPoint',
          count: { $sum: 1 }
        }
      }
    ]);

    // Get logs grouped by date
    const dailyStats = await VisitLog.aggregate([
      {
        $match: {
          timestamp: { $gte: start, $lte: end }
        }
      },
      {
        $group: {
          _id: {
            $dateToString: { format: '%Y-%m-%d', date: '$timestamp' }
          },
          authorized: {
            $sum: { $cond: [{ $eq: ['$status', 'authorized'] }, 1, 0] }
          },
          denied: {
            $sum: { $cond: [{ $eq: ['$status', 'denied'] }, 1, 0] }
          },
          total: { $sum: 1 }
        }
      },
      {
        $sort: { _id: 1 }
      }
    ]);

    res.status(200).json({
      status: 'success',
      data: {
        overall: statistics,
        byEntryPoint: entryPointStats,
        daily: dailyStats
      }
    });

  } catch (error) {
    console.error('Error fetching visit stats:', error);
    res.status(500).json({
      status: 'error',
      message: 'Failed to fetch visit statistics',
      error: process.env.NODE_ENV === 'development' ? error.message : undefined
    });
  }
};

module.exports = {
  // User management
  getAllUsers,
  getUserById,
  createUser,
  updateUser,
  deleteUser,

  // Visit logs
  getVisitLogs,
  getTodayLogs,
  getDeniedAttempts,

  // Current visitors
  getCurrentVisitors,
  getVisitorCount,

  // Statistics
  getDashboardStats,
  getVisitStats
};

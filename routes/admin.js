/**
 * Admin Routes
 *
 * Administrative routes for managing users, viewing logs,
 * and monitoring the system. These endpoints are intended
 * for the admin dashboard or management interface.
 *
 * Note: In production, these routes should be protected with
 * authentication middleware (e.g., JWT, session-based auth).
 */

const express = require('express');
const router = express.Router();

// Import admin controllers
const {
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
} = require('../controllers/adminController');

/**
 * ============================================
 * USER MANAGEMENT ROUTES
 * ============================================
 */

/**
 * @route   GET /api/admin/users
 * @desc    Get all users with filtering and pagination
 * @access  Admin
 * @query   status, department, search, page, limit
 */
router.get('/users', getAllUsers);

/**
 * @route   GET /api/admin/users/:id
 * @desc    Get user by ID with recent visit history
 * @access  Admin
 */
router.get('/users/:id', getUserById);

/**
 * @route   POST /api/admin/users
 * @desc    Create new user
 * @access  Admin
 * @body    { name, uid, status, department, email, phone, notes }
 */
router.post('/users', createUser);

/**
 * @route   PUT /api/admin/users/:id
 * @desc    Update user
 * @access  Admin
 * @body    { name, uid, status, department, email, phone, notes }
 */
router.put('/users/:id', updateUser);

/**
 * @route   DELETE /api/admin/users/:id
 * @desc    Delete user
 * @access  Admin
 */
router.delete('/users/:id', deleteUser);

/**
 * ============================================
 * VISIT LOG ROUTES
 * ============================================
 */

/**
 * @route   GET /api/admin/logs
 * @desc    Get all visit logs with filtering and pagination
 * @access  Admin
 * @query   status, uid, entryPoint, startDate, endDate, page, limit
 */
router.get('/logs', getVisitLogs);

/**
 * @route   GET /api/admin/logs/today
 * @desc    Get today's visit logs
 * @access  Admin
 */
router.get('/logs/today', getTodayLogs);

/**
 * @route   GET /api/admin/logs/denied
 * @desc    Get denied access attempts
 * @access  Admin
 * @query   limit
 */
router.get('/logs/denied', getDeniedAttempts);

/**
 * ============================================
 * CURRENT VISITORS ROUTES
 * ============================================
 */

/**
 * @route   GET /api/admin/visitors/current
 * @desc    Get all current visitors
 * @access  Admin
 * @query   department
 */
router.get('/visitors/current', getCurrentVisitors);

/**
 * @route   GET /api/admin/visitors/count
 * @desc    Get current visitor count
 * @access  Admin
 */
router.get('/visitors/count', getVisitorCount);

/**
 * ============================================
 * STATISTICS & ANALYTICS ROUTES
 * ============================================
 */

/**
 * @route   GET /api/admin/stats/dashboard
 * @desc    Get dashboard statistics
 * @access  Admin
 */
router.get('/stats/dashboard', getDashboardStats);

/**
 * @route   GET /api/admin/stats/visits
 * @desc    Get visit statistics by date range
 * @access  Admin
 * @query   startDate, endDate
 */
router.get('/stats/visits', getVisitStats);

module.exports = router;

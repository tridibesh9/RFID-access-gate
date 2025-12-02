/**
 * RFID Gate Authentication Server
 *
 * Main entry point for the RFID-based gate authentication system.
 * This Express server handles check-in/check-out requests from ESP32 devices
 * and provides administrative APIs for user and log management.
 *
 * @author Your Name
 * @version 1.0.0
 */

// Load environment variables from .env file
require('dotenv').config();

const express = require('express');
const cors = require('cors');

// Import database connection
const connectDB = require('./config/db');

// Import routes
const apiRoutes = require('./routes/api');
const adminRoutes = require('./routes/admin');

// ============================================
// CONFIGURATION
// ============================================

const PORT = process.env.PORT || 8080;
const NODE_ENV = process.env.NODE_ENV || 'development';

// ============================================
// INITIALIZE EXPRESS APP
// ============================================

const app = express();

// ============================================
// MIDDLEWARE
// ============================================

// Enable CORS (Cross-Origin Resource Sharing)
// This allows the ESP32 and admin dashboards to access the API
app.use(cors({
  origin: '*', // In production, specify allowed origins
  methods: ['GET', 'POST', 'PUT', 'DELETE'],
  allowedHeaders: ['Content-Type', 'Authorization']
}));

// Parse JSON request bodies
app.use(express.json());

// Parse URL-encoded request bodies
app.use(express.urlencoded({ extended: true }));

// Serve static files (admin dashboard)
app.use(express.static('public'));

// Request logging middleware (simple version)
app.use((req, res, next) => {
  const timestamp = new Date().toISOString();
  console.log(`[${timestamp}] ${req.method} ${req.path}`);
  next();
});

// ============================================
// ROUTES
// ============================================

// Root endpoint
app.get('/', (req, res) => {
  res.json({
    message: 'RFID Gate Authentication Server',
    version: '1.0.0',
    status: 'running',
    endpoints: {
      health: '/api/health',
      checkIn: 'POST /api/check-in',
      checkOut: 'POST /api/check-out',
      admin: '/api/admin/*'
    },
    documentation: 'See README.md for API documentation'
  });
});

// Mount API routes (for ESP32 devices)
app.use('/api', apiRoutes);

// Mount admin routes (for management dashboard)
app.use('/api/admin', adminRoutes);

// ============================================
// ERROR HANDLING
// ============================================

// 404 handler - Route not found
app.use((req, res, next) => {
  res.status(404).json({
    status: 'error',
    message: 'Route not found',
    path: req.path
  });
});

// Global error handler
app.use((err, req, res, next) => {
  console.error('❌ Error:', err);

  const statusCode = err.statusCode || 500;
  const message = err.message || 'Internal server error';

  res.status(statusCode).json({
    status: 'error',
    message,
    ...(NODE_ENV === 'development' && { stack: err.stack })
  });
});

// ============================================
// DATABASE CONNECTION & SERVER STARTUP
// ============================================

/**
 * Start the server
 * Connects to MongoDB first, then starts listening for requests
 */
const startServer = async () => {
  try {
    // Connect to MongoDB
    await connectDB();

    // Start Express server
    const server = app.listen(PORT, () => {
      console.log('╔═══════════════════════════════════════════════════════════╗');
      console.log('║  RFID Gate Authentication Server                         ║');
      console.log('╚═══════════════════════════════════════════════════════════╝');
      console.log(`🚀 Server running in ${NODE_ENV} mode`);
      console.log(`🌐 Server listening on port ${PORT}`);
      console.log(`📡 ESP32 endpoint: http://localhost:${PORT}/api/check-in`);
      console.log(`🔧 Admin dashboard: http://localhost:${PORT}/api/admin`);
      console.log(`❤️  Health check: http://localhost:${PORT}/api/health`);
      console.log('═══════════════════════════════════════════════════════════');
      console.log(`⏰ Server started at: ${new Date().toLocaleString()}`);
      console.log('═══════════════════════════════════════════════════════════');
      console.log('Press Ctrl+C to stop the server');
    });

    // Graceful shutdown handler
    const gracefulShutdown = async (signal) => {
      console.log(`\n⚠️  ${signal} received. Starting graceful shutdown...`);

      server.close(() => {
        console.log('✅ HTTP server closed');
      });

      // Close database connection
      const mongoose = require('mongoose');
      await mongoose.connection.close();
      console.log('✅ Database connection closed');

      console.log('👋 Server shutdown complete');
      process.exit(0);
    };

    // Listen for termination signals
    process.on('SIGTERM', () => gracefulShutdown('SIGTERM'));
    process.on('SIGINT', () => gracefulShutdown('SIGINT'));

  } catch (error) {
    console.error('❌ Failed to start server:', error);
    process.exit(1);
  }
};

// ============================================
// START THE SERVER
// ============================================

startServer();

// Export app for testing purposes
module.exports = app;

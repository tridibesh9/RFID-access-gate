#!/bin/bash

# RFID Gate Authentication Backend - Setup Script
# This script helps you get started quickly

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║  RFID Gate Authentication Backend - Setup Script         ║"
echo "╚═══════════════════════════════════════════════════════════╝"
echo ""

# Check if Node.js is installed
if ! command -v node &> /dev/null
then
    echo "❌ Node.js is not installed. Please install Node.js (>= 14.0.0) first."
    echo "   Visit: https://nodejs.org/"
    exit 1
fi

echo "✅ Node.js version: $(node --version)"
echo ""

# Check if MongoDB is accessible
echo "🔍 Checking MongoDB connection..."
if command -v mongosh &> /dev/null || command -v mongo &> /dev/null
then
    echo "✅ MongoDB CLI found"
else
    echo "⚠️  MongoDB CLI not found. Make sure MongoDB is installed or you have access to MongoDB Atlas."
fi
echo ""

# Install dependencies
echo "📦 Installing dependencies..."
npm install
echo ""

# Create .env file if it doesn't exist
if [ ! -f .env ]; then
    echo "📝 Creating .env file from template..."
    cp .env.example .env
    echo "✅ .env file created"
    echo "⚠️  Please edit .env and update MONGO_URI with your MongoDB connection string"
else
    echo "✅ .env file already exists"
fi
echo ""

echo "╔═══════════════════════════════════════════════════════════╗"
echo "║  Setup Complete!                                          ║"
echo "╚═══════════════════════════════════════════════════════════╝"
echo ""
echo "Next steps:"
echo "1. Edit .env and update MONGO_URI with your MongoDB connection string"
echo "2. Run 'npm run dev' to start the development server"
echo "3. Visit http://localhost:8080/api/health to verify server is running"
echo ""
echo "For more information, see README.md"
echo ""

# RFID Gate Authentication Backend

A complete, modular Node.js backend application for an RFID-based gate authentication system. This server handles check-in/check-out requests from ESP32 devices and provides comprehensive administrative APIs for user management, visit logging, and analytics.

## Features

- **RFID Authentication**: Validate RFID card UIDs against registered users
- **Real-time Access Control**: Grant or deny access based on user status
- **Visit Logging**: Complete audit trail of all access attempts
- **Current Visitor Tracking**: Real-time monitoring of who's inside
- **Admin Dashboard APIs**: Comprehensive management and analytics endpoints
- **Modular Architecture**: Clean separation of concerns (MVC pattern)
- **MongoDB Integration**: Scalable database with Mongoose ODM
- **Production Ready**: Error handling, logging, and graceful shutdown

## Technology Stack

- **Runtime**: Node.js (>= 14.0.0)
- **Framework**: Express.js
- **Database**: MongoDB
- **ODM**: Mongoose
- **Environment**: dotenv

## Project Structure

```
rfid-gate-authentication-backend/
├── config/
│   └── db.js                 # Database connection configuration
├── models/
│   ├── User.js              # User schema and model
│   ├── VisitLog.js          # Visit log schema and model
│   └── CurrentVisitor.js    # Current visitor schema and model
├── controllers/
│   ├── authController.js    # Authentication logic (check-in/out)
│   └── adminController.js   # Admin management logic
├── routes/
│   ├── api.js              # ESP32 device routes
│   └── admin.js            # Admin dashboard routes
├── server.js               # Main application entry point
├── package.json            # Dependencies and scripts
├── .env.example           # Environment variable template
├── .gitignore             # Git ignore rules
└── README.md              # This file
```

## Installation

### Prerequisites

- Node.js (version 14 or higher)
- MongoDB (local installation or MongoDB Atlas account)
- npm or yarn

### Setup Steps

1. **Clone the repository**
   ```bash
   git clone <repository-url>
   cd rfid-gate-authentication-backend
   ```

2. **Install dependencies**
   ```bash
   npm install
   ```

3. **Configure environment variables**
   ```bash
   cp .env.example .env
   ```

   Edit `.env` and update the following:
   ```env
   PORT=8080
   NODE_ENV=development
   MONGO_URI=your_mongodb_connection_string
   ```

4. **Start MongoDB** (if running locally)
   ```bash
   mongod
   ```

5. **Run the server**
   ```bash
   # Development mode (with auto-reload)
   npm run dev

   # Production mode
   npm start
   ```

6. **Verify server is running**
   ```bash
   curl http://localhost:8080/api/health
   ```

## API Documentation

### Base URL
```
http://localhost:8080
```

---

## ESP32 Device Endpoints

### 1. Check-In (RFID Authentication)

**Endpoint**: `POST /api/check-in`

**Description**: Main endpoint called by ESP32 when an RFID card is scanned.

**Request Body**:
```json
{
  "uid": "C7 B1 1A 29",
  "entryPoint": "MainGate",
  "deviceId": "ESP32_GATE_001"
}
```

**Success Response** (200 OK):
```json
{
  "status": "authorized",
  "message": "Access granted",
  "name": "John Doe",
  "department": "Engineering",
  "uid": "C7 B1 1A 29",
  "timestamp": "2024-01-15T10:30:00.000Z"
}
```

**Denied - User Not Found** (404):
```json
{
  "status": "denied",
  "message": "Access denied - User not found",
  "reason": "user_not_found"
}
```

**Denied - Account Suspended** (403):
```json
{
  "status": "denied",
  "message": "Access denied - Account is suspended",
  "reason": "suspended",
  "name": "John Doe"
}
```

**ESP32 Example Code**:
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

String serverUrl = "http://192.168.1.100:8080/api/check-in";

void checkIn(String uid) {
  HTTPClient http;
  http.begin(serverUrl);
  http.addHeader("Content-Type", "application/json");

  String payload = "{\"uid\":\"" + uid + "\",\"entryPoint\":\"MainGate\"}";
  int httpCode = http.POST(payload);

  if (httpCode == 200) {
    String response = http.getString();
    // Parse JSON and open gate
    Serial.println("Access Granted!");
  } else {
    Serial.println("Access Denied!");
  }

  http.end();
}
```

### 2. Check-Out

**Endpoint**: `POST /api/check-out`

**Description**: Track when users exit the facility.

**Request Body**:
```json
{
  "uid": "C7 B1 1A 29"
}
```

**Response** (200 OK):
```json
{
  "status": "success",
  "message": "Check-out successful",
  "name": "John Doe",
  "timestamp": "2024-01-15T18:30:00.000Z"
}
```

### 3. Health Check

**Endpoint**: `GET /api/health`

**Response** (200 OK):
```json
{
  "status": "ok",
  "message": "RFID Gate Authentication Server is running",
  "timestamp": "2024-01-15T10:30:00.000Z",
  "uptime": 3600
}
```

---

## Admin Dashboard Endpoints

### User Management

#### Get All Users

**Endpoint**: `GET /api/admin/users`

**Query Parameters**:
- `status` (optional): Filter by status (active, suspended, expired)
- `department` (optional): Filter by department
- `search` (optional): Search by name, UID, or email
- `page` (optional): Page number (default: 1)
- `limit` (optional): Items per page (default: 50)

**Example Request**:
```bash
GET /api/admin/users?status=active&department=Engineering&page=1&limit=20
```

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "users": [
      {
        "_id": "507f1f77bcf86cd799439011",
        "name": "John Doe",
        "uid": "C7 B1 1A 29",
        "status": "active",
        "department": "Engineering",
        "email": "john@example.com",
        "phone": "+1234567890",
        "createdAt": "2024-01-01T00:00:00.000Z",
        "updatedAt": "2024-01-15T10:30:00.000Z"
      }
    ],
    "pagination": {
      "total": 100,
      "page": 1,
      "limit": 20,
      "pages": 5
    }
  }
}
```

#### Get User by ID

**Endpoint**: `GET /api/admin/users/:id`

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "user": {
      "_id": "507f1f77bcf86cd799439011",
      "name": "John Doe",
      "uid": "C7 B1 1A 29",
      "status": "active",
      "department": "Engineering"
    },
    "recentVisits": [
      {
        "timestamp": "2024-01-15T10:30:00.000Z",
        "status": "authorized",
        "entryPoint": "MainGate"
      }
    ],
    "isCurrentlyInside": true
  }
}
```

#### Create User

**Endpoint**: `POST /api/admin/users`

**Request Body**:
```json
{
  "name": "Jane Smith",
  "uid": "AB CD EF 12",
  "status": "active",
  "department": "HR",
  "email": "jane@example.com",
  "phone": "+1234567890",
  "notes": "New employee"
}
```

**Response** (201 Created):
```json
{
  "status": "success",
  "message": "User created successfully",
  "data": {
    "user": {
      "_id": "507f1f77bcf86cd799439012",
      "name": "Jane Smith",
      "uid": "AB CD EF 12",
      "status": "active",
      "department": "HR"
    }
  }
}
```

#### Update User

**Endpoint**: `PUT /api/admin/users/:id`

**Request Body** (all fields optional):
```json
{
  "name": "Jane Smith Updated",
  "status": "suspended",
  "department": "Engineering"
}
```

**Response** (200 OK):
```json
{
  "status": "success",
  "message": "User updated successfully",
  "data": {
    "user": { /* updated user object */ }
  }
}
```

#### Delete User

**Endpoint**: `DELETE /api/admin/users/:id`

**Response** (200 OK):
```json
{
  "status": "success",
  "message": "User deleted successfully"
}
```

---

### Visit Logs

#### Get All Visit Logs

**Endpoint**: `GET /api/admin/logs`

**Query Parameters**:
- `status` (optional): Filter by status (authorized, denied)
- `uid` (optional): Filter by specific UID
- `entryPoint` (optional): Filter by entry point
- `startDate` (optional): Start date (ISO format)
- `endDate` (optional): End date (ISO format)
- `page` (optional): Page number (default: 1)
- `limit` (optional): Items per page (default: 100)

**Example Request**:
```bash
GET /api/admin/logs?status=denied&startDate=2024-01-01&endDate=2024-01-31
```

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "logs": [
      {
        "_id": "507f1f77bcf86cd799439013",
        "uid": "C7 B1 1A 29",
        "name": "John Doe",
        "timestamp": "2024-01-15T10:30:00.000Z",
        "status": "authorized",
        "entryPoint": "MainGate",
        "department": "Engineering"
      }
    ],
    "pagination": {
      "total": 500,
      "page": 1,
      "limit": 100,
      "pages": 5
    }
  }
}
```

#### Get Today's Logs

**Endpoint**: `GET /api/admin/logs/today`

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "logs": [ /* array of today's logs */ ],
    "count": 45
  }
}
```

#### Get Denied Attempts

**Endpoint**: `GET /api/admin/logs/denied`

**Query Parameters**:
- `limit` (optional): Number of records (default: 100)

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "logs": [
      {
        "uid": "XX XX XX XX",
        "name": "Unknown User",
        "timestamp": "2024-01-15T10:30:00.000Z",
        "status": "denied",
        "denialReason": "user_not_found"
      }
    ],
    "count": 12
  }
}
```

---

### Current Visitors

#### Get All Current Visitors

**Endpoint**: `GET /api/admin/visitors/current`

**Query Parameters**:
- `department` (optional): Filter by department

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "visitors": [
      {
        "_id": "507f1f77bcf86cd799439014",
        "uid": "C7 B1 1A 29",
        "name": "John Doe",
        "entryTime": "2024-01-15T08:00:00.000Z",
        "entryPoint": "MainGate",
        "department": "Engineering",
        "isInside": true
      }
    ],
    "count": 25
  }
}
```

#### Get Visitor Count

**Endpoint**: `GET /api/admin/visitors/count`

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "count": 25
  }
}
```

---

### Statistics & Analytics

#### Get Dashboard Statistics

**Endpoint**: `GET /api/admin/stats/dashboard`

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "currentVisitors": 25,
    "users": {
      "total": 150,
      "active": 140,
      "suspended": 10
    },
    "today": {
      "total": 45,
      "authorized": 42,
      "denied": 3
    },
    "week": {
      "total": 315,
      "authorized": 305,
      "denied": 10
    },
    "recentDenied": [ /* last 10 denied attempts */ ]
  }
}
```

#### Get Visit Statistics

**Endpoint**: `GET /api/admin/stats/visits`

**Query Parameters**:
- `startDate` (required): Start date (ISO format)
- `endDate` (required): End date (ISO format)

**Example Request**:
```bash
GET /api/admin/stats/visits?startDate=2024-01-01&endDate=2024-01-31
```

**Response** (200 OK):
```json
{
  "status": "success",
  "data": {
    "overall": [
      { "_id": "authorized", "count": 850 },
      { "_id": "denied", "count": 25 }
    ],
    "byEntryPoint": [
      { "_id": "MainGate", "count": 500 },
      { "_id": "BackGate", "count": 375 }
    ],
    "daily": [
      {
        "_id": "2024-01-01",
        "authorized": 28,
        "denied": 1,
        "total": 29
      }
    ]
  }
}
```

---

## Database Schema

### Users Collection

```javascript
{
  name: String (required),
  uid: String (required, unique),
  status: String (enum: ['active', 'suspended', 'expired']),
  department: String,
  email: String,
  phone: String,
  notes: String,
  createdAt: Date,
  updatedAt: Date
}
```

### Visit Logs Collection

```javascript
{
  uid: String (required),
  name: String (required),
  timestamp: Date,
  status: String (enum: ['authorized', 'denied']),
  entryPoint: String,
  denialReason: String,
  department: String,
  userId: ObjectId (ref: 'User'),
  deviceId: String
}
```

### Current Visitors Collection

```javascript
{
  uid: String (required, unique),
  name: String (required),
  entryTime: Date,
  entryPoint: String,
  department: String,
  userId: ObjectId (ref: 'User'),
  isInside: Boolean,
  lastUpdated: Date
}
```

---

## Testing with curl

### Test Check-In
```bash
curl -X POST http://localhost:8080/api/check-in \
  -H "Content-Type: application/json" \
  -d '{"uid":"C7 B1 1A 29","entryPoint":"MainGate"}'
```

### Create User
```bash
curl -X POST http://localhost:8080/api/admin/users \
  -H "Content-Type: application/json" \
  -d '{
    "name":"John Doe",
    "uid":"C7 B1 1A 29",
    "status":"active",
    "department":"Engineering",
    "email":"john@example.com"
  }'
```

### Get All Users
```bash
curl http://localhost:8080/api/admin/users
```

### Get Dashboard Stats
```bash
curl http://localhost:8080/api/admin/stats/dashboard
```

---

## Security Considerations

⚠️ **Important**: This is a basic implementation. For production use:

1. **Add Authentication**: Implement JWT or session-based auth for admin endpoints
2. **Add Authorization**: Role-based access control (RBAC)
3. **Rate Limiting**: Prevent abuse of API endpoints
4. **Input Validation**: Add request validation middleware (e.g., Joi, express-validator)
5. **HTTPS**: Use SSL/TLS certificates
6. **Environment Variables**: Never commit `.env` to version control
7. **Database Security**: Use strong passwords, enable authentication
8. **CORS**: Configure allowed origins properly
9. **Logging**: Implement comprehensive logging (e.g., Winston, Morgan)
10. **Error Handling**: Don't expose stack traces in production

---

## Future Enhancements

- [ ] JWT authentication for admin endpoints
- [ ] WebSocket support for real-time visitor updates
- [ ] Email/SMS notifications for denied access attempts
- [ ] Automatic cleanup of stale current_visitors entries
- [ ] Export visit logs to CSV/PDF
- [ ] Multi-language support
- [ ] Photo capture integration
- [ ] Visitor badge printing
- [ ] Integration with third-party access control systems

---

## Troubleshooting

### MongoDB Connection Error
```
Error: connect ECONNREFUSED
```
**Solution**: Ensure MongoDB is running and `MONGO_URI` is correct

### Port Already in Use
```
Error: listen EADDRINUSE
```
**Solution**: Change `PORT` in `.env` or kill the process using that port

### UID Format Issues
**Solution**: UIDs are normalized to uppercase. Use format "XX XX XX XX" or "XXXXXXXX"

---

## License

MIT

---

## Support

For issues, questions, or contributions, please open an issue in the repository.

---

**Happy Coding!** 🚀

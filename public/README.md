# RFID Gate Admin Dashboard

A modern, responsive web-based admin dashboard for managing the RFID gate authentication system.

## Features

### 📊 Dashboard Overview
- Real-time statistics (current visitors, total users, today's access)
- Recent denied access attempts with reasons
- Auto-refresh every 30 seconds

### 👥 User Management
- **Add new users** with RFID card UIDs
- **Edit user details** (name, department, status, contact info)
- **Delete users** with confirmation
- **Filter users** by status (active/suspended/expired)
- **Search users** by name, UID, email, or department

### 🚪 Current Visitors
- See who's currently inside the facility
- View entry time and duration
- Filter by department
- Real-time updates

### 📋 Access Logs
- Complete audit trail of all access attempts
- Filter by status (authorized/denied)
- Filter by date
- View denial reasons
- Export capability (upcoming)

### 📈 Analytics
- Weekly activity statistics
- User status breakdown
- Entry point analytics
- Visit trends

## Getting Started

### 1. Start the Server

Make sure your server is running:

```bash
npm start
```

### 2. Open the Dashboard

Open your browser and navigate to:

```
http://localhost:8080
```

### 3. Add Your First User

1. Click **"Add New User"** button in the header
2. Fill in the user details:
   - **Name**: Full name of the user
   - **RFID UID**: The RFID card UID (e.g., `C7 B1 1A 29`)
   - **Department**: Optional department/group
   - **Status**: Active, Suspended, or Expired
   - **Email & Phone**: Optional contact information
3. Click **"Save User"**

### 4. Test Access

1. Use the Arduino sketch to scan the RFID card
2. The ESP32 will send the UID to the server
3. Check the **Access Logs** section to see the attempt
4. If authorized, the user will appear in **Current Visitors**

## Dashboard Sections

### Dashboard (Home)
- Quick overview of system status
- Current visitor count
- Today's statistics
- Recent security alerts (denied attempts)

### Users
- Manage all registered users
- Add/Edit/Delete users
- Bulk actions (upcoming)
- Export user list (upcoming)

### Current Visitors
- Real-time list of people inside
- Entry time and duration
- Useful for occupancy tracking

### Access Logs
- Complete history of all access attempts
- Both authorized and denied entries
- Searchable and filterable
- Perfect for security audits

### Analytics
- Weekly trends
- User distribution
- Peak hours (upcoming)
- Department-wise analysis (upcoming)

## Adding RFID Cards

### Method 1: Through Dashboard (Recommended)
1. Click **"Add New User"**
2. Enter the RFID UID you got from scanning
3. Fill in other details
4. Save

### Method 2: Scan Unknown Card First
1. Scan an unknown RFID card with your ESP32
2. Check the **Access Logs** - you'll see a "denied" entry with the UID
3. Copy the UID
4. Add a new user with that UID

## Tips

- **UID Format**: The system accepts UIDs in various formats:
  - `C7 B1 1A 29` (with spaces)
  - `C7B11A29` (without spaces)
  - Automatically converted to uppercase

- **User Status**:
  - **Active**: Can access the facility
  - **Suspended**: Temporarily blocked
  - **Expired**: Permanently disabled (can be reactivated)

- **Auto-Refresh**: The dashboard auto-refreshes every 30 seconds when on the Dashboard or Visitors sections

- **Search**: Use the search box to quickly find users by name, UID, email, or department

## Keyboard Shortcuts (Upcoming)

- `Ctrl + N` - Add new user
- `Ctrl + R` - Refresh data
- `/` - Focus search box

## Browser Compatibility

Works best on:
- Chrome/Edge (recommended)
- Firefox
- Safari
- Opera

Mobile responsive - works on tablets and smartphones!

## Security Notes

⚠️ **Important**: This dashboard currently has no authentication. In production:

1. Add login system (JWT or session-based)
2. Use HTTPS
3. Implement role-based access control
4. Add rate limiting
5. Keep server behind firewall

## Troubleshooting

### Can't connect to server
- Make sure the server is running (`npm start`)
- Check if you're using the correct URL (http://localhost:8080)
- Verify firewall settings

### Users not showing up
- Check browser console for errors (F12)
- Verify MongoDB is running and connected
- Try refreshing the page

### Real-time updates not working
- Check network tab for failed API calls
- Verify CORS is enabled on the server
- Try manual refresh button

## Customization

You can customize the dashboard by editing:

- `styles.css` - Colors, fonts, layout
- `app.js` - Functionality, API endpoints
- `index.html` - Structure, sections

## Support

For issues or questions:
1. Check server logs
2. Check browser console (F12)
3. Review the API documentation
4. Check MongoDB connection

---

**Version**: 1.0.0  
**Last Updated**: December 2025

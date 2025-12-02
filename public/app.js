/* =====================================================
   RFID Gate Admin Dashboard - JavaScript
   ===================================================== */

// Configuration
const API_BASE_URL = 'http://localhost:8080/api';

// Global state
let allUsers = [];
let allLogs = [];

// =====================================================
// INITIALIZATION
// =====================================================

document.addEventListener('DOMContentLoaded', () => {
    console.log('Dashboard initialized');
    loadDashboard();
    
    // Auto-refresh dashboard every 30 seconds
    setInterval(() => {
        const activeSection = document.querySelector('.section.active').id;
        if (activeSection === 'dashboard-section') {
            loadDashboard();
        } else if (activeSection === 'visitors-section') {
            loadCurrentVisitors();
        }
    }, 30000);
});

// =====================================================
// NAVIGATION
// =====================================================

function switchSection(sectionName) {
    // Update nav items
    document.querySelectorAll('.nav-item').forEach(item => {
        item.classList.remove('active');
    });
    document.querySelector(`[data-section="${sectionName}"]`).classList.add('active');

    // Update sections
    document.querySelectorAll('.section').forEach(section => {
        section.classList.remove('active');
    });
    document.getElementById(`${sectionName}-section`).classList.add('active');

    // Load section data
    switch(sectionName) {
        case 'dashboard':
            loadDashboard();
            break;
        case 'users':
            loadUsers();
            break;
        case 'visitors':
            loadCurrentVisitors();
            break;
        case 'logs':
            loadLogs();
            break;
        case 'analytics':
            loadAnalytics();
            break;
    }
}

// =====================================================
// DASHBOARD SECTION
// =====================================================

async function loadDashboard() {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/stats/dashboard`);
        const result = await response.json();

        if (result.status === 'success') {
            const data = result.data;

            // Update stat cards
            document.getElementById('stat-current-visitors').textContent = data.currentVisitors;
            document.getElementById('stat-total-users').textContent = data.users.total;
            document.getElementById('stat-today-authorized').textContent = data.today.authorized;
            document.getElementById('stat-today-denied').textContent = data.today.denied;

            // Update recent denied attempts
            const deniedList = document.getElementById('recent-denied-list');
            if (data.recentDenied && data.recentDenied.length > 0) {
                deniedList.innerHTML = data.recentDenied.map(log => `
                    <div class="activity-item">
                        <div class="activity-icon">
                            <i class="fas fa-times"></i>
                        </div>
                        <div class="activity-details">
                            <strong>${log.name}</strong>
                            <small>${log.uid} - ${formatDateTime(log.timestamp)}</small>
                            <small style="display: block; color: #e74c3c; margin-top: 0.25rem;">
                                Reason: ${formatDenialReason(log.denialReason)}
                            </small>
                        </div>
                    </div>
                `).join('');
            } else {
                deniedList.innerHTML = '<div class="loading">No denied attempts recently</div>';
            }
        }
    } catch (error) {
        console.error('Error loading dashboard:', error);
        showToast('Failed to load dashboard data', 'error');
    }
}

function refreshDashboard() {
    const activeSection = document.querySelector('.section.active').id;
    
    switch(activeSection) {
        case 'dashboard-section':
            loadDashboard();
            break;
        case 'users-section':
            loadUsers();
            break;
        case 'visitors-section':
            loadCurrentVisitors();
            break;
        case 'logs-section':
            loadLogs();
            break;
        case 'analytics-section':
            loadAnalytics();
            break;
    }
    
    showToast('Data refreshed', 'success');
}

// =====================================================
// USERS SECTION
// =====================================================

async function loadUsers() {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/users?limit=1000`);
        const result = await response.json();

        if (result.status === 'success') {
            allUsers = result.data.users;
            displayUsers(allUsers);
        }
    } catch (error) {
        console.error('Error loading users:', error);
        showToast('Failed to load users', 'error');
    }
}

function displayUsers(users) {
    const tbody = document.getElementById('users-tbody');

    if (users.length === 0) {
        tbody.innerHTML = '<tr><td colspan="6" class="loading">No users found</td></tr>';
        return;
    }

    tbody.innerHTML = users.map(user => `
        <tr>
            <td><strong>${user.name}</strong></td>
            <td><code>${user.uid}</code></td>
            <td>${user.department || '-'}</td>
            <td>
                <span class="badge badge-${getStatusClass(user.status)}">
                    ${user.status}
                </span>
            </td>
            <td>${formatDate(user.createdAt)}</td>
            <td>
                <div class="action-buttons">
                    <button class="btn btn-small btn-primary" onclick="editUser('${user._id}')">
                        <i class="fas fa-edit"></i> Edit
                    </button>
                    <button class="btn btn-small btn-danger" onclick="deleteUser('${user._id}', '${user.name}')">
                        <i class="fas fa-trash"></i> Delete
                    </button>
                </div>
            </td>
        </tr>
    `).join('');
}

function filterUsers() {
    const searchTerm = document.getElementById('user-search').value.toLowerCase();
    const statusFilter = document.getElementById('user-status-filter').value;

    let filtered = allUsers;

    // Filter by search term
    if (searchTerm) {
        filtered = filtered.filter(user =>
            user.name.toLowerCase().includes(searchTerm) ||
            user.uid.toLowerCase().includes(searchTerm) ||
            (user.email && user.email.toLowerCase().includes(searchTerm)) ||
            (user.department && user.department.toLowerCase().includes(searchTerm))
        );
    }

    // Filter by status
    if (statusFilter) {
        filtered = filtered.filter(user => user.status === statusFilter);
    }

    displayUsers(filtered);
}

function showAddUserModal() {
    document.getElementById('modal-title').textContent = 'Add New User';
    document.getElementById('user-form').reset();
    document.getElementById('edit-user-id').value = '';
    document.getElementById('user-modal').classList.add('active');
}

function closeUserModal() {
    document.getElementById('user-modal').classList.remove('active');
}

async function editUser(userId) {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/users/${userId}`);
        const result = await response.json();

        if (result.status === 'success') {
            const user = result.data.user;

            document.getElementById('modal-title').textContent = 'Edit User';
            document.getElementById('edit-user-id').value = user._id;
            document.getElementById('user-name').value = user.name;
            document.getElementById('user-uid').value = user.uid;
            document.getElementById('user-department').value = user.department || '';
            document.getElementById('user-status').value = user.status;
            document.getElementById('user-email').value = user.email || '';
            document.getElementById('user-phone').value = user.phone || '';
            document.getElementById('user-notes').value = user.notes || '';

            document.getElementById('user-modal').classList.add('active');
        }
    } catch (error) {
        console.error('Error loading user:', error);
        showToast('Failed to load user data', 'error');
    }
}

async function saveUser(event) {
    event.preventDefault();

    const userId = document.getElementById('edit-user-id').value;
    const userData = {
        name: document.getElementById('user-name').value,
        uid: document.getElementById('user-uid').value,
        department: document.getElementById('user-department').value,
        status: document.getElementById('user-status').value,
        email: document.getElementById('user-email').value,
        phone: document.getElementById('user-phone').value,
        notes: document.getElementById('user-notes').value
    };

    try {
        let response;
        if (userId) {
            // Update existing user
            response = await fetch(`${API_BASE_URL}/admin/users/${userId}`, {
                method: 'PUT',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(userData)
            });
        } else {
            // Create new user
            response = await fetch(`${API_BASE_URL}/admin/users`, {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify(userData)
            });
        }

        const result = await response.json();

        if (result.status === 'success') {
            showToast(userId ? 'User updated successfully' : 'User created successfully', 'success');
            closeUserModal();
            loadUsers();
        } else {
            showToast(result.message || 'Failed to save user', 'error');
        }
    } catch (error) {
        console.error('Error saving user:', error);
        showToast('Failed to save user', 'error');
    }
}

async function deleteUser(userId, userName) {
    if (!confirm(`Are you sure you want to delete ${userName}? This action cannot be undone.`)) {
        return;
    }

    try {
        const response = await fetch(`${API_BASE_URL}/admin/users/${userId}`, {
            method: 'DELETE'
        });

        const result = await response.json();

        if (result.status === 'success') {
            showToast('User deleted successfully', 'success');
            loadUsers();
        } else {
            showToast(result.message || 'Failed to delete user', 'error');
        }
    } catch (error) {
        console.error('Error deleting user:', error);
        showToast('Failed to delete user', 'error');
    }
}

// =====================================================
// CURRENT VISITORS SECTION
// =====================================================

async function loadCurrentVisitors() {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/visitors/current`);
        const result = await response.json();

        if (result.status === 'success') {
            const visitors = result.data.visitors;
            const count = result.data.count;

            document.getElementById('visitor-count-badge').textContent = `${count} Inside`;

            const grid = document.getElementById('visitors-grid');

            if (visitors.length === 0) {
                grid.innerHTML = '<div class="loading">No visitors currently inside</div>';
                return;
            }

            grid.innerHTML = visitors.map(visitor => `
                <div class="visitor-card">
                    <h4><i class="fas fa-user"></i> ${visitor.name}</h4>
                    <div class="visitor-info">
                        <div><i class="fas fa-id-card"></i> ${visitor.uid}</div>
                        <div><i class="fas fa-building"></i> ${visitor.department || 'N/A'}</div>
                        <div><i class="fas fa-door-open"></i> ${visitor.entryPoint}</div>
                        <div><i class="fas fa-clock"></i> Entered: ${formatDateTime(visitor.entryTime)}</div>
                        <div><i class="fas fa-hourglass-half"></i> Duration: ${calculateDuration(visitor.entryTime)}</div>
                    </div>
                </div>
            `).join('');
        }
    } catch (error) {
        console.error('Error loading visitors:', error);
        showToast('Failed to load current visitors', 'error');
    }
}

// =====================================================
// ACCESS LOGS SECTION
// =====================================================

async function loadLogs() {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/logs?limit=500`);
        const result = await response.json();

        if (result.status === 'success') {
            allLogs = result.data.logs;
            displayLogs(allLogs);
        }
    } catch (error) {
        console.error('Error loading logs:', error);
        showToast('Failed to load logs', 'error');
    }
}

function displayLogs(logs) {
    const tbody = document.getElementById('logs-tbody');

    if (logs.length === 0) {
        tbody.innerHTML = '<tr><td colspan="6" class="loading">No logs found</td></tr>';
        return;
    }

    tbody.innerHTML = logs.map(log => `
        <tr>
            <td>${formatDateTime(log.timestamp)}</td>
            <td><strong>${log.name}</strong></td>
            <td><code>${log.uid}</code></td>
            <td>${log.entryPoint}</td>
            <td>
                <span class="badge badge-${log.status === 'authorized' ? 'success' : 'danger'}">
                    ${log.status}
                </span>
                ${log.denialReason ? `<br><small>${formatDenialReason(log.denialReason)}</small>` : ''}
            </td>
            <td>${log.department || '-'}</td>
        </tr>
    `).join('');
}

function filterLogs() {
    const statusFilter = document.getElementById('log-status-filter').value;
    const dateFilter = document.getElementById('log-date-filter').value;

    let filtered = allLogs;

    // Filter by status
    if (statusFilter) {
        filtered = filtered.filter(log => log.status === statusFilter);
    }

    // Filter by date
    if (dateFilter) {
        const filterDate = new Date(dateFilter);
        filtered = filtered.filter(log => {
            const logDate = new Date(log.timestamp);
            return logDate.toDateString() === filterDate.toDateString();
        });
    }

    displayLogs(filtered);
}

// =====================================================
// ANALYTICS SECTION
// =====================================================

async function loadAnalytics() {
    try {
        const response = await fetch(`${API_BASE_URL}/admin/stats/dashboard`);
        const result = await response.json();

        if (result.status === 'success') {
            const data = result.data;

            // Week statistics
            document.getElementById('week-total').textContent = data.week.total;
            document.getElementById('week-authorized').textContent = data.week.authorized;
            document.getElementById('week-denied').textContent = data.week.denied;

            // User status statistics
            document.getElementById('users-active').textContent = data.users.active;
            document.getElementById('users-suspended').textContent = data.users.suspended || 0;
            
            // Calculate expired users
            const expired = data.users.total - data.users.active - (data.users.suspended || 0);
            document.getElementById('users-expired').textContent = expired >= 0 ? expired : 0;
        }
    } catch (error) {
        console.error('Error loading analytics:', error);
        showToast('Failed to load analytics', 'error');
    }
}

// =====================================================
// UTILITY FUNCTIONS
// =====================================================

function formatDateTime(timestamp) {
    const date = new Date(timestamp);
    return date.toLocaleString('en-US', {
        year: 'numeric',
        month: 'short',
        day: 'numeric',
        hour: '2-digit',
        minute: '2-digit'
    });
}

function formatDate(timestamp) {
    const date = new Date(timestamp);
    return date.toLocaleString('en-US', {
        year: 'numeric',
        month: 'short',
        day: 'numeric'
    });
}

function calculateDuration(entryTime) {
    const now = new Date();
    const entry = new Date(entryTime);
    const diffMs = now - entry;
    const diffMins = Math.floor(diffMs / 60000);
    
    if (diffMins < 60) {
        return `${diffMins} min${diffMins !== 1 ? 's' : ''}`;
    }
    
    const hours = Math.floor(diffMins / 60);
    const mins = diffMins % 60;
    return `${hours}h ${mins}m`;
}

function getStatusClass(status) {
    switch(status) {
        case 'active': return 'success';
        case 'suspended': return 'warning';
        case 'expired': return 'danger';
        default: return 'primary';
    }
}

function formatDenialReason(reason) {
    const reasons = {
        'user_not_found': 'User Not Found',
        'suspended': 'Account Suspended',
        'expired': 'Account Expired',
        'inactive': 'Account Inactive',
        'other': 'Other'
    };
    return reasons[reason] || reason;
}

function showToast(message, type = 'success') {
    const toast = document.getElementById('toast');
    toast.textContent = message;
    toast.className = `toast ${type}`;
    toast.classList.add('show');

    setTimeout(() => {
        toast.classList.remove('show');
    }, 3000);
}

// Close modal when clicking outside
window.onclick = function(event) {
    const modal = document.getElementById('user-modal');
    if (event.target === modal) {
        closeUserModal();
    }
}

# AUV Interface - REST API Documentation

## Overview

The AUV Interface now includes a built-in REST API server that runs on port 8080. This allows you to interact with the keyboard logs database from external applications or scripts.

## Starting the API Server

The REST API server starts automatically when you launch the application. It listens on `http://localhost:8080`.

## API Endpoints

### 1. Get All Logs
**Endpoint:** `GET /api/logs`

**Query Parameters:**
- `limit` (optional): Maximum number of logs to return (default: 100, max: 1000)

**Example:**
```bash
curl "http://localhost:8080/api/logs?limit=50"
```

**Response:**
```json
[
  {
    "id": 1,
    "keyName": "W",
    "timestamp": "2026-02-26 14:32:15",
    "description": "Key press event"
  },
  {
    "id": 2,
    "keyName": "A",
    "timestamp": "2026-02-26 14:32:16",
    "description": "Key press event"
  }
]
```

### 2. Get Logs by Key
**Endpoint:** `GET /api/logs?key=<keyName>`

**Parameters:**
- `key`: The key name to filter by (W, A, S, D, UP, DOWN, LEFT, RIGHT, Q, E)

**Example:**
```bash
curl "http://localhost:8080/api/logs?key=W"
```

**Response:**
```json
[
  {
    "id": 1,
    "keyName": "W",
    "timestamp": "2026-02-26 14:32:15",
    "description": "Key press event"
  }
]
```

### 3. Add New Log
**Endpoint:** `POST /api/logs`

**Request Body (JSON):**
```json
{
  "keyName": "W",
  "description": "Manual log entry"
}
```

**Example:**
```bash
curl -X POST http://localhost:8080/api/logs \
  -H "Content-Type: application/json" \
  -d '{"keyName":"W","description":"Manual entry"}'
```

**Response:**
```json
{
  "success": true,
  "message": "Log added successfully"
}
```

### 4. Delete Specific Log
**Endpoint:** `DELETE /api/logs/<id>`

**Parameters:**
- `id`: The log ID to delete

**Example:**
```bash
curl -X DELETE http://localhost:8080/api/logs/1
```

**Response:**
```json
{
  "success": true,
  "message": "Log deleted successfully"
}
```

### 5. Clear All Logs
**Endpoint:** `DELETE /api/logs`

**Example:**
```bash
curl -X DELETE http://localhost:8080/api/logs
```

**Response:**
```json
{
  "success": true,
  "message": "All logs cleared successfully"
}
```

### 6. Get Statistics
**Endpoint:** `GET /api/stats`

**Example:**
```bash
curl http://localhost:8080/api/stats
```

**Response:**
```json
{
  "totalLogs": 42,
  "apiVersion": "1.0",
  "status": "running"
}
```

## Database

### Location
The SQLite database is stored locally as `auv_logs.db` in the application's working directory.

### Schema
```sql
CREATE TABLE keyboard_logs (
    id INTEGER PRIMARY KEY AUTOINCREMENT,
    key_name TEXT NOT NULL,
    timestamp DATETIME DEFAULT CURRENT_TIMESTAMP,
    description TEXT
);

CREATE INDEX idx_key_name ON keyboard_logs(key_name);
CREATE INDEX idx_timestamp ON keyboard_logs(timestamp);
```

## HTTP Status Codes

- `200 OK`: Request successful
- `201 Created`: Resource created successfully
- `400 Bad Request`: Invalid request format
- `404 Not Found`: Endpoint not found
- `405 Method Not Allowed`: HTTP method not supported
- `500 Internal Server Error`: Server error

## Usage Examples

### Python Example
```python
import requests
import json

# Get all logs
response = requests.get("http://localhost:8080/api/logs?limit=10")
logs = response.json()
print(f"Retrieved {len(logs)} logs")

# Add a new log
new_log = {"keyName": "W", "description": "Forward movement"}
response = requests.post("http://localhost:8080/api/logs", json=new_log)
print(response.json())

# Get logs for specific key
response = requests.get("http://localhost:8080/api/logs?key=W")
w_logs = response.json()
print(f"Found {len(w_logs)} W key presses")

# Get statistics
response = requests.get("http://localhost:8080/api/stats")
stats = response.json()
print(f"Total logs in database: {stats['totalLogs']}")
```

### JavaScript Example
```javascript
// Get all logs
fetch('http://localhost:8080/api/logs?limit=50')
  .then(response => response.json())
  .then(logs => console.log('Logs:', logs));

// Add a new log
fetch('http://localhost:8080/api/logs', {
  method: 'POST',
  headers: { 'Content-Type': 'application/json' },
  body: JSON.stringify({
    keyName: 'W',
    description: 'Forward movement'
  })
})
.then(response => response.json())
.then(data => console.log('Response:', data));

// Get statistics
fetch('http://localhost:8080/api/stats')
  .then(response => response.json())
  .then(stats => console.log('Stats:', stats));
```

### Bash/cURL Examples
```bash
# Get all logs
curl "http://localhost:8080/api/logs"

# Get last 20 logs
curl "http://localhost:8080/api/logs?limit=20"

# Get all W key presses
curl "http://localhost:8080/api/logs?key=W"

# Add a log
curl -X POST http://localhost:8080/api/logs \
  -H "Content-Type: application/json" \
  -d '{"keyName":"W","description":"Test"}'

# Delete log with ID 1
curl -X DELETE http://localhost:8080/api/logs/1

# Clear all logs
curl -X DELETE http://localhost:8080/api/logs

# Get statistics
curl http://localhost:8080/api/stats
```

## Features

✅ **Automatic Logging**: All keyboard inputs are automatically logged to the database
✅ **REST API**: Full CRUD operations via HTTP
✅ **JSON Response**: All responses are in JSON format
✅ **SQLite Database**: Persistent local storage
✅ **Indexed Queries**: Fast searching by key name and timestamp
✅ **Port 8080**: Runs on standard development port

## Notes

- The API server starts automatically with the application
- All timestamps are in UTC format
- The database file `auv_logs.db` is created in the application's working directory
- All keyboard inputs (W, A, S, D, UP, DOWN, LEFT, RIGHT, Q, E) are automatically logged
- The API is accessible from the local machine only (localhost)

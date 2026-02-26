# AUV Interface - Quick Start Guide

## Build and Run

```bash
# Navigate to project directory
cd /testbed/auv-interface/auv_interface

# Create and enter build directory
mkdir -p build && cd build

# Configure with CMake
cmake ..

# Build the project
make

# Run the application
./auv_interface
```

**One-liner:**
```bash
cd /testbed/auv-interface/auv_interface && rm -rf build && mkdir build && cd build && cmake .. && make && ./auv_interface
```

## What You'll See

1. **Application Window**: AUV Control Interface with two tabs
2. **Main View Tab** (📹):
   - Camera feed with reticle overlay
   - Sensor data (DVL, Pressure)
   - Compass with heading indicator
3. **Settings Tab** (⚙️):
   - Left: Velocity and Acceleration controls
   - Right: Keyboard input logs

## Features

### Control the AUV
- **W/A/S/D**: Forward, Left, Backward, Right
- **Arrow Keys**: Rotate and vertical movement
- **Q/E**: Vertical thrust up/down

### Database & REST API
- **Automatic Logging**: All key presses saved to `auv_logs.db`
- **REST API**: Available at `http://localhost:8080`
- **Endpoints**:
  - `GET /api/logs` - Get all logs
  - `GET /api/logs?key=W` - Get W key presses
  - `POST /api/logs` - Add new log
  - `DELETE /api/logs/{id}` - Delete log
  - `GET /api/stats` - Get statistics

## Test the API

```bash
# In another terminal, test the API:

# Get all logs
curl http://localhost:8080/api/logs

# Get statistics
curl http://localhost:8080/api/stats

# Add a log
curl -X POST http://localhost:8080/api/logs \
  -H "Content-Type: application/json" \
  -d '{"keyName":"W","description":"Test"}'

# Get W key presses
curl "http://localhost:8080/api/logs?key=W"
```

## Key Files

| File | Purpose |
|------|---------|
| `auv_logs.db` | SQLite database (created on first run) |
| `build/auv_interface` | Executable |
| `CMakeLists.txt` | Build configuration |
| `include/DatabaseManager.h` | Database operations |
| `include/RestAPIServer.h` | REST API server |

## Troubleshooting

### Port 8080 Already in Use
```bash
# Find and kill process using port 8080
lsof -ti:8080 | xargs kill -9
```

### Build Fails - Missing Dependencies
```bash
# Install Qt5
sudo apt-get install qt5-qmake qtbase5-dev

# Install SQLite3
sudo apt-get install libsqlite3-dev
```

### Database Issues
```bash
# Reset database (will be recreated)
rm auv_logs.db
./auv_interface
```

## Documentation

- **BUILD_INSTRUCTIONS.md**: Detailed build guide
- **REST_API_DOCUMENTATION.md**: Complete API reference
- **FINAL_SUMMARY.md**: Full feature summary

## Next Steps

1. Run the application
2. Press some keys to generate logs
3. Open another terminal and test the API with curl
4. Check the database: `sqlite3 auv_logs.db "SELECT * FROM keyboard_logs;"`

Enjoy! 🚀

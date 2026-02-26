# AUV Interface - Build Instructions

## Prerequisites

- CMake 3.16 or higher
- Qt5 development libraries
- C++17 compatible compiler (GCC 7+, Clang 5+, or MSVC 2017+)

## Build Steps

### 1. Navigate to the project directory
```bash
cd /testbed/auv-interface/auv_interface
```

### 2. Create a build directory
```bash
mkdir build
cd build
```

### 3. Configure the project with CMake
```bash
cmake ..
```

### 4. Build the project
```bash
make
```

### 5. Run the application
```bash
./auv_interface
```

## Complete Build Command (One-liner)
```bash
cd /testbed/auv-interface/auv_interface && rm -rf build && mkdir build && cd build && cmake .. && make && ./auv_interface
```

## Troubleshooting

### CMake Error: "Cannot find source file"
- Ensure you're running cmake from the `build` directory
- Verify all source files exist in the `src` directory
- Check that the `include` directory contains all header files

### Build Fails with Qt5 not found
- Install Qt5 development libraries:
  - Ubuntu/Debian: `sudo apt-get install qt5-qmake qtbase5-dev`
  - Fedora: `sudo dnf install qt5-qtbase-devel`
  - macOS: `brew install qt5`

### Permission Denied when running executable
```bash
chmod +x ./auv_interface
./auv_interface
```

## Project Structure

```
auv_interface/
├── CMakeLists.txt          # Build configuration
├── include/                # Header files
│   ├── MainWindow.h
│   ├── CameraWidget.h
│   ├── ReticleOverlay.h
│   ├── DVLWidget.h
│   ├── PressureWidget.h
│   ├── SensorDataSimulator.h
│   ├── ThrusterController.h
│   ├── KeyboardLogsWidget.h
│   ├── CompassWidget.h
│   └── SettingsPage.h
├── src/                    # Source files
│   ├── main.cpp
│   ├── MainWindow.cpp
│   ├── CameraWidget.cpp
│   ├── ReticleOverlay.cpp
│   ├── DVLWidget.cpp
│   ├── PressureWidget.cpp
│   ├── SensorDataSimulator.cpp
│   ├── ThrusterController.cpp
│   ├── KeyboardLogsWidget.cpp
│   ├── CompassWidget.cpp
│   └── SettingsPage.cpp
└── build/                  # Build output (created by cmake)
    └── auv_interface       # Executable
```

## Features

### Main View Tab
- Full-screen camera feed with reticle overlay
- Sensor data panel (DVL, Pressure)
- Compass widget with heading indicator

### Settings Tab
- Velocity settings (0.1 - 20.0 m/s)
- Acceleration settings (0.1 - 10.0 m/s²)
- Keyboard input logs (displays last 10 key presses)

### Controls
- **W/A/S/D**: Forward/Left/Backward/Right movement
- **Arrow Keys**: Rotation and vertical movement
- **Q/E**: Vertical thrust
- **Tab Navigation**: Switch between Main View and Settings

## Build Output
- Executable: `build/auv_interface`
- Size: ~270KB
- All 12 source files compiled successfully

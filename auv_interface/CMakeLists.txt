cmake_minimum_required(VERSION 3.16)
project(AUVInterface VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 REQUIRED COMPONENTS Core Widgets Gui Network)

# Find SQLite3
find_package(SQLite3 REQUIRED)

set(SOURCES
    src/main.cpp
    src/MainWindow.cpp
    src/CameraWidget.cpp
    src/ReticleOverlay.cpp
    src/DVLWidget.cpp
    src/PressureWidget.cpp
    src/SensorDataSimulator.cpp
    src/ThrusterController.cpp
    src/KeyboardLogsWidget.cpp
    src/CompassWidget.cpp
    src/SettingsPage.cpp
    src/DatabaseManager.cpp
    src/RestAPIServer.cpp
    src/NavigationMapWidget.cpp
)

set(HEADERS
    include/MainWindow.h
    include/CameraWidget.h
    include/ReticleOverlay.h
    include/DVLWidget.h
    include/PressureWidget.h
    include/SensorDataSimulator.h
    include/ThrusterController.h
    include/KeyboardLogsWidget.h
    include/CompassWidget.h
    include/SettingsPage.h
    include/DatabaseManager.h
    include/RestAPIServer.h
    include/NavigationMapWidget.h
)

add_executable(auv_interface ${SOURCES} ${HEADERS})

target_include_directories(auv_interface PRIVATE include)

# Ensure Qt5::Network is properly linked
target_link_libraries(auv_interface PRIVATE
    Qt5::Core
    Qt5::Gui
    Qt5::Widgets
    Qt5::Network
    SQLite::SQLite3
)

# Add Qt5 include directories explicitly
include_directories(${Qt5Core_INCLUDE_DIRS} ${Qt5Gui_INCLUDE_DIRS} ${Qt5Widgets_INCLUDE_DIRS} ${Qt5Network_INCLUDE_DIRS})

set_target_properties(auv_interface PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)

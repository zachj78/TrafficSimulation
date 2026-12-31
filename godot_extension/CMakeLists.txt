
cmake_minimum_required(VERSION 3.20)

project(TrafficGodotExtension LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Godot version
set(GODOTCPP_API_VERSION "4.4" CACHE STRING "Godot API version")

# Godot C++ bindings
add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../godot-cpp"
    "${CMAKE_CURRENT_BINARY_DIR}/godot-cpp"
)

# Existing simulation project
add_subdirectory(
    "${CMAKE_CURRENT_SOURCE_DIR}/../TrafficSim"
    "${CMAKE_CURRENT_BINARY_DIR}/TrafficSim"
    EXCLUDE_FROM_ALL
)

# GDExtension library
add_library(traffic_extension SHARED
    src/init.cpp
    src/register_types.cpp
    src/traffic_simulation_godot.cpp
    src/CarNode_2D.cpp
    src/LaneNode_2D.cpp
    src/ConnectionNode.cpp
    src/RangeConnectionNode_2D.cpp
    src/PointConnectionNode_2D.cpp
)

target_include_directories(traffic_extension PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/headers"
)

target_link_libraries(traffic_extension PRIVATE
    godot-cpp
    traffic_core
)

set_target_properties(traffic_extension PROPERTIES
    PREFIX ""
)

# Godot bin output
set(GODOT_BIN_DIR
    "${CMAKE_CURRENT_SOURCE_DIR}/../godot-project/bin"
)
file(MAKE_DIRECTORY "${GODOT_BIN_DIR}")

# DEBUG
message(STATUS "Godot project directory: ${CMAKE_CURRENT_SOURCE_DIR}/../godot-project")
message(STATUS "Godot DLL output directory: ${GODOT_BIN_DIR}")

set_target_properties(traffic_extension PROPERTIES
    PREFIX ""
    OUTPUT_NAME "traffic_extension"

    RUNTIME_OUTPUT_DIRECTORY "${GODOT_BIN_DIR}"
    LIBRARY_OUTPUT_DIRECTORY "${GODOT_BIN_DIR}"

    RUNTIME_OUTPUT_DIRECTORY_DEBUG "${GODOT_BIN_DIR}"
    RUNTIME_OUTPUT_DIRECTORY_RELEASE "${GODOT_BIN_DIR}"
)


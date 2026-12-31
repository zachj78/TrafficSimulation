cmake_minimum_required(VERSION 3.20)

project(TrafficSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(traffic_core STATIC
    src/TrafficSimulation.cpp
)

target_include_directories(traffic_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/headers
)

set_target_properties(traffic_core PROPERTIES
    POSITION_INDEPENDENT_CODE ON
)

add_executable(TrafficSim
    src/main.cpp
)

target_link_libraries(TrafficSim PRIVATE
    traffic_core
)
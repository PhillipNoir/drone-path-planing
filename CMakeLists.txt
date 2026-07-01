# ==============================================================================
# Initial configuration and requirements
# ==============================================================================
cmake_minimum_required(VERSION 3.14)

# Project name and language (CXX = C++)
project(DronePathFinder VERSION 1.0 LANGUAGES CXX)

# ==============================================================================
# Compiler and standards configuration
# ==============================================================================
# Require C++23 explicitly to ensure [[nodiscard]] and std::format work
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF) # Disable compiler extensions for better portability

# Compilation flags for strict warnings and maximum speed (-O3)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra -pedantic -O3")

# ==============================================================================
# Directory organization
# ==============================================================================
# Tell the compiler where to find the .hpp files
include_directories(include)

# Group all source files from the core architecture
set(CORE_SOURCES
    src/LSystem.cpp
    src/Systems.cpp
    src/Turtle.cpp
    src/Backtracking.cpp
)

# ==============================================================================
# Testing configuration (Google Test)
# ==============================================================================
# Enable the ability to run tests in CMake (to use the 'ctest' command)
enable_testing()

# Find the GTest library in the system
find_package(GTest REQUIRED)

# Create the monolithic executable for the tests
add_executable(run_tests tests/test_monolith.cpp ${CORE_SOURCES})

# Link the executable with the GTest libraries and thread support (pthread)
target_link_libraries(run_tests PRIVATE GTest::gtest GTest::gtest_main pthread)

# Register the executable in the CMake testing system
add_test(NAME MonolithicDroneTests COMMAND run_tests)

# ==============================================================================
# Main executable
# ==============================================================================
# If I ever want to have a normal main.cpp in the future, I can use:
# add_executable(main_app src/main.cpp ${CORE_SOURCES})
cmake_minimum_required(VERSION 3.21)

project(NeoGDPSwitcher VERSION 1.0.0)

# C++23
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Visibility
set(CMAKE_CXX_VISIBILITY_PRESET hidden)

# Disable C++ modules scanning
set(CMAKE_CXX_SCAN_FOR_MODULES OFF)

# Geode SDK
if (NOT DEFINED ENV{GEODE_SDK})
    message(FATAL_ERROR
        "Unable to find Geode SDK! Define GEODE_SDK."
    )
endif()

message(STATUS "Found Geode: $ENV{GEODE_SDK}")

add_subdirectory(
    "$ENV{GEODE_SDK}"
    "${CMAKE_CURRENT_BINARY_DIR}/geode"
)

# Sources
file(GLOB_RECURSE SOURCES
    CONFIGURE_DEPENDS
    src/*.cpp
)

# Mod library
add_library(${PROJECT_NAME} SHARED ${SOURCES})

# Includes
target_include_directories(${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

# Geode
setup_geode_mod(${PROJECT_NAME})

# Build information
message(STATUS "Neo GDPS Switcher sources:")

foreach(SOURCE ${SOURCES})
    message(STATUS "  ${SOURCE}")
endforeach()

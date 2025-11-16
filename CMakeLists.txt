cmake_minimum_required(VERSION 3.10)
project(cub3D VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Source files
file(GLOB SOURCES
    sources/*.cpp
)

# Include directories
include_directories(
    includes
)

# SDL2 and SDL2_image
    find_package(SDL2 REQUIRED)
    find_package(SDL2_image REQUIRED)
    # include_directories(${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS})

# Performance build option
option(PERFORMANCE_BUILD "Enable high performance build flags" OFF)
if(PERFORMANCE_BUILD)
    message(STATUS "Performance build enabled")
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -O3 -march=native -flto -DNDEBUG -ffast-math")
endif()

add_executable(cub3D ${SOURCES})
    target_link_libraries(cub3D SDL2::SDL2 SDL2_image::SDL2_image)

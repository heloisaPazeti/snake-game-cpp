cmake_minimum_required(VERSION 3.16)
project(snake_game LANGUAGES CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Finds SDL2 installed on the system. Fails with a clear error if missing.
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

file(GLOB SOURCES CONFIGURE_DEPENDS src/*.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})
target_include_directories(${PROJECT_NAME} PRIVATE include)

# Links SDL2 and also adds its include directories and flags automatically.
target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2)

# Only needed on Windows; SDL2main does not exist on every platform.
if(TARGET SDL2::SDL2main)
    target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2main)
endif()

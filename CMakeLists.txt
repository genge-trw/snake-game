cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

# Find SDL2
find_package(SDL2 REQUIRED)

# Add executable
add_executable(SnakeGame src/main.cpp)

# Link SDL2 libraries
find_package(SDL2_ttf REQUIRED)
target_link_libraries(SnakeGame PRIVATE SDL2::SDL2 SDL2_ttf::SDL2_ttf)
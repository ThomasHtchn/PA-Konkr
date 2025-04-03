cmake_minimum_required(VERSION 3.10)
project(konkr LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find SDL2
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)

# Add source files
add_executable(${PROJECT_NAME} "")
target_sources(${PROJECT_NAME} PRIVATE src/konkr.cpp)

# Link SDL2
target_include_directories(konkr PRIVATE ${SDL2_INCLUDE_DIRS} ${SDL2_IMAGE_INCLUDE_DIRS})
target_link_libraries(${PROJECT_NAME} PRIVATE SDL2::SDL2 SDL2::SDL2main SDL2_image::SDL2_image)
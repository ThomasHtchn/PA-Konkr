cmake_minimum_required(VERSION 3.10)
project(konkr LANGUAGES CXX)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Find SDL2
find_package(SDL2 REQUIRED)
#find_package(SDL2_image REQUIRED)
find_package(PkgConfig REQUIRED)

pkg_check_modules(SDL2_IMAGE REQUIRED SDL2_image)

# Add source files
add_executable(${PROJECT_NAME} "")
target_sources(${PROJECT_NAME} PRIVATE src/test.cpp)

# Link SDL2
target_include_directories(konkr PRIVATE 
    ${SDL2_INCLUDE_DIRS} 
    ${SDL2_IMAGE_INCLUDE_DIRS}
)

target_link_libraries(konkr PRIVATE 
    ${SDL2_LIBRARIES}
    ${SDL2_IMAGE_LIBRARIES}
)

target_compile_definitions(konkr PRIVATE "SDL_MAIN_HANDLED")


cmake_minimum_required(VERSION 3.20)

project(image-rotation VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) 

find_package(OpenCV REQUIRED)

add_executable(image-rotation
    src/main.cpp
    src/image_processor.cpp
)

target_include_directories(image-rotation PRIVATE
    include
)

target_link_libraries(image-rotation PRIVATE
    ${OpenCV_LIBS}
)

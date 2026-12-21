cmake_minimum_required(VERSION 3.16)

project(ImageProcessor VERSION 0.1 LANGUAGES CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_add_executable(ImageProcessor
    MANUAL_FINALIZATION
    main.cpp
    imageprocessor.cpp
    imageprocessor.h
    imagetransform.cpp
    imagetransform.h
)

target_link_libraries(ImageProcessor PRIVATE Qt6::Widgets)

set_target_properties(ImageProcessor PROPERTIES
    WIN32_EXECUTABLE TRUE
)

qt_finalize_executable(ImageProcessor)

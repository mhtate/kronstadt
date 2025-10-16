cmake_minimum_required(VERSION 3.15)

project(kronstadt LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 COMPONENTS Core Quick REQUIRED)

add_executable(kronstadt
    "qml.qrc"
    "reading.h"
    "calculating.h"
    "widget.h"
    "app.h"
    "reading.cpp"
    "calculating.cpp"
    "widget.cpp"
    "app.cpp"
    "main"
    )

target_link_libraries(kronstadt
    Qt5::Core Qt5::Quick
    )

cmake_minimum_required(VERSION 3.16)
cmake_policy(SET CMP0100 NEW)
project(wds-2026 LANGUAGES CXX)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets SerialPort)

add_executable(wds-2026 src/main.cpp 
                        src/mainwindow.cpp
                        src/sensorreader.cpp
                        inc/mainwindow.hh
                        inc/sensorreader.hh)
target_link_libraries(wds-2026 PRIVATE Qt6::Core Qt6::Gui Qt6::Widgets Qt6::SerialPort)
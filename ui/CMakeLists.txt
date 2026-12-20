cmake_minimum_required(VERSION 3.21)
project(GtaRpBySam VERSION 0.4.2 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Network)
qt_add_executable(gta-rp-by-sam main.cpp)
# Build the Qt frontend as a Windows GUI application, not a console application.
# This prevents a terminal window from appearing alongside the app.
set_target_properties(gta-rp-by-sam PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_libraries(gta-rp-by-sam PRIVATE Qt6::Widgets Qt6::Network)

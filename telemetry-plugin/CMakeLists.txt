cmake_minimum_required(VERSION 3.21)
project(GtaRichPTelemetry CXX)

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 8)
  message(FATAL_ERROR "GTA RichP telemetry plugin is x64 only")
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
set(VICEHOOK_SDK "${CMAKE_SOURCE_DIR}/SDK" CACHE PATH "ViceHook SDK folder")

add_library(GtaRichPTelemetry SHARED src/plugin.cpp)
set_target_properties(GtaRichPTelemetry PROPERTIES SUFFIX ".asi")
target_include_directories(GtaRichPTelemetry PRIVATE "${VICEHOOK_SDK}/inc")
target_link_libraries(GtaRichPTelemetry PRIVATE "${VICEHOOK_SDK}/lib/ViceHook.lib" ws2_32)
target_compile_definitions(GtaRichPTelemetry PRIVATE NOMINMAX WIN32_LEAN_AND_MEAN)
target_compile_options(GtaRichPTelemetry PRIVATE /W4 /WX /utf-8)

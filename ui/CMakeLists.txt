cmake_minimum_required(VERSION 3.21)
# Cargo.toml is the single source of truth for the application version.
file(STRINGS "${CMAKE_CURRENT_SOURCE_DIR}/../Cargo.toml" CARGO_VERSION_LINE REGEX "^version = ")
string(REGEX REPLACE "^version = \"([^\"]+)\"$" "\\1" APP_VERSION_STRING "${CARGO_VERSION_LINE}")
# CMake project VERSION accepts only numeric components. Keep the complete
# Cargo version (including hotfix/prerelease suffixes) for the application,
# and use its numeric prefix for CMake project metadata.
string(REGEX REPLACE "-.*$" "" APP_CMAKE_VERSION "${APP_VERSION_STRING}")
project(GtaRichP VERSION "${APP_CMAKE_VERSION}" LANGUAGES CXX)
option(APP_BETA_BUILD "Build with beta branding" OFF)
option(APP_ALPHA_BUILD "Build with Alpha branding" OFF)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Network)
qt_add_executable(GTA-RichP main.cpp)
qt_add_resources(GTA-RichP "home_assets"
  PREFIX "/home"
  FILES "neon-palm-city-sunset.png" "images.jpg" "discord-logo.png" "monitoring.png" "gta-vi-integration.png" "telemetry.png" "map-services.png" "updater.png"
)
qt_add_resources(GTA-RichP "brand_assets"
  PREFIX "/branding"
  FILES "gta-richp-logo.png"
)
# Embed the application icon in the Qt executable itself. The portable icon.ico
# is also shipped for the window and system-tray icons at runtime.
if(WIN32)
  enable_language(RC)
  set(APP_ICON_PATH "${CMAKE_CURRENT_SOURCE_DIR}/../icon.ico")
  configure_file(app.rc.in "${CMAKE_CURRENT_BINARY_DIR}/app.rc" @ONLY)
  target_sources(GTA-RichP PRIVATE "${CMAKE_CURRENT_BINARY_DIR}/app.rc")
endif()
# Build the Qt frontend as a Windows GUI application, not a console application.
set_target_properties(GTA-RichP PROPERTIES WIN32_EXECUTABLE TRUE)
target_link_libraries(GTA-RichP PRIVATE Qt6::Widgets Qt6::Network)
target_compile_definitions(GTA-RichP PRIVATE GTA_RP_VERSION="${APP_VERSION_STRING}")
if(APP_BETA_BUILD)
  target_compile_definitions(GTA-RichP PRIVATE GTA_RP_BETA)
endif()
if(APP_ALPHA_BUILD)
  target_compile_definitions(GTA-RichP PRIVATE GTA_RP_ALPHA)
endif()

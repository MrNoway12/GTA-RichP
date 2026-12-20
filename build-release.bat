@echo off
setlocal
cd /d "%~dp0"
title GTA RP by Sam - Build v0.3.5
echo ========================================
echo       GTA RP by Sam - v0.3.5
echo ========================================
echo.
where cargo >nul 2>nul
if errorlevel 1 (echo Cargo not found. Install Rust from https://rustup.rs/ & pause & exit /b 1)
echo Building release executable...
cargo build --release
if errorlevel 1 (echo BUILD FAILED. Copy the complete error output and send it to Sam's assistant. & pause & exit /b 1)
if not exist "target\release\config" mkdir "target\release\config"
copy /Y "config\settings.json" "target\release\config\settings.json" >nul
copy /Y "icon.ico" "target\release\icon.ico" >nul
echo.
echo BUILD COMPLETE!
echo EXE: %CD%\target\release\gta-rp-by-sam.exe
echo Closing the window minimises to the tray. Right-click tray icon to Exit.
echo.
pause

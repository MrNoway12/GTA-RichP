@echo off
setlocal
cd /d "%~dp0"
title GTA RP by Sam - Build v0.4.0
echo ========================================
echo       GTA RP by Sam - v0.4.0
echo ========================================
echo.
where cargo >nul 2>nul
if errorlevel 1 (echo Cargo not found. Install Rust from https://rustup.rs/ & pause & exit /b 1)

echo Building application and updater...
cargo build --release --bins
if errorlevel 1 (echo BUILD FAILED. Copy the complete error output and send it to Sam's assistant. & pause & exit /b 1)

if not exist "target\release\config" mkdir "target\release\config"
copy /Y "config\settings.json" "target\release\config\settings.json" >nul
copy /Y "icon.ico" "target\release\icon.ico" >nul

if not exist "release" mkdir "release"
if exist "release\GTA-RP-by-Sam-v0.4.0" rmdir /S /Q "release\GTA-RP-by-Sam-v0.4.0"
mkdir "release\GTA-RP-by-Sam-v0.4.0"
mkdir "release\GTA-RP-by-Sam-v0.4.0\config"
copy /Y "target\release\gta-rp-by-sam.exe" "release\GTA-RP-by-Sam-v0.4.0\gta-rp-by-sam.exe" >nul
copy /Y "target\release\gta-rp-updater.exe" "release\GTA-RP-by-Sam-v0.4.0\gta-rp-updater.exe" >nul
copy /Y "icon.ico" "release\GTA-RP-by-Sam-v0.4.0\icon.ico" >nul
copy /Y "config\settings.json" "release\GTA-RP-by-Sam-v0.4.0\config\settings.json" >nul

powershell -NoProfile -Command "Compress-Archive -Path 'release\GTA-RP-by-Sam-v0.4.0' -DestinationPath 'release\GTA-RP-by-Sam-v0.4.0-portable.zip' -Force"
if errorlevel 1 (echo ZIP PACKAGING FAILED. & pause & exit /b 1)

echo.
echo BUILD COMPLETE!
echo EXE: %CD%\release\GTA-RP-by-Sam-v0.4.0\gta-rp-by-sam.exe
echo PORTABLE ZIP: %CD%\release\GTA-RP-by-Sam-v0.4.0-portable.zip
echo Keep the application and updater EXEs together in the same folder.
echo Closing the window minimises the app to the tray. Right-click tray icon to Exit.
echo.
pause

# GTA RP by Sam — C++ / Qt UI Concept

This is an isolated visual prototype exploring a more polished C++/Qt 6 interface.

## Important
- This is a **standalone UI concept**, not a replacement for the v0.4.1 application.
- It does not connect to Discord, detect VODKA, save settings, manage the system tray, or perform OTA updates.
- The production Rust application and its release pipeline remain untouched.
- The prototype is deliberately separated so the look and feel can be reviewed before deciding whether to port anything.

## Build
Requirements: Windows 10/11, CMake 3.21+, a C++17 compiler, and Qt 6.5+ with the Widgets component.

```powershell
cmake -S . -B build
cmake --build build --config Release
```

Run `gta-rp-ui-concept.exe` from the build output.

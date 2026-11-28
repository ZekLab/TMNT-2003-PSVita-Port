# TMNT 2003 Android Port Project Structure

This directory contains the Android Native port of the TMNT 2003 PS Vita static recompilation.
It uses the Android NDK, Gradle, and JNI to interface the Java/Kotlin launcher with the C/C++ runtime.

## Directory Structure
- `app/`: Main Android application module
  - `src/main/java/...`: Java/Kotlin launcher code (settings, file loading, on-screen controls)
  - `src/main/jniLibs/`: Precompiled native libraries (tmnt_code.so)
  - `src/main/res/`: Android resources (launcher icons, control assets)
  - `src/main/cpp/`: Native C/C++ source files (Android platform layer)
- `build.gradle`: Root build configuration
- `gradlew`, `gradlew.bat`: Gradle wrapper
- `local.properties`: Local SDK/NDK paths

## Build Requirements
- Android SDK (API 21+)
- Android NDK (r21+)
- Gradle 7.x+
- CMake 3.10+

## Integration
- The native code in `src/main/cpp/` implements `rt/plat_android.c` and adapts `rt/d3d9_gl.c`, `rt/settings.c`, `rt/dinput.c`, `rt/dsound.c`, and `rt/win32.c`.
- The Java/Kotlin launcher loads original game files (`TMNT_EN.EXE` data, `TMNT.DAT`, `TMNT_EN.DAT`, etc.) and provides settings (texture resolution, graphics, on-screen controls).

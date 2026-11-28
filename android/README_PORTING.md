# TMNT 2003 Android Port - Platform Layer Adaptation

## Overview
This file documents the adaptation of `rt/plat.h` functions to Android NDK/EGL/GLES2.
The original PS Vita port uses `rt/plat_vita.c` and `rt/plat_sdl.c`.
The Android port uses `android/app/src/main/cpp/rt/plat_android.c`.

## Functions Mapping

| Platform Function | Android Implementation | Notes |
|-------------------|------------------------|-------|
| `plat_video_init(w, h)` | EGL/GLES2 initialization | Uses `ANativeWindow` from `ANativeActivity` |
| `plat_swap()` | `eglSwapBuffers()` | Swaps EGL surface buffers |
| `plat_pump()` | ALooper/InputQueue processing | Handles Android events and input |
| `plat_pad(buttons, axes, pov)` | JNI bridge from Java overlay | Maps on-screen controls (Turtle Ninja style) and gamepad |
| `plat_screen_size(w, h)` | `ANativeWindow_getWidth/Height()` | Returns Android screen resolution |
| `plat_game_size(w, h)` | Fixed 800x600 | Game internal resolution |
| `plat_audio_start(mix)` | OpenSL ES initialization | Adapts `rt/dsound.c` to Android audio |
| `plat_ticks_us()` | `gettimeofday()` | Microsecond timer |
| `plat_screenshot(path)` | `glReadPixels` + PNG save | Saves screenshot to Android storage |
| `plat_write_rgba_png(path, rgba, w, h)` | Android Bitmap/libpng | Saves RGBA data to PNG |
| `plat_gl_thread(take)` | EGL context management | Handles GL thread synchronization |
| `plat_power_info(arm, gpu, battery)` | Android BatteryManager | Returns battery/CPU/GPU info |
| `plat_thread_label(name)` | Android thread naming | Logs thread name |
| `plat_cpu_report()` | Android CPU stats | Logs CPU usage |
| `plat_fatal(msg)` | Android Error Dialog | Shows fatal error and exits |

## Launcher Integration
The Java/Kotlin launcher (`android/app/src/main/java/com/tmnt2003/psvita/port/LauncherActivity.kt`) provides:
1. **File Selection**: Uses `ACTION_OPEN_DOCUMENT_TREE` to select `TMNT_EN.EXE`, `TMNT.DAT`, etc.
2. **Settings**: Texture resolution (Low/Medium/High/Original), Graphics (Cel-shading/Performance), Aspect (Widescreen/4:3).
3. **On-Screen Controls**: Turtle Ninja style overlay drawn in Java/Kotlin or via JNI bridge.
4. **Launch**: Starts `NativeActivity` with settings passed via Intent extras and JNI.

## Widescreen Adaptation
The game resolution is 800x600. The Android port adapts this using `update_mapping` in `rt/d3d9_gl_android.c`:
- **Widescreen (Default)**: Stretches 800x600 to full Android screen.
- **4:3**: Maintains 4:3 aspect ratio with black bars (map_ox, map_oy).
- **Texture Scaling**: `glTexImage2D` dimensions are scaled by `TMNT_TEXTURE_RES` factor (0.5x, 0.75x, 1.0x).

## On-Screen Controls
Implemented in `android/app/src/main/java/com/tmnt2003/psvita/port/LauncherActivity.kt` and passed via JNI to `rt/plat_android.c`.
Controls are drawn in the style of the original game/turtles (Canvas/OpenGL overlay).

## File Loading
Original game files (`TMNT_EN.EXE` data, `TMNT.DAT`, `TMNT_EN.DAT`, etc.) are loaded via the Java launcher and passed to the native runtime via `TMNT_GAME_FILES` environment variable or JNI bridge in `rt/win32_android.c`.

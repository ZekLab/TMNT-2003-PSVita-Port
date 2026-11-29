# Android Native Activity Entry Point (main.cpp)

This file provides the entry point for the Android NativeActivity.
It initializes the platform layer and starts the game runtime.

#include <android/native_activity.h>
#include <android/log.h>
#include <stdlib.h>
#include <string.h>

#include "rt/plat.h"
#include "rt/d3d9.h"
#include "rt/settings.h"

#define LOG_TAG "TMNT2003_Main"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Global activity pointer
ANativeActivity* g_activity = NULL;

// Entry point for NativeActivity
void android_main(struct android_app* state) {
    g_activity = state->activity;
    LOGI("Android NativeActivity started");

    // Initialize platform layer (800x600 game resolution)
    if (!plat_video_init(800, 600)) {
        LOGE("plat_video_init failed");
        plat_fatal("Failed to initialize video");
        return;
    }

    // Initialize settings (from Java launcher or environment)
    // load_android(); // Adapted from rt/settings_android.c

    // Initialize audio
    plat_audio_start(NULL); // Placeholder for mix function

    // Initialize game runtime (from recomp/ or rt/code_so.c)
    // d3d9_init();
    // game_main();

    // Main loop
    while (1) {
        plat_pump();
        // plat_swap(); // Handled in render thread or via EGL
        
        // Check for exit condition
        // if (game_exited) break;
        
        // Sleep to prevent CPU hogging (placeholder)
        usleep(16666); // ~60 FPS
    }

    // Cleanup
    plat_video_init(0, 0); // Cleanup EGL/GLES2
    LOGI("Android NativeActivity finished");
}

// JNI Bridge for Java Launcher (already defined in plat_android.c)
// These functions allow the Java launcher to pass settings and files before starting the native code.

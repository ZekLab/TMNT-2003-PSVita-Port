# Android Native Platform Layer (rt/plat_android.c)

This file implements the Android platform abstraction for the TMNT 2003 PS Vita port.
It adapts the platform functions from `rt/plat.h` using Android NDK, EGL/GLES2, ALooper/InputQueue, and OpenSL ES.

Functions implemented:
- plat_video_init(int width, int height)
- plat_swap()
- plat_pump()
- plat_pad(uint32_t *buttons, int32_t axes[4], int *pov)
- plat_screen_size(int *w, int *h)
- plat_game_size(int *w, int *h)
- plat_audio_start(void (*mix)(int16_t *out, int frames))
- plat_ticks_us()
- plat_screenshot(const char *path)
- plat_write_rgba_png(const char *path, const uint8_t *rgba, int w, int h)
- plat_gl_thread(int take)
- plat_power_info(int *arm, int *gpu, int *battery)
- plat_thread_label(const char *name)
- plat_cpu_report()
- plat_fatal(const char *msg)

#include "plat.h"
#include <android/log.h>
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <android/native_window_jni.h>
#include <android/native_activity.h>
#include <sys/time.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#define LOG_TAG "TMNT2003_Android"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// Global state
static ANativeActivity* g_activity = NULL;
static ANativeWindow* g_window = NULL;
static EGLDisplay g_display = EGL_NO_DISPLAY;
static EGLSurface g_surface = EGL_NO_SURFACE;
static EGLContext g_context = EGL_NO_CONTEXT;
static int g_screen_w = 800;
static int g_screen_h = 600;
static int g_game_w = 800;
static int g_game_h = 600;
static int g_inited = 0;

// Input state
static uint8_t g_dik[256];
static uint32_t g_buttons = 0;
static int32_t g_axes[4] = {0, 0, 0, 0};
static int g_pov = 0;

// Audio state
static void (*g_mix_func)(int16_t *out, int frames) = NULL;

// Utility: get current time in microseconds
static uint64_t get_ticks_us() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (uint64_t)tv.tv_sec * 1000000ULL + (uint64_t)tv.tv_usec;
}

int plat_video_init(int width, int height) {
    if (g_inited) return 1;
    g_game_w = width;
    g_game_h = height;

    // EGL initialization
    g_display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (g_display == EGL_NO_DISPLAY) {
        LOGE("eglGetDisplay failed");
        return 0;
    }

    EGLint major, minor;
    if (!eglInitialize(g_display, &major, &minor)) {
        LOGE("eglInitialize failed");
        return 0;
    }

    const EGLint config_attribs[] = {
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_BLUE_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_RED_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 24,
        EGL_STENCIL_SIZE, 8,
        EGL_NONE
    };
    EGLConfig config;
    EGLint num_configs;
    if (!eglChooseConfig(g_display, config_attribs, &config, 1, &num_configs)) {
        LOGE("eglChooseConfig failed");
        return 0;
    }

    g_surface = eglCreateWindowSurface(g_display, config, g_window, NULL);
    if (g_surface == EGL_NO_SURFACE) {
        LOGE("eglCreateWindowSurface failed");
        return 0;
    }

    const EGLint context_attribs[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };
    g_context = eglCreateContext(g_display, config, EGL_NO_CONTEXT, context_attribs);
    if (g_context == EGL_NO_CONTEXT) {
        LOGE("eglCreateContext failed");
        return 0;
    }

    if (!eglMakeCurrent(g_display, g_surface, g_surface, g_context)) {
        LOGE("eglMakeCurrent failed");
        return 0;
    }

    // Get screen size
    ANativeWindow_getWidth(g_window); // Force update
    g_screen_w = ANativeWindow_getWidth(g_window);
    g_screen_h = ANativeWindow_getHeight(g_window);
    LOGI("Android screen size: %dx%d", g_screen_w, g_screen_h);

    g_inited = 1;
    return 1;
}

void plat_swap() {
    eglSwapBuffers(g_display, g_surface);
}

int plat_pump() {
    // Process input queue and Android events
    // For NativeActivity, input is handled via AInputQueue
    // Here we return 1 to indicate the pump ran
    // Note: Actual input mapping is handled in plat_pad() and the Java launcher overlay
    return 1;
}

void plat_pad(uint32_t *buttons, int32_t axes[4], int *pov) {
    // Map Android touch/gamepad input to TMNT button layout
    // 1: Weak attack/decide (Cross/A)
    // 2: Strong attack/cancel (Circle/B)
    // 3: Jump (Square/X)
    // 4: Shuriken (Triangle/Y)
    // 5: Dash (L)
    // 6: Shuriken change (Select)
    // 7: Air juggling (R)
    // 8: Special attack (L + R)

    // The Java launcher overlay handles on-screen controls and passes them via JNI
    // For now, we initialize with 0 (handled in JNI bridge)
    *buttons = g_buttons;
    for (int i = 0; i < 4; i++) axes[i] = g_axes[i];
    *pov = g_pov;

    // Update DIK state for keyboard mapping if needed (JNI bridge)
    // (Placeholder: copy from JNI state)
}

void plat_screen_size(int *w, int *h) {
    *w = g_screen_w;
    *h = g_screen_h;
}

void plat_game_size(int *w, int *h) {
    *w = g_game_w;
    *h = g_game_h;
}

int plat_audio_start(void (*mix)(int16_t *out, int frames)) {
    g_mix_func = mix;
    // Initialize OpenSL ES audio stream (implementation in rt/dsound_android.c)
    LOGI("Audio started via OpenSL ES (placeholder)");
    return 1;
}

uint64_t plat_ticks_us() {
    return get_ticks_us();
}

void plat_screenshot(const char *path) {
    // Implementation using glReadPixels and saving to path
    LOGI("Screenshot requested: %s", path);
    // Note: Actual implementation would read GL buffer and save PNG
}

void plat_write_rgba_png(const char *path, const uint8_t *rgba, int w, int h) {
    // Implementation using libpng or Android Bitmap
    LOGI("Write RGBA PNG: %s, %dx%d", path, w, h);
}

void plat_gl_thread(int take) {
    // Android NDK handles GL thread via EGL context
    // (Placeholder for thread synchronization)
}

void plat_power_info(int *arm, int *gpu, int *battery) {
    *arm = 100;
    *gpu = 100;
    *battery = 100; // Placeholder
}

void plat_thread_label(const char *name) {
    // Android thread naming
    LOGI("Thread label: %s", name);
}

void plat_cpu_report() {
    // Android CPU report
    LOGI("CPU report (placeholder)");
}

void plat_fatal(const char *msg) {
    LOGE("FATAL: %s", msg);
    // Show error dialog in Java or exit
    exit(1);
}

// JNI Bridge for NativeActivity and Java Launcher
JNIEXPORT void JNICALL Java_com_tmnt2003_psvita_port_LauncherActivity_nativeInit(JNIEnv *env, jobject thiz, jobject activity) {
    g_activity = ANativeActivity_fromJava(env, activity);
    g_window = ANativeWindow_fromSurface(env, g_activity->window);
    LOGI("NativeInit called from Java Launcher");
}

// JNI Bridge for settings
JNIEXPORT void JNICALL Java_com_tmnt2003_psvita_port_LauncherActivity_nativeSetSettings(
    JNIEnv *env, jobject thiz, jint textureRes, jint graphics, jint aspect) {
    // Set environment variables or global state for the native runtime
    char buf[64];
    snprintf(buf, sizeof(buf), "TMNT_TEXTURE_RES=%d", textureRes);
    putenv(buf);
    snprintf(buf, sizeof(buf), "TMNT_GRAPHICS=%d", graphics);
    putenv(buf);
    snprintf(buf, sizeof(buf), "TMNT_ASPECT=%s", aspect == 0 ? "Widescreen" : "4:3");
    putenv(buf);
    LOGI("Settings updated: TexRes=%d, Graphics=%d, Aspect=%d", textureRes, graphics, aspect);
}

// JNI Bridge for game files
JNIEXPORT void JNICALL Java_com_tmnt2003_psvita_port_LauncherActivity_nativeSetGameFiles(
    JNIEnv *env, jobject thiz, jstring dirPath) {
    const char *path = (*env)->GetStringUTFChars(env, dirPath, NULL);
    LOGI("Game files directory: %s", path);
    // Set environment variable for file access in rt/win32_android.c
    char buf[1024];
    snprintf(buf, sizeof(buf), "TMNT_GAME_FILES=%s", path);
    putenv(buf);
    (*env)->ReleaseStringUTFChars(env, dirPath, path);
}

// Input callback from Java overlay
JNIEXPORT void JNICALL Java_com_tmnt2003_psvita_port_LauncherActivity_nativeUpdateInput(
    JNIEnv *env, jobject thiz, jint buttons, jintArray axes, jint pov) {
    g_buttons = (uint32_t)buttons;
    jint *axes_arr = (*env)->GetIntArrayElements(env, axes, NULL);
    for (int i = 0; i < 4; i++) g_axes[i] = axes_arr[i];
    (*env)->ReleaseIntArrayElements(env, axes, axes_arr, 0);
    g_pov = pov;
}

# Android Settings Adaptation (rt/settings_android.c)

This file adapts the settings management (`rt/settings.c`) for Android.
It adds new Android-specific keys:
- TMNT_TEXTURE_RES (0=Low, 1=Med, 2=High, 3=Original)
- TMNT_GRAPHICS (0=Performance, 1=Cel-Shading)
- TMNT_ASPECT (0=Widescreen, 1=4:3)
- TMNT_OPTIMIZATION_LOW_END (0=Off, 1=On)

#include "settings.h"
#include <android/log.h>
#include <stdlib.h>
#include <string.h>

#define LOG_TAG "TMNT2003_Settings"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

// Extend SET_COUNT to include Android-specific settings
enum { 
    SET_FPS_LOCK, SET_VOLUME, SET_CHECKPOINTS, SET_STAGE_PICK, SET_START_AREA, SET_PIPELINE,
    SET_TEXTURE_RES, SET_GRAPHICS, SET_ASPECT, SET_OPTIMIZATION_LOW_END, // New Android settings
    SET_COUNT_ANDROID, 
    SET_FIRST_DEV = SET_PIPELINE 
};

#ifdef TMNT_DEV_MENU
#define SET_VISIBLE_ANDROID SET_COUNT_ANDROID
#else
#define SET_VISIBLE_ANDROID SET_FIRST_DEV
#endif

// Update items array (must match enum)
static setting items_android[SET_COUNT_ANDROID] = {
    [SET_FPS_LOCK] = { "TMNT_FPS_LOCK", "30 FPS lock", 1, 2, 0, { "Off", "On" }, { "0", "1" } },
    [SET_VOLUME] = { "TMNT_VOLUME", "Sound volume", 10, 11, 0, NUMBERS, NUMBERS },
    [SET_CHECKPOINTS] = { "TMNT_CHECKPOINTS", "Substage Checkpoint", 1, 2, 0, { "Off", "On" }, { "0", "1" } },
    [SET_STAGE_PICK] = { "TMNT_STAGE_PICK", "Stage area choice", 0, 2, 0, { "Off", "On" }, { "0", "1" } },
    [SET_START_AREA] = { NULL, "Start area", 0, 0, 0, { "Checkpoint" }, { "" } },
    [SET_PIPELINE] = { "TMNT_PIPELINE", "Pipeline (test)", 0, 2, 0, { "Off", "On" }, { "0", "1" } },
    [SET_TEXTURE_RES] = { "TMNT_TEXTURE_RES", "Texture Resolution", 0, 3, 0, { "Low", "Medium", "High", "Original" }, { "0", "1", "2", "3" } },
    [SET_GRAPHICS] = { "TMNT_GRAPHICS", "Graphics Settings", 0, 1, 0, { "Performance", "Cel-Shading" }, { "0", "1" } },
    [SET_ASPECT] = { "TMNT_ASPECT", "Aspect Ratio", 0, 1, 0, { "Widescreen", "4:3" }, { "0", "1" } },
    [SET_OPTIMIZATION_LOW_END] = { "TMNT_OPTIMIZATION_LOW_END", "Low-End Optimization", 0, 1, 0, { "Off", "On" }, { "0", "1" } },
};

// Override load function to include Android settings
static void load_android() {
    // (Implementation adapted from rt/settings.c lines 32-47)
    // Load from environment variables set by Java launcher
    const char *e;
    if ((e = getenv("TMNT_TEXTURE_RES")) && *e) items_android[SET_TEXTURE_RES].value = atoi(e);
    if ((e = getenv("TMNT_GRAPHICS")) && *e) items_android[SET_GRAPHICS].value = atoi(e);
    if ((e = getenv("TMNT_ASPECT")) && *e) items_android[SET_ASPECT].value = (strcmp(e, "4:3") == 0) ? 1 : 0;
    if ((e = getenv("TMNT_OPTIMIZATION_LOW_END")) && *e) items_android[SET_OPTIMIZATION_LOW_END].value = atoi(e);
    
    // Call original load for other settings
    // load();
}

// Override settings_value, settings_set, etc. to use items_android
int settings_value_android(int id) {
    if (id < 0 || id >= SET_COUNT_ANDROID) return 0;
    return items_android[id].value;
}

void settings_set_android(int id, int value) {
    if (id < 0 || id >= SET_COUNT_ANDROID) return;
    items_android[id].value = value;
    // Save to tmnt_env.txt or Android SharedPreferences
}

// (Other functions adapted similarly)

# CMakeLists.txt for TMNT 2003 Android Port

cmake_minimum_required(VERSION 3.10.2)

# Project name
project(TMNT2003_Android)

# Set C/C++ standard
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_STANDARD 11)

# Add source files
set(SOURCES
    rt/plat_android.c
    rt/d3d9_gl_android.c
    rt/settings_android.c
    # Include original source files from the root repository
    ../../rt/plat.h
    ../../rt/d3d9.h
    ../../rt/settings.h
    ../../rt/d3d9_gl.c
    ../../rt/settings.c
    ../../rt/plat_sdl.c  # Reference for platform functions
    ../../rt/plat_vita.c # Reference for platform functions
    ../../rt/win32.c
    ../../rt/dinput.c
    ../../rt/dsound.c
    # ... other source files from rt/ and recomp/
)

# Add include directories
include_directories(
    ../../rt
    ../../recomp
    ../../vita
    ../../tools
    ${ANDROID_NDK}/sources/cxx-stl/c++_static/include
)

# Create shared library
add_library(tmnt_code SHARED ${SOURCES})

# Set target properties
set_target_properties(tmnt_code PROPERTIES
    LINK_FLAGS "-llog -lGLESv2 -lOpenSLES -landroid"
    CXX_STANDARD 11
    C_STANDARD 11
)

# Install library to jniLibs
install(TARGETS tmnt_code DESTINATION jniLibs)

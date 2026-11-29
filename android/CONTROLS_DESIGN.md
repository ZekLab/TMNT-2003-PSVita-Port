# TMNT 2003 Android Port - On-Screen Controls (Turtle Ninja Style)

The on-screen controls are implemented in the Java/Kotlin launcher (`android/app/src/main/java/com/tmnt2003/psvita/port/LauncherActivity.kt`)
and passed to the native runtime via JNI bridge (`android/app/src/main/cpp/rt/plat_android.c`).

## Control Layout (Turtle Ninja Style)
- **Weak Attack / Decide (1)**: Cross/A button (Bottom Right)
- **Strong Attack / Cancel (2)**: Circle/B button (Top Right)
- **Jump (3)**: Square/X button (Left)
- **Shuriken (4)**: Triangle/Y button (Top Left)
- **Dash (5)**: L Trigger (Top Left Corner)
- **Shuriken Change (6)**: Select (Bottom Center)
- **Air Juggling (7)**: R Trigger (Top Right Corner)
- **Special Attack (8)**: L + R (Top Corners)

## Drawing Implementation
The controls are drawn using Android Canvas or OpenGL overlay in the Java launcher.
The positions and sizes are mapped to the Android screen resolution (via `plat_screen_size`).
The style uses the original game's turtle colors and shapes (Green/Brown/Orange/Purple).

## JNI Bridge
The Java launcher calls `nativeUpdateInput(buttons, axes, pov)` in `rt/plat_android.c`
to update the `g_buttons`, `g_axes`, and `g_pov` state used by `plat_pad()`.

## Widescreen Adaptation
The controls are positioned relative to the screen corners, adapting to the Android screen resolution
and the `TMNT_ASPECT` setting (Widescreen vs 4:3).

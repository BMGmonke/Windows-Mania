/*
 * Windows Mania - Android platform boundary
 *
 * Android replacement contract for the Win32 desktop shell. Gameplay and
 * entity physics stay in SonicMania/Desktop.c; Android supplies virtual
 * desktop platform rectangles and forwards touch/controller input.
 * This header deliberately has no Windows or SDL dependencies.
 */
#ifndef WINDOWS_MANIA_ANDROID_PLATFORM_H
#define WINDOWS_MANIA_ANDROID_PLATFORM_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct WMAndroidRect {
    int32_t left, top, right, bottom;
} WMAndroidRect;

typedef int32_t (*WMAndroidFramePresenter)(const uint16_t *pixels, int32_t width, int32_t height, int32_t pitch_pixels, void *user_data);

typedef enum WMAndroidInput {
    WM_ANDROID_INPUT_LEFT   = 1u << 0,
    WM_ANDROID_INPUT_RIGHT  = 1u << 1,
    WM_ANDROID_INPUT_UP     = 1u << 2,
    WM_ANDROID_INPUT_DOWN   = 1u << 3,
    WM_ANDROID_INPUT_JUMP   = 1u << 4,
    WM_ANDROID_INPUT_ACTION = 1u << 5,
    WM_ANDROID_INPUT_PAUSE  = 1u << 6
} WMAndroidInput;

/* Surface dimensions are physical pixels, not density-independent units. */
void WMAndroid_SurfaceCreated(int32_t width, int32_t height);
void WMAndroid_SurfaceResized(int32_t width, int32_t height);
void WMAndroid_SurfaceDestroyed(void);
void WMAndroid_GetSurfaceSize(int32_t *width, int32_t *height);
void WMAndroid_SetFramePresenter(WMAndroidFramePresenter presenter, void *user_data);
/* Pass an ANativeWindow* obtained from the Android Surface via JNI. */
void WMAndroid_SetNativeWindow(void *native_window);
int32_t WMAndroid_PresentFrame(const uint16_t *pixels, int32_t width, int32_t height, int32_t pitch_pixels);
void WMAndroid_SetPointerPosition(int32_t x, int32_t y, int32_t pressed);
int32_t WMAndroid_GetPointerPosition(int32_t *x, int32_t *y, int32_t *pressed);

/* A bitmask preserves simultaneous direction + jump touch input. */
void WMAndroid_SetInputMask(uint32_t mask);
uint32_t WMAndroid_GetInputMask(void);

/* Virtual desktop geometry; collision and movement remain game-side. */
int32_t WMAndroid_SetPlatformRect(uint32_t platform_id, WMAndroidRect rect);
int32_t WMAndroid_RemovePlatform(uint32_t platform_id);
uint32_t WMAndroid_GetPlatformCount(void);
int32_t WMAndroid_GetPlatformRect(uint32_t platform_id, WMAndroidRect *out_rect);

#ifdef __cplusplus
}
#endif
#endif

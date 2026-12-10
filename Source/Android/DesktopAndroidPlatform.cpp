#include "DesktopAndroidPlatform.h"
#include <stddef.h>

#define WM_ANDROID_MAX_PLATFORMS 128u

typedef struct WMAndroidPlatformSlot {
    WMAndroidRect rect;
    uint8_t active;
} WMAndroidPlatformSlot;

static WMAndroidPlatformSlot platforms[WM_ANDROID_MAX_PLATFORMS];
static uint32_t input_mask;
static int32_t surface_width;
static int32_t surface_height;
static int32_t pointer_x, pointer_y, pointer_pressed;
static WMAndroidFramePresenter frame_presenter;
static void *frame_presenter_user_data;

void WMAndroid_SurfaceCreated(int32_t width, int32_t height)
{
    surface_width = width > 0 ? width : 0;
    surface_height = height > 0 ? height : 0;
}

void WMAndroid_SurfaceResized(int32_t width, int32_t height)
{
    WMAndroid_SurfaceCreated(width, height);
}

void WMAndroid_GetSurfaceSize(int32_t *width, int32_t *height)
{
    if (width) *width = surface_width;
    if (height) *height = surface_height;
}

void WMAndroid_SetFramePresenter(WMAndroidFramePresenter presenter, void *user_data)
{
    frame_presenter = presenter;
    frame_presenter_user_data = user_data;
}

int32_t WMAndroid_PresentFrame(const uint16_t *pixels, int32_t width, int32_t height, int32_t pitch_pixels)
{
    if (!pixels || width <= 0 || height <= 0 || pitch_pixels < width || !frame_presenter)
        return 0;
    return frame_presenter(pixels, width, height, pitch_pixels, frame_presenter_user_data);
}

void WMAndroid_SetPointerPosition(int32_t x, int32_t y, int32_t pressed)
{
    pointer_x = x;
    pointer_y = y;
    pointer_pressed = pressed != 0;
}

int32_t WMAndroid_GetPointerPosition(int32_t *x, int32_t *y, int32_t *pressed)
{
    if (!surface_width || !surface_height) return 0;
    if (x) *x = pointer_x;
    if (y) *y = pointer_y;
    if (pressed) *pressed = pointer_pressed;
    return 1;
}

void WMAndroid_SurfaceDestroyed(void)
{
    surface_width = 0;
    surface_height = 0;
    input_mask = 0;
    pointer_pressed = 0;
}

void WMAndroid_SetInputMask(uint32_t mask)
{
    const uint32_t valid = WM_ANDROID_INPUT_LEFT | WM_ANDROID_INPUT_RIGHT |
        WM_ANDROID_INPUT_UP | WM_ANDROID_INPUT_DOWN | WM_ANDROID_INPUT_JUMP |
        WM_ANDROID_INPUT_ACTION | WM_ANDROID_INPUT_PAUSE;
    input_mask = mask & valid;
}

uint32_t WMAndroid_GetInputMask(void)
{
    return input_mask;
}

int32_t WMAndroid_SetPlatformRect(uint32_t platform_id, WMAndroidRect rect)
{
    if (platform_id >= WM_ANDROID_MAX_PLATFORMS ||
        rect.right <= rect.left || rect.bottom <= rect.top)
        return 0;
    platforms[platform_id].rect = rect;
    platforms[platform_id].active = 1;
    return 1;
}

int32_t WMAndroid_RemovePlatform(uint32_t platform_id)
{
    if (platform_id >= WM_ANDROID_MAX_PLATFORMS ||
        !platforms[platform_id].active)
        return 0;
    platforms[platform_id].active = 0;
    return 1;
}

uint32_t WMAndroid_GetPlatformCount(void)
{
    uint32_t count = 0;
    for (uint32_t i = 0; i < WM_ANDROID_MAX_PLATFORMS; ++i)
        count += platforms[i].active != 0;
    return count;
}

int32_t WMAndroid_GetPlatformRect(uint32_t platform_id, WMAndroidRect *out_rect)
{
    if (platform_id >= WM_ANDROID_MAX_PLATFORMS || !out_rect ||
        !platforms[platform_id].active)
        return 0;
    *out_rect = platforms[platform_id].rect;
    return 1;
}

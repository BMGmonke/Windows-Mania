#include "DesktopAndroidPlatform.h"
#include <android/native_window.h>
#include <algorithm>
#include <cstddef>
#include <mutex>

static std::mutex nativeWindowMutex;
static ANativeWindow *nativeWindow;

static int32_t presentRgb565(const uint16_t *pixels, int32_t width, int32_t height,
                             int32_t pitchPixels, void *userData)
{
    ANativeWindow *window = static_cast<ANativeWindow *>(userData);
    if (!window || !pixels || width <= 0 || height <= 0 || pitchPixels < width)
        return 0;

    std::lock_guard<std::mutex> guard(nativeWindowMutex);
    if (window != nativeWindow)
        return 0;

    if (ANativeWindow_setBuffersGeometry(window, width, height, WINDOW_FORMAT_RGB_565) != 0)
        return 0;

    ANativeWindow_Buffer buffer = {};
    if (ANativeWindow_lock(window, &buffer, nullptr) != 0)
        return 0;

    if (buffer.format == WINDOW_FORMAT_RGB_565) {
        uint16_t *destination = static_cast<uint16_t *>(buffer.bits);
        for (int32_t y = 0; y < buffer.height; ++y) {
            const int32_t sourceY = std::min<int32_t>(height - 1, static_cast<int32_t>((int64_t)y * height / buffer.height));
            uint16_t *destinationRow = destination + (size_t)y * buffer.stride;
            const uint16_t *sourceRow = pixels + (size_t)sourceY * pitchPixels;
            for (int32_t x = 0; x < buffer.width; ++x) {
                const int32_t sourceX = std::min<int32_t>(width - 1, static_cast<int32_t>((int64_t)x * width / buffer.width));
                destinationRow[x] = sourceRow[sourceX];
            }
        }
    } else {
        ANativeWindow_unlockAndPost(window);
        return 0;
    }

    return ANativeWindow_unlockAndPost(window) == 0;
}

extern "C" void WMAndroid_SetNativeWindow(void *native_window)
{
    std::lock_guard<std::mutex> guard(nativeWindowMutex);
    ANativeWindow *replacement = static_cast<ANativeWindow *>(native_window);
    if (replacement)
        ANativeWindow_acquire(replacement);
    if (nativeWindow)
        ANativeWindow_release(nativeWindow);
    nativeWindow = replacement;
    WMAndroid_SetFramePresenter(replacement ? presentRgb565 : nullptr, replacement);
    if (replacement) {
        const int32_t width = ANativeWindow_getWidth(replacement);
        const int32_t height = ANativeWindow_getHeight(replacement);
        WMAndroid_SurfaceCreated(width, height);
    } else {
        WMAndroid_SurfaceDestroyed();
    }
}

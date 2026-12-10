# Android port status

This branch adds the first Android application shell for Windows Mania.

## Included in this milestone

- Android app module (Kotlin, min API 26).
- User-selected `Data.rsdk` import through the Storage Access Framework; the selected file is copied into app-private storage.
- Explicit Android "Display over other apps" permission flow.
- User-initiated overlay foreground service.
- Overlay session button labeled **GAME OVER** that removes the overlay and stops the service.
- On-screen directional pad and A/B touch buttons. They emit package-scoped `com.bmgmonke.windowsmania.GAMEPAD_INPUT` broadcasts with `key` and `pressed` extras.

## Not implemented yet

This is not a playable Sonic Mania Android port. The Windows Mania code currently targets x86_64 Windows and depends on Win32 APIs. No Android/ARM64 engine build or renderer/input/audio platform backend is connected. The overlay currently displays a clearly labeled engine-pending panel, not a fake Sonic character. The touch pad emits input broadcasts, but no game-engine receiver consumes them yet. The imported data file is staged for a future native engine adapter; it is not yet parsed or passed to the game engine.

## Build

Open the repository in Android Studio with Android SDK 35 and JDK 17 installed, then build the `app` module. A Gradle wrapper is not included yet.

## Session behavior

The Activity enables **START** only after a non-empty data file is imported and overlay permission is granted. Starting creates the overlay session and changes the same menu button to **GAME OVER**. Tapping **GAME OVER** in either the menu or overlay removes the overlay and stops its foreground service; the menu button returns to **START** when the app is foregrounded again.

A GitHub Actions workflow at `.github/workflows/android.yml` assembles a debug APK and uploads it as a workflow artifact when the Android project changes.

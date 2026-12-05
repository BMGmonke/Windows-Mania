# Sonic Windows Mania 1.1

## New features

- Debug item captions show the selected item and variant below its preview.
- Random spawns has its own main-menu entry, with separate item, monitor and ring settings, editable batch sizes, item filters, and repeat intervals starting at 0.1 seconds.
- Spawn windows include Create, Apply and Stop controls, plus a menu option to stop all random spawns.
- The main Opponents menu brings together spawning, controller control, cooperation, S monitors and respawn settings.
- Choose what happens to opponents when you die: keep them while you respawn normally (the default), despawn them, or wait for their battle to finish.

## Fixes and improvements

- Increased object capacity and fixed the allocator overwriting live objects while free slots remained. New placed objects stop at 7,680, leaving room for game effects. Very dense scenes may run slowly.
- Fixed invisible monitors in random monitor batches and incorrect variant counts on single-variant debug items.
- Spawn settings open without leaving the right-click menu behind. Switching spawn windows replaces the previous one, and moving the window keeps gameplay and audio running.
- Renamed the application to **Windows Mania.exe** and updated the CMD launcher.

## Download and update

Download **WindowsMania-1.1-win64.zip**, extract it into a fresh folder, and launch **Windows Mania.exe** or **Start Windows Mania.cmd**. To retain your preferences, copy only **DesktopSettings.ini** from your old installation.

**If this update seems unstable on your computer, try an [older release](https://github.com/DesktopDash/Windows-Mania/releases).** Keep your previous installation until you are happy with the update.

A legitimate local Sonic Mania installation on 64-bit Windows is required. Retail game data is not included.

[Watch the gameplay showcase](https://youtu.be/lHt4wFXbRSA)

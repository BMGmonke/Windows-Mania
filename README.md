<p align="center">
  <img src="assets/wordmark.png" width="500" alt="Sonic Windows Mania">
</p>

Bring Sonic Mania onto your Windows desktop. Run across windows, build courses,
add buddies and rivals, and take on boss encounters adapted for desktop play.

Created and maintained by **DesktopDash**.

**Unofficial fan project. A legitimate local copy of Sonic Mania is required.**
This project is not affiliated with or endorsed by SEGA. Retail game data is not
included in application downloads.

![Sonic standing on a desktop window](assets/hero.png)

## What you can do

- Play as Sonic, Tails, Knuckles, Mighty or Ray.
- Run and jump on desktop windows, or create movable dummy windows as platforms.
- Add CPU buddies and opponents, with local multiplayer for up to five human
  characters, subject to encounter-specific rules.
- Play 30 boss encounters, individually or in normal, hard and random boss rush.
- Place items, enemies, platforms, terrain, ramps and loops.
- Use animated stage backgrounds, scrolling options and music from your own game data.
- Customize abilities, behavior, controls and presentation from the right-click menu.

## Download and install

**Public release in preparation.** The current private candidate is
**1.0.0-rc.3**. The gameplay showcase will be linked here for the public release.

When a release is available:

1. Install Sonic Mania locally through Steam on a **64-bit Windows** computer.
2. Open this repository's **Releases** section and download its attached Windows
   application ZIP. GitHub's automatic “Source code” archives are for development.
3. Extract the entire ZIP into a new folder. Do not run the EXE from inside the ZIP.
4. Launch **DesktopMania.exe** or **Start Sonic Windows Mania.cmd**. Keep
   **Game.dll** and the other supplied files beside the EXE.
5. The launcher searches Steam libraries for your local **Data.rsdk**.
6. At the title screen, press **Enter**, **Space** or controller **Start**, or
   click Sonic or the emblem.
7. Right-click a character or the Mania stats to open the settings menu.

The internal executable and settings filenames retain their original names for
compatibility. You do not need Python or a compiler to run a prebuilt release.

See [installation and updates](docs/INSTALL.txt) for manual data-path setup,
preference migration and resetting settings. Do not upload or share Data.rsdk.

## Controls

| Input | Action |
| --- | --- |
| Arrow keys | Move, look up and crouch |
| Space | Jump |
| Down + Space | Spin dash |
| V | Transform when Super forms are enabled and the character is eligible |
| Right-click a character or stats | Open settings |
| Mouse drag | Pick up characters and supported placed objects |
| Middle-click an item, terrain piece or boss | Remove it |
| F8 | Toggle keyboard control |
| Ctrl + Alt + F12 | Exit |

Controller and co-op options are available in the right-click menu. Controlled
characters have separate Mania stats. The menu also provides pause, sound,
background, item-spawning and building options.

## Screenshots

The captures below show the application running on a real Windows desktop.
Visible folders, Steam and other application windows are part of that demonstration.

### Window platforming

![Sonic and Tails using desktop windows as platforms](assets/screenshots/window-platforming.png)

### Five-character play

![Sonic, Tails, Knuckles, Mighty and Ray with separate stats](assets/screenshots/five-character-play.png)

### Heavy King battle

![Five characters sharing the Heavy King arena](assets/screenshots/heavy-king-battle.png)

### Phantom Egg battle

![Super Sonic facing Phantom Egg on the desktop](assets/screenshots/phantom-egg-battle.png)

### Course building

![Placed terrain and loops alongside folders and Steam](assets/screenshots/course-building.png)

### Title screen

![The Mania title emblem displayed over the desktop wallpaper](assets/screenshots/title-screen.png)

## Compatibility and current status

The supplied build targets **64-bit Windows**. This build does not support macOS
or Linux. Automatic game-data detection is documented for local Steam installs.
Minimum hardware requirements and guaranteed frame rates have not been established.

The release candidate retains the v92 gameplay baseline and performance work,
with new branding, the creator-supplied application icon and a fix allowing
characters to run off window edges while still following windows when moved.

Targeted regression fixtures passed, including native movement on real dummy
and ordinary windows. The v92 baseline also passed all 30 boss startup checks.
These checks do not replace complete boss playthroughs, broader hardware testing
or multi-hour sessions. See [known issues and testing status](docs/KNOWN-ISSUES.md).

## Report a problem

Use the repository's bug-report form. Include the version, Windows version,
display setup, controllers, number of characters, affected encounter and steps
to reproduce. Say whether the app closed or gameplay froze while audio continued.

See [troubleshooting](docs/TROUBLESHOOTING.txt). Review logs and recordings for
personal information before sharing them. Do not include retail game data,
passwords or access tokens.

## Build from source

Desktop adapters and the native game/engine patches are in [Source](Source).
See the [build guide](docs/BUILD.md) for the pinned upstream revision, required
tools and build command. Retail assets are required separately to run the result.

## Credits and licenses

Project direction, release artwork and gameplay recordings: **DesktopDash**.
The desktop-play concept was inspired by **Sonic WindowsZone**.

The project uses the
[Sonic Mania decompilation](https://github.com/RSDKModding/Sonic-Mania-Decompilation)
and its RSDKv5 dependency. Original game and engine work, decompilation work and
third-party libraries retain their authors' credits and license terms.

See [credits](docs/CREDITS.txt) and [license information](LICENSES.md).
The bundled licenses are not replaced by a blanket project-wide license.

# Known issues and testing status

The current candidate is **1.0.0-rc.3**, prepared privately for feedback and testing.
It is not the final public 1.0 release.

## Testing still needed

- Complete playthroughs of every boss, including defeat and return transitions.
- Multiplayer survivor handoffs and repeated encounters after player deaths.
- Multi-hour background rotation, audio and gameplay sessions.
- Controllers connecting and disconnecting during ordinary play and menus.
- Mixed-resolution displays, Windows scaling and window interactions.
- Performance on additional hardware, including lower-power laptops.

There is no measured minimum system specification or promised frame rate yet.

## Recent fix

Characters can leave both edges of desktop windows without being held inside
the window bounds. Window carrying still follows the window's displacement.
The fix passed 20 edge cases across five characters and window/selection
surfaces, four native-player crossings using actual ordinary and dummy windows,
and the moving-window attachment and jump-release fixtures.

## Reporting

If something fails, report the version and reproducible steps rather than assuming
the same issue affects every encounter. Include display and controller details
and explain whether the whole application closed or gameplay stopped.

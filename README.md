# Gamemode Trainer

A C++ Geode mod with dedicated, built-in Geometry Dash gamemode practice
courses.

## Practice

1. Tap the green trainer button at the bottom-right of the main menu.
2. Select a gamemode and tap **Classic Mode**. The selected game type is
   highlighted; tap **OK - Start Course** to save it in the generated level
   and launch the course. Classic Mode is selected by default.
3. Each course has a Start Position above the opening runway, on top of its
   first floor block. Play using normal on-screen taps (or mouse clicks on
   desktop); hold where the selected gamemode requires it. Each course starts
   with a clear runway before its first obstacles.
4. The trainer HUD shows course progress, progress while the selected mode is
   active, health, and trainer points. You start with five trainer lives;
   each death costs one life. Completing the course earns a score based on
   lives remaining. If you lose all five lives, use the game's retry button to
   restart the course or return to the menu and choose a course again.

Scores award trainer-only points: 100 points gives 200, 70-80 gives 85, 50
gives 35, and 10-30 gives 20. Scores are based on remaining lives (5/4/3/2/1
lives = 100/80/50/30/10 points). These are displayed as practice points only;
the mod does not change Geometry Dash's orbs, stats, saves, or online records.

## Build in Visual Studio Code

1. Install Visual Studio Code, a C++23 compiler, CMake 3.21 or newer, and Ninja.
2. Install the **C/C++** and **CMake Tools** VS Code extensions.
3. Install the Geode CLI and SDK 6.1.0 using the
   [Geode getting started guide](https://docs.geode-sdk.org/getting-started/).
4. Set `GEODE_SDK` to the installed Geode SDK directory. It must contain
   `CMakeLists.txt`.
5. Open this folder in VS Code. Select the **Geode mod** configure preset, then
   build with the **geode** build preset (or run `cmake --preset geode` and
   `cmake --build --preset geode` in a terminal).

CMake packages the built mod as a `.geode` file under `build/`. The project
keeps C++ code in `src/`, mod metadata in `mod.json`, the menu button art in
`resources/`, and the Geode mod-list icon in the root `logo.png`. The editable
icon artwork is in `logo.svg`.

## Install and run the mod

A `.geode` file is a mod package, not a program you run by itself. Install
Geometry Dash and Geode for the same platform as the package, copy the `.geode`
file into Geode's `mods` folder, then launch Geometry Dash. On Windows, the
usual folder is `%LOCALAPPDATA%\GeometryDash\geode\mods`. Geode loads the mod
when the game starts; check the Geode log if it does not appear.

You can also download the combined `.geode` package from the **Build Output**
artifact attached to a successful run under the repository's **Actions** tab.

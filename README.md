# Gamemode Trainer

A C++ Geode mod project for Geometry Dash. The current starter mod confirms it
loaded in the Geode log; trainer features can be added in `src/`.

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
keeps C++ code in `src/`, mod metadata in `mod.json`, and bundled assets in
`resources/`.

## Install and run the mod

A `.geode` file is a mod package, not a program you run by itself. Install
Geometry Dash and Geode for the same platform as the package, copy the `.geode`
file into Geode's `mods` folder, then launch Geometry Dash. On Windows, the
usual folder is `%LOCALAPPDATA%\GeometryDash\geode\mods`. Geode loads the mod
when the game starts; check the Geode log for `Gamemode Trainer loaded`.

You can also download the combined `.geode` package from the **Build Output**
artifact attached to a successful run under the repository's **Actions** tab.

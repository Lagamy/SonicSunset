# SonicSunset

C++ reimplementation of the behavior of Sonic Adventure and Shadow the Hedgehog (2005). Docs: `docs/ARCHITECTURE.md`.

## The engine

The engine is **SunsetEngine**, a separate project with its own repo (https://github.com/Lagamy/SunsetEngine) that this game and DevilMayCry Rebirth share. Clone it next to this repo; the symlink expects the folder name `SunsetEngine`:

```
git clone git@github.com:Lagamy/SunsetEngine.git
```

Layout:

The disc formats are the engine's **parsers**, folders of this repo: `Parsers/GameCube`, `Parsers/SADX` and `Parsers/STH2005`.

```
Github/
  SunsetEngine/
  SonicSunset/        <- this repo; SunsetEngine -> ../SunsetEngine is a committed symlink
```

The game's `CMakeLists.txt` adds it with `add_subdirectory(SunsetEngine ${CMAKE_BINARY_DIR}/SunsetEngine)` and links the static library; `sunset_link_parsers(SonicSunset)` links the parsers in `Parsers/`. On Windows the symlink needs `git config core.symlinks true` and developer mode (or recreate it with `mklink /D SunsetEngine ..\SunsetEngine`). What the engine expects from a game is in the engine's README.

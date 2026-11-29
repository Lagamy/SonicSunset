# SunsetSADX

The [SunsetEngine](https://github.com/Lagamy/SunsetEngine) parser of the Sonic Adventure (DX) formats, built as the static library `SunsetSADX`.

| Folder | Holds |
|---|---|
| `src/Importers/Ninja` | models, motions, GVM textures, land tables, shapes, SET files (bytes in, `std::runtime_error` out) |
| `src/Graphics` | `SAMesh`, `TextureSet`, `SAInstance`, `SALevelInstance`, the graphics pools and getters (`SADXGraphics.h`) |
| `src/Keys` | the resource key types (`SAKeys.h`) |
| `Shaders/SA` | the shaders, copied to `Assets/Shaders/SA` |

## Using it from a game

This folder sits in the game's `Parsers/`, next to [SunsetGameCube](../GameCube), which it needs. The engine adds every folder in `Parsers/`; the game's CMake calls `sunset_link_parsers(Game)`.

The game includes `SADXGraphics.h` from its `GameGraphicsGlobals.h` and `GameGraphicsAPI.h`, and defines `Loading::releaseSAMesh`, `releaseSAMotion` and `releaseTextureSet` (`GameLoaders.h`).

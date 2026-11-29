# SunsetSTH2005

The [SunsetEngine](https://github.com/Lagamy/SunsetEngine) parser of the Shadow the Hedgehog (2005) formats, built as the static library `SunsetSTH2005`.

| Folder | Holds |
|---|---|
| `src/Importers/STH2005` | ONE archives, PRS, models, motions, collision, placement (bytes in, `std::runtime_error` out) |
| `src/Importers/Renderware` | DFF, TXD, world, collision world, UV animations |
| `src/Graphics` | `RenderWareMesh`, `ONEInstance`, `ONELevelInstance`, the shader's uniform locations (`STH2005Shader.h`), the graphics pools and getters (`STH2005Graphics.h`) |
| `src/Keys` | the resource key types (`STH2005Keys.h`) |
| `Shaders/STH2005` | the shaders, copied to `Assets/Shaders/STH2005` |

## Using it from a game

This folder sits in the game's `Parsers/`, next to [SunsetGameCube](../GameCube), which it needs. The engine adds every folder in `Parsers/`; the game's CMake calls `sunset_link_parsers(Game)`.

The game includes `STH2005Graphics.h` from its `GameGraphicsGlobals.h` and `GameGraphicsAPI.h`, and defines `Loading::releaseONE` (`GameLoaders.h`). Its `destroyGameGraphics` calls `Graphics::destroyONEBoneBuffer` (`ONEInstance.h`).

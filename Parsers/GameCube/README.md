# SunsetGameCube

The [SunsetEngine](https://github.com/Lagamy/SunsetEngine) parser of the GameCube formats, built as the static library `SunsetGameCube`.

| Folder | Holds |
|---|---|
| `src/Importers` | disc images (`GCDisc`), rel modules, `SaComp`, the GX texture decoders (bytes in, `std::runtime_error` out), the games' disc paths and opened discs (`GameDiscs.h`) |
| `src/Graphics` | `TextureBinding`, a mesh's submeshes resolved against a texture source (the SADX and Shadow parsers') |

## Using it from a game

This folder sits in the game's `Parsers/`. The engine adds every folder in `Parsers/`; the game's CMake calls `sunset_link_parsers(Game)`.

`SunsetSADX` and `SunsetSTH2005` need this parser.

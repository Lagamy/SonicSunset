# The parser of the GameCube formats for SunsetEngine (see its README.md): disc images, rel modules, compressed data, GX texture decoders and the texture binding. The SADX and Shadow parsers use it.
# It is not built alone: the engine adds it from the game's Parsers/ folder.
add_library(SunsetGameCube STATIC
	src/Importers/GCDisc.cpp
	src/Importers/Rel.cpp
	src/Importers/GXTexture.cpp
	src/Importers/SaComp.cpp
)

# The engine's include folders and definitions (EDITOR, ENGINE_DEBUG): the struct layouts must match.
target_link_libraries(SunsetGameCube PUBLIC SunsetEngine)

# The engine includes the game's headers, which include these, so the engine needs the folders to compile.
target_include_directories(SunsetEngine PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/src/Importers
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Resources
)

sunset_register_parser(SunsetGameCube)

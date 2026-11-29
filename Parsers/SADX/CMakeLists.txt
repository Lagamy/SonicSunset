# The parser of the Sonic Adventure (DX) format family for SunsetEngine (see its README.md): Ninja models and motions, GVM textures, rel land tables, SET files, the meshes and instances they feed, the graphics pools, the keys and the shaders.
# It is not built alone: the engine adds it and SunsetGameCube from the game's Parsers/ folder.
add_library(SunsetSADX STATIC
	src/Importers/Ninja/SAMdl.cpp
	src/Importers/Ninja/Gvm.cpp
	src/Importers/Ninja/SAMotion.cpp
	src/Importers/Ninja/SALandTable.cpp
	src/Importers/Ninja/SAShapes.cpp
	src/Importers/Ninja/SASet.cpp
	src/Graphics/Resources/SAMesh.cpp
	src/Graphics/Resources/TextureSet.cpp
	src/Graphics/InstanceData/SAInstance.cpp
	src/Graphics/InstanceData/SALevelInstance.cpp
	src/Graphics/Formats/SADXGraphics.cpp
)

# The engine's include folders and definitions (EDITOR, ENGINE_DEBUG): the struct layouts must match. SunsetGameCube reads the disc, the rel modules and the textures.
target_link_libraries(SunsetSADX PUBLIC SunsetEngine SunsetGameCube)

# The engine includes the game's headers, which include these, so the engine needs the folders to compile.
target_include_directories(SunsetEngine PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/src/Importers/Ninja
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Resources
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/InstanceData
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Formats
	${CMAKE_CURRENT_SOURCE_DIR}/src/Keys
)

sunset_register_parser(SunsetSADX Shaders/SA)

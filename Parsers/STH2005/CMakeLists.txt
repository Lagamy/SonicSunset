# The parser of the Shadow the Hedgehog (2005) format family for SunsetEngine (see its README.md): ONE archives, PRS, models, motions, collision, placement, RenderWare, the meshes and instances they feed, the graphics pools, the keys and the shaders.
# It is not built alone: the engine adds it and SunsetGameCube from the game's Parsers/ folder.
add_library(SunsetSTH2005 STATIC
	src/Importers/STH2005/Prs.cpp
	src/Importers/STH2005/ONE.cpp
	src/Importers/STH2005/Bon.cpp
	src/Importers/STH2005/CCL.cpp
	src/Importers/STH2005/Placement.cpp
	src/Importers/STH2005/RingLine.cpp
	src/Importers/STH2005/Model.cpp
	src/Importers/STH2005/Mtp.cpp
	src/Importers/Renderware/Dff.cpp
	src/Importers/Renderware/RwMaterial.cpp
	src/Importers/Renderware/World.cpp
	src/Importers/Renderware/CollisionWorld.cpp
	src/Importers/Renderware/Txd.cpp
	src/Importers/Renderware/Uva.cpp
	src/Graphics/Resources/RenderWareMesh.cpp
	src/Graphics/InstanceData/ONEInstance.cpp
	src/Graphics/InstanceData/ONELevelInstance.cpp
	src/Graphics/Formats/STH2005Graphics.cpp
)

# The engine's include folders and definitions (EDITOR, ENGINE_DEBUG): the struct layouts must match. SunsetGameCube reads the disc and the textures.
target_link_libraries(SunsetSTH2005 PUBLIC SunsetEngine SunsetGameCube)

# The engine includes the game's headers, which include these, so the engine needs the folders to compile.
target_include_directories(SunsetEngine PUBLIC
	${CMAKE_CURRENT_SOURCE_DIR}/src/Importers/STH2005
	${CMAKE_CURRENT_SOURCE_DIR}/src/Importers/Renderware
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Resources
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/InstanceData
	${CMAKE_CURRENT_SOURCE_DIR}/src/Graphics/Formats
	${CMAKE_CURRENT_SOURCE_DIR}/src/Keys
)

sunset_register_parser(SunsetSTH2005 Shaders/STH2005)

#pragma once
#include "BoundingSphere.h"
#include <cstdint>
#include <string>
#include <vector>
#include <glm/glm.hpp>
#include "BasicMesh.h"
#include "NinjaTransform.h"
#include "PoolId.h"

namespace Graphics
{
/*
textureIndex is the material's texture id from the file, an index into the file order of the TextureSet that
the instance's TextureBinding resolves it against. The mesh itself holds no Texture pool ids, so different bindings can texture the same mesh differently.
clampU / clampV come from the material: an axis that is not clamped repeats the texture, mirrored at every repeat with flipU / flipV (see readAttach).
additive is a material whose source and destination blend factors (attribute bits 29-31 and 26-28) are both 1 (disc file: the item box's object _Main.rel 0x2B38E4 (hypothesis: its glass), attributes 0x2671A400, texture fine_sky_ref, opaque CMPR; other materials such as 0x94218400 are 4 / 5, source alpha over inverse source alpha; the factor numbering is external, SA Tools' blend modes as remembered, not checked): it is drawn by adding its color to the framebuffer, without writing depth.
doubleSided is bit 23 (0x800000) of the material's attributes: the submesh is drawn without back-face culling (external: SA Tools' material flags / Ninja's NJD_FLAG_DOUBLE_SIDE as remembered; the same enum as the clamp and flip bits above; not yet checked on a model file).
*/
constexpr uint32_t SANoTexture = 0xFFFFFFFF;

struct SASubmesh
{
	BasicMesh mesh;
	uint32_t textureIndex = SANoTexture;
	bool clampU = false;
	bool clampV = false;
	bool flipU = false;
	bool flipV = false;
	bool doubleSided = false;
	bool additive = false;
};

/*
One node of the model's hierarchy. parent is an index into SAMesh::nodes, -1 for a root.
Nodes are stored parent before child, so poses can be computed in one pass.
localTransform is the rest transform from the file, composed from restPosition / restRotation / restScale and flags,
which an animation uses for the channels it doesn't set; animated poses live in the instance.
*/
struct SANode
{
	int32_t parent;
	glm::mat4 localTransform;
	glm::vec3 restPosition;
	glm::ivec3 restRotation;
	glm::vec3 restScale;
	uint32_t flags;
	std::vector<SASubmesh> submeshes;
};

/*
A relocated .rel module (see relocateRel), kept while meshes and motions imported from it are alive so that the next one
imported from the same module does not read and relocate it again. users counts those meshes and motions; at 0 the
bytes are freed.
Graphics::relModules, by module path.
*/
struct RelModule
{
	std::vector<uint8_t> bytes;
	uint32_t users = 0;
};

/*
users counts the instances using the mesh; at 0 it is removed (releaseSAMesh).
rel is the path of the .rel module the mesh was imported from (empty for a mesh from another source); the mesh holds one
user of that module's RelModule until it is removed.
*/
struct SAMesh
{
	std::vector<SANode> nodes;
	uint32_t users = 0;
	std::string rel;

	BoundingSphere bounds;

	void use();
	void destroy();

	/* Fills bounds from the vertices in the rest pose, once. */
	void computeBounds();
};
}

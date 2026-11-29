#pragma once
#include <cstdint>
#include <glad/glad.h>

namespace Graphics
{
/* Location of the skinned uniform of Shaders/STH2005/vertex.glsl (layout(location = 2)). */
constexpr GLint SkinnedLocation = 2;

/* Locations of the uvOffset uniform of Shaders/STH2005/vertex.glsl (layout(location = 3)) and the effectTint uniform of its fragment.glsl (layout(location = 4)); both default to no change. */
constexpr GLint UvOffsetLocation = 3;
constexpr GLint EffectTintLocation = 4;

/* Most skin matrices one draw can use: the size of the bone buffer (SSBO, binding 1, Shaders/STH2005/vertex.glsl). */
constexpr uint32_t MaxSkinBones = 256;
}

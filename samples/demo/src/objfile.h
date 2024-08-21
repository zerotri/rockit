#pragma once
#include <rockit/core/array.h>
#include <rockit/math/vec2.h>
#include <rockit/math/vec3.h>

using Vec2Array = Rockit::MutableArray<Rockit::Vec2>;
using Vec3Array = Rockit::MutableArray<Rockit::Vec3>;
int LoadObjFile(const char* filename, Vec3Array& vertices);
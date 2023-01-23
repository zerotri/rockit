#include <rockit/graphics/renderer.h>
#include <vector>
#include "math.h"

struct DrawingElement {
    Vec3 vertex;
    Vec2 uv;
};
using DrawArray = std::vector<DrawingElement>;
using UVArray = std::vector<Vec3>;

void DrawClear(DrawArray &array);
void DrawTriangle2d(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, float z);
void DrawQuad2d(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z);
void DrawTexturedQuad(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle);
void DrawRect2d(DrawArray &array, Vec2 a, Vec2 b, float z);
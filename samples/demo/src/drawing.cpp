#include "drawing.h"

void DrawClear(DrawArray &array)
{
    array.clear();
}
void DrawTriangle2d(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, float z)
{
    array.push_back({a.x, a.y, z});
    array.push_back({b.x, b.y, z});
    array.push_back({c.x, c.y, z});
}

void DrawQuad2d(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z)
{
    array.push_back({a.x, a.y, z});
    array.push_back({b.x, b.y, z});
    array.push_back({c.x, c.y, z});

    array.push_back({a.x, a.y, z});
    array.push_back({d.x, d.y, z});
    array.push_back({c.x, c.y, z});
}

void DrawTexturedQuad(DrawArray &array, Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle)
{
    array.push_back({a.x, a.y, z, 0.0f, 0.0f});
    array.push_back({b.x, b.y, z, 1.0f, 0.0f});
    array.push_back({c.x, c.y, z, 1.0f, 1.0f});

    array.push_back({a.x, a.y, z, 0.0f, 0.0f});
    array.push_back({d.x, d.y, z, 0.0f, 1.0f});
    array.push_back({c.x, c.y, z, 1.0f, 1.0f});
}

void DrawRect2d(DrawArray &array, Vec2 a, Vec2 b, float z)
{
    array.push_back({a.x, a.y, z});
    array.push_back({b.x, a.y, z});
    array.push_back({b.x, b.y, z});

    array.push_back({b.x, a.y, z});
    array.push_back({b.x, b.y, z});
    array.push_back({a.x, b.y, z});
}
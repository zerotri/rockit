#pragma once

#include <rockit/core/resource.h>
#include <rockit/graphics/bindable.h>
#include <rockit/graphics/rendertarget.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/shader.h>
#include <rockit/graphics/texture.h>
#include <rockit/graphics/vertexbuffer.h>
#include <rockit/math/vec2.h>
#include <rockit/math/vec3.h>
#include <rockit/math/mat4.h>
#include <vector>

namespace Rockit
{
    struct DrawingElement {
        Rockit::Vec3 vertex;
        Rockit::Vec2 uv;
    };
    using DrawArray = std::vector<DrawingElement>;
    using UVArray = std::vector<Rockit::Vec3>;

    class Renderer2D
    {
    private:
        SharedPointer<Renderer> renderer;

        Renderer::BufferHandle vertexBuffer;
        Renderer::CommandBuffer commandBuffer;
        DrawArray drawArray;
//        Vec3Array objVertices;

        Renderer::ShaderHandle defaultShader;
        Renderer::ShaderHandle defaultShaderNoTex;
    public:
        Renderer2D(SharedPointer<Renderer> renderer);

        void BeginFrame();
        void EndFrame(Renderer::TextureHandle textureHandle);
        void DrawClear();
        size_t DrawTriangle2d(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, float z);
        size_t DrawQuad2d(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, Rockit::Vec2 d, float z);
        size_t DrawTexturedQuad(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, Rockit::Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle);
        size_t DrawRect2d(Rockit::Vec2 a, Rockit::Vec2 b, float z);
    };
}
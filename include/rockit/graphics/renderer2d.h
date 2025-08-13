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
#include "resourcemanager.h"

namespace Rockit
{
    using Float = float;
    using Float2 = Float[2];
    using Float3 = Float[3];
    using Float4 = Float[4];

    using UByte = uint8_t;
    using UByte4 = UByte[4];

    struct DrawingElement {
        Rockit::Float3 vertex; //Vec3
        Rockit::Float2 uv; //Vec2
        Rockit::Float4 color;
    };

    using DrawArray = std::vector<DrawingElement>;
//    using UVArray = std::vector<Rockit::Vec3>;

    class Renderer2D
    {
    private:
        SharedPointer<Renderer> renderer;

        Renderer::BufferHandle vertexBuffer;
        Renderer::CommandBuffer inputCommands;
        Renderer::CommandBuffer mainCommandBuffer;
        DrawArray drawArray;
        Renderer::TextureHandle currentTexture = {0};
        Renderer::PipelineHandle pipeline;

        Renderer::ShaderHandle defaultShader;
        Renderer::ShaderHandle defaultShaderNoTex;

        uint32_t currentBufferHead = 0;
        uint32_t currentVertices = 0;
    public:
        Renderer::TextureHandle NoTexture = {0xffffffffffffffff};
        Renderer2D(SharedPointer<Renderer> renderer,
                   SharedPointer<ResourceManager> resourceManager);

        void _DrawFlush(Rockit::Renderer::TextureHandle textureHandle);
        void _ProcessCommands();
        void ResetFrame();
        void ClearFrame();
        void BeginFrame();
        void EndFrame(); // Renderer::TextureHandle textureHandle
        void EndFrameSkip(int line = 0);
        void DrawClear();
        size_t DrawTriangle2d(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, float z);
        size_t DrawQuad2d(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, Rockit::Vec2 d, float z);
        size_t DrawTexturedQuad2d(Rockit::Vec2 a, Rockit::Vec2 b, Rockit::Vec2 c, Rockit::Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle);
        size_t DrawRect2d(Rockit::Vec2 a, Rockit::Vec2 b, float z);
    };
}
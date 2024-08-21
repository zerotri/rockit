#include <rockit/graphics/renderer2d.h>
//#include "rockit/platform/platform.h"

// language=glsl
static auto vertShaderSource = u8R"---(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec2 aTexCoord;

out vec2 TexCoord;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoord = aTexCoord;
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
)---";

// language=glsl
static auto fragShaderSource = u8R"---(
#version 330 core
in vec2 TexCoord;
out vec4 FragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

uniform sampler2D ourTexture;

void main()
{
    FragColor = texture(ourTexture, TexCoord);
}
)---";

// language=glsl
static auto vertShaderSourceNoTex = u8R"---(
#version 330 core
layout (location = 0) in vec3 aPos;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);
}
)---";

// language=glsl
static auto fragShaderSourceNoTex = u8R"---(
#version 330 core
out vec4 FragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    FragColor = vec4(1.0f, 1.0f, 1.0f, 0.5f);
}
)---";

namespace Rockit {
    Renderer2D::Renderer2D(SharedPointer<Renderer> renderer)
    : renderer(renderer)
    {
        defaultShader = renderer->CreateShader({
                                                             .vertexShader = { .source = vertShaderSource },
                                                             .fragmentShader = { .source = fragShaderSource },
                                                             .uniforms = {
                                                                     {.name = "aPos", .size = sizeof(Vec3)},
                                                             }
                                                     });

        defaultShaderNoTex = renderer->CreateShader({
                                                                  .vertexShader = { .source = vertShaderSourceNoTex },
                                                                  .fragmentShader = { .source = fragShaderSourceNoTex },
                                                                  .uniforms = {
                                                                          {.name = "aPos", .size = sizeof(Vec3)},
                                                                  }
                                                          });

        vertexBuffer = renderer->CreateBuffer({
                                                             .type = Renderer::VertexType::Float32,
                                                             .size = static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
                                                             .data = static_cast<void *>(&drawArray[0]),
                                                     });
        commandBuffer = renderer->CreateCommandBuffer();
    }

    void Renderer2D::BeginFrame()
    {
        drawArray.clear();
        renderer->ResetCommandBuffer(commandBuffer);
        renderer->UpdateBuffer(
                commandBuffer,
                vertexBuffer,
                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
                static_cast<void *>(&drawArray[0]));
    }
    void Renderer2D::EndFrame(Renderer::TextureHandle textureHandle)
    {
        renderer->BeginFrame(commandBuffer);
        renderer->Bind(commandBuffer, {
                .vertexBuffers = { vertexBuffer },
                .textures = { textureHandle },
                .elementSize = 5 * sizeof(float),
                .elementType = Rockit::Renderer::Vec3_Uv2,
        });
        renderer->SetPipeline(commandBuffer, {
                .shader = defaultShaderNoTex,
                .blend = {
                        .enabled = true,
                        .operationRgb = Rockit::Renderer::Add,
                        .sourceRgb = Rockit::Renderer::SourceAlpha,
                        .destinationRgb = Rockit::Renderer::OneMinusSourceAlpha,
                        .operationAlpha = Rockit::Renderer::Add,
                        .sourceAlpha = Rockit::Renderer::One,
                        .destinationAlpha = Rockit::Renderer::OneMinusSourceAlpha
                },
        });
//        Platform::LogInfo("R2D", "Drawing Array of size %i", drawArray.size());
        renderer->Draw(commandBuffer, 0, drawArray.size(), 1);
        renderer->Submit(commandBuffer);
        renderer->ExecuteCommandBuffer(commandBuffer);
    }
    void Renderer2D::DrawClear()
    {
        drawArray.clear();
    }
    size_t Renderer2D::DrawTriangle2d(Vec2 a, Vec2 b, Vec2 c, float z)
    {
        drawArray.push_back({a.x, a.y, z});
        drawArray.push_back({b.x, b.y, z});
        drawArray.push_back({c.x, c.y, z});

        return  drawArray.size();
    }
    size_t Renderer2D::DrawQuad2d(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z)
    {
        drawArray.push_back({a.x, a.y, z});
        drawArray.push_back({b.x, b.y, z});
        drawArray.push_back({c.x, c.y, z});

        drawArray.push_back({a.x, a.y, z});
        drawArray.push_back({d.x, d.y, z});
        drawArray.push_back({c.x, c.y, z});

        return drawArray.size();
    }
    size_t Renderer2D::DrawTexturedQuad(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle)
    {
        drawArray.push_back({a.x, a.y, z, 0.0f, 0.0f});
        drawArray.push_back({b.x, b.y, z, 1.0f, 0.0f});
        drawArray.push_back({c.x, c.y, z, 1.0f, 1.0f});

        drawArray.push_back({a.x, a.y, z, 0.0f, 0.0f});
        drawArray.push_back({d.x, d.y, z, 0.0f, 1.0f});
        drawArray.push_back({c.x, c.y, z, 1.0f, 1.0f});

        return drawArray.size();
    }
    size_t Renderer2D::DrawRect2d(Vec2 a, Vec2 b, float z)
    {
        drawArray.push_back({a.x, a.y, z});
        drawArray.push_back({b.x, a.y, z});
        drawArray.push_back({b.x, b.y, z});

        drawArray.push_back({b.x, a.y, z});
        drawArray.push_back({b.x, b.y, z});
        drawArray.push_back({a.x, b.y, z});

        return drawArray.size();
    }
}
#pragma once
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer2d.h>
#include <vector>

class DebugDraw
{
public:
    using FColor = Rockit::Float[4];
    struct DrawingElement {
        Rockit::Float3 vertex; //Vec3
//        Rockit::Float2 uv; //Vec2
        Rockit::Float4 color;
    };
    using DrawArray = std::vector<DrawingElement>;
    using RendererPtr = Rockit::SharedPointer<Rockit::Renderer>;
    using ResourceManagerPtr = Rockit::SharedPointer<Rockit::ResourceManager>;
    using Shader = Rockit::Renderer::ShaderHandle;
private:
    RendererPtr renderer;
    ResourceManagerPtr resourceManager;

    Shader nullHandle = {0};
    Shader debugShader;

    Rockit::Renderer::BufferHandle vertexBuffer;
//    Rockit::Renderer::CommandBuffer inputCommands;
    Rockit::Renderer::CommandBuffer mainCommandBuffer;
    Rockit::Renderer::PipelineHandle pipeline;

    uint32_t currentBufferHead = 0;
    uint32_t currentVertices = 0;

    DrawArray drawArray;
public:
    DebugDraw(RendererPtr renderer, ResourceManagerPtr resourceManager)
    : renderer(renderer), resourceManager(resourceManager) {

        std::vector<Rockit::Renderer::ShaderUniformDescription> uniforms{
                {.name = "aPos", .size = sizeof(Rockit::Vec3)},
                {.name = "aVertexColor", .size = sizeof(Rockit::Float4)},
        };

//        debugShader = resourceManager->loadShaderFromMemory(debugVertShader, debugFragShader, uniforms).value_or(nullHandle);
        debugShader = resourceManager->loadShaderByName("defaultNoTexture", uniforms).value_or(nullHandle);

        vertexBuffer = renderer->CreateBuffer({
              .format = Rockit::Renderer::VertexType::Float32,
              .type = Rockit::Renderer::BufferType::Vertex,
              .size = static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
              .data = static_cast<void *>(&drawArray[0])
                                              });
//        pipeline = renderer->CreatePipeline()
//        inputCommands = renderer->CreateCommandBuffer();
        mainCommandBuffer = renderer->CreateCommandBuffer();
    }
    ~DebugDraw() {}
    void begin()
    {
        //        0.842051 [                Renderer|Info    ]: BeginFrame 1
        currentBufferHead = 0;
        currentVertices = 0;

        drawArray.clear();
        renderer->BeginFrame(mainCommandBuffer);
        renderer->ResetCommandBuffer(mainCommandBuffer);

        //        //        0.843696 [                Renderer|Info    ]: Bind 280
        renderer->Bind(mainCommandBuffer, pipeline);
//        renderer->Bind(mainCommandBuffer, {
//                .vertexBuffers = { vertexBuffer },
//                .textures = { 0 },
//                .attributes = {
//                        Rockit::Renderer::AttributeType::Vec3,
//                        Rockit::Renderer::AttributeType::Color
//                },
//                .attributeCount = 2,
//        });
    }

    void end()
    {
        renderer->UpdateBuffer(
                mainCommandBuffer,
                vertexBuffer,
                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
                static_cast<void *>(&drawArray[0]));
//        renderer->BeginFrame(mainCommandBuffer);

        renderer->EndFrame(mainCommandBuffer);
        renderer->ExecuteCommandBuffer(mainCommandBuffer);
//        //        0.842192 [                Renderer|Info    ]: UpdateBuffer 48
//        renderer->UpdateBuffer(
//                mainCommandBuffer,
//                vertexBuffer,
//                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
//                static_cast<void *>(&drawArray[0]));
//
//        //        0.843699 [                Renderer|Info    ]: SetPipeline 48: 9
//        renderer->SetPipeline(mainCommandBuffer, {
//                .shader = debugShader,
//                .blend = {
//                        .enabled = true,
//                        .operationRgb = Rockit::Renderer::BlendOperationType::Add,
//                        .sourceRgb = Rockit::Renderer::BlendFactorType::SourceAlpha,
//                        .destinationRgb = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha,
//                        .operationAlpha = Rockit::Renderer::BlendOperationType::Add,
//                        .sourceAlpha = Rockit::Renderer::BlendFactorType::One,
//                        .destinationAlpha = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha
//                },
//        });
//
//        //        0.843703 [                Renderer|Info    ]: Draw 16
//        //        0.843719 [                Renderer|Info    ]: Submit 1
//        //        0.843721 [                Renderer|Info    ]: EndFrame 1
//        renderer->Draw(Rockit::PrimitiveType::TriangleStrip, mainCommandBuffer, currentBufferHead, currentVertices, 1);
//        renderer->Submit(mainCommandBuffer);
//
//        currentBufferHead += currentVertices;
//
//        renderer->EndFrame(mainCommandBuffer);
//        renderer->ExecuteCommandBuffer(mainCommandBuffer);

    }
    void drawLine(int x1, int y1, int x2, int y2, FColor color)
    {

        // LINE
        drawArray.insert(drawArray.end(), {
                {(float)x1, (float)y1, -0.5f,   1.0f, 1.0f, 1.0f, 1.0f},     //  0.0f, 0.0f,
                {(float)x2, (float)y2, -0.5f,   1.0f, 1.0f, 1.0f, 1.0f},     //  0.0f, 0.0f,
                {(float)x1, (float)y2, -0.5f,   1.0f, 1.0f, 1.0f, 1.0f}});   //  0.0f, 0.0f,

        currentVertices += 3;
    }
};
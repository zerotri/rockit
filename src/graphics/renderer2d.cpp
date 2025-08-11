#include <rockit/graphics/renderer2d.h>
#include "rockit/platform/platform.h"
//#include "rockit/platform/platform.h"

enum class Renderer2DCommands : uint8_t {
    None = 0,
    DrawClear = 1,
    DrawTriangle2d = 2,
    DrawQuad2d = 3,
    DrawTexturedQuad2d = 4,
    DrawRect2d = 5,
};

struct Renderer2DCommand_None {
    Renderer2DCommands command = Renderer2DCommands::None;
};

struct Renderer2DCommand_DrawClear {
    Renderer2DCommands command = Renderer2DCommands::DrawClear;
};

struct Renderer2DCommand_DrawTriangle2d {
    Renderer2DCommands command = Renderer2DCommands::DrawTriangle2d;
    Rockit::Vec2 a{}, b{}, c{};
    float z = 0.0f;
};

struct Renderer2DCommand_DrawQuad2d {
    Renderer2DCommands command = Renderer2DCommands::DrawQuad2d;
    Rockit::Vec2 a{}, b{}, c{}, d{};
    float z = 0.0f;
};

struct Renderer2DCommand_DrawTexturedQuad2d {
    Renderer2DCommands command = Renderer2DCommands::DrawTexturedQuad2d;
    Rockit::Vec2 a{}, b{}, c{}, d{};
    float z = 0.0f;
    Rockit::Renderer::TextureHandle textureHandle;
};

struct Renderer2DCommand_DrawRect2d {
    Renderer2DCommands command = Renderer2DCommands::DrawRect2d;
    Rockit::Vec2 a{}, b{};
    float z = 0.0f;
};

#define r2d_swap_texture_if(__new_texture) \
    do { if(currentTexture.handle != (__new_texture).handle) { \
        _DrawFlush(currentTexture); \
        currentTexture = __new_texture; \
    } } while (0)

#define r2d_cmd_get_data(data, pointer, type) \
    Platform::LogDebug("Renderer2DCommands", #type); \
    Renderer2DCommand_##type &data = *(Renderer2DCommand_##type *) pointer; \
    pointer += sizeof(Renderer2DCommand_##type)

#define r2d_cmd_put_data(type, buffer, ...) \
    Renderer2DCommand_##type &dataRef = *(Renderer2DCommand_##type*) (buffer.bufferStart + buffer.offset); \
    dataRef = (Renderer2DCommand_##type){ __VA_ARGS__ }; \
    dataRef.command = Renderer2DCommands::type; \
    buffer.offset += sizeof(Renderer2DCommand_##type)

#define r2d_data_put_vertices(...) \
    drawArray.insert(drawArray.end(), { \
        __VA_ARGS__ \
    })

namespace Rockit {
    Renderer2D::Renderer2D(SharedPointer<Renderer> renderer,
                           SharedPointer<ResourceManager> resourceManager)
    : renderer(renderer)
    {
        std::vector<Renderer::ShaderUniformDescription> uniforms{
                {.name = "aPos", .size = sizeof(Vec3)},
                {.name = "aTexCoords", .size = sizeof(Float2)},
                {.name = "aVertexColor", .size = sizeof(Float4)},
        };

        std::vector<Renderer::ShaderUniformDescription> uniformsNoTex{
                {.name = "aPos", .size = sizeof(Vec3)},
                {.name = "aVertexColor", .size = sizeof(Float4)},
        };

        auto nullHandle = Renderer::ShaderHandle{0};
        defaultShader = resourceManager->loadShaderByName("default", uniforms).value_or(nullHandle);
        defaultShaderNoTex = resourceManager->loadShaderByName("defaultNoTexture", uniformsNoTex).value_or(nullHandle);

        vertexBuffer = renderer->CreateBuffer({
                            .format = Renderer::VertexType::Float32,
                            .type = Rockit::Renderer::BufferType::Vertex,
                            .size = static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
                            .data = static_cast<void *>(&drawArray[0])
                        });
        inputCommands = renderer->CreateCommandBuffer();
        mainCommandBuffer = renderer->CreateCommandBuffer();
    }
    void Renderer2D::ResetFrame()
    {
        currentVertices = 0;
        currentBufferHead = 0;
        currentTexture = {0xffffffffffffffff};
        drawArray.clear();
    }
    void Renderer2D::ClearFrame()
    {
        renderer->ClearFrame(mainCommandBuffer);
    }
    void Renderer2D::BeginFrame()
    {
//        currentVertices = 0;
//        currentBufferHead = 0;
//        currentTexture = {0xffffffffffffffff};
//        drawArray.clear();
        renderer->ResetCommandBuffer(inputCommands);
        renderer->ResetCommandBuffer(mainCommandBuffer);
        renderer->BeginFrame(mainCommandBuffer);
    }
    void Renderer2D::_ProcessCommands() {
        unsigned char *cmdAddress = inputCommands.bufferStart;
        while(cmdAddress < cmdAddress + inputCommands.offset) {
            auto command = (Renderer2DCommands)(uint8_t) *cmdAddress;
            switch (command) {
                case Renderer2DCommands::DrawClear: {
                    r2d_cmd_get_data(data, cmdAddress, DrawClear);
                } break;
                case Renderer2DCommands::DrawTriangle2d: {
                    r2d_cmd_get_data(data, cmdAddress, DrawTriangle2d);
                    r2d_swap_texture_if(NoTexture);
                    currentVertices += 3;
                } break;
                case Renderer2DCommands::DrawQuad2d: {
                    r2d_cmd_get_data(data, cmdAddress, DrawQuad2d);
                    r2d_swap_texture_if(NoTexture);
                    currentVertices += 6;
                } break;
                case Renderer2DCommands::DrawTexturedQuad2d: {
                    r2d_cmd_get_data(data, cmdAddress, DrawTexturedQuad2d);
                    r2d_swap_texture_if(data.textureHandle);
                    currentVertices += 6;
                } break;
                case Renderer2DCommands::DrawRect2d: {
                    r2d_cmd_get_data(data, cmdAddress, DrawRect2d);
                    r2d_swap_texture_if(NoTexture);
                    currentVertices += 6;
                } break;
                case Renderer2DCommands::None:
                    Platform::LogDebug("Renderer2DCommands", "None");
                default: {
                    Platform::LogDebug("Renderer2DCommands", "Exiting command buffer execution");
                    Platform::LogDebug("Renderer2DCommands", "-------");
                    return;
                }
            }
        }
    }
    void Renderer2D::EndFrame() // Renderer::TextureHandle textureHandle
    {
        r2d_cmd_put_data(None, inputCommands);
        renderer->UpdateBuffer(
                mainCommandBuffer,
                vertexBuffer,
                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size() - currentBufferHead), // drawArray.size() - currentBufferHead
                static_cast<void *>(&drawArray[currentBufferHead]));
        _ProcessCommands();
        _DrawFlush(currentTexture);
        renderer->EndFrame(mainCommandBuffer);
        renderer->ExecuteCommandBuffer(mainCommandBuffer);
    }
    void Renderer2D::EndFrameSkip(int line)
    {
        #define BREAKAT if(line == __LINE__) return;

        BREAKAT r2d_cmd_put_data(None, inputCommands);
        BREAKAT renderer->UpdateBuffer(
                mainCommandBuffer,
                vertexBuffer,
                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size() - currentBufferHead), // drawArray.size() - currentBufferHead
                static_cast<void *>(&drawArray[currentBufferHead]));
        BREAKAT _ProcessCommands();
        BREAKAT _DrawFlush(currentTexture);
        BREAKAT renderer->EndFrame(mainCommandBuffer);
        BREAKAT renderer->ExecuteCommandBuffer(mainCommandBuffer);
    }
    void Renderer2D::DrawClear()
    {
        r2d_cmd_put_data(DrawClear, inputCommands);
    }
    size_t Renderer2D::DrawTriangle2d(Vec2 a, Vec2 b, Vec2 c, float z)
    {
        r2d_data_put_vertices(
            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, b.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {c.x, c.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f});

        r2d_cmd_put_data(DrawTriangle2d, inputCommands,
            .a = a, .b = b, .c = c, .z = z);
        return 0;
    }
    size_t Renderer2D::DrawQuad2d(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z)
    {
        r2d_data_put_vertices(
            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, b.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {c.x, c.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},

            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {d.x, d.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {c.x, c.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f});

        r2d_cmd_put_data(DrawQuad2d, inputCommands,
            .a = a,
            .b = b,
            .c = c,
            .z = z);
        return 0;
    }
    size_t Renderer2D::DrawTexturedQuad2d(Vec2 a, Vec2 b, Vec2 c, Vec2 d, float z, Rockit::Renderer::TextureHandle textureHandle)
    {
        r2d_data_put_vertices(
            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, b.y, z,   1.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {c.x, c.y, z,   1.0f, 1.0f,     1.0f, 1.0f, 1.0f, 1.0f},

            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {d.x, d.y, z,   0.0f, 1.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {c.x, c.y, z,   1.0f, 1.0f,     1.0f, 1.0f, 1.0f, 1.0f});

        r2d_cmd_put_data(DrawTexturedQuad2d, inputCommands,
            .a = a,
            .b = b,
            .c = c,
            .d = d,
            .z = z,
            .textureHandle = textureHandle);
        return 0;
    }
    size_t Renderer2D::DrawRect2d(Vec2 a, Vec2 b, float z)
    {
        r2d_data_put_vertices(
            {a.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, b.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},

            {b.x, a.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {b.x, b.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f},
            {a.x, b.y, z,   0.0f, 0.0f,     1.0f, 1.0f, 1.0f, 1.0f});

        r2d_cmd_put_data(DrawRect2d, inputCommands,
            .a = a,
            .b = b,
            .z = z);
        return 0;
    }

    void Renderer2D::_DrawFlush(Rockit::Renderer::TextureHandle textureHandle) {
        Platform::LogDebug("Renderer2D", "_DrawFlush %i", textureHandle.handle);
        auto shader = defaultShader;
        if(textureHandle.handle == 0xffffffffffffffff) {
            shader = defaultShaderNoTex;
        }

        pipeline = renderer->CreatePipeline({
                 .shader = shader,
                 .blend = {
                         .enabled = true,
                         .operationRgb = Rockit::Renderer::BlendOperationType::Add,
                         .sourceRgb = Rockit::Renderer::BlendFactorType::SourceAlpha,
                         .destinationRgb = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha,
                         .operationAlpha = Rockit::Renderer::BlendOperationType::Add,
                         .sourceAlpha = Rockit::Renderer::BlendFactorType::One,
                         .destinationAlpha = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha
                 },
                 .bindings = {
                         .vertexBuffers = { vertexBuffer },
                         .textures = { textureHandle },
                         .attributes = {
                                 {.format = Renderer::AttributeFormat::Vec3},
                                 {.format = Renderer::AttributeFormat::Uv2},
                                 {.format = Renderer::AttributeFormat::Color}
                         },
                         .attributeCount = 3,
                 }
         });
        renderer->Bind(mainCommandBuffer, pipeline);

        renderer->Draw(Rockit::PrimitiveType::TriangleList, mainCommandBuffer, currentBufferHead, currentVertices, 1);
        renderer->Submit(mainCommandBuffer);

//        Platform::LogInfo("R2D", "Drawing Array of size %i", drawArray.size());

        currentBufferHead += currentVertices;
    }
}

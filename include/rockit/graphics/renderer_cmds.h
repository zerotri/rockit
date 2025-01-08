#pragma once

#include <rockit/core/resource.h>
#include <rockit/graphics/bindable.h>
#include <rockit/graphics/pipeline.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/shader.h>
#include <rockit/graphics/texture.h>
#include <rockit/graphics/vertexbuffer.h>

namespace Rockit
{
    enum class RendererCommands : uint8_t {
        None = 0,
        UpdateBuffer = 1,
        BeginFrame = 2,
        SetPipeline = 3,
        Bind = 4,
        Draw = 5,
        DrawIndexed = 6,
        Submit = 7,
        EndFrame = 8,
        Uniform = 9,
    };

    struct RendererCommand_UpdateBuffer {
        RendererCommands command;
        Renderer::BufferHandle buffer;
        uint32_t size;
        void* data;
    };
    struct RendererCommand_BeginFrame {
        RendererCommands command;
    };
    struct RendererCommand_SetPipeline {
        RendererCommands command;
        Renderer::Pipeline pipeline;
    };
    struct RendererCommand_Bind {
        RendererCommands command;
        Renderer::Bindings bindings;
    };
    struct RendererCommand_Draw {
        RendererCommands command;
        uint32_t start;
        uint32_t vertices;
        uint32_t instances;
    };
    struct RendererCommand_DrawIndexed {
        RendererCommands command;
        Renderer::BufferHandle indexBuffer;
        uint32_t start;
        uint32_t indices;
        uint32_t instances;
    };
    struct RendererCommand_Submit {
        RendererCommands command;
    };
    struct RendererCommand_EndFrame {
        RendererCommands command;
    };
    struct RendererCommand_Uniform {
        RendererCommands command;
        Renderer::Format type;
    };
}
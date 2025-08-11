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
        ClearFrame = 2,
        BeginFrame = 3,
        SetPipeline = 4,
        Bind = 5,
        Draw = 6,
        DrawIndexed = 7,
        Submit = 8,
        EndFrame = 9,
        Uniform = 10,
    };

    struct RendererCommand_UpdateBuffer {
        RendererCommands command;
        Renderer::BufferHandle buffer;
        uint32_t size;
        void* data;
    };
    struct RendererCommand_ClearFrame {
        RendererCommands command;
    };
    struct RendererCommand_BeginFrame {
        RendererCommands command;
    };
//    struct RendererCommand_BindPipeline {
//        RendererCommands command;
//        Renderer::PipelineHandle pipeline;
//    };
    struct RendererCommand_Bind {
        RendererCommands command;
        Renderer::PipelineHandle pipeline;
    };
    struct RendererCommand_Draw {
        RendererCommands command;
        PrimitiveType primitive;
        uint32_t start;
        uint32_t vertices;
        uint32_t instances;
    };
    struct RendererCommand_DrawIndexed {
        RendererCommands command;
        PrimitiveType primitive;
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
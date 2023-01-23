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
    enum class RendererCommands {
        None = 0,
        BeginFrame,
        SetPipeline,
        Bind,
        Draw,
        Submit,
        EndFrame,
    };

    struct RendererCommand_BeginFrame {};
    struct RendererCommand_SetPipeline {
        Pipeline pipeline;
    };
    struct RendererCommand_Bind {
        Renderer::Bindings bindings;
    };
    struct RendererCommand_Draw {
        uint32_t start;
        uint32_t vertices;
        uint32_t instances;

        // todo(Wynter): benchmark whether this padding variable makes a difference
        //   in theory there is the potential for performance improvements in SIMD operations
        //   due to 16-byte alignment. In practice, there may not be many SIMD oprations to
        //   perform on this data and the additional 25% of data may perform better
        // uint32_t __padding;
    };
    struct RendererCommand_Submit {};
    struct RendererCommand_EndFrame {};
}
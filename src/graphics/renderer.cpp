#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer_cmds.h>
#include <rockit/platform/platform.h>
#define ROCKIT_DISABLE_CMDBUF (1)

Rockit::Renderer::BufferHandle Rockit::Renderer::CreateBuffer(BufferDescription description) {

};
void Rockit::Renderer::UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data) {
    Platform::LogDebug("Renderer", "UpdateBuffer %d", sizeof(RendererCommand_UpdateBuffer));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_UpdateBuffer *dataPointer = (RendererCommand_UpdateBuffer*) (commandBuffer.bufferStart + commandBuffer.offset);
    dataPointer->command = RendererCommands::UpdateBuffer;
    dataPointer->buffer = buffer;
    dataPointer->size = size;
    dataPointer->data = data;
    commandBuffer.offset += sizeof(RendererCommand_UpdateBuffer);
#else
    gpuCommands.UpdateBuffer(buffer, size, data);
#endif
};
void Rockit::Renderer::DestroyBuffer(BufferHandle buffer) {

};
void Rockit::Renderer::ClearFrame(CommandBuffer &buffer) {
    Platform::LogDebug("Renderer", "ClearFrame %d", sizeof(RendererCommand_ClearFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_ClearFrame *dataPointer = (RendererCommand_ClearFrame*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::ClearFrame;
    buffer.offset += sizeof(RendererCommand_ClearFrame);
#else
    gpuCommands.ClearFrame();
#endif
};
void Rockit::Renderer::BeginFrame(CommandBuffer &buffer) {
    Platform::LogDebug("Renderer", "BeginFrame %d", sizeof(RendererCommand_BeginFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_BeginFrame *dataPointer = (RendererCommand_BeginFrame*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::BeginFrame;
    buffer.offset += sizeof(RendererCommand_BeginFrame);
#else
    gpuCommands.BeginFrame();
#endif
};
//void Rockit::Renderer::SetPipeline(CommandBuffer &commandBuffer, Pipeline pipeline) {
//    Platform::LogDebug("Renderer", "SetPipeline %d: %i", sizeof(RendererCommand_SetPipeline), pipeline.shader.programHandle);
//#if ROCKIT_DISABLE_CMDBUF == 0
//    RendererCommand_SetPipeline *dataPointer = (RendererCommand_SetPipeline*) (commandBuffer.bufferStart + commandBuffer.offset);
//    dataPointer->command = RendererCommands::SetPipeline;
//    dataPointer->pipeline = pipeline;
//    commandBuffer.offset += sizeof(RendererCommand_SetPipeline);
//    // Read Uniforms here
//#else
//    gpuCommands.SetPipeline(pipeline);
//#endif
//};
void Rockit::Renderer::Bind(CommandBuffer &commandBuffer, PipelineHandle pipelineHandle) {
    Platform::LogDebug("Renderer", "Bind %d", sizeof(RendererCommand_Bind));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_Bind *dataPointer = (RendererCommand_Bind*) (commandBuffer.bufferStart + commandBuffer.offset);
    dataPointer->pipeline = pipelineHandle;
    dataPointer->command = RendererCommands::Bind;
    commandBuffer.offset += sizeof(RendererCommand_Bind);
#else
    gpuCommands.Bind(pipelineHandle);
#endif
};
void Rockit::Renderer::Draw(PrimitiveType primitiveType, CommandBuffer &buffer, uint32_t start, uint32_t vertices, uint32_t instances) {
    Platform::LogDebug("Renderer", "Draw %d: [%i, %i, %i]", sizeof(RendererCommand_Draw),
                       start, vertices, instances);
    if(vertices == 0) return;

#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_Draw *dataPointer = (RendererCommand_Draw*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::Draw;
    dataPointer->primitive = primitiveType;
    dataPointer->start = start;
    dataPointer->vertices = vertices;
    dataPointer->instances = instances;
    buffer.offset += sizeof(RendererCommand_Draw);
#else
    gpuCommands.Draw(primitiveType, start, vertices, instances);
#endif
};
void Rockit::Renderer::DrawIndexed(PrimitiveType primitiveType, CommandBuffer &buffer, BufferHandle indexBuffer, uint32_t start, uint32_t indices, uint32_t instances) {
    Platform::LogDebug("Renderer", "DrawIndexed %d: [%i, %i, %i]", sizeof(RendererCommand_DrawIndexed),
                       start, indices, instances);
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_DrawIndexed *dataPointer = (RendererCommand_DrawIndexed*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::DrawIndexed;
    dataPointer->primitive = primitiveType;
    dataPointer->start = start;
    dataPointer->indices = indices;
    dataPointer->instances = instances;
    dataPointer->indexBuffer = indexBuffer;
    buffer.offset += sizeof(RendererCommand_DrawIndexed);
#else
    gpuCommands.DrawIndexed(primitiveType, indexBuffer, start, indices, instances);
#endif
};
void Rockit::Renderer::Submit(CommandBuffer &buffer) {
    Platform::LogDebug("Renderer", "Submit %d", sizeof(RendererCommand_Submit));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_Submit *dataPointer = (RendererCommand_Submit*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::Submit;
    buffer.offset += sizeof(RendererCommand_Submit);
#else
    gpuCommands.Submit();
#endif
};
void Rockit::Renderer::EndFrame(CommandBuffer &buffer) {
    Platform::LogDebug("Renderer", "EndFrame %d", sizeof(RendererCommand_EndFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
    RendererCommand_EndFrame *dataPointer = (RendererCommand_EndFrame*) (buffer.bufferStart + buffer.offset);
    dataPointer->command = RendererCommands::EndFrame;
    buffer.offset += sizeof(RendererCommand_EndFrame);
#else
    gpuCommands.EndFrame();
#endif
};

Rockit::Renderer::CommandBuffer Rockit::Renderer::CreateCommandBuffer() {
    const size_t bufferSize = 65535;
    CommandBuffer buffer = {
            .name = "command buffer",
            .bufferStart = nullptr,
            .offset = 0,
            .size = bufferSize
    };

    buffer.bufferStart = (uint8_t*)malloc(bufferSize);
    memset(buffer.bufferStart, 0, bufferSize);
    return buffer;
}
void Rockit::Renderer::ResetCommandBuffer(CommandBuffer &commandBuffer) {
    commandBuffer.offset = 0;
    RendererCommands *cmdAddress = (RendererCommands*) commandBuffer.bufferStart;
    *cmdAddress = RendererCommands::None;
}

void Rockit::Renderer::ExecuteCommandBuffer(CommandBuffer commandBuffer) {
    Platform::LogDebug("Renderer", "Executing buffer of size %d", commandBuffer.offset);
    unsigned char *cmdAddress = commandBuffer.bufferStart;
    while(cmdAddress < cmdAddress + commandBuffer.offset)
    {
        RendererCommands command = (RendererCommands)(uint8_t)*cmdAddress;
        switch(command) {
            case RendererCommands::UpdateBuffer: {
                Platform::LogDebug("CommandBuffer", "UpdateBuffer");
                RendererCommand_UpdateBuffer* data = (RendererCommand_UpdateBuffer*) cmdAddress;
                gpuCommands.UpdateBuffer(data->buffer, data->size, data->data);
                cmdAddress += sizeof(RendererCommand_UpdateBuffer);
            } break;
            case RendererCommands::ClearFrame: {
                Platform::LogDebug("CommandBuffer", "ClearFrame");
                gpuCommands.ClearFrame();
                cmdAddress += sizeof(RendererCommand_ClearFrame);
            } break;
            case RendererCommands::BeginFrame: {
                Platform::LogDebug("CommandBuffer", "BeginFrame");
                gpuCommands.BeginFrame();
                cmdAddress += sizeof(RendererCommand_BeginFrame);
            } break;
//            case RendererCommands::SetPipeline: {
//                Platform::LogDebug("CommandBuffer", "SetPipeline");
//                RendererCommand_SetPipeline* pipelineCommand = (RendererCommand_SetPipeline*) cmdAddress;
//                gpuCommands.SetPipeline(pipelineCommand->pipeline);
//                cmdAddress += sizeof(RendererCommand_SetPipeline);
//            } break;
            case RendererCommands::Bind: {
                Platform::LogDebug("CommandBuffer", "Bind");
                RendererCommand_Bind* bindCommand = (RendererCommand_Bind*) cmdAddress;
                gpuCommands.Bind(bindCommand->pipeline);
                cmdAddress += sizeof(RendererCommand_Bind);
            } break;
            case RendererCommands::Draw: {
                Platform::LogDebug("CommandBuffer", "Draw");
                RendererCommand_Draw* drawCommand = (RendererCommand_Draw*) cmdAddress;
                gpuCommands.Draw(drawCommand->primitive, drawCommand->start, drawCommand->vertices, drawCommand->instances);
                cmdAddress += sizeof(RendererCommand_Draw);
            } break;
            case RendererCommands::DrawIndexed: {
                Platform::LogDebug("CommandBuffer", "DrawIndexed");
                RendererCommand_DrawIndexed* command = (RendererCommand_DrawIndexed*) cmdAddress;
                gpuCommands.DrawIndexed(command->primitive, command->indexBuffer, command->start, command->indices, command->instances);
                cmdAddress += sizeof(RendererCommand_DrawIndexed);
            } break;
            case RendererCommands::Submit: {
                Platform::LogDebug("CommandBuffer", "Submit");
                gpuCommands.Submit();
                cmdAddress += sizeof(RendererCommand_Submit);
            } break;
            case RendererCommands::EndFrame: {
                Platform::LogDebug("CommandBuffer", "EndFrame");
                gpuCommands.EndFrame();
                cmdAddress += sizeof(RendererCommand_EndFrame);
            } break;
            case RendererCommands::None:
                Platform::LogDebug("CommandBuffer", "None");
            default: {
                Platform::LogDebug("CommandBuffer", "Exiting command buffer execution");
                Platform::LogDebug("CommandBuffer", "-------");
                return;
            }
        }
    }
}
#include <rockit/platform/platform.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer_cmds.h>
#include <cmath>
#include <vector>
#include <map>

#include <raylib.h>

#define ROCKIT_DISABLE_CMDBUF (1)

namespace Rockit
{
    class RaylibTexture : public Texture
    {
    protected:
        Image image;
    public:
        RaylibTexture(uint32_t width, uint32_t height, Texture::Format format)
                : Texture(width, height, format)
        {
            image.width = width;
            image.height = height;
            auto newFormat = format;

            // for now, we treat the default as using back buffer formats
            if(newFormat == Texture::Format::Backbuffer || newFormat == Texture::Format::Default)
            {
                auto applicationInstance = Application::GetApplicationInstance();
                auto backBuffer = applicationInstance->GetBackBuffer();
                auto backBufferTex = backBuffer->GetTexture();
                auto backBufferFormat = backBufferTex->GetFormat();
                newFormat = backBufferFormat;
            }

//            Image img = {
//                    .data = smp->data,
//                    .width = 28,
//                    .height = 28,
//                    .format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE,
//                    .mipmaps = 1
//            };
        }
        ~RaylibTexture() override
        {
//            if (textureHandle != 0)
//            {
//                glDeleteTextures(1, &textureHandle);
//            }
        }
    };

    class RaylibRenderer : public Renderer
    {
    protected:
        std::map<uint64_t, ShaderDescription> shaders;
    public:
        RaylibRenderer()
        {
            backendApi = Renderer::Backend::Raylib;

#ifndef ROCKIT_USE_MGL
            auto init_res = glewInit();
            if(init_res != GLEW_OK)
            {
                Platform::LogError("Renderer", "Error initializing glew %s", glewGetErrorString(init_res));
            }
            else
            {
                Platform::LogInfo("Renderer", "Successfully initialized glew");
            }
#endif
        };
        ~RaylibRenderer() override = default;

        CommandBuffer CreateCommandBuffer() override
        {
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
        };

        void ResetCommandBuffer(CommandBuffer &commandBuffer) override
        {
            commandBuffer.offset = 0;
            RendererCommands *cmdAddress = (RendererCommands*) commandBuffer.bufferStart;
            *cmdAddress = RendererCommands::None;
        };

        void ReadUniform() {

        }

        void ExecuteCommandBuffer(CommandBuffer commandBuffer) override
        {
            Platform::LogDebug("Renderer", "Executing buffer of size %d", commandBuffer.offset);
            unsigned char *cmdAddress = commandBuffer.bufferStart;
            while(cmdAddress < cmdAddress + commandBuffer.offset)
            {
                RendererCommands command = (RendererCommands)(uint8_t)*cmdAddress;
                switch(command) {
                    case RendererCommands::UpdateBuffer: {
                        Platform::LogDebug("CommandBuffer", "UpdateBuffer");
                        RendererCommand_UpdateBuffer* data = (RendererCommand_UpdateBuffer*) cmdAddress;
                        Command_UpdateBuffer(data->buffer, data->size, data->data);
                        cmdAddress += sizeof(RendererCommand_UpdateBuffer);
                    } break;
                    case RendererCommands::BeginFrame: {
                        Platform::LogDebug("CommandBuffer", "BeginFrame");
                        Command_BeginFrame();
                        cmdAddress += sizeof(RendererCommand_BeginFrame);
                    } break;
                    case RendererCommands::SetPipeline: {
                        Platform::LogDebug("CommandBuffer", "SetPipeline");
                        RendererCommand_SetPipeline* pipelineCommand = (RendererCommand_SetPipeline*) cmdAddress;
                        Command_SetPipeline(pipelineCommand->pipeline);
                        cmdAddress += sizeof(RendererCommand_SetPipeline);
                    } break;
                    case RendererCommands::Bind: {
                        Platform::LogDebug("CommandBuffer", "Bind");
                        RendererCommand_Bind* bindCommand = (RendererCommand_Bind*) cmdAddress;
                        Command_Bind(bindCommand->bindings);
                        cmdAddress += sizeof(RendererCommand_Bind);
                    } break;
                    case RendererCommands::Draw: {
                        Platform::LogDebug("CommandBuffer", "Draw");
                        RendererCommand_Draw* drawCommand = (RendererCommand_Draw*) cmdAddress;
                        Command_Draw(drawCommand->start, drawCommand->vertices, drawCommand->instances);
                        cmdAddress += sizeof(RendererCommand_Draw);
                    } break;
                    case RendererCommands::Submit: {
                        Platform::LogDebug("CommandBuffer", "Submit");
                        Command_Submit();
                        cmdAddress += sizeof(RendererCommand_Submit);
                    } break;
                    case RendererCommands::EndFrame: {
                        Platform::LogDebug("CommandBuffer", "EndFrame");
                        Command_EndFrame();
                        cmdAddress += sizeof(RendererCommand_EndFrame);
                    } break;
                    case RendererCommands::None:
                        Platform::LogDebug("CommandBuffer", "None");
                    default: {
                        Platform::LogDebug("CommandBuffer", "Exiting command buffer execution");
                        Platform::LogDebug("CommandBuffer", "-------");
                        return;
                    } break;
                }
//                logGlErrors();
            }
        }

        void UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data) override
        {
//            Platform::LogInfo("Renderer", "UpdateBuffer %d", sizeof(RendererCommand_UpdateBuffer));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_UpdateBuffer *dataPointer = (RendererCommand_UpdateBuffer*) (commandBuffer.bufferStart + commandBuffer.offset);
            dataPointer->command = RendererCommands::UpdateBuffer;
            dataPointer->buffer = buffer;
            dataPointer->size = size;
            dataPointer->data = data;
            commandBuffer.offset += sizeof(RendererCommand_UpdateBuffer);
#else
            GlCommand_UpdateBuffer(buffer, size, data);
#endif
        }
        void BeginFrame(CommandBuffer &buffer) override
        {
//            Platform::LogInfo("Renderer", "BeginFrame %d", sizeof(RendererCommand_BeginFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_BeginFrame *dataPointer = (RendererCommand_BeginFrame*) (buffer.bufferStart + buffer.offset);
            dataPointer->command = RendererCommands::BeginFrame;
            buffer.offset += sizeof(RendererCommand_BeginFrame);
#else
            GLCommand_BeginFrame();
#endif
        };

        void SetPipeline(CommandBuffer &commandBuffer, Renderer::Pipeline pipeline) override
        {
//            Platform::LogInfo("Renderer", "SetPipeline %d", sizeof(RendererCommand_SetPipeline));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_SetPipeline *dataPointer = (RendererCommand_SetPipeline*) (commandBuffer.bufferStart + commandBuffer.offset);
            dataPointer->command = RendererCommands::SetPipeline;
            dataPointer->pipeline = pipeline;
            commandBuffer.offset += sizeof(RendererCommand_SetPipeline);
            // Read Uniforms here
#else
            GLCommand_SetPipeline(pipeline);
#endif
        };
        void Bind(CommandBuffer &commandBuffer, Bindings bindings) override
        {
//            Platform::LogInfo("Renderer", "Bind %d", sizeof(RendererCommand_Bind));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_Bind *dataPointer = (RendererCommand_Bind*) (commandBuffer.bufferStart + commandBuffer.offset);
            dataPointer->bindings = bindings;
            dataPointer->command = RendererCommands::Bind;
            commandBuffer.offset += sizeof(RendererCommand_Bind);
#else
            GLCommand_Bind(bindings);
#endif
        };
        void Draw(CommandBuffer &buffer, int32_t start, int32_t vertices, int32_t instances) override
        {
//            Platform::LogInfo("Renderer", "Draw %d", sizeof(RendererCommand_Draw));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_Draw *dataPointer = (RendererCommand_Draw*) (buffer.bufferStart + buffer.offset);
            dataPointer->command = RendererCommands::Draw;
            dataPointer->start = start;
            dataPointer->vertices = vertices;
            dataPointer->instances = instances;
            buffer.offset += sizeof(RendererCommand_Draw);
#else
            GLCommand_Draw(start, vertices, instances);
#endif
        };
        void Submit(CommandBuffer &buffer) override
        {
//            Platform::LogInfo("Renderer", "Submit %d", sizeof(RendererCommand_Submit));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_Submit *dataPointer = (RendererCommand_Submit*) (buffer.bufferStart + buffer.offset);
            dataPointer->command = RendererCommands::Submit;
            buffer.offset += sizeof(RendererCommand_Submit);
#else
            GLCommand_Submit();
#endif
        };
        void EndFrame(CommandBuffer &buffer) override
        {
//            Platform::LogInfo("Renderer", "EndFrame %d", sizeof(RendererCommand_EndFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_EndFrame *dataPointer = (RendererCommand_EndFrame*) (buffer.bufferStart + buffer.offset);
            dataPointer->command = RendererCommands::EndFrame;
            buffer.offset += sizeof(RendererCommand_EndFrame);
#else
            GLCommand_EndFrame();
#endif
        };

        TextureHandle CreateTexture(TextureDescription description) override
        {
            return { .handle = 0 };
        }
        ShaderHandle CreateShader(ShaderDescription description) override
        {
            auto shader = ShaderHandle{ .handle = static_cast<uint64_t>(0) };
            shaders[shader.handle] = description;

            return shader;
        };
        void DestroyShader(ShaderHandle shader) override
        {
            auto element = shaders.find(shader.handle);
            shaders.erase(element);
        };

        BufferHandle CreateBuffer(BufferDescription description) override
        {
            return { .handle = 0, .array_handle = 0 };
        };

        static void Command_UpdateBuffer(BufferHandle buffer, uint32_t size, void* data)
        {
        };
        void BindBuffer(BufferHandle buffer, uint32_t index, size_t elementSize)
        {
        };

        void DestroyBuffer(BufferHandle buffer) override
        {
        };

        static void Command_BeginFrame()
        {
            BeginDrawing();
            ClearBackground(DARKGRAY);
        };

        static void Command_SetPipeline(Pipeline pipeline)
        {
        };

        static void Command_Bind(Bindings bindings)
        {
        };

        static void Command_Draw(int32_t start, int32_t vertices, int32_t instances)
        {
        };

        static void Command_Submit()
        {
        };

        static void Command_EndFrame()
        {
            EndDrawing();
        };
    };
}
#include <rockit/platform/platform.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer_cmds.h>
#include <cmath>
#include <vector>
#include <map>

#define ROCKIT_DISABLE_CMDBUF (0)
// #include <SDL2/SDL_opengl.h>
#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include <GL/glew.h>
//    #include "OpenGL/gl3.h"
//    #include "OpenGL/gl.h"
#else
    #include <GL/glew.h>
    #include <GL/gl.h>
#endif

void logGlErrors()
{
    GLenum err;
    while((err = glGetError()) != GL_NO_ERROR)
    {
        const char* errorString = nullptr;
        switch(err)
        {
            case GL_INVALID_ENUM: errorString = "Invalid Enum"; break;
            case GL_INVALID_VALUE: errorString = "Invalid Value"; break;
            case GL_INVALID_OPERATION: errorString = "Invalid Operation"; break;
            case GL_STACK_OVERFLOW: errorString = "Stack Overflow"; break;
            case GL_STACK_UNDERFLOW: errorString = "Stack Underflow"; break;
            case GL_OUT_OF_MEMORY: errorString = "Out of Memory"; break;
        }

        Rockit::Platform::LogError("Main", "OpenGL Error: %s", errorString);
        throw std::runtime_error("");
    }
}

namespace Rockit
{
    class OpenGLTexture : public Texture
    {
    protected:
        GLuint textureHandle = 0;
    public:
        OpenGLTexture(uint32_t width, uint32_t height, Texture::Format format)
                : Texture(width, height, format)
        {
            GLint internalFormat = 0;
            GLint dataFormat = 0;
            GLint dataType = 0;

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

            switch(newFormat)
            {
                case Texture::Format::R8U:
                    dataFormat = GL_R;
                    dataType = GL_UNSIGNED_BYTE;
                    break;
                case Texture::Format::R32F:
                    dataFormat = GL_R;
                    dataType = GL_FLOAT;
                    break;
                case Texture::Format::RGB8U:
                    dataFormat = GL_RGB;
                    dataType = GL_UNSIGNED_BYTE;
                    break;
                case Texture::Format::RGB8S:
                    dataFormat = GL_RGB;
                    dataType = 	GL_BYTE;
                    break;
                case Texture::Format::RGBA8U:
                    dataFormat = GL_RGBA;
                    dataType = GL_UNSIGNED_BYTE;
                    break;
                case Texture::Format::RGBA8S:
                    dataFormat = GL_RGBA;
                    dataType = 	GL_BYTE;
                    break;
                case Texture::Format::RGBA32F:
                    dataFormat = GL_RGBA;
                    dataType = GL_FLOAT;
                    break;
                case Texture::Format::SRGB8:
                    dataFormat = GL_SRGB;
                    dataType = GL_UNSIGNED_BYTE;
                    break;
                case Texture::Format::SRGBA8:
                    dataFormat = GL_SRGB_ALPHA;
                    dataType = GL_UNSIGNED_BYTE;
                    break;
                default:
                    // invalid format
                    break;
            }

            if(newFormat != Texture::Format::None)
            {
                internalFormat = dataFormat;
                glGenTextures(1, &textureHandle);
                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, textureHandle);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, (GLint)width, (GLint)height, 0, dataFormat, dataType, nullptr);
            }
        }
        ~OpenGLTexture() override
        {
            if (textureHandle != 0)
            {
                glDeleteTextures(1, &textureHandle);
            }
        }
    };

    class OpenGLRenderer : public Renderer
    {
    protected:
        std::map<uint64_t, ShaderDescription> shaders;
    public:
        OpenGLRenderer()
        {
            backendApi = Renderer::Backend::OpenGL;

            auto init_res = glewInit();
            if(init_res != GLEW_OK)
            {
                Platform::LogError("Renderer", "Error initializing glew %s", glewGetErrorString(init_res));
            }
            else
            {
                Platform::LogInfo("Renderer", "Successfully initialized glew");
            }
        };
        ~OpenGLRenderer() override = default;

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
                        GlCommand_UpdateBuffer(data->buffer, data->size, data->data);
                        cmdAddress += sizeof(RendererCommand_UpdateBuffer);
                    } break;
                    case RendererCommands::BeginFrame: {
                        Platform::LogDebug("CommandBuffer", "BeginFrame");
                        GLCommand_BeginFrame();
                        cmdAddress += sizeof(RendererCommand_BeginFrame);
                    } break;
                    case RendererCommands::SetPipeline: {
                        Platform::LogDebug("CommandBuffer", "SetPipeline");
                        RendererCommand_SetPipeline* pipelineCommand = (RendererCommand_SetPipeline*) cmdAddress;
                        GLCommand_SetPipeline(pipelineCommand->pipeline);
                        cmdAddress += sizeof(RendererCommand_SetPipeline);
                    } break;
                    case RendererCommands::Bind: {
//                        Platform::LogInfo("CommandBuffer", "Bind");
                        RendererCommand_Bind* bindCommand = (RendererCommand_Bind*) cmdAddress;
                        GLCommand_Bind(bindCommand->bindings);
                        cmdAddress += sizeof(RendererCommand_Bind);
                    } break;
                    case RendererCommands::Draw: {
                        Platform::LogDebug("CommandBuffer", "Draw");
                        RendererCommand_Draw* drawCommand = (RendererCommand_Draw*) cmdAddress;
                        GLCommand_Draw(drawCommand->start, drawCommand->vertices, drawCommand->instances);
                        cmdAddress += sizeof(RendererCommand_Draw);
                    } break;
                    case RendererCommands::Submit: {
                        Platform::LogDebug("CommandBuffer", "Submit");
                        GLCommand_Submit();
                        cmdAddress += sizeof(RendererCommand_Submit);
                    } break;
                    case RendererCommands::EndFrame: {
                        Platform::LogDebug("CommandBuffer", "EndFrame");
                        GLCommand_EndFrame();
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
                logGlErrors();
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
            GLint internalFormat = 0;
            GLint dataFormat = 0;
            GLint dataType = 0;
            GLuint textureId = 0;

            auto newFormat = description.format;

            // for now, we treat the default as using back buffer formats
//            if(newFormat == Texture::Format::Backbuffer || newFormat == Texture::Format::Default)
//            {
//                auto applicationInstance = Application::GetApplicationInstance();
//                auto backBuffer = applicationInstance->GetBackBuffer();
//                auto backBufferTex = backBuffer->GetTexture();
//                auto backBufferFormat = backBufferTex->GetFormat();
//                newFormat = backBufferFormat;
//            }

//            switch(newFormat)
//            {
//                case Texture::Format::R8U:
//                    dataFormat = GL_R;
//                    dataType = GL_UNSIGNED_BYTE;
//                    break;
//                case Texture::Format::R32F:
//                    dataFormat = GL_R;
//                    dataType = GL_FLOAT;
//                    break;
//                case Texture::Format::RGB8U:
//                    dataFormat = GL_RGB;
//                    dataType = GL_UNSIGNED_BYTE;
//                    break;
//                case Texture::Format::RGB8S:
//                    dataFormat = GL_RGB;
//                    dataType = 	GL_BYTE;
//                    break;
//                case Texture::Format::RGBA8U:
//                    dataFormat = GL_RGBA;
//                    dataType = GL_UNSIGNED_BYTE;
//                    break;
//                case Texture::Format::RGBA8S:
//                    dataFormat = GL_RGBA;
//                    dataType = 	GL_BYTE;
//                    break;
//                case Texture::Format::RGBA32F:
//                    dataFormat = GL_RGBA;
//                    dataType = GL_FLOAT;
//                    break;
//                case Texture::Format::SRGB8:
//                    dataFormat = GL_SRGB;
//                    dataType = GL_UNSIGNED_BYTE;
//                    break;
//                case Texture::Format::SRGBA8:
//                    dataFormat = GL_SRGB_ALPHA;
//                    dataType = GL_UNSIGNED_BYTE;
//                    break;
//                default:
//                    // invalid format
//                    break;
//            }

            if(newFormat != Texture::Format::None)
            {
                Platform::LogInfo("RendererOpenGL", "Creating new texture of size %d, %d",
                                  description.width, description.height);
                internalFormat = GL_RGBA; //dataFormat;
                glGenTextures(1, &textureId);

                Platform::LogInfo("RendererOpenGL", "TextureId %d", textureId);
//                glActiveTexture(GL_TEXTURE0);
                glBindTexture(GL_TEXTURE_2D, textureId);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
                glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
                glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, (GLint)description.width, (GLint)description.height, 0, GL_RGBA, GL_UNSIGNED_BYTE, description.pixels);
                glBindTexture(GL_TEXTURE_2D, 0);
                logGlErrors();
            }
            else
            {
                Platform::LogError("RendererOpenGL", "Not creating new texture");
            }

            return { .handle = textureId };
        }
        ShaderHandle CreateShader(ShaderDescription description) override
        {
            int success;
            char infoLog[512];

            // Vertex Shader
            auto vertexShaderId = glCreateShader( GL_VERTEX_SHADER );
            glShaderSource(vertexShaderId, 1, &description.vertexShader.source, nullptr );
            glCompileShader( vertexShaderId );

            logGlErrors();

            glGetShaderiv(vertexShaderId, GL_COMPILE_STATUS, &success);
            if(!success) {
                glGetShaderInfoLog(vertexShaderId, 512, nullptr, infoLog);
                Platform::LogError("Main", "Error building shader: %s", infoLog);
            }

            // Fragment Shader
            auto fragmentShaderId = glCreateShader( GL_FRAGMENT_SHADER );
            glShaderSource(fragmentShaderId, 1, &description.fragmentShader.source, nullptr );
            glCompileShader( fragmentShaderId );

            logGlErrors();

            glGetShaderiv(fragmentShaderId, GL_COMPILE_STATUS, &success);
            if(!success) {
                glGetShaderInfoLog(fragmentShaderId, 512, nullptr, infoLog);
                Platform::LogError("Main", "Error building shader: %s", infoLog);
            }

            // Program
            auto programId = glCreateProgram();
            glAttachShader(programId, vertexShaderId);
            glAttachShader(programId, fragmentShaderId);
            glBindAttribLocation(programId, 0, "aPos");
            glLinkProgram(programId);

            logGlErrors();

            glGetProgramiv(programId, GL_LINK_STATUS, &success);
            if(!success) {
                glGetProgramInfoLog(programId, 512, nullptr, infoLog);
                Platform::LogError("Main", "Error building shader program: %s", infoLog);
            }

//            glDeleteShader(vertexShaderId);
//            glDeleteShader(fragmentShaderId);

            logGlErrors();

            auto shader = ShaderHandle{ .handle = static_cast<uint64_t>(programId) };
            shaders[shader.handle] = description;

            return shader;
        };
        void DestroyShader(ShaderHandle shader) override
        {
            auto element = shaders.find(shader.handle);
            shaders.erase(element);
            glDeleteProgram(static_cast<GLuint>(shader.handle));
            logGlErrors();
        };

#define ROCKIT_GL_USE_MAPPED_BUFFERS

        BufferHandle CreateBuffer(BufferDescription description) override
        {
            logGlErrors();
            GLuint bufferId = 0;
            GLuint arrayId = 0;
            glGenBuffers(1, &bufferId);
            logGlErrors();
            glBindBuffer(GL_ARRAY_BUFFER, bufferId);
            logGlErrors();
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            glBufferData(GL_ARRAY_BUFFER, description.size, description.data, GL_DYNAMIC_DRAW);
#else
            glBufferData(GL_ARRAY_BUFFER, sizeof(float)*65535, description.data, GL_DYNAMIC_DRAW);
            logGlErrors();
#endif

            glBindBuffer(GL_ARRAY_BUFFER, 0);
            logGlErrors();
            glGenVertexArrays(1, &arrayId);

            logGlErrors();
            return { .handle = bufferId, .array_handle = arrayId };
        };

        void GlCommand_UpdateBuffer(BufferHandle buffer, uint32_t size, void* data)
        {
            buffer.size = size;
            glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(buffer.handle));
            logGlErrors();
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
#else
            void *mappedBufferPtr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
            memcpy(mappedBufferPtr, data, size);
            glUnmapBuffer(GL_ARRAY_BUFFER);
            logGlErrors();
#endif
            glBindBuffer(GL_ARRAY_BUFFER, 0);
            logGlErrors();
        };
        void BindBuffer(BufferHandle buffer, uint32_t index, size_t elementSize)
        {
            logGlErrors();
            auto bufferId = static_cast<GLint>(buffer.handle);
            auto arrayId = static_cast<GLint>(buffer.array_handle);
            auto size = static_cast<GLint>(buffer.size);
            glBindBuffer(GL_ARRAY_BUFFER, bufferId);
            logGlErrors();
            glBindVertexArray(arrayId);
            logGlErrors();
            logGlErrors();
        };

        void DestroyBuffer(BufferHandle buffer) override
        {
            const GLuint handle = static_cast<GLuint>(buffer.handle);
            if(glIsBuffer(handle) != GL_TRUE) {
                // error here
                return;
            }
            glDeleteBuffers(1, &handle);
        };

        void GLCommand_BeginFrame()
        {
//            glMatrixMode(GL_PROJECTION);
//            logGlErrors();
//            glLoadIdentity();
//            logGlErrors();
//            glFrustum(-2,2,-2,2,5,9);      // Left=-2, Right=2, Bottom=-2, Top=2, Near=5, Far=9
//            logGlErrors();
//            glMatrixMode(GL_MODELVIEW);
//            logGlErrors();
//            glOrtho( 0.f, 1280, 720, 0.f, 0.f, 1.f );
            glClearColor( 0.f, 0.6f, 0.7f, 1.f );
            logGlErrors();
            glClear( GL_COLOR_BUFFER_BIT );
            logGlErrors();
            glEnable(GL_BLEND);
            logGlErrors();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//            glMatrixMode(GL_PROJECTION);
//            glLoadIdentity();
            logGlErrors();
        };

        void GLCommand_SetPipeline(Pipeline pipeline)
        {
            auto convertBlendFuncToGlEnum = [](BlendOperationType operation) -> GLenum {
                switch(operation) {
                    case Renderer::Add: return GL_FUNC_ADD;
                    case Renderer::Max: return GL_MAX;
                    case Renderer::Min: return GL_ADD;
                    case Renderer::Subtract: return GL_FUNC_SUBTRACT;
                    case Renderer::ReverseSubtract: return GL_FUNC_REVERSE_SUBTRACT;
                }
            };
            auto convertBlendModeToGlEnum = [](BlendFactorType blend) -> GLenum {
                switch(blend) {
                    case Renderer::Zero: return GL_ZERO;
                    case Renderer::One: return GL_ONE;
                    case Renderer::SourceColor: return GL_SRC_COLOR;
                    case Renderer::SourceAlpha: return GL_SRC_ALPHA;
                    case Renderer::SourceAlphaSaturate: return GL_SRC_ALPHA_SATURATE;
                    case Renderer::DestinationColor: return GL_DST_COLOR;
                    case Renderer::DestinationAlpha: return GL_DST_ALPHA;
                    case Renderer::OneMinusSourceColor: return GL_ONE_MINUS_SRC_COLOR;
                    case Renderer::OneMinusSourceAlpha: return GL_ONE_MINUS_SRC_ALPHA;
                    case Renderer::OneMinusDestinationColor: return GL_ONE_MINUS_DST_COLOR;
                    case Renderer::OneMinusDestionationAlpha: return GL_ONE_MINUS_DST_ALPHA;
                    case Renderer::ConstantColor: return GL_CONSTANT_COLOR;
                    case Renderer::ConstantAlpha: return GL_CONSTANT_ALPHA;
                    case Renderer::OneMinusConstantColor: return GL_ONE_MINUS_CONSTANT_COLOR;
                    case Renderer::OneMinusConstantAlpha: return GL_ONE_MINUS_CONSTANT_ALPHA;
                }
            };
            auto shader = static_cast<GLuint>(pipeline.shader.handle);
            glUseProgram(shader);
            logGlErrors();
            auto& blend = pipeline.blend;
            if(blend.enabled) {
                glEnable(GL_BLEND);
                auto sourceRgb = convertBlendModeToGlEnum(blend.sourceRgb);
                auto destinationRgb = convertBlendModeToGlEnum(blend.destinationRgb);
                auto sourceAlpha = convertBlendModeToGlEnum(blend.sourceAlpha);
                auto destinationAlpha = convertBlendModeToGlEnum(blend.destinationAlpha);

                auto operation = convertBlendFuncToGlEnum(blend.operationRgb);
                glBlendEquation(operation);
                logGlErrors();
                glBlendFuncSeparatei(1, sourceRgb, destinationRgb, sourceAlpha, destinationAlpha);
//                glBlendFunc(sourceAlpha, destinationAlpha); // 1, sourceRgb, destinationRgb, sourceAlpha, destinationAlpha);
                logGlErrors();
            } else {
                glDisable(GL_BLEND);
            }

            auto& cullType = pipeline.culling;
            switch(cullType) {
                case Renderer::Front:
                    glEnable(GL_CULL_FACE);
                    glCullFace(GL_FRONT);
                    break;
                case Renderer::Back:
                    glEnable(GL_CULL_FACE);
                    glCullFace(GL_BACK);
                    break;
                case Renderer::NoCulling:
                default:
                    glDisable(GL_CULL_FACE);
                    break;
            }
        };

        void GLCommand_Bind(Bindings bindings)
        {
            auto vertexBuffer = bindings.vertexBuffers[0];
            auto texture = bindings.textures[0];
            auto elementSize = 0;
            auto uvSize = 0;

            if(bindings.elementType & ElementType::Vec2) {
                elementSize = 2;
            } else if(bindings.elementType & ElementType::Vec3) {
                elementSize = 3;
            }

            auto hasUv = (bindings.elementType & ElementType::Uv2);

            auto uvOffset = elementSize;
            if(hasUv) {
                uvSize = 2;
            }

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture.handle);
            logGlErrors();

            BindBuffer(vertexBuffer, 0, 3);
            logGlErrors();

            // commenting out temporarily
            glVertexAttribPointer(0, elementSize, GL_FLOAT, GL_FALSE, (elementSize + uvSize) * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);
            logGlErrors();

            if(hasUv) {
                glVertexAttribPointer(1, uvSize, GL_FLOAT, GL_FALSE, (elementSize + uvSize) * sizeof(float), (void*)(uvOffset * sizeof(float)));
                glEnableVertexAttribArray(1);
                logGlErrors();
            }

            //            glVertexAttribPointer(index, elementSize, GL_FLOAT, GL_FALSE, elementSize * sizeof(float), (void*)0);




//            for (auto vertexBuffer: bindings.vertexBuffers) {
//                if(!vertexBuffer) return;
//                vertexBuffer->Bind();
//            }
            logGlErrors();
        };

        void GLCommand_Draw(int32_t start, int32_t vertices, int32_t instances)
        {
            glDrawArrays(GL_TRIANGLES, start, vertices);
            glDisableVertexAttribArray(0);
            logGlErrors();
        };

        void GLCommand_Submit()
        {

        };

        void GLCommand_EndFrame()
        {

        };
    };
}
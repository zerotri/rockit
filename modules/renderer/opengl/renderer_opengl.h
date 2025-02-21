#include <rockit/platform/platform.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer_cmds.h>
#include <cmath>
#include <vector>
#include <map>

//#define ROCKIT_DISABLE_CMDBUF (0)
#define ROCKIT_DISABLE_CMDBUF (1)
// #include <SDL2/SDL_opengl.h>
#ifdef __APPLE__
//    # define __gl_h_
    # define GL_DO_NOT_WARN_IF_MULTI_GL_VERSION_HEADERS_INCLUDED
    #define GL_SILENCE_DEPRECATION
    #ifdef ROCKIT_USE_MGL

    #include <OpenGL/gl3.h>
    #include <OpenGL/gl.h>
        extern "C" {
        #include "MGLContext.h"
        }
        #include "MGLRenderer.h"
    #else
    #include <GL/glew.h>
    #endif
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
            case GL_INVALID_ENUM: errorString = "GL Invalid Enum"; break;
            case GL_INVALID_VALUE: errorString = "GL Invalid Value"; break;
            case GL_INVALID_OPERATION: errorString = "GL Invalid Operation"; break;
            case GL_STACK_OVERFLOW: errorString = "GL Stack Overflow"; break;
            case GL_STACK_UNDERFLOW: errorString = "GL Stack Underflow"; break;
            case GL_OUT_OF_MEMORY: errorString = "GL Out of Memory"; break;
        }

        Rockit::Platform::LogError("Main", "OpenGL Error: %s", errorString);
        throw std::runtime_error(errorString);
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
        std::map<uint64_t, ShaderDescription> shaderDescriptions;
    public:
        OpenGLRenderer()
        {
            backendApi = Renderer::Backend::OpenGL;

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
                    case RendererCommands::ClearFrame: {
                        Platform::LogDebug("CommandBuffer", "ClearFrame");
                        GLCommand_ClearFrame();
                        cmdAddress += sizeof(RendererCommand_ClearFrame);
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
                        Platform::LogDebug("CommandBuffer", "Bind");
                        RendererCommand_Bind* bindCommand = (RendererCommand_Bind*) cmdAddress;
                        GLCommand_Bind(bindCommand->bindings);
                        cmdAddress += sizeof(RendererCommand_Bind);
                    } break;
                    case RendererCommands::Draw: {
                        Platform::LogDebug("CommandBuffer", "Draw");
                        RendererCommand_Draw* drawCommand = (RendererCommand_Draw*) cmdAddress;
                        GLCommand_Draw(drawCommand->primitive, drawCommand->start, drawCommand->vertices, drawCommand->instances);
                        cmdAddress += sizeof(RendererCommand_Draw);
                    } break;
                    case RendererCommands::DrawIndexed: {
                        Platform::LogDebug("CommandBuffer", "DrawIndexed");
                        RendererCommand_DrawIndexed* command = (RendererCommand_DrawIndexed*) cmdAddress;
                        GLCommand_DrawIndexed(command->primitive, command->indexBuffer, command->start, command->indices, command->instances);
                        cmdAddress += sizeof(RendererCommand_DrawIndexed);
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
                    }
                }
                logGlErrors();
            }
        }

        void UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data) override
        {
            Platform::LogDebug("Renderer", "UpdateBuffer %d", sizeof(RendererCommand_UpdateBuffer));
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
        void ClearFrame(CommandBuffer &buffer) override
        {
            Platform::LogDebug("Renderer", "ClearFrame %d", sizeof(RendererCommand_ClearFrame));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_ClearFrame *dataPointer = (RendererCommand_ClearFrame*) (buffer.bufferStart + buffer.offset);
            dataPointer->command = RendererCommands::ClearFrame;
            buffer.offset += sizeof(RendererCommand_ClearFrame);
#else
            GLCommand_ClearFrame();
#endif
        }
        void BeginFrame(CommandBuffer &buffer) override
        {
            Platform::LogDebug("Renderer", "BeginFrame %d", sizeof(RendererCommand_BeginFrame));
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
            Platform::LogDebug("Renderer", "SetPipeline %d: %i", sizeof(RendererCommand_SetPipeline), pipeline.shader.handle);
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
            Platform::LogDebug("Renderer", "Bind %d", sizeof(RendererCommand_Bind));
#if ROCKIT_DISABLE_CMDBUF == 0
            RendererCommand_Bind *dataPointer = (RendererCommand_Bind*) (commandBuffer.bufferStart + commandBuffer.offset);
            dataPointer->bindings = bindings;
            dataPointer->command = RendererCommands::Bind;
            commandBuffer.offset += sizeof(RendererCommand_Bind);
#else
            GLCommand_Bind(bindings);
#endif
        };
        void Draw(PrimitiveType primitiveType, CommandBuffer &buffer, uint32_t start, uint32_t vertices, uint32_t instances) override
        {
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
            GLCommand_Draw(primitiveType, start, vertices, instances);
#endif
        };
        void DrawIndexed(PrimitiveType primitiveType, CommandBuffer &buffer, BufferHandle indexBuffer, uint32_t start, uint32_t indices, uint32_t instances) override
        {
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
            GLCommand_DrawIndexed(primitiveType, indexBuffer, start, indices, instances);
#endif
        }
        void Submit(CommandBuffer &buffer) override
        {
            Platform::LogDebug("Renderer", "Submit %d", sizeof(RendererCommand_Submit));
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
            Platform::LogDebug("Renderer", "EndFrame %d", sizeof(RendererCommand_EndFrame));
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
                Platform::LogDebug("RendererOpenGL", "Creating new texture of size %d, %d named %s",
                                  description.width, description.height, description.name);
                internalFormat = GL_RGBA8; //dataFormat;
                glGenTextures(1, &textureId);

                Platform::LogDebug("RendererOpenGL", "TextureId %d", textureId);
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
        void __printProgramParameters(GLint programId)
        {
            // List attributes and uniforms
            GLint i;
            GLint count;

            GLint size; // size of the variable
            GLenum type; // type of the variable (float, vec3 or mat4, etc)

            const GLsizei bufSize = 16; // maximum name length
            GLchar name[bufSize]; // variable name in GLSL
            GLsizei length; // name length
#ifndef ROCKIT_USE_MGL
            glGetProgramiv(programId, GL_ACTIVE_ATTRIBUTES, &count);
            Platform::LogInfo("OGLRenderer", "Active Attributes: %d", count);

            for (i = 0; i < count; i++)
            {
                glGetActiveAttrib(programId, (GLuint)i, bufSize, &length, &size, &type, name);

                Platform::LogInfo("OGLRenderer", "Attribute #%d Type: %u Name: %s", i, type, name);
            }

            glGetProgramiv(programId, GL_ACTIVE_UNIFORMS, &count);
            Platform::LogInfo("OGLRenderer", "Active Uniforms: %d", count);

            for (i = 0; i < count; i++)
            {
                glGetActiveUniform(programId, (GLuint)i, bufSize, &length, &size, &type, name);

                Platform::LogInfo("OGLRenderer", "Uniform #%d Type: %u Name: %s", i, type, name);
            }
#endif // ROCKIT_USE_MGL
        }
        Format getFormatFromGLenum(GLenum uniformType)
        {
            switch(uniformType)
            {
                case GL_FLOAT: return Format::Float;
                case GL_FLOAT_VEC2: return Format::Float2;
                case GL_FLOAT_VEC3: return Format::Float3;
                case GL_FLOAT_VEC4: return Format::Float4;
                case GL_DOUBLE: return Format::None;
                case GL_DOUBLE_VEC2: return Format::None;
                case GL_DOUBLE_VEC3: return Format::None;
                case GL_DOUBLE_VEC4: return Format::None;
                case GL_INT: return Format::None;
                case GL_INT_VEC2: return Format::None;
                case GL_INT_VEC3: return Format::None;
                case GL_INT_VEC4: return Format::None;
                case GL_UNSIGNED_INT: return Format::None;
                case GL_UNSIGNED_INT_VEC2: return Format::None;
                case GL_UNSIGNED_INT_VEC3: return Format::None;
                case GL_UNSIGNED_INT_VEC4: return Format::None;
                case GL_BOOL: return Format::None;
                case GL_BOOL_VEC2: return Format::None;
                case GL_BOOL_VEC3: return Format::None;
                case GL_BOOL_VEC4: return Format::None;
                default: return Format::None;
            }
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

            assert(description.uniformCount <= 8);
            for(int uniformIndex = 0; uniformIndex < description.uniformCount; uniformIndex++)
            {
                glBindAttribLocation(programId, 0, description.uniforms[uniformIndex].name);
            }
            glLinkProgram(programId);
            logGlErrors();

            Platform::LogInfo("Main", "Created Shader %i: %s", programId, description.name);

            GLsizei bufferSize = 16;
            GLchar nameBuffer[bufferSize];
            GLsizei nameLength = 0;

            GLint uniformCount = 0;
            GLint uniformSize = 0; // size of the variable
            GLenum uniformType = 0; // type of the variable (float, vec3 or mat4, etc)
#ifndef ROCKIT_USE_MGL
            glGetProgramiv(programId, GL_ACTIVE_UNIFORMS, &uniformCount);

            description.uniformCount = uniformCount;
            for (uint8_t i = 0; i < uniformCount; i++)
            {
                glGetActiveUniform(programId, (GLuint)i, bufferSize, &nameLength, &uniformSize, &uniformType, nameBuffer);
                description.uniforms[i].name = strdup(nameBuffer);
                description.uniforms[i].size = uniformSize;
                description.uniforms[i].type = getFormatFromGLenum(uniformType);
                description.uniforms[i].handle = {.shader = static_cast<uint16_t>(programId), .flags = 1, .location = i};

                Platform::LogInfo("OGLRenderer", "Uniform #%d Type: %u Name: %s", i, uniformType, nameBuffer);
            }

            GLint attributeCount = 0;
            GLint attributeSize = 0; // size of the variable
            GLenum attributeType = 0; // type of the variable (float, vec3 or mat4, etc)

            glGetProgramiv(programId, GL_ACTIVE_ATTRIBUTES, &attributeCount);

            description.attributeCount = attributeCount;
            for (uint8_t i = 0; i < attributeCount; i++)
            {
                glGetActiveAttrib(programId, (GLuint)i, bufferSize, &nameLength, &attributeSize, &attributeType, nameBuffer);
                description.uniforms[i].name = strdup(nameBuffer);
                description.uniforms[i].size = attributeSize;
                description.uniforms[i].type = getFormatFromGLenum(attributeType);
                description.uniforms[i].handle = {.shader = static_cast<uint16_t>(programId), .flags = 1, .location = i};

                Platform::LogInfo("OGLRenderer", "Attribute #%d Type: %u Name: %s", i, attributeType, nameBuffer);
            }

            __printProgramParameters(programId);
#endif // ROCKIT_USE_MGL
//            glGetProgramiv(programId, GL_LINK_STATUS, &success);
//            if(!success) {
//                glGetProgramInfoLog(programId, 512, nullptr, infoLog);
//                Platform::LogError("Main", "Error building shader program: %s", infoLog);
//            }

//            glDeleteShader(vertexShaderId);
//            glDeleteShader(fragmentShaderId);

            logGlErrors();

            auto shader = ShaderHandle{ .handle = static_cast<uint64_t>(programId) };
            shaderDescriptions[shader.handle] = description;

            return shader;
        };
        void DestroyShader(ShaderHandle shader) override
        {
            auto element = shaderDescriptions.find(shader.handle);
            shaderDescriptions.erase(element);
            glDeleteProgram(static_cast<GLuint>(shader.handle));
            logGlErrors();
        };
        ShaderUniformHandle FindShaderUniform(ShaderHandle shader, std::string uniformName) override
        {
            auto element = shaderDescriptions.find(shader.handle);
            if(element == shaderDescriptions.end())
            {
                // not found
            }
            auto description = element->second;
            for(uint8_t idx = 0; idx < description.uniformCount; idx++)
            {
                auto &uniform = description.uniforms[idx];
                if(uniformName == uniform.name)
                {
                    return uniform.handle;
                }
            }
            return {0};
        }

        ShaderAttributeHandle FindShaderAttribute(ShaderHandle shader, std::string attributeName) override
        {
            auto element = shaderDescriptions.find(shader.handle);
            if(element == shaderDescriptions.end())
            {
                // not found
            }
            auto description = element->second;
            for(uint8_t idx = 0; idx < description.attributeCount; idx++)
            {
                auto &attribute = description.attributes[idx];
                if(attributeName == attribute.name)
                {
                    return attribute.handle;
                }
            }
            return {0};
        }

//#define ROCKIT_GL_USE_MAPPED_BUFFERS

        BufferHandle CreateBuffer(BufferDescription description) override
        {
            logGlErrors();
            GLuint bufferId = 0;
            GLuint arrayId = 0;
            glGenBuffers(1, &bufferId);
            logGlErrors();
            auto bufferType = 0;

            bufferType = GL_ARRAY_BUFFER;
            glBindBuffer(bufferType, bufferId);
            logGlErrors();
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            glBufferData(bufferType, description.size, description.data, GL_DYNAMIC_DRAW);
            logGlErrors();
#else
            glBufferData(bufferType, sizeof(float)*65535, description.data, GL_DYNAMIC_DRAW);
            logGlErrors();
#endif

            glBindBuffer(bufferType, 0);
            logGlErrors();
            glGenVertexArrays(1, &arrayId);

            logGlErrors();
            return { .handle = bufferId, .array_handle = arrayId };
        };

        void GlCommand_UpdateBuffer(BufferHandle buffer, uint32_t size, void* data)
        {
            Platform::LogDebug("GLCommand::UpdateBuffer", "[%i, %i, %p]", buffer.handle, size, data);
            buffer.size = size;
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            if(buffer.type == BufferType::Vertex) {
                glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(buffer.handle));
                logGlErrors();
                glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
                logGlErrors();
                glBindBuffer(GL_ARRAY_BUFFER, 0);
                logGlErrors();
            } else if(buffer.type == BufferType::Index) {
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, static_cast<GLuint>(buffer.handle));
                logGlErrors();
                glBufferData(GL_ELEMENT_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
                logGlErrors();
                glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
            }
            logGlErrors();
#else
            void *mappedBufferPtr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
            memcpy(mappedBufferPtr, data, size);
            glUnmapBuffer(GL_ARRAY_BUFFER);
            logGlErrors();
#endif
        };
        void BindBuffer(BufferHandle buffer, uint32_t index, size_t elementSize)
        {
//            auto bufferId = static_cast<GLint>(buffer.handle);
//            auto arrayId = static_cast<GLint>(buffer.array_handle);
//            auto size = static_cast<GLint>(buffer.size);
//            glBindBuffer(GL_ARRAY_BUFFER, bufferId);
//            logGlErrors();
//            glBindVertexArray(arrayId);
//            logGlErrors();
        };

        void DestroyBuffer(BufferHandle buffer) override
        {
            const GLuint handle = static_cast<GLuint>(buffer.handle);
            if(glIsBuffer(handle) != GL_TRUE) {
                // error here
                return;
            }
            glDeleteBuffers(1, &handle);
            logGlErrors();
        };

        void GLCommand_ClearFrame()
        {
            glClearColor( 0.f, 0.6f, 0.7f, 1.f );
            logGlErrors();
            glClear( GL_COLOR_BUFFER_BIT );
            logGlErrors();
        }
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
            glEnable(GL_BLEND);
            logGlErrors();
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
//            glMatrixMode(GL_PROJECTION);
//            glLoadIdentity();
            logGlErrors();
        };

        void GLCommand_SetPipeline(Pipeline pipeline)
        {
            Platform::LogDebug("GLCommand::SetPipeline", "[%i, %i, %p]", pipeline.shader.handle);
            auto convertBlendFuncToGlEnum = [](BlendOperationType operation) -> GLenum {
                switch(operation) {
                    case Renderer::BlendOperationType::Add: return GL_FUNC_ADD;
                    case Renderer::BlendOperationType::Max: return GL_MAX;
                    case Renderer::BlendOperationType::Min: return GL_ADD;
                    case Renderer::BlendOperationType::Subtract: return GL_FUNC_SUBTRACT;
                    case Renderer::BlendOperationType::ReverseSubtract: return GL_FUNC_REVERSE_SUBTRACT;
                }
            };
            auto convertBlendModeToGlEnum = [](BlendFactorType blend) -> GLenum {
                switch(blend) {
                    case Renderer::BlendFactorType::Zero: return GL_ZERO;
                    case Renderer::BlendFactorType::One: return GL_ONE;
                    case Renderer::BlendFactorType::SourceColor: return GL_SRC_COLOR;
                    case Renderer::BlendFactorType::SourceAlpha: return GL_SRC_ALPHA;
                    case Renderer::BlendFactorType::SourceAlphaSaturate: return GL_SRC_ALPHA_SATURATE;
                    case Renderer::BlendFactorType::DestinationColor: return GL_DST_COLOR;
                    case Renderer::BlendFactorType::DestinationAlpha: return GL_DST_ALPHA;
                    case Renderer::BlendFactorType::OneMinusSourceColor: return GL_ONE_MINUS_SRC_COLOR;
                    case Renderer::BlendFactorType::OneMinusSourceAlpha: return GL_ONE_MINUS_SRC_ALPHA;
                    case Renderer::BlendFactorType::OneMinusDestinationColor: return GL_ONE_MINUS_DST_COLOR;
                    case Renderer::BlendFactorType::OneMinusDestionationAlpha: return GL_ONE_MINUS_DST_ALPHA;
                    case Renderer::BlendFactorType::ConstantColor: return GL_CONSTANT_COLOR;
                    case Renderer::BlendFactorType::ConstantAlpha: return GL_CONSTANT_ALPHA;
                    case Renderer::BlendFactorType::OneMinusConstantColor: return GL_ONE_MINUS_CONSTANT_COLOR;
                    case Renderer::BlendFactorType::OneMinusConstantAlpha: return GL_ONE_MINUS_CONSTANT_ALPHA;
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
                logGlErrors();
            }

            auto& cullType = pipeline.culling;
            switch(cullType) {
                case Renderer::CullType::Front:
                    glEnable(GL_CULL_FACE);
                    glCullFace(GL_FRONT);
                    break;
                case Renderer::CullType::Back:
                    glEnable(GL_CULL_FACE);
                    glCullFace(GL_BACK);
                    break;
                case Renderer::CullType::NoCulling:
                default:
                    glDisable(GL_CULL_FACE);
                    break;
            }
            logGlErrors();
        };

        uint32_t get_attribute_size(AttributeType attribute)
        {
            switch (attribute) {
                case AttributeType::Vec2: return 2;
                case AttributeType::Vec3: return 3;
                case AttributeType::Uv2: return 2;
                case AttributeType::Color: return 4;
                case AttributeType::None:
                default: return 0; break;
            }
        }

        uint32_t calculate_stride(int32_t attributeCount, AttributeType *attributes)
        {
            uint32_t stride = 0;
            assert(attributeCount <= 8);
            for(int attrIndex = 0; attrIndex < attributeCount; attrIndex++) {
                auto attrSize = get_attribute_size(attributes[attrIndex]);

                stride += attrSize;

                if(attrSize == 0) break;
            }
            return stride * sizeof(float);
        }

        void GLCommand_Bind(Bindings bindings)
        {
            auto texture = bindings.textures[0];

            if(texture.handle != 0xffffffffffffffff) {
                glActiveTexture(GL_TEXTURE0);
                logGlErrors();
                glBindTexture(GL_TEXTURE_2D, texture.handle);
                logGlErrors();
            }

            auto stride = calculate_stride(bindings.attributeCount, bindings.attributes);
            uintptr_t elementOffset = 0;

//            BindBuffer(vertexBuffer, 0, 3);


            for(int i = 0; i < 8; i++) {
                auto vertexBuffer = bindings.vertexBuffers[i];
                if(vertexBuffer.handle == 0) break;

                auto size = static_cast<GLint>(vertexBuffer.size);
                glBindBuffer(GL_ARRAY_BUFFER, vertexBuffer.handle);
                logGlErrors();
                glBindVertexArray(vertexBuffer.array_handle);
                logGlErrors();
                auto indexBuffer = bindings.indexBuffers[i];
                if(indexBuffer.handle != 0) {
                    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer.handle);
                }
            }

            assert(bindings.attributeCount <= 8);
            for(int attrIndex = 0; attrIndex < bindings.attributeCount; attrIndex++)
            {
                auto attr = bindings.attributes[attrIndex];
                if(attr == AttributeType::None) break;

                uintptr_t elementSize = get_attribute_size(attr);

                glEnableVertexAttribArray(attrIndex);
                logGlErrors();
                glVertexAttribPointer(attrIndex, elementSize, GL_FLOAT, GL_FALSE, stride, (void*)elementOffset);
                logGlErrors();

                elementOffset += elementSize * sizeof(float);
            }
        };

        void GLCommand_Draw(PrimitiveType primitiveType, int32_t start, int32_t vertices, int32_t instances)
        {
            GLenum primitiveMode = GL_TRIANGLES;
            switch(primitiveType) {
                case PrimitiveType::LineList:
                    primitiveMode = GL_LINES;
                    break;
                case PrimitiveType::LineStrip:
                    primitiveMode = GL_LINE_STRIP;
                    break;
                case PrimitiveType::PointList:
                    primitiveMode = GL_POINTS;
                    break;
                case PrimitiveType::TriangleList:
                    primitiveMode = GL_TRIANGLES;
                    break;
                case PrimitiveType::TriangleStrip:
                    primitiveMode = GL_TRIANGLE_STRIP;
                    break;
            }
            glDrawArrays(primitiveMode, start, vertices);
            logGlErrors();
            glDisableVertexAttribArray(0);
            logGlErrors();
        };
        void GLCommand_DrawIndexed(PrimitiveType primitiveType, BufferHandle indexBuffer, int32_t start, int32_t indices, int32_t instances)
        {
            GLenum primitiveMode = GL_TRIANGLES;
            switch(primitiveType) {
                case PrimitiveType::LineList:
                    primitiveMode = GL_LINES;
                    break;
                case PrimitiveType::LineStrip:
                    primitiveMode = GL_LINE_STRIP;
                    break;
                case PrimitiveType::PointList:
                    primitiveMode = GL_POINTS;
                    break;
                case PrimitiveType::TriangleList:
                    primitiveMode = GL_TRIANGLES;
                    break;
                case PrimitiveType::TriangleStrip:
                    primitiveMode = GL_TRIANGLE_STRIP;
                    break;
            }
            // Index buffer
//            glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, indexBuffer.handle);

            // Draw the triangles !
            glDrawElements(
                    primitiveMode,       // mode
                    indices,            // count
                    GL_UNSIGNED_SHORT,  // type
                    (void*)((intptr_t) start)        // element array buffer offset
            );
            logGlErrors();
//            glDisableVertexAttribArray(0);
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

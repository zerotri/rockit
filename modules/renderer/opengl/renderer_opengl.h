#include <rockit/platform/platform.h>
#include <rockit/graphics/renderer.h>
#include <cmath>
#include <vector>
#include <map>

// #include <SDL2/SDL_opengl.h>
#ifdef __APPLE__
    #define GL_SILENCE_DEPRECATION
    #include "OpenGL/gl.h"
    #include "OpenGL/gl3.h"
//    #include <GL/glew.h>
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

//            auto init_res = glewInit();
//            if(init_res != GLEW_OK)
//            {
////                std::cout << glewGetErrorString(glewInit()) << std::endl;
//            }
        };
        ~OpenGLRenderer() override = default;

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
        };

#define ROCKIT_GL_USE_MAPPED_BUFFERS

        BufferHandle CreateBuffer(BufferDescription description) override
        {
            logGlErrors();
            GLuint bufferId = 0;
            GLuint arrayId = 0;
            glGenBuffers(1, &bufferId);
            glBindBuffer(GL_ARRAY_BUFFER, bufferId);
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            glBufferData(GL_ARRAY_BUFFER, description.size, description.data, GL_DYNAMIC_DRAW);
#else
            glBufferData(GL_ARRAY_BUFFER, sizeof(float)*65535, description.data, GL_DYNAMIC_DRAW);
#endif

            glBindBuffer(GL_ARRAY_BUFFER, 0);
            glGenVertexArrays(1, &arrayId);

            logGlErrors();
            return { .handle = bufferId, .array_handle = arrayId };
        };

        void UpdateBuffer(BufferHandle buffer, uint32_t size, void* data) override
        {
            buffer.size = size;
            glBindBuffer(GL_ARRAY_BUFFER, static_cast<GLuint>(buffer.handle));
#ifndef ROCKIT_GL_USE_MAPPED_BUFFERS
            glBufferData(GL_ARRAY_BUFFER, size, data, GL_DYNAMIC_DRAW);
#else
            void *mappedBufferPtr = glMapBuffer(GL_ARRAY_BUFFER, GL_WRITE_ONLY);
            memcpy(mappedBufferPtr, data, size);
            glUnmapBuffer(GL_ARRAY_BUFFER);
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

        void BeginFrame() override
        {
//            glOrtho( 0.f, 1280, 720, 0.f, 0.f, 1.f );
            glClearColor( 0.f, 0.6f, 0.7f, 1.f );
            glClear( GL_COLOR_BUFFER_BIT );
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            logGlErrors();
        };

        void SetPipeline(Pipeline pipeline) override
        {
            auto shader = static_cast<GLuint>(pipeline.shader.handle);
            glUseProgram(shader);
            logGlErrors();
        };

        void Bind(Bindings bindings) override
        {
            auto vertexBuffer = bindings.vertexBuffers[0];
            auto texture = bindings.textures[0];

            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, texture.handle);
            logGlErrors();

            BindBuffer(vertexBuffer, 0, 3);
            logGlErrors();

            // commenting out temporarily
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(0);

            glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3*sizeof(float)));
            glEnableVertexAttribArray(1);
            logGlErrors();

            //            glVertexAttribPointer(index, elementSize, GL_FLOAT, GL_FALSE, elementSize * sizeof(float), (void*)0);




//            for (auto vertexBuffer: bindings.vertexBuffers) {
//                if(!vertexBuffer) return;
//                vertexBuffer->Bind();
//            }
//            logGlErrors();
        };

        void Draw(int32_t start, int32_t vertices, int32_t instances) override
        {
            glDrawArrays(GL_TRIANGLES, start, vertices);
            glDisableVertexAttribArray(0);
            logGlErrors();
        };

        void Submit() override
        {

        };

        void EndFrame() override
        {

        };
    };
}
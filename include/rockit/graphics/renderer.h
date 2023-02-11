#pragma once

#include <rockit/core/resource.h>
#include <rockit/graphics/bindable.h>
#include <rockit/graphics/rendertarget.h>
#include <rockit/graphics/shader.h>
#include <rockit/graphics/texture.h>
#include <rockit/graphics/vertexbuffer.h>

namespace Rockit
{
    class Renderer
    {
    public:
        enum Backend
        {
            None = 0,
            OpenGL = 1,
            Vulkan = 2
        };

        struct CommandBufferHandle { uint64_t handle = 0; };
        struct ShaderHandle { uint64_t handle = 0; };
        struct ShaderProgramHandle { uint64_t handle = 0; };
        struct TextureHandle { uint64_t handle = 0; };
        struct BufferHandle {
            uint64_t handle = 0;
            uint64_t array_handle = 0;
            uint64_t size = 0;
        };

        enum VertexType {
            UInt8,
            UInt16,
            UInt32,
            UInt64,
            Int8,
            Int16,
            Int32,
            Int64,
            Float32,
            Float64,
        };

        struct BufferDescription
        {
            const char *name = "";
            VertexType type;
            uint32_t size;
            void *data = nullptr;
        };

        struct CommandBuffer
        {
            const char* name = "";
            uint8_t* bufferStart = nullptr;
            size_t offset = 0;
            size_t size = 0;
        };

        enum class ShaderType
        {
            Vertex,
            Fragment,
            // todo(Wynter): Someday we can add Tesselation/Evaluation shaders
            // Geometry,
            // Compute
        };

        struct ShaderStageDescription
        {
            const char* source;
            ShaderType type;
        };

        struct ShaderUniformDescription
        {
            const char* name;
            size_t size;
        };

        struct ShaderDescription
        {
            ShaderStageDescription vertexShader;
            ShaderStageDescription fragmentShader;
            ShaderUniformDescription uniforms[8];
        };

        struct TextureDescription
        {
            uint64_t width;
            uint64_t height;
            Texture::Format format;
            uint8_t *pixels;
        };

        struct Pipeline
        {
            ShaderHandle shader;
        };

        struct Bindings
        {
            BufferHandle vertexBuffers[8];
            TextureHandle textures[8];
        };

    protected:
        Backend backendApi = None;

    public:
        Renderer() = default;
        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer& operator=(Renderer&&) = delete;
        virtual ~Renderer() {};

        virtual CommandBuffer CreateCommandBuffer() = 0;
        virtual void ResetCommandBuffer(CommandBuffer &commandBuffer) = 0;
        virtual void ExecuteCommandBuffer(CommandBuffer commandBuffer) = 0;

        virtual TextureHandle CreateTexture(TextureDescription description) = 0;
//        virtual SharedPointer<RenderTarget> CreateRenderTarget(uint32_t width, uint32_t height) = 0;
//        virtual SharedPointer<Shader> CreateShader(Shader::Description description) = 0;
        virtual ShaderHandle CreateShader(ShaderDescription description) = 0;
        virtual void DestroyShader(ShaderHandle shader) = 0;

        virtual BufferHandle CreateBuffer(BufferDescription description) = 0;
        virtual void UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data) = 0;

        virtual void BeginFrame(CommandBuffer &buffer) = 0;
        virtual void SetPipeline(CommandBuffer &buffer, Pipeline pipeline) {};
        virtual void Bind(CommandBuffer &buffer, Bindings bindings) {};
        virtual void Draw(CommandBuffer &buffer, int32_t start, int32_t vertices, int32_t instances) {};
        virtual void Submit(CommandBuffer &buffer) {};
        virtual void EndFrame(CommandBuffer &buffer) {};

        Backend GetBackendApi() { return backendApi; };

    };
}
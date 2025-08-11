#pragma once

#include <rockit/core/array.h>
#include <rockit/core/resource.h>
#include <rockit/graphics/bindable.h>
#include <rockit/graphics/rendertarget.h>
#include <rockit/graphics/shader.h>
#include <rockit/graphics/texture.h>
#include <rockit/graphics/vertexbuffer.h>
#include "pipeline.h"

namespace Rockit
{
    class Renderer
    {
    public:
        enum Backend
        {
            NullBackend = 0,
            OpenGL = 1,
            Vulkan = 2,
            Raylib = 3,
            SDL_GPU = 4
        };

        enum BufferType {
            None = 0,
            Vertex = 1,
            Index = 2
        };

        struct CommandBufferHandle { uintptr_t handle = 0; };
        struct ShaderHandle {
            uintptr_t programHandle = 0;
            uintptr_t vertexStage = 0;
            uintptr_t fragmentStage = 0;
        };
        struct ShaderProgramHandle { uintptr_t handle = 0; };
        struct ShaderUniformHandle {
            uint16_t shader = 0;
            uint8_t flags = 0;
            uint8_t location = 0;
        };
        struct ShaderAttributeHandle {
            uint16_t shader = 0;
            uint8_t flags = 0;
            uint8_t location = 0;
        };
        struct TextureHandle { uintptr_t handle = 0; };
        struct BufferHandle {
            uintptr_t handle = 0;
            uintptr_t array_handle = 0;
            uint64_t size = 0;
            BufferType type = BufferType::Vertex;
        };
        struct PipelineHandle { uintptr_t handle = 0; };

        enum class VertexType {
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
        enum class AttributeFormat {
            None = 0,
            Vec2 = 1,
            Vec3 = 2,
            Uv2  = 4,
            Color = 8
        };

        enum class BlendFactorType {
            Zero = 0,
            One = 1,
            SourceColor = 2,
            SourceAlpha = 3,
            SourceAlphaSaturate = 4,
            DestinationColor = 5,
            DestinationAlpha = 6,
            OneMinusSourceColor = 7,
            OneMinusSourceAlpha = 8,
            OneMinusDestinationColor = 9,
            OneMinusDestionationAlpha = 10,
            ConstantColor = 11,
            ConstantAlpha = 12,
            OneMinusConstantColor = 13,
            OneMinusConstantAlpha = 14
        };

        enum class BlendOperationType {
            Add = 1,
            Subtract = 2,
            ReverseSubtract = 3,
            Min = 4,
            Max = 5
        };

        enum class CullType {
            NoCulling = 0,
            Front = 1,
            Back = 2
        };

        struct BufferDescription
        {
            const char *name = "";
            VertexType format;
            BufferType type;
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

        enum class Format : uint8_t {
            None = 0,
            Float = 1,
            Float2 = 2,
            Float3 = 3,
            Float4 = 4,
            Mat4 = 8,
            Texture2D = 10,
        };

        struct ShaderUniformDescription
        {
            const char* name;
            size_t size;
            Format type;
            ShaderUniformHandle handle;
        };
        struct ShaderAttributeDescription
        {
            const char* name;
            size_t size;
            Format type;
            ShaderAttributeHandle handle;
        };

        struct ShaderDescription
        {
            const char* name = nullptr;
            ShaderStageDescription vertexShader;
            ShaderStageDescription fragmentShader;
            ShaderUniformDescription uniforms[8];
            ShaderAttributeDescription attributes[8];
            int uniformCount;
            int attributeCount;
        };

        struct TextureDescription
        {
            const char* name = nullptr;
            int32_t width;
            int32_t height;
            Texture::Format format;
            uint8_t *pixels;
        };

        struct AttributeDescription
        {
            AttributeFormat format;
            uint32_t slot;
        };

        struct Bindings
        {
            BufferHandle vertexBuffers[8];
            BufferHandle indexBuffers[8];
            TextureHandle textures[8];
            AttributeDescription attributes[8];

            int attributeCount;
//            size_t elementSize;
//            ElementType elementType;
        };

        struct PipelineDescription
        {
            ShaderHandle shader;
            struct {
                bool enabled;
                BlendOperationType operationRgb;
                BlendFactorType sourceRgb;
                BlendFactorType destinationRgb;
                BlendOperationType operationAlpha;
                BlendFactorType sourceAlpha;
                BlendFactorType destinationAlpha;
            } blend;
            CullType culling;
            Bindings bindings;
        };

//        struct VertexAttributeType
//        {
//            size_t bufferIndex;
//            size_t bufferOffset;
//            ElementType elementType;
//        };

        struct Color32
        {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;
        };

        struct GPUCommands {
            std::function<void()> BeginFrame;
            std::function<void()> ClearFrame;
//            std::function<void(Pipeline pipeline)> SetPipeline;
            std::function<void(PipelineHandle pipeline)> Bind;
            std::function<void(PrimitiveType primitiveType, int32_t start, int32_t vertices, int32_t instances)> Draw;
            std::function<void(PrimitiveType primitiveType, BufferHandle indexBuffer, int32_t start, int32_t indices, int32_t instances)> DrawIndexed;
            std::function<void(BufferHandle buffer, uint32_t size, void* data)> UpdateBuffer;
            std::function<void()> Submit;
            std::function<void()> EndFrame;
        };

    public:
        ShaderHandle NullShader = {.programHandle = 0, .vertexStage = 0, .fragmentStage = 0};
        ShaderProgramHandle NullShaderProgram = {.handle = 0};
        ShaderUniformHandle NullShaderUniform = {.shader = 0, .flags = 0, .location = 0};
        ShaderAttributeHandle NullShaderAttribute = {.shader = 0, .flags = 0, .location = 0};
        TextureHandle NullTexture = {.handle = 0};
        BufferHandle NullBuffer = {.handle = 0};
        PipelineHandle NullPipeline = {.handle = 0};

    protected:
        Backend backendApi = NullBackend;
        GPUCommands gpuCommands;

    public:
        Renderer() = default;
        Renderer(const Renderer&) = delete;
        Renderer& operator=(const Renderer&) = delete;
        Renderer& operator=(Renderer&&) = delete;
        virtual ~Renderer() {};

        virtual TextureHandle CreateTexture(TextureDescription description) = 0;
//        virtual SharedPointer<RenderTarget> CreateRenderTarget(uint32_t width, uint32_t height) = 0;
//        virtual SharedPointer<Shader> CreateShader(Shader::Description description) = 0;
        virtual ShaderHandle CreateShader(ShaderDescription description) = 0;
        virtual void DestroyShader(ShaderHandle shader) = 0;
        virtual ShaderUniformHandle FindShaderUniform(ShaderHandle shader, std::string uniformName) = 0;
        virtual ShaderAttributeHandle FindShaderAttribute(ShaderHandle shader, std::string attributeName) = 0;

        virtual BufferHandle CreateBuffer(BufferDescription description) = 0;
        virtual void DestroyBuffer(BufferHandle buffer) = 0;

        virtual PipelineHandle CreatePipeline(PipelineDescription pipeline) = 0;

        // GPU Command Buffers
        CommandBuffer CreateCommandBuffer();
        void ResetCommandBuffer(CommandBuffer &commandBuffer);
        void ExecuteCommandBuffer(CommandBuffer commandBuffer);

        // GPU Command APIs
        virtual void ClearFrame(CommandBuffer &buffer);
        virtual void BeginFrame(CommandBuffer &buffer);
//        virtual void SetPipeline(CommandBuffer &buffer, PipelineHandle pipeline, Bindings bindings);
        virtual void Bind(CommandBuffer &buffer, PipelineHandle pipeline);
        virtual void Draw(PrimitiveType primitiveType, CommandBuffer &buffer, uint32_t start, uint32_t vertices, uint32_t instances);
        virtual void DrawIndexed(PrimitiveType primitiveType, CommandBuffer &buffer, BufferHandle indexBuffer, uint32_t start, uint32_t indices, uint32_t instances);
        virtual void Submit(CommandBuffer &buffer);
        virtual void EndFrame(CommandBuffer &buffer);
        virtual void UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data);

        Backend GetBackendApi() { return backendApi; };
    };
}
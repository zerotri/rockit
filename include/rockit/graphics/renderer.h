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
            Raylib = 3
        };

        enum BufferType {
            None = 0,
            Vertex = 1,
            Index = 2
        };

        struct CommandBufferHandle { uint64_t handle = 0; };
        struct ShaderHandle { uint64_t handle = 0; };
        struct ShaderProgramHandle { uint64_t handle = 0; };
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
        struct TextureHandle { uint64_t handle = 0; };
        struct BufferHandle {
            uint64_t handle = 0;
            uint64_t array_handle = 0;
            uint64_t size = 0;
            BufferType type = BufferType::Vertex;
        };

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
        enum class AttributeType {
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
            uint64_t width;
            uint64_t height;
            Texture::Format format;
            uint8_t *pixels;
        };

        struct Pipeline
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
        };

//        struct VertexAttributeType
//        {
//            size_t bufferIndex;
//            size_t bufferOffset;
//            ElementType elementType;
//        };

        struct Bindings
        {
            BufferHandle vertexBuffers[8];
            BufferHandle indexBuffers[8];
            TextureHandle textures[8];
            AttributeType attributes[8];
            int attributeCount;
//            size_t elementSize;
//            ElementType elementType;
        };

        struct Color32
        {
            uint8_t r;
            uint8_t g;
            uint8_t b;
            uint8_t a;
        };

    protected:
        Backend backendApi = NullBackend;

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
        virtual ShaderUniformHandle FindShaderUniform(ShaderHandle shader, std::string uniformName) = 0;
        virtual ShaderAttributeHandle FindShaderAttribute(ShaderHandle shader, std::string attributeName) = 0;

        virtual BufferHandle CreateBuffer(BufferDescription description) = 0;
        virtual void UpdateBuffer(CommandBuffer &commandBuffer, BufferHandle buffer, uint32_t size, void* data) = 0;
        virtual void DestroyBuffer(BufferHandle buffer) = 0;

        virtual void ClearFrame(CommandBuffer &buffer) = 0;
        virtual void BeginFrame(CommandBuffer &buffer) = 0;
        virtual void SetPipeline(CommandBuffer &buffer, Pipeline pipeline) {};
        virtual void Bind(CommandBuffer &buffer, Bindings bindings) {};
        virtual void Draw(PrimitiveType primitiveType, CommandBuffer &buffer, uint32_t start, uint32_t vertices, uint32_t instances) {};
        virtual void DrawIndexed(PrimitiveType primitiveType, CommandBuffer &buffer, BufferHandle indexBuffer, uint32_t start, uint32_t indices, uint32_t instances) {};
        virtual void Submit(CommandBuffer &buffer) {};
        virtual void EndFrame(CommandBuffer &buffer) {};

        Backend GetBackendApi() { return backendApi; };

    };
}
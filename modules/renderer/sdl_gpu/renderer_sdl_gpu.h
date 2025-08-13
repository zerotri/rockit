#include <rockit/platform/platform.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer_cmds.h>
#include <cmath>
#include <vector>
#include <map>

#include <SDL3/SDL_log.h>
#include <SDL3/SDL_gpu.h>

//#define ROCKIT_DISABLE_CMDBUF (0)
#define ROCKIT_DISABLE_CMDBUF (1)

namespace Rockit
{
    class SDLGPURenderer : public Renderer
    {
    protected:
        std::map<uint64_t, ShaderDescription> shaderDescriptions;
        SharedPointer<Window> windowPtr;
        SharedPointer<SDL_GPUDevice> devicePtr;
        SDL_GPUTexture* swapchainTexture;
        SDL_GPUCommandBuffer* commandBuffer;
        SDL_GPURenderPass* renderPass;
        struct PipelineCacheEntry {
            Renderer::Bindings bindings; // original bindings used to create pipeline (textures, attributes)
            uint32_t strideBytes = 0;    // computed from attributes
        };
        std::map<uintptr_t, PipelineCacheEntry> pipelineCache; // keyed by PipelineHandle.handle
        SDL_GPUBuffer* currentVertexBuffer = nullptr; // last updated vertex buffer
    public:
        SDLGPURenderer(SharedPointer<Window> window);
        ~SDLGPURenderer() override = default;

        TextureHandle CreateTexture(TextureDescription description) override;

        ShaderHandle CreateShader(ShaderDescription description) override;
        void DestroyShader(ShaderHandle shader) override;

        PipelineHandle CreatePipeline(PipelineDescription pipeline) override;

        ShaderUniformHandle FindShaderUniform(ShaderHandle shader, std::string uniformName) override;

        ShaderAttributeHandle FindShaderAttribute(ShaderHandle shader, std::string attributeName) override;

        BufferHandle CreateBuffer(BufferDescription description) override;

        void BindBuffer(BufferHandle buffer, uint32_t index, size_t elementSize) {};

        void DestroyBuffer(BufferHandle buffer) override;

        // uint32_t get_attribute_size(AttributeFormat attribute)
        // {
        //     switch (attribute) {
        //         case AttributeFormat::Vec2: return sizeof(Float2);
        //         case AttributeFormat::Vec3: return sizeof(Float3);
        //         case AttributeFormat::Uv2: return sizeof(Float2);
        //         case AttributeFormat::Color: return sizeof(UByte4);
        //         case AttributeFormat::None:
        //         default: return 0; break;
        //     }
        // }

        // uint32_t calculate_stride(int32_t attributeCount, AttributeDescription *attributes)
        // {
        //     uint32_t stride = 0;
        //     assert(attributeCount <= 8);
        //     for(int attrIndex = 0; attrIndex < attributeCount; attrIndex++) {
        //         auto attrSize = get_attribute_size(attributes[attrIndex].format);

        //         stride += attrSize;

        //         if(attrSize == 0) break;
        //     }
        //     return stride * sizeof(float);
        // }
    };
}

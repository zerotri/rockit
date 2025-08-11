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
    public:
        SDLGPURenderer(SharedPointer<Window> window);
        ~SDLGPURenderer() override = default;

        TextureHandle CreateTexture(TextureDescription description) override;

        ShaderHandle CreateShader(ShaderDescription description) override;
        void DestroyShader(ShaderHandle shader) override
        {
//            auto element = shaderDescriptions.find(shader.handle);
//            shaderDescriptions.erase(element);
//            glDeleteProgram(static_cast<GLuint>(shader.handle));
//            logGlErrors();
        };

        PipelineHandle CreatePipeline(PipelineDescription pipeline) override;

        ShaderUniformHandle FindShaderUniform(ShaderHandle shader, std::string uniformName) override
        {
            return {0};
        }

        ShaderAttributeHandle FindShaderAttribute(ShaderHandle shader, std::string attributeName) override
        {
            return {0};
        }

        BufferHandle CreateBuffer(BufferDescription description) override
        {
            uint32_t bufferId = 0;
            uint32_t arrayId = 0;
            return { .handle = bufferId, .array_handle = arrayId };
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
//            const GLuint handle = static_cast<GLuint>(buffer.handle);
//            if(glIsBuffer(handle) != GL_TRUE) {
//                // error here
//                return;
//            }
//            glDeleteBuffers(1, &handle);
//            logGlErrors();
        };

        uint32_t get_attribute_size(AttributeFormat attribute)
        {
            switch (attribute) {
                case AttributeFormat::Vec2: return 2 * sizeof(float);
                case AttributeFormat::Vec3: return 3 * sizeof(float);
                case AttributeFormat::Uv2: return 2 * sizeof(float);
                case AttributeFormat::Color: return 4 * sizeof(float);
                case AttributeFormat::None:
                default: return 0; break;
            }
        }

        uint32_t calculate_stride(int32_t attributeCount, AttributeDescription *attributes)
        {
            uint32_t stride = 0;
            assert(attributeCount <= 8);
            for(int attrIndex = 0; attrIndex < attributeCount; attrIndex++) {
                auto attrSize = get_attribute_size(attributes[attrIndex].format);

                stride += attrSize;

                if(attrSize == 0) break;
            }
            return stride * sizeof(float);
        }
    };
}

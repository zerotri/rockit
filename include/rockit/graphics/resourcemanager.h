#pragma once
#include <rockit/graphics/renderer.h>
#include <rockit/core/optional.h>

#include <string>
#include <vector>

namespace Rockit {
    Optional<std::vector<uint8_t>> tryLoadFile(std::string filename);

    class ResourceManager {
    private:
        SharedPointer<Renderer> rendererPtr;
    public:
//        std::map<std::string, SharedPointer<Renderer::TextureHandle>> textures;
//        std::map<std::string, SharedPointer<Renderer::ShaderHandle>> shaders;

        explicit ResourceManager(SharedPointer<Renderer> rendererPtr) : rendererPtr(rendererPtr) {};
        Optional<Renderer::TextureHandle> loadTextureFromMemory(const std::string &name, int32_t width, int32_t height, Texture::Format format, uint8_t* pixels);
        Optional<Renderer::TextureHandle> loadTextureFromFile(const std::string& filename);
        Optional<Renderer::ShaderHandle> loadShaderFromMemory(const std::string& vertexShader, const std::string& fragmentShader, std::vector<Renderer::ShaderUniformDescription> uniforms);
        Optional<Renderer::ShaderHandle> loadShaderFromFile(const std::string& vertexShaderFilename, const std::string& fragmentShaderFilename, std::vector<Renderer::ShaderUniformDescription> uniforms);
        Optional<Renderer::ShaderHandle> loadShaderByName(const std::string& shaderName, std::vector<Renderer::ShaderUniformDescription> uniforms);
    };
}

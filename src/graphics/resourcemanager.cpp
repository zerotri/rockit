#include <rockit/graphics/resourcemanager.h>

#include <filesystem>
#include <rockit/platform/platform.h>
#define CUTE_PNG_IMPLEMENTATION
#include <cute_png.h>
#include <fstream>

namespace Rockit {

Optional<std::vector<uint8_t>> tryLoadFile(std::string filename)
{
    std::ifstream file(filename, std::ios::binary);
    if (file.fail()) {
        return std::nullopt;
    }
    file.seekg(0, std::ios::end);
    int fileSize = file.tellg();
    file.seekg(0, std::ios::beg);
    fileSize -= file.tellg();

//#if ROCKIT_RENDERER_OPENGL_MGL
//    std::string version_string = "#version 460 core\n";
//#else
//    std::string version_string = "#version 410 core\n";
//#endif
//    std::vector<uint8_t> buffer(version_string.begin(), version_string.end());
//    auto writeStart = buffer.size();
//    buffer.resize(writeStart + fileSize);
//    file.read((char *)&(buffer[writeStart]), fileSize);
//    file.close();

    std::vector<uint8_t> buffer;
    buffer.resize(fileSize);
    file.read((char *)&(buffer[0]), fileSize);
    file.close();
    return buffer;
}

Optional<Renderer::TextureHandle> ResourceManager::loadTextureFromMemory(const std::string &name, int32_t width, int32_t height, Texture::Format format, uint8_t* pixels)
{
    return rendererPtr->CreateTexture({
        .name = name.c_str(),
        .width = width,
        .height = height,
        .format = format,
        .pixels = reinterpret_cast<uint8_t*>(pixels)
    });
}

Optional<Renderer::TextureHandle> ResourceManager::loadTextureFromFile(const std::string& filename)
{
    auto working_dir = std::filesystem::current_path();
    Platform::LogInfo("ResourceManager", "Working dir: %s", working_dir.c_str());

    auto sprite = cp_load_png(filename.c_str());
    if(sprite.pix == nullptr) {
        Platform::LogError("ResourceManager", "Failed to load sprite %s", filename.c_str());
    }

    return loadTextureFromMemory(filename, sprite.w, sprite.h, Texture::Format::RGBA8U,
                                 reinterpret_cast<uint8_t *>(sprite.pix));
}

Optional<Renderer::ShaderHandle> ResourceManager::loadShaderFromMemory(
        const std::string &vertexShaderString,
        const std::string &fragmentShaderString,
        std::vector<Renderer::ShaderUniformDescription> uniforms)
{
    Renderer::ShaderDescription description = {
            .name = "default shader, no tex",
            .vertexShader = { .source = vertexShaderString.c_str() },
            .fragmentShader = { .source = fragmentShaderString.c_str() },
            .uniforms = {}
    };
    auto idx = 0;
    for(auto uniform : uniforms) {
        description.uniforms[idx++] = uniform;
    }
    description.uniforms[idx] = {};
    // create program from shaders
    auto shader = rendererPtr->CreateShader(description);
    return shader;
}
Optional<Renderer::ShaderHandle> ResourceManager::loadShaderFromFile(
        const std::string &vertexShaderFilename,
        const std::string &fragmentShaderFilename,
        std::vector<Renderer::ShaderUniformDescription> uniforms)
{
    auto fragmentShaderData = tryLoadFile(fragmentShaderFilename);
    auto vertexShaderData = tryLoadFile(vertexShaderFilename);
    if(!fragmentShaderData.has_value() || !vertexShaderData.has_value())
    {
        return {};
    }

    auto fragmentShaderString = std::string(fragmentShaderData->begin(), fragmentShaderData->end());
    auto vertexShaderString = std::string(vertexShaderData->begin(), vertexShaderData->end());

    return loadShaderFromMemory(vertexShaderString, fragmentShaderString, uniforms);
}
Optional<Renderer::ShaderHandle> ResourceManager::loadShaderByName(
        const std::string& shaderName,
        std::vector<Renderer::ShaderUniformDescription> uniforms)
{
    auto assetPath = "assets/shaders/";
#if USE_SEPARATE_VERTEX_AND_FRAGMENT_SHADERS == 1
    auto fragmentShaderName = shaderName + ".fsh.hlsl";
    auto vertexShaderName = shaderName + ".vsh.hlsl";
    auto fragmentShaderPath = assetPath + fragmentShaderName;
    auto vertexShaderPath = assetPath + vertexShaderName;
#else
    auto fragmentShaderPath = assetPath + shaderName + ".hlsl";
    auto vertexShaderPath = assetPath + shaderName + ".hlsl";
#endif

    return loadShaderFromFile(vertexShaderPath, fragmentShaderPath, uniforms);
}
} // namespace Rockit
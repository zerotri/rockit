#include <renderer/sdl_gpu/renderer_sdl_gpu.h>
#include <platform/sdl/platform_sdl.h>

#include <SDL3_shadercross/SDL_shadercross.h>

namespace Rockit {

    uint32_t get_attribute_size_in_bytes(Renderer::AttributeFormat attribute)
    {
        switch (attribute) {
            case Renderer::AttributeFormat::Vec2: return sizeof(Rockit::Vec2);
            case Renderer::AttributeFormat::Vec3: return sizeof(Rockit::Vec3);
            case Renderer::AttributeFormat::Uv2: return sizeof(Rockit::Vec2);
            case Renderer::AttributeFormat::Color: return sizeof(Rockit::UByte4);
            case Renderer::AttributeFormat::None:
            default: return 0; break;
        }
    }

    uint32_t calculate_stride(int32_t attributeCount, Renderer::AttributeDescription *attributes)
    {
        uint32_t stride = 0;
        assert(attributeCount <= 8);
        for(int attrIndex = 0; attrIndex < attributeCount; attrIndex++) {
            auto attrSize = get_attribute_size_in_bytes(attributes[attrIndex].format);

            stride += attrSize;

            if(attrSize == 0) break;
        }
        return stride;
    }

    SDL_GPUVertexElementFormat get_attribute_format(Renderer::AttributeFormat attribute)
    {
        switch (attribute) {
            case Renderer::AttributeFormat::Vec2: return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
            case Renderer::AttributeFormat::Vec3: return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT3;
            case Renderer::AttributeFormat::Uv2: return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2;
            case Renderer::AttributeFormat::Color: return SDL_GPU_VERTEXELEMENTFORMAT_UBYTE4_NORM;
            case Renderer::AttributeFormat::None:
            default: return SDL_GPU_VERTEXELEMENTFORMAT_FLOAT2; break;
        }
    }

    SDLGPURenderer::SDLGPURenderer(SharedPointer<Window> window) {
        auto sdlWindowPtr = dynamic_cast<SDL2Window*>(window.Get());
        backendApi = Renderer::Backend::SDL_GPU;

        devicePtr = MakeSharedPointer(SDL_CreateGPUDevice(
                SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
                false,
                nullptr), +[](SDL_GPUDevice* device_ptr) { SDL_DestroyGPUDevice(device_ptr); });

        windowPtr = window;

        SDL_ClaimWindowForGPUDevice(devicePtr.Get(), sdlWindowPtr->windowPtr);

        // Initialize state
        swapchainTexture = nullptr;
        commandBuffer = nullptr;
        renderPass = nullptr;

        gpuCommands = GPUCommands {
                .BeginFrame = [this, sdlWindowPtr]() {
                    commandBuffer = SDL_AcquireGPUCommandBuffer(devicePtr.Get());
                    if (!commandBuffer)
                    {
                        SDL_Log("AcquireGPUCommandBuffer failed: %s", SDL_GetError());
                        return;
                    }

                    SDL_GPUTexture* tempSwapchainTexture;
                    if (!SDL_WaitAndAcquireGPUSwapchainTexture(commandBuffer, sdlWindowPtr->windowPtr, &tempSwapchainTexture, nullptr, nullptr)) {
                        SDL_Log("WaitAndAcquireGPUSwapchainTexture failed: %s", SDL_GetError());
                        return;
                    }

                    if (tempSwapchainTexture == nullptr) {
                        SDL_Log("SwapchainTexture is null");
                    }

                    swapchainTexture = tempSwapchainTexture;
                },
                .ClearFrame = [this]() {
                    if (swapchainTexture != nullptr) {
                        SDL_GPUColorTargetInfo colorTargetInfo = { 0 };
                        colorTargetInfo.texture = swapchainTexture;
                        colorTargetInfo.clear_color = (SDL_FColor){ 0.f, 0.6f, 0.7f, 1.f };
                        colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR;
                        colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;

                        renderPass = SDL_BeginGPURenderPass(commandBuffer, &colorTargetInfo, 1, nullptr);
                    }
                },
//                .SetPipeline = [](Pipeline pipeline) {
//                    Platform::LogDebug("GLCommand::SetPipeline", "[%i, %i, %p]", pipeline.shader.programHandle);
////                    auto convertBlendFuncToGlEnum = [](BlendOperationType operation) -> GLenum {
////                        switch(operation) {
////                            case Renderer::BlendOperationType::Add: return GL_FUNC_ADD;
////                            case Renderer::BlendOperationType::Max: return GL_MAX;
////                            case Renderer::BlendOperationType::Min: return GL_ADD;
////                            case Renderer::BlendOperationType::Subtract: return GL_FUNC_SUBTRACT;
////                            case Renderer::BlendOperationType::ReverseSubtract: return GL_FUNC_REVERSE_SUBTRACT;
////                        }
////                    };
////                    auto convertBlendModeToGlEnum = [](BlendFactorType blend) -> GLenum {
////                        switch(blend) {
////                            case Renderer::BlendFactorType::Zero: return GL_ZERO;
////                            case Renderer::BlendFactorType::One: return GL_ONE;
////                            case Renderer::BlendFactorType::SourceColor: return GL_SRC_COLOR;
////                            case Renderer::BlendFactorType::SourceAlpha: return GL_SRC_ALPHA;
////                            case Renderer::BlendFactorType::SourceAlphaSaturate: return GL_SRC_ALPHA_SATURATE;
////                            case Renderer::BlendFactorType::DestinationColor: return GL_DST_COLOR;
////                            case Renderer::BlendFactorType::DestinationAlpha: return GL_DST_ALPHA;
////                            case Renderer::BlendFactorType::OneMinusSourceColor: return GL_ONE_MINUS_SRC_COLOR;
////                            case Renderer::BlendFactorType::OneMinusSourceAlpha: return GL_ONE_MINUS_SRC_ALPHA;
////                            case Renderer::BlendFactorType::OneMinusDestinationColor: return GL_ONE_MINUS_DST_COLOR;
////                            case Renderer::BlendFactorType::OneMinusDestionationAlpha: return GL_ONE_MINUS_DST_ALPHA;
////                            case Renderer::BlendFactorType::ConstantColor: return GL_CONSTANT_COLOR;
////                            case Renderer::BlendFactorType::ConstantAlpha: return GL_CONSTANT_ALPHA;
////                            case Renderer::BlendFactorType::OneMinusConstantColor: return GL_ONE_MINUS_CONSTANT_COLOR;
////                            case Renderer::BlendFactorType::OneMinusConstantAlpha: return GL_ONE_MINUS_CONSTANT_ALPHA;
////                        }
////                    };
////                    auto shader = static_cast<GLuint>(pipeline.shader.handle);
////                    glUseProgram(shader);
////                    logGlErrors();
////                    auto& blend = pipeline.blend;
////                    if(blend.enabled) {
////                        glEnable(GL_BLEND);
////                        auto sourceRgb = convertBlendModeToGlEnum(blend.sourceRgb);
////                        auto destinationRgb = convertBlendModeToGlEnum(blend.destinationRgb);
////                        auto sourceAlpha = convertBlendModeToGlEnum(blend.sourceAlpha);
////                        auto destinationAlpha = convertBlendModeToGlEnum(blend.destinationAlpha);
////
////                        auto operation = convertBlendFuncToGlEnum(blend.operationRgb);
////                        glBlendEquation(operation);
////                        logGlErrors();
////                        glBlendFuncSeparatei(1, sourceRgb, destinationRgb, sourceAlpha, destinationAlpha);
//////                glBlendFunc(sourceAlpha, destinationAlpha); // 1, sourceRgb, destinationRgb, sourceAlpha, destinationAlpha);
////                        logGlErrors();
////                    } else {
////                        glDisable(GL_BLEND);
////                        logGlErrors();
////                    }
////
////                    auto& cullType = pipeline.culling;
////                    switch(cullType) {
////                        case Renderer::CullType::Front:
////                            glEnable(GL_CULL_FACE);
////                            glCullFace(GL_FRONT);
////                            break;
////                        case Renderer::CullType::Back:
////                            glEnable(GL_CULL_FACE);
////                            glCullFace(GL_BACK);
////                            break;
////                        case Renderer::CullType::NoCulling:
////                        default:
////                            glDisable(GL_CULL_FACE);
////                            break;
////                    }
////                    logGlErrors();
//                },
                .Bind = [this](PipelineHandle pipelineHandle) {
                    SDL_GPUGraphicsPipeline* pipeline = reinterpret_cast<SDL_GPUGraphicsPipeline*>(pipelineHandle.handle);
                    if (pipeline == nullptr) {
                        SDL_Log("SDLGPURenderer::Bind - invalid pipeline: %p", (void*)pipelineHandle.handle);
                        return;
                    }
                    if (renderPass == nullptr && swapchainTexture != nullptr) {
                        SDL_GPUColorTargetInfo colorTargetInfo = { 0 };
                        colorTargetInfo.texture = swapchainTexture;
                        colorTargetInfo.clear_color = (SDL_FColor){ 0.f, 0.f, 0.f, 0.f };
                        colorTargetInfo.load_op = SDL_GPU_LOADOP_CLEAR; // SDL_GPU_LOADOP_LOAD | 
                        colorTargetInfo.store_op = SDL_GPU_STOREOP_STORE;
                        renderPass = SDL_BeginGPURenderPass(commandBuffer, &colorTargetInfo, 1, nullptr);
                    }
                    if (renderPass == nullptr) {
                        SDL_Log("SDLGPURenderer::Bind - no render pass available: %p", (void*)pipelineHandle.handle);
                        return;
                    }
                    SDL_BindGPUGraphicsPipeline(renderPass, pipeline);

                    if (currentVertexBuffer != nullptr) {
                        SDL_GPUBufferBinding vb = { currentVertexBuffer, 0 };
                        SDL_BindGPUVertexBuffers(renderPass, 0, &vb, 1);
                    }
                },
                .Draw = [this](int32_t start, int32_t vertices, int32_t instances) {
                    if (renderPass == nullptr) {
                        SDL_Log("SDLGPURenderer::Draw - no render pass begun");
                        return;
                    }
                    SDL_DrawGPUPrimitives(renderPass, (Uint32)vertices, (Uint32)instances, (Uint32)start, 0);
                },
                .DrawIndexed = [](BufferHandle indexBuffer, int32_t start, int32_t indices, int32_t instances) {
                },
                .UpdateBuffer = [this](BufferHandle buffer, uint32_t size, void* data) {
                    SDL_GPUBuffer* sdlBuffer = reinterpret_cast<SDL_GPUBuffer*>(buffer.handle);
                    if (sdlBuffer == nullptr || commandBuffer == nullptr) {
                        SDL_Log("SDLGPURenderer::UpdateBuffer - invalid buffer or command buffer");
                        return;
                    }
                    // If a render pass is open on this command buffer, end it before starting a copy pass
                    if (renderPass != nullptr) {
                        SDL_EndGPURenderPass(renderPass);
                        renderPass = nullptr;
                    }
                    SDL_GPUTransferBufferCreateInfo tbInfo{};
                    tbInfo.usage = SDL_GPU_TRANSFERBUFFERUSAGE_UPLOAD;
                    tbInfo.size = size;
                    tbInfo.props = 0;
                    SDL_GPUTransferBuffer* staging = SDL_CreateGPUTransferBuffer(devicePtr.Get(), &tbInfo);
                    if (staging == nullptr) {
                        SDL_Log("SDL_CreateGPUTransferBuffer failed: %s", SDL_GetError());
                        return;
                    }
                    void* mapped = SDL_MapGPUTransferBuffer(devicePtr.Get(), staging, true);
                    if (mapped == nullptr) {
                        SDL_Log("MapGPUTransferBuffer failed: %s", SDL_GetError());
                        SDL_ReleaseGPUTransferBuffer(devicePtr.Get(), staging);
                        return;
                    }
                    memcpy(mapped, data, size);
                    SDL_UnmapGPUTransferBuffer(devicePtr.Get(), staging);

                    // Copy pass must not overlap with a render pass; begin a fresh copy pass on the same command buffer
                    SDL_GPUCopyPass* copyPass = SDL_BeginGPUCopyPass(commandBuffer);
                    SDL_GPUTransferBufferLocation src = { staging, 0 };
                    SDL_GPUBufferRegion dst = { sdlBuffer, 0, size };
                    SDL_UploadToGPUBuffer(copyPass, &src, &dst, true);
                    SDL_EndGPUCopyPass(copyPass);
                    SDL_ReleaseGPUTransferBuffer(devicePtr.Get(), staging);

                    currentVertexBuffer = sdlBuffer;
                },
                .Submit = []() {},
                .EndFrame = [this]() {
                    if (renderPass != nullptr) {
                        SDL_EndGPURenderPass(renderPass);
                        renderPass = nullptr;
                    }

                    if (commandBuffer != nullptr) {
                        if (!SDL_SubmitGPUCommandBuffer(commandBuffer)) {
                            SDL_Log("SubmitGPUCommandBuffer failed: %s", SDL_GetError());
                        }
                        commandBuffer = nullptr;
                    }

                    swapchainTexture = nullptr;
                }
        };
    }

    Rockit::Renderer::TextureHandle SDLGPURenderer::CreateTexture(TextureDescription description) {
        SDL_GPUTexture *textureHandle = nullptr;
        SDL_GPUTextureType type = SDL_GPU_TEXTURETYPE_2D;
        SDL_GPUTextureFormat internalFormat = SDL_GPU_TEXTUREFORMAT_INVALID;
        SDL_GPUTextureUsageFlags usageFlags = SDL_GPU_TEXTUREUSAGE_SAMPLER;

        auto newFormat = description.format;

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
                internalFormat = SDL_GPU_TEXTUREFORMAT_R8_UINT;
                break;
            case Texture::Format::R32F:
                internalFormat = SDL_GPU_TEXTUREFORMAT_R32_FLOAT;
                break;
            case Texture::Format::RGB8U:
                internalFormat = SDL_GPU_TEXTUREFORMAT_INVALID;
                break;
            case Texture::Format::RGB8S:
                internalFormat = SDL_GPU_TEXTUREFORMAT_INVALID;
                break;
            case Texture::Format::RGBA8U:
                internalFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UINT;
                break;
            case Texture::Format::RGBA8S:
                internalFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_INT;
                break;
            case Texture::Format::RGBA32F:
                internalFormat = SDL_GPU_TEXTUREFORMAT_R32G32B32A32_FLOAT;
                break;
            case Texture::Format::SRGB8:
                internalFormat = SDL_GPU_TEXTUREFORMAT_INVALID;
                break;
            case Texture::Format::SRGBA8:
                internalFormat = SDL_GPU_TEXTUREFORMAT_R8G8B8A8_UNORM_SRGB;
                break;
            default:
                // invalid format
                break;
        }

        if(newFormat != Texture::Format::None)
        {
            const SDL_GPUTextureCreateInfo textureCreateInfo = {
                .type = type,
                .format = internalFormat,
                .usage = usageFlags,
                .width = static_cast<uint32_t>(description.width),
                .height = static_cast<uint32_t>(description.height),
                .num_levels =  1
            };

            SDL_GPUTexture * newTexture = SDL_CreateGPUTexture(devicePtr.Get(), &textureCreateInfo);
            return { .handle = (uintptr_t)newTexture };
        }
        return {.handle = 0};
    }
    Rockit::Renderer::ShaderHandle SDLGPURenderer::CreateShader(ShaderDescription description) {
        char fullPath[256];
        const char *entrypoint;
        SDL_GPUDevice *gpuDevice = devicePtr.Get();

        // Auto-detect the shader stage from the file name for convenience
        SDL_ShaderCross_ShaderStage vertexStage;
        SDL_ShaderCross_ShaderStage fragmentStage;

        SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(gpuDevice);
        SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;

        SDL_ShaderCross_HLSL_Info vertexInfo = {
                .source = description.vertexShader.source,
                .entrypoint = "vs_main",
                .include_dir = nullptr,
                .defines = nullptr,
                .shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX,
                .enable_debug = true,
                .name = description.name,
                .props = 0
        };
        SDL_ShaderCross_HLSL_Info fragmentInfo = {
                .source = description.fragmentShader.source,
                .entrypoint = "fs_main",
                .include_dir = nullptr,
                .defines = nullptr,
                .shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT,
                .enable_debug = true,
                .name = description.name,
                .props = 0
        };
        SDL_ShaderCross_GraphicsShaderMetadata metadata = { 0 };

        SDL_Log("Formats: %i\n", backendFormats);

        if(backendFormats & SDL_GPU_SHADERFORMAT_SPIRV) {
            SDL_Log("Supports SPIRV\n");
        }
        if(backendFormats & SDL_GPU_SHADERFORMAT_METALLIB) {
            SDL_Log("Supports Metal Lib\n");
        }
        if(backendFormats & SDL_GPU_SHADERFORMAT_MSL) {
            SDL_Log("Supports MSL\n");
        }

        size_t vertex_spirv_size = 0;
        void* vertex_spirv_bytecode = SDL_ShaderCross_CompileSPIRVFromHLSL(&vertexInfo, &vertex_spirv_size);

        size_t fragment_spirv_size = 0;
        void* fragment_spirv_bytecode = SDL_ShaderCross_CompileSPIRVFromHLSL(&fragmentInfo, &fragment_spirv_size);

        if (!vertex_spirv_size || !vertex_spirv_size || vertex_spirv_size == 0 || fragment_spirv_size == 0) {
            SDL_Log("HLSL to SPIR-V compilation failed!\n%s", SDL_GetError());
        }

        // Vertex Shader
        SDL_ShaderCross_SPIRV_Info vertex_spirv_info = {
            .bytecode = static_cast<uint8_t *>(vertex_spirv_bytecode),
            .bytecode_size = vertex_spirv_size,
            .entrypoint = "vs_main",
            .shader_stage = SDL_SHADERCROSS_SHADERSTAGE_VERTEX,
            .enable_debug = true,
            .name = description.name,
        };

        SDL_ShaderCross_GraphicsShaderMetadata* vertex_metadata = SDL_ShaderCross_ReflectGraphicsSPIRV(vertex_spirv_info.bytecode, vertex_spirv_info.bytecode_size, 0);

        // Fragment Shader
        SDL_ShaderCross_SPIRV_Info fragment_spirv_info = {
            .bytecode = static_cast<uint8_t *>(fragment_spirv_bytecode),
            .bytecode_size = fragment_spirv_size,
            .entrypoint = "fs_main",
            .shader_stage = SDL_SHADERCROSS_SHADERSTAGE_FRAGMENT,
            .enable_debug = true,
            .name = description.name,
        };
        SDL_ShaderCross_GraphicsShaderMetadata* fragment_metadata = SDL_ShaderCross_ReflectGraphicsSPIRV(fragment_spirv_info.bytecode, fragment_spirv_info.bytecode_size, 0);

        SDL_GPUShader *vertexShader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(gpuDevice, &vertex_spirv_info, vertex_metadata, 0);
        if (vertexShader == nullptr)
        {
            SDL_Log("Failed to create vertex shader! %s", SDL_GetError());
        }

        SDL_GPUShader* fragmentShader = SDL_ShaderCross_CompileGraphicsShaderFromSPIRV(gpuDevice, &fragment_spirv_info, fragment_metadata, 0);
        if (fragmentShader == nullptr)
        {
            SDL_Log("Failed to create fragment shader! %s", SDL_GetError());
        }

        auto shader = ShaderHandle{
            .programHandle = 0,
            .vertexStage = reinterpret_cast<uintptr_t>(vertexShader),
            .fragmentStage = reinterpret_cast<uintptr_t>(fragmentShader)
        };

        shaderDescriptions[shader.programHandle] = description;

        return shader;
    }

    void SDLGPURenderer::DestroyShader(ShaderHandle shader) {
        if (shader.vertexStage) {
            SDL_ReleaseGPUShader(devicePtr.Get(), reinterpret_cast<SDL_GPUShader*>(shader.vertexStage));
        }
        if (shader.fragmentStage) {
            SDL_ReleaseGPUShader(devicePtr.Get(), reinterpret_cast<SDL_GPUShader*>(shader.fragmentStage));
        }
        shaderDescriptions.erase(shader.programHandle);
    }

    // uint32_t get_attribute_size(Renderer::AttributeFormat attribute)
    // {
    //     switch (attribute) {
    //         case Renderer::AttributeFormat::Vec2: return 2;
    //         case Renderer::AttributeFormat::Vec3: return 3;
    //         case Renderer::AttributeFormat::Uv2: return 2;
    //         case Renderer::AttributeFormat::Color: return 4;
    //         case Renderer::AttributeFormat::None:
    //         default: return 0; break;
    //     }
    // }
    // uint32_t get_attribute_size(AttributeFormat attribute)
    //     {
    //         switch (attribute) {
    //             case AttributeFormat::Vec2: return sizeof(Float2);
    //             case AttributeFormat::Vec3: return sizeof(Float3);
    //             case AttributeFormat::Uv2: return sizeof(Float2);
    //             case AttributeFormat::Color: return sizeof(UByte4);
    //             case AttributeFormat::None:
    //             default: return 0; break;
    //         }
    //     }

    Rockit::Renderer::PipelineHandle SDLGPURenderer::CreatePipeline(PipelineDescription pipeline) {
        auto platformWindow = dynamic_cast<SDL2Window*>(windowPtr.Get());

        // Create the pipelines
        SDL_GPUTextureFormat windowFormat = SDL_GetGPUSwapchainTextureFormat(devicePtr.Get(), platformWindow->windowPtr);
        SDL_GPUColorTargetDescription colorTargetDescriptions[] = {
                {
                    .format = windowFormat,
                    .blend_state = {
                        .enable_blend = true,
                        .src_color_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
                        .dst_color_blendfactor = SDL_GPU_BLENDFACTOR_ONE_MINUS_SRC_ALPHA,
                        .src_alpha_blendfactor = SDL_GPU_BLENDFACTOR_SRC_ALPHA,
                    }
                }
        };

        SDL_GPUVertexAttribute *vertexAttributes = new SDL_GPUVertexAttribute[pipeline.bindings.attributeCount];
        uint32_t offset = 0;
        for(int attrIndex = 0; attrIndex < pipeline.bindings.attributeCount; attrIndex++) {
            auto &attributeDescription = pipeline.bindings.attributes[attrIndex];

            auto attributeSize = get_attribute_size_in_bytes(attributeDescription.format);
            Platform::LogInfo("SDL Renderer", "Attribute %d: %d bytes offset, size %d", attrIndex, offset, attributeSize);

            vertexAttributes[attrIndex].location = attrIndex;
            vertexAttributes[attrIndex].format = get_attribute_format(attributeDescription.format);
            vertexAttributes[attrIndex].offset = offset;
            vertexAttributes[attrIndex].buffer_slot = 0;

            offset += attributeSize;
        }

        // auto stride = calculate_stride(pipeline.bindings.attributeCount, pipeline.bindings.attributes);
        SDL_GPUVertexBufferDescription vertexBufferDescriptions[] = {
                {
                        .slot = 0,
                        .pitch = offset, //stride,
                        .input_rate = SDL_GPU_VERTEXINPUTRATE_VERTEX,
                        .instance_step_rate = 0
                }
        };
        Platform::LogInfo("SDL Renderer", "Stride %d bytes, Attribute Count %d", offset, pipeline.bindings.attributeCount);

        SDL_GPUPrimitiveType primitiveType = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
        switch (pipeline.primitiveType) {
            case PrimitiveType::PointList:
                primitiveType = SDL_GPU_PRIMITIVETYPE_POINTLIST;
                break;
            case PrimitiveType::LineList:
                primitiveType = SDL_GPU_PRIMITIVETYPE_LINELIST;
                break;
            case PrimitiveType::LineStrip:
                primitiveType = SDL_GPU_PRIMITIVETYPE_LINESTRIP;
                break;
            case PrimitiveType::TriangleList:
                primitiveType = SDL_GPU_PRIMITIVETYPE_TRIANGLELIST;
                break;
            case PrimitiveType::TriangleStrip:
                primitiveType = SDL_GPU_PRIMITIVETYPE_TRIANGLESTRIP;
                break;
        }

        SDL_GPUGraphicsPipelineCreateInfo pipelineCreateInfo = {
            // This is set up to match the vertex shader layout!
            .vertex_shader = reinterpret_cast<SDL_GPUShader *>(pipeline.shader.vertexStage),
            .fragment_shader = reinterpret_cast<SDL_GPUShader *>(pipeline.shader.fragmentStage),
            .vertex_input_state = (SDL_GPUVertexInputState){
                    .vertex_buffer_descriptions = vertexBufferDescriptions,
                    .num_vertex_buffers = 1,
                    .vertex_attributes = vertexAttributes,
                    .num_vertex_attributes = (uint32_t)pipeline.bindings.attributeCount,
            },
            .primitive_type = primitiveType,
            .rasterizer_state = (SDL_GPURasterizerState){
                    .fill_mode = SDL_GPU_FILLMODE_FILL,
                    .cull_mode = SDL_GPU_CULLMODE_NONE,
                    .front_face = SDL_GPU_FRONTFACE_COUNTER_CLOCKWISE,
                    .depth_bias_constant_factor = 0,
                    .depth_bias_clamp = 0,
                    .depth_bias_slope_factor = 0,
                    .enable_depth_bias = false,
                    .enable_depth_clip = false,
            },
            .multisample_state = (SDL_GPUMultisampleState){
                    .sample_count = SDL_GPU_SAMPLECOUNT_1,
                    .sample_mask = 0,
                    .enable_mask = false,
                    .enable_alpha_to_coverage = false,
            },
            .depth_stencil_state = (SDL_GPUDepthStencilState){
                    .compare_op = SDL_GPU_COMPAREOP_ALWAYS,
                    .back_stencil_state = {},
                    .front_stencil_state = {},
                    .compare_mask = 0,
                    .write_mask = 0,
                    .enable_depth_test = false,
                    .enable_depth_write = false,
                    .enable_stencil_test = false,
            },
            .target_info = {
                    .color_target_descriptions = colorTargetDescriptions,
                    .num_color_targets = 1,
                    .depth_stencil_format = SDL_GPU_TEXTUREFORMAT_INVALID,
                    .has_depth_stencil_target = false,
            }
        };

        // Validate shaders
        if (pipeline.shader.vertexStage == 0 || pipeline.shader.fragmentStage == 0) {
            SDL_Log("Failed to create pipeline: invalid shader stages");
            return { .handle = 0 };
        }

        SDL_GPUGraphicsPipeline *sdlPipeline = SDL_CreateGPUGraphicsPipeline(devicePtr.Get(), &pipelineCreateInfo);
        if (sdlPipeline == nullptr)
        {
            SDL_Log("Failed to create pipeline! %s", SDL_GetError());
        }
        return {.handle = (uintptr_t) sdlPipeline};
    }

    // SDL GPU buffer management
    Rockit::Renderer::BufferHandle SDLGPURenderer::CreateBuffer(BufferDescription description) {
        SDL_GPUBufferCreateInfo info = { 0 };
        info.usage = (description.type == BufferType::Vertex) ? SDL_GPU_BUFFERUSAGE_VERTEX : SDL_GPU_BUFFERUSAGE_INDEX;
        Uint32 requested = description.size;
        // Avoid zero-sized buffers; pick a reasonable default capacity
        info.size = requested > 0 ? requested : (1u << 20); // 1 MB
        SDL_GPUBuffer* buffer = SDL_CreateGPUBuffer(devicePtr.Get(), &info);
        if (buffer == nullptr) {
            SDL_Log("SDL_CreateGPUBuffer failed: %s", SDL_GetError());
            return { .handle = 0 };
        }
        return { .handle = (uintptr_t) buffer, .array_handle = 0, .size = info.size, .type = description.type };
    }
    void SDLGPURenderer::DestroyBuffer(BufferHandle buffer) {
        if (buffer.handle) {
            SDL_ReleaseGPUBuffer(devicePtr.Get(), reinterpret_cast<SDL_GPUBuffer*>(buffer.handle));
        }
    }

    // Not implemented yet, rely on pipeline reflection later
    Rockit::Renderer::ShaderUniformHandle SDLGPURenderer::FindShaderUniform(ShaderHandle shader, std::string uniformName) { return {0}; }
    Rockit::Renderer::ShaderAttributeHandle SDLGPURenderer::FindShaderAttribute(ShaderHandle shader, std::string attributeName) { return {0}; }
}
#include <cstdio>
#include <filesystem>
#include <rockit/core/application.h>

#define CUTE_PNG_IMPLEMENTATION
#include <cute_png.h>
#include "rockit/platform/platform.h"
#include <rockit/graphics/renderer_cmds.h>
#include "drawing.h"
#include "shaders.h"

#define ROCKIT_EXTERN extern "C"

using namespace Rockit;

using Vec3Array = Rockit::MutableArray<Vec3>;

struct gameState {
    Renderer::CommandBuffer commandBuffer;
    Renderer::ShaderHandle defaultShader;
    Renderer::ShaderHandle defaultShaderNoTex;
    Renderer::BufferHandle vertexBuffer;
    Renderer::BufferHandle uvBuffer;
    Renderer::TextureHandle textureHandle;
    Renderer::TextureHandle spookyGirl;

    Renderer::BufferHandle objTestBuffer;

    DrawArray drawArray;
    Vec3Array objVertices;
    uint32_t framesSinceReset = 0;
    Vec2 location = {0.0f, 0.0f};
    Vec2 endA = {-30.0f, 0.0f};
    Vec2 endB = { 30.0f, 0.0f};
    bool shouldMoveBackwards = false;
//    World world;
};

extern "C" int init(void* game_state) {
    gameState* state = new (game_state) gameState();

    Platform::LogInfo("Game", "Loaded plugin");

    auto instance = Application::GetApplicationInstance();
    auto renderer = instance->GetRenderer();

    state->defaultShader = renderer->CreateShader({
        .vertexShader = { .source = vertShaderSource },
        .fragmentShader = { .source = fragShaderSource },
        .uniforms = {
            {.name = "aPos", .size = sizeof(Vec3)},
        }
    });

    state->defaultShaderNoTex = renderer->CreateShader({
          .vertexShader = { .source = vertShaderSourceNoTex },
          .fragmentShader = { .source = fragShaderSourceNoTex },
          .uniforms = {
                  {.name = "aPos", .size = sizeof(Vec3)},
          }
    });

    state->vertexBuffer = renderer->CreateBuffer({
        .format = Renderer::VertexType::Float32,
        .type = Rockit::Renderer::BufferType::Vertex,
        .size = static_cast<uint32_t>(sizeof(DrawingElement) * state->drawArray.size()),
        .data = static_cast<void *>(&state->drawArray[0]),
    });

    state->objTestBuffer = renderer->CreateBuffer({
         .format = Renderer::VertexType::Float32,
         .type = Rockit::Renderer::BufferType::Vertex,
         .size = static_cast<uint32_t>(sizeof(DrawingElement) * state->objVertices.Count()),
         .data = static_cast<void *>(&state->objVertices[0]),
     });

    auto working_dir = std::filesystem::current_path();
    Platform::LogInfo("Demo", "Working dir: %s", working_dir.c_str());
    auto sprite = cp_load_png("assets/Spooky_Bits.png");
    if(sprite.pix == nullptr) {
        Platform::LogError("Demo", "Failed to load sprite");
    }

    auto spookyGirlSprite = cp_load_png("assets/witch.png");
    if(spookyGirlSprite.pix == nullptr) {
        Platform::LogError("Demo", "Failed to load sprite");
    }

    state->textureHandle = renderer->CreateTexture({
                                                          .width = static_cast<uint64_t>(sprite.w),
                                                          .height = static_cast<uint64_t>(sprite.h),
                                                          .format = Texture::Format::RGBA8U,
                                                          .pixels = reinterpret_cast<uint8_t*>(sprite.pix)
                                                  });
    state->spookyGirl = renderer->CreateTexture({
                                                       .width = static_cast<uint64_t>(spookyGirlSprite.w),
                                                       .height = static_cast<uint64_t>(spookyGirlSprite.h),
                                                       .format = Texture::Format::RGBA8U,
                                                       .pixels = reinterpret_cast<uint8_t*>(spookyGirlSprite.pix)
                                               });

    state->commandBuffer = renderer->CreateCommandBuffer();

    Platform::LogInfo("", "sizeof RendererCommands: %d", sizeof(RendererCommands));
    Platform::LogInfo("", "sizeof RendererCommand_BeginFrame: %d", sizeof(RendererCommand_BeginFrame));

    return 1;
}

ROCKIT_EXTERN int update(void* game_state) {
//    printf("Update\n");
    return 0;
}

ROCKIT_EXTERN int render(void* game_state) {
    auto instance = Application::GetApplicationInstance();
    auto renderer = instance->GetRenderer();
    auto renderer2d = instance->GetRenderer2D();

    if(game_state == nullptr) {
        Platform::LogError("Game", "State is null");
    }
    gameState& state = *(gameState*) game_state;

    auto model = Mat4(1.0f);
    model = model.Rotate(-55.0f, Vec3{1.0f, 0.0f, 0.0f});

    auto view = Mat4(1.0f);
    // note that we're translating the scene in the reverse direction of where we want to move
    view = view.Translate(Vec3{0.0f, 0.0f, -3.0f});

    auto projection = Mat4::ProjectPerspective(45.0f, 1280.0f / 720.0f, 0.1f, 100.0f);

    auto stepSize = M_PI / 180.0;
    auto radius = 0.25;
    auto speed = 45.0;

    auto time = Platform::Time();

    auto time_mod = time * speed;
    float xOffset = radius * sin(time_mod * stepSize);
    float yOffset = radius * cos(time_mod * stepSize);

    float xSpookyOffset = radius * sin(time_mod * stepSize) + 0.5f;
    float ySpookyOffset = radius * cos(time_mod * stepSize) + 0.5f;

    auto &location = state.location;

    float scale = abs(sin(time_mod / 32.0f));

//    renderer2d->BeginFrame();
//    renderer2d->DrawClear();
//    renderer2d->DrawTexturedQuad(
//                     {-0.75f  + state.location.x,  -0.5f + state.location.y},
//                     {-0.5f   + state.location.x,  -0.5f + state.location.y},
//                     {-0.5f   + state.location.x, -0.75f + state.location.y},
//                     {-0.75f  + state.location.x, -0.75f + state.location.y},
//                     0.0f, state.textureHandle);
//
//    auto bitsEnd = renderer2d->DrawTexturedQuad(
//                                    { -scale,scale },
//                                    {scale, scale },
//                                    {scale, -scale },
//                                    {-scale, -scale },
//                                    0.0f, state.textureHandle);
//
    const float xSpookyGirlSize = 0.714f;
    const float ySpookyGirlSize = 2.0f;
//    auto spookyGirlEnd = renderer2d->DrawTexturedQuad(
//                                          {                     xSpookyOffset, ySpookyOffset},
//                                          { xSpookyGirlSize   + xSpookyOffset, ySpookyOffset},
//                                          { xSpookyGirlSize   + xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                                          {                     xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                                          0.0f, state.spookyGirl);
//    auto spookyGirlSize = spookyGirlEnd - bitsEnd;

    renderer->ResetCommandBuffer(state.commandBuffer);
    renderer->UpdateBuffer(
            state.commandBuffer,
            state.vertexBuffer,
            static_cast<uint32_t>(sizeof(DrawingElement) * state.drawArray.size()),
            static_cast<void *>(&state.drawArray[0]));

    renderer->UpdateBuffer(
            state.commandBuffer,
            state.objTestBuffer,
            static_cast<uint32_t>(state.objVertices.Count()),
            static_cast<void *>(&state.objVertices[0]));

    renderer->BeginFrame(state.commandBuffer);
    renderer->Bind(state.commandBuffer, {
            .vertexBuffers = { state.vertexBuffer },
            .textures = { state.textureHandle },
            .attributes = {
                    Renderer::Vec3,
                    Renderer::Uv2
            },
            .attributeCount = 2,
    });

    StaticArray attributes{
            Renderer::Vec3,
            Renderer::Uv2
    };
    renderer->SetPipeline(state.commandBuffer, {
            .shader = state.defaultShader,
            .blend = {
                    .enabled = true,
                    .operationRgb = Rockit::Renderer::Add,
                    .sourceRgb = Rockit::Renderer::SourceAlpha,
                    .destinationRgb = Rockit::Renderer::OneMinusSourceAlpha,
                    .operationAlpha = Rockit::Renderer::Add,
                    .sourceAlpha = Rockit::Renderer::One,
                    .destinationAlpha = Rockit::Renderer::OneMinusSourceAlpha
            },
    });
//    renderer->Draw(state.commandBuffer, 0, bitsEnd, 1);
//    renderer->Submit(state.commandBuffer);

    renderer->Bind(state.commandBuffer, {
            .vertexBuffers = { state.vertexBuffer },
            .textures = { state.spookyGirl },
            .attributes = {
                    { .elementType = Renderer::Vec3 },
                    { .elementType = Renderer::Uv2 }
            },
            .attributeCount = 2,
    });
    renderer->SetPipeline(state.commandBuffer, {
            .shader = state.defaultShader,
            .blend = {
                    .enabled = true,
                    .operationRgb = Rockit::Renderer::Add,

                    .sourceRgb = Rockit::Renderer::SourceAlpha,
                    .destinationRgb = Rockit::Renderer::OneMinusSourceAlpha,
                    .operationAlpha = Rockit::Renderer::Add,
                    .sourceAlpha = Rockit::Renderer::One,
                    .destinationAlpha = Rockit::Renderer::OneMinusSourceAlpha
            },
            .culling = Rockit::Renderer::NoCulling,
    });
//    renderer->Draw(state.commandBuffer, bitsEnd, spookyGirlSize, 1);
//    renderer2d->EndFrame({0});
//    renderer->Submit(state.commandBuffer);

    renderer->EndFrame(state.commandBuffer);

    renderer->ExecuteCommandBuffer(state.commandBuffer);
    return 0;
}

extern "C" int shutdown(void* game_state) {
    Platform::LogInfo("Game", "Unloaded plugin");
    return 0;
}
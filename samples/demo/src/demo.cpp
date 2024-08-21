#include <iostream>
#include <rockit/core/application.h>
#include <rockit/core/coroutine.h>
#include <rockit/core/pointer.h>
#include <rockit/core/array.h>
#include <rockit/platform/platform.h>
#include <rockit/core/actor.h>
#include <vector>
#include <filesystem>
#include <cmath>
#include "drawing.h"
#include "shaders.h"
#include "objfile.h"
#include "rockit/graphics/renderer_cmds.h"
#include "world.h"

#include <zero/zero_jobs.h>

#define CUTE_PNG_IMPLEMENTATION
#include <cute_png.h>
#include <tracy/Tracy.hpp>

using namespace Rockit;

//constexpr int32_t __hash_fnv1a(char const* s, std::size_t count)
//{
//    return ((count ? __hash(s, count - 1) : 2166136261) ^ s[count]) * 16777619;
//}

//constexpr size_t val_const{ 0xcbf29ce484222325 };
//constexpr size_t prime_const{ 0x100000001b3 };
//
//constexpr size_t Hash(const char* const str, const size_t value) noexcept
//{
//    return (str[0] == '\0') ? value : Hash(&str[1], (value ^ size_t(str[0])) * prime_const);
//}

constexpr size_t Hash(char const* s)
{
    size_t h = 0;
    while (*s)
    {
        h = h * 6364136223846793005ULL + *s + 0xda3e39cb94b95bdbULL;
        s++;
    }
    return h;
}

constexpr size_t kTestHash = Hash("testString");


int main(int argc, char **argv)
{
    std::thread threads[NumThreads];
    MutableArray<std::string> stringArray(10);
    stringArray.Add("This is a string from main");

    Platform::LogInfo("Main", "Called from main function");
    Platform::LogInfo("Main", "%s", stringArray[0].c_str());
    Platform::LogInfo("Main", "Hash of 'testString': %d", kTestHash); // 531760449

    class TestClass
    {
    public:
        TestClass()
        {
            Platform::LogInfo("TestClass", "TestClass ctor");
        }

        ~TestClass()
        {
            Platform::LogInfo("TestClass", "TestClass dtor");
        }
    };

    auto entrypoint = [stringArray](Coroutine &co, Coroutine::UserData userData) -> void *
    {
        TestClass testObj;
        Platform::LogInfo("Coroutine", "Called from within coroutine");
        Platform::LogInfo("Coroutine", "%s", stringArray[0].c_str());

        int i = 0;
        while (++i < 10)
        {
            Platform::LogInfo("Coroutine", ".");
            Scheduler::Wait(0.5);
        }
        return nullptr;
    };

    auto fiber2 = [](Coroutine &co, Coroutine::UserData userData) -> void *
    {
        Platform::LogInfo("Coroutine", "Called from fiber2");

        int i = 0;
        while (++i < 100)
        {
            Scheduler::Wait(0.5);
        }
        return nullptr;
    };

    auto fiber3 = [](Coroutine &co, Coroutine::UserData userData) -> void *
    {
        Platform::LogInfo("Coroutine", "Called from fiber3");

        int i = 0;
        while (++i < 50)
        {
            Scheduler::Wait(0.5);
        }
        return nullptr;
    };

    threads[0] = std::thread();

    double globalTimer = 0.0;
    double timer = 0.0;
    auto testActor = MakeSharedPointer<Actor>();

    int count = 0;

//    struct Player {
//
//    } player;

    struct {
        Renderer::CommandBuffer commandBuffer;
        Renderer::ShaderHandle defaultShader;
        Renderer::ShaderHandle defaultShaderNoTex;
        Renderer::BufferHandle vertexBuffer;
        Renderer::BufferHandle uvBuffer;
        Renderer::TextureHandle textureHandle;
        Renderer::TextureHandle spookyGirl;

        Renderer::BufferHandle objTestBuffer;

        Rockit::DrawArray drawArray;
        Vec3Array objVertices;
        uint32_t framesSinceReset = 0;
        Rockit::Vec2 location = {0.0f, 0.0f};
        Rockit::Vec2 endA = {-30.0f, 0.0f};
        Rockit::Vec2 endB = { 30.0f, 0.0f};
        bool shouldMoveBackwards = false;
        World world;
    } state;

    testActor->AddBehaviour({
        .onUpdate = [&timer, &globalTimer, &count, &state](double deltaTime){
            timer += deltaTime;
            globalTimer += deltaTime;

            if(timer >= 1.0)
            {
                Platform::LogInfo("Application", "timer: %fs, fps: %i", timer, state.framesSinceReset);

                state.framesSinceReset = 0;

                state.shouldMoveBackwards = !state.shouldMoveBackwards;

//                if (coroutine.IsRunning())
//                {
//                    coroutine.Resume(nullptr);
//                    fflush(nullptr);
//
//                    if(++count > 3) {
//                        coroutine.Cancel();
//                    }
//                }
                timer -= 1.0;
                if(timer >= 60.0)
                {
                    Platform::LogInfo("Application", "Timer out of sync at %fs, recalibrating", timer);
                    timer = 0.0f;
                }
            }
        }
    });

    Scheduler scheduler;
    Application application({
        .name = "Rockit Demo",
        .width = 1280,
        .height = 720,
        .onLoad = [&state] {
            auto instance = Application::GetApplicationInstance();
            auto renderer = instance->GetRenderer();

            LoadObjFile("assets/just-a-girl.obj", state.objVertices);

            state.defaultShader = renderer->CreateShader({
                .vertexShader = { .source = vertShaderSource },
                .fragmentShader = { .source = fragShaderSource },
                .uniforms = {
                        {.name = "aPos", .size = sizeof(Rockit::Vec3)},
                }
            });

            state.defaultShaderNoTex = renderer->CreateShader({
                .vertexShader = { .source = vertShaderSourceNoTex },
                .fragmentShader = { .source = fragShaderSourceNoTex },
                .uniforms = {
                        {.name = "aPos", .size = sizeof(Rockit::Vec3)},
                }
            });

            state.vertexBuffer = renderer->CreateBuffer({
                .type = Renderer::VertexType::Float32,
                .size = static_cast<uint32_t>(sizeof(Rockit::DrawingElement) * state.drawArray.size()),
                .data = static_cast<void *>(&state.drawArray[0]),
            });

            state.objTestBuffer = renderer->CreateBuffer({
                .type = Renderer::VertexType::Float32,
                .size = static_cast<uint32_t>(sizeof(Rockit::DrawingElement) * state.objVertices.Count()),
                .data = static_cast<void *>(&state.objVertices[0]),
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

            state.textureHandle = renderer->CreateTexture({
                .width = static_cast<uint64_t>(sprite.w),
                .height = static_cast<uint64_t>(sprite.h),
                .format = Texture::Format::RGBA8U,
                .pixels = reinterpret_cast<uint8_t*>(sprite.pix)
            });
            state.spookyGirl = renderer->CreateTexture({
                .width = static_cast<uint64_t>(spookyGirlSprite.w),
                .height = static_cast<uint64_t>(spookyGirlSprite.h),
                .format = Texture::Format::RGBA8U,
                .pixels = reinterpret_cast<uint8_t*>(spookyGirlSprite.pix)
            });

            state.commandBuffer = renderer->CreateCommandBuffer();

            Platform::LogInfo("", "sizeof RendererCommands: %d", sizeof(RendererCommands));
            Platform::LogInfo("", "sizeof RendererCommand_BeginFrame: %d", sizeof(RendererCommand_BeginFrame));

        },
        .onStart = [&scheduler, &entrypoint, &fiber2, &fiber3, &state, &testActor] {
            scheduler.Create("Main", entrypoint, nullptr);
            scheduler.Create("Fiber 2", fiber2, nullptr);
            scheduler.Create("Fiber 3", fiber3, nullptr);
            state.world.AddActor(testActor);
        },
        .onUpdate = [&scheduler, &state](double deltaTime)
        {
            const double currentTime = Platform::Time();
            scheduler.Run(currentTime);
//            testActor.Update(deltaTime);
            state.world.UpdateActors(deltaTime);
        },
        .onDisplaySwap = [&state](double deltaTime)
        {
            auto instance = Application::GetApplicationInstance();
            auto renderer = instance->GetRenderer();
            auto r2d = instance->GetRenderer2D();

            auto model = Mat4(1.0f);
            model = model.Rotate(-55.0f, Rockit::Vec3{1.0f, 0.0f, 0.0f});

            auto view = Mat4(1.0f);
            // note that we're translating the scene in the reverse direction of where we want to move
            view = view.Translate(Rockit::Vec3{0.0f, 0.0f, -3.0f});

            auto projection = Mat4::ProjectPerspective(45.0f, 1280.0f / 720.0f, 0.1f, 100.0f);

            auto stepSize = M_PI / 180.0;
            auto radius = 0.25;
            auto speed = 15.0;

            auto time = Platform::Time();
//            auto time_mod = fmod(time, 1.0f);
            auto time_mod = time * speed;
            float xOffset = radius * sin(time_mod * stepSize);
            float yOffset = radius * cos(time_mod * stepSize);

            float xSpookyOffset = radius * sin(time_mod * stepSize) + 0.5f;
            float ySpookyOffset = radius * cos(time_mod * stepSize) + 0.5f;

            auto &location = state.location;

            if(state.shouldMoveBackwards) {
                location = Lerp(location, Vec2{-0.5, 0}, 0.01);
//                location.x -= time_mod/1000.0f; //0.001f;
            } else {
                location = Lerp(location, Vec2{ 0.5, 0}, 0.01);
//                location.x += time_mod/1000.0f; //0.001f;
            }

            r2d->BeginFrame();
            r2d->DrawClear();
            r2d->DrawTriangle2d(
                           {location.x - 0.5f, -0.5f},
                           {location.x + 0.5f, -0.5f},
                           {location.x,  0.5f}, 0.0f);
            float scale = 1.0f;
            r2d->DrawTexturedQuad(
                       {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
                       {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
                       {-1.0f * scale + xOffset,  -1.0f * scale + yOffset},
                       {-1.0f * scale + xOffset,  -1.0f * scale + yOffset}, 0.0f,
                             state.textureHandle);

            r2d->DrawTexturedQuad(
                       {-0.75f  + location.x,  -0.5f + location.y},
                       {-0.5f   + location.x,  -0.5f + location.y},
                       {-0.5f   + location.x, -0.75f + location.y},
                       {-0.75f  + location.x, -0.75f + location.y},
                       0.0f, state.textureHandle);

//            auto bitsEnd = r2d->DrawTexturedQuad(
//                       { -scale,scale },
//                       {scale, scale },
//                       {scale, -scale },
//                       {-scale, -scale },
//                       0.0f, state.textureHandle);
//
//            const float xSpookyGirlSize = 0.714f;
//            const float ySpookyGirlSize = 2.0f;
//            auto spookyGirlEnd = r2d->DrawTexturedQuad(
//                     {                     xSpookyOffset, ySpookyOffset},
//                     { xSpookyGirlSize   + xSpookyOffset, ySpookyOffset},
//                     { xSpookyGirlSize   + xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                     {                     xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                     0.0f, state.spookyGirl);
//            auto spookyGirlSize = spookyGirlEnd - bitsEnd;
//
//            renderer->ResetCommandBuffer(state.commandBuffer);
//            renderer->UpdateBuffer(
//                    state.commandBuffer,
//                    state.vertexBuffer,
//                    static_cast<uint32_t>(sizeof(DrawingElement) * state.drawArray.size()),
//                    static_cast<void *>(&state.drawArray[0]));
//
//            renderer->UpdateBuffer(
//                    state.commandBuffer,
//                    state.objTestBuffer,
//                    static_cast<uint32_t>(state.objVertices.Count()),
//                    static_cast<void *>(&state.objVertices[0]));
//
//            renderer->BeginFrame(state.commandBuffer);
//            renderer->Bind(state.commandBuffer, {
//                .vertexBuffers = { state.vertexBuffer },
//                .textures = { state.textureHandle },
//                .elementSize = 5 * sizeof(float),
//                .elementType = Rockit::Renderer::Vec3_Uv2,
//            });
//            renderer->SetPipeline(state.commandBuffer, {
//                .shader = state.defaultShader,
//                .blend = {
//                        .enabled = true,
//                        .operationRgb = Rockit::Renderer::Add,
//                        .sourceRgb = Rockit::Renderer::SourceAlpha,
//                        .destinationRgb = Rockit::Renderer::OneMinusSourceAlpha,
//                        .operationAlpha = Rockit::Renderer::Add,
//                        .sourceAlpha = Rockit::Renderer::One,
//                        .destinationAlpha = Rockit::Renderer::OneMinusSourceAlpha
//                },
//            });
//            renderer->Draw(state.commandBuffer, 0, bitsEnd, 1);
//            renderer->Submit(state.commandBuffer);
//
//            renderer->Bind(state.commandBuffer, {
//                .vertexBuffers = { state.vertexBuffer },
//                .textures = { state.spookyGirl },
//                .elementSize = 5 * sizeof(float),
//                .elementType = Rockit::Renderer::Vec3_Uv2,
//           });
//            renderer->SetPipeline(state.commandBuffer, {
//                .shader = state.defaultShader,
//                .blend = {
//                        .enabled = true,
//                        .operationRgb = Rockit::Renderer::Add,
//                        .sourceRgb = Rockit::Renderer::SourceAlpha,
//                        .destinationRgb = Rockit::Renderer::OneMinusSourceAlpha,
//                        .operationAlpha = Rockit::Renderer::Add,
//                        .sourceAlpha = Rockit::Renderer::One,
//                        .destinationAlpha = Rockit::Renderer::OneMinusSourceAlpha
//                },
//                .culling = Rockit::Renderer::NoCulling,
//            });
//            renderer->Draw(state.commandBuffer, bitsEnd, spookyGirlSize, 1);
//            renderer->Submit(state.commandBuffer);
//
////            // Draw objFile
////            renderer->Bind(state.commandBuffer, {
////                .vertexBuffers = { state.objTestBuffer },
////                .textures = { 0 },
////                .elementType = Rockit::Renderer::Vec3_Uv2,
////                .elementSize = 3 * sizeof(float),
////            });
////            renderer->SetPipeline(state.commandBuffer, { .shader = state.defaultShaderNoTex });
////            renderer->Draw(state.commandBuffer, 0, state.objVertices.Count()/3, 1);
////            renderer->Submit(state.commandBuffer);
//
//            renderer->EndFrame(state.commandBuffer);
//
            r2d->EndFrame(state.textureHandle);
//

//            renderer->ExecuteCommandBuffer(state.commandBuffer);
            state.framesSinceReset++;
        }
    });

    application.Run();

    return 0;
}

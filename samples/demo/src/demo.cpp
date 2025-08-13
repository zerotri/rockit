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
#include "rockit/graphics/renderer_cmds.h"
#include "rockit/graphics/resourcemanager.h"

#include "r2.hpp"

#include "debug_draw.h"

#include <zero/zero_jobs.h>

#include <cute_png.h>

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
        ZoneScopedNC("Coroutine", 0x8470ff);
        TestClass testObj;
        Platform::LogInfo("Coroutine", "Called from within coroutine");
        Platform::LogInfo("Coroutine", "%s", stringArray[0].c_str());

        int i = 0;
        while (++i < 10000)
        {
            Platform::LogInfo("Coroutine", ".");
            Scheduler::Wait(0.5);
        }
        return nullptr;
    };

    threads[0] = std::thread();

    double globalTimer = 0.0;
    double timer = 0.0;
    Actor testActor;

    int count = 0;

    std::string this_is_a_string = "hello"
                                   ""
                                   "world";

    struct {
        Renderer::CommandBuffer commandBuffer;
        Renderer::ShaderHandle defaultShader;
        Renderer::BufferHandle vertexBuffer;
        Renderer::BufferHandle uvBuffer;
        Renderer::TextureHandle textureHandle;
        Renderer::TextureHandle spookyGirl;
        ::DrawArray drawArray;
        uint32_t framesSinceReset = 0;
        Vec2 location = {0.0f, 0.0f};
        bool shouldMoveBackwards = false;
        SharedPointer<DebugDraw> debugRenderer;
    } state;

    testActor.AddBehaviour({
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
            auto resources = instance->GetResourceManager();

            state.debugRenderer = MakeSharedPointer<DebugDraw>(renderer, resources);

            std::vector<Renderer::ShaderUniformDescription> uniforms{
                    {.name = "aPos", .size = sizeof(Vec3)},
                    {.name = "aTexCoords", .size = sizeof(Float2)},
                    {.name = "aVertexColor", .size = sizeof(Float4)},
            };

            std::vector<Renderer::ShaderUniformDescription> uniformsNoTex{
                    {.name = "aPos", .size = sizeof(Vec3)},
                    {.name = "aVertexColor", .size = sizeof(Float4)},
            };

            auto nullHandle = Renderer::ShaderHandle{0};

            state.defaultShader = resources->loadShaderByName("default", uniforms).value_or(nullHandle);
        //    auto defaultShaderNoTex = resources->loadShaderByName("defaultNoTexture", uniformsNoTex).value_or(nullHandle);

        //    state.defaultShader = renderer->CreateShader({
        //        .name = "default shader",
        //        .vertexShader = { .source = vertShaderSource },
        //        .fragmentShader = { .source = fragShaderSource },
        //        .uniforms = {
        //                {.name = "aPos", .size = sizeof(Vec3), .type = Rockit::Renderer::Format::Float3},
        //        },
        //        .uniformCount = 1
        //    });

            state.vertexBuffer = renderer->CreateBuffer({
                .format = Renderer::VertexType::Float32,
                .type = Rockit::Renderer::BufferType::Vertex,
                .size = static_cast<uint32_t>(sizeof(::DrawingElement) * state.drawArray.size()),
                .data = static_cast<void *>(&state.drawArray[0]),
            });

            state.textureHandle = resources->loadTextureFromFile("assets/Spooky_Bits.png").value();
            state.spookyGirl = resources->loadTextureFromFile("assets/witch.png").value();

            state.commandBuffer = renderer->CreateCommandBuffer();

            Platform::LogInfo("", "sizeof RendererCommands: %d", sizeof(RendererCommands));
            Platform::LogInfo("", "sizeof RendererCommand_BeginFrame: %d", sizeof(RendererCommand_BeginFrame));
            Platform::SetLogLevel(Rockit::Platform::LogLevel::Info);

        },
        .onStart = [&scheduler, &entrypoint] {
            scheduler.Create("", entrypoint, nullptr);
        },
        .onUpdate = [&testActor, &scheduler](double deltaTime)
        {
            const double currentTime = Platform::Time();
            scheduler.Run(currentTime);
            testActor.Update(deltaTime);
        },
        .onDisplaySwap = [&state](double deltaTime)
        {
            auto instance = Application::GetApplicationInstance();
            auto renderer = instance->GetRenderer();
            auto r2d = instance->GetRenderer2D();
            r2d->ResetFrame();
            auto &debugDraw = *state.debugRenderer;

            debugDraw.begin();

            // debugDraw.drawLine(32, 32, 64, 96, DebugDraw::FColor{1.0f, 0.0f, 1.0f, 1.0f});
            // debugDraw.drawLine(32, 64, 32, 96, DebugDraw::FColor{1.0f, 1.0f, 1.0f, 1.0f});

            auto alpha = 0.3f;

            debugDraw.drawLine(32, 32, 32, 64, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha});
            debugDraw.drawLine(32, 64, 96, 64, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha});
            debugDraw.drawLine(96, 64, 96, 32, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha});
            debugDraw.drawLine(96, 32, 32, 32, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha});

            //debugDraw.drawArc(100, 100, 50, 30.0f, 105.0f, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha}, false, 40, 12.0f);
            debugDraw.drawRoundedRect(100, 100, 50, 50, 10, DebugDraw::FColor{1.0f, 1.0f, 1.0f, alpha}, true, 40, 12.0f);

            debugDraw.end();
//
//             auto stepSize = M_PI / 180.0;
//             auto radius = 0.25;
//             auto speed = 15.0;
//
//             auto time = Platform::Time();
// //            auto time_mod = fmod(time, 1.0f);
//             auto time_mod = time * speed;
//             float xOffset = radius * sin(time_mod * stepSize);
//             float yOffset = radius * cos(time_mod * stepSize);
//
//             float xSpookyOffset = radius * sin(time_mod * stepSize) + 0.5f;
//             float ySpookyOffset = radius * cos(time_mod * stepSize) + 0.5f;
//
//             auto &location = state.location;
//
//             if(state.shouldMoveBackwards) {
//                 location.x -= time_mod/1000.0f; //0.001f;
//             } else {
//                 location.x += time_mod/1000.0f; //0.001f;
//             }
//
// #define TEST_R2D
// //        0.842051 [                Renderer|Info    ]: BeginFrame 1
// //        0.842192 [                Renderer|Info    ]: UpdateBuffer 48
// //        0.842203 [                Renderer|Info    ]: BeginFrame 1
// //        0.842205 [                Renderer|Info    ]: Bind 280
// //        0.842225 [                Renderer|Info    ]: SetPipeline 48: 9
// //        0.842231 [                Renderer|Info    ]: Draw 16
// //        0.843688 [                Renderer|Info    ]: Submit 1
// //        0.843696 [                Renderer|Info    ]: Bind 280
// //        0.843699 [                Renderer|Info    ]: SetPipeline 48: 9
// //        0.843703 [                Renderer|Info    ]: Draw 16
// //        0.843719 [                Renderer|Info    ]: Submit 1
// //        0.843721 [                Renderer|Info    ]: EndFrame 1
//
// //        0.843279 [                Renderer|Info    ]: BeginFrame 1
// //        0.843434 [                Renderer|Info    ]: UpdateBuffer 48
// //        0.843448 [                Renderer|Info    ]: BeginFrame 1
// //        0.843452 [      Renderer2DCommands|Info    ]: DrawTexturedQuad2d
// //        0.843454 [                Renderer|Info    ]: Bind 280
// //        0.843475 [                Renderer|Info    ]: SetPipeline 48: 3
// //        0.843483 [                Renderer|Info    ]: Draw 16
// //        0.844895 [                Renderer|Info    ]: Submit 1
// //        0.844911 [      Renderer2DCommands|Info    ]: DrawTexturedQuad2d
// //        0.844913 [      Renderer2DCommands|Info    ]: DrawTexturedQuad2d
// //        0.844915 [      Renderer2DCommands|Info    ]: DrawTexturedQuad2d
// //        0.844917 [                Renderer|Info    ]: Bind 280
// //        0.844922 [                Renderer|Info    ]: SetPipeline 48: 3
// //        0.844927 [                Renderer|Info    ]: Draw 16
// //        0.844929 [                Renderer|Info    ]: Submit 1
// //        0.844931 [                Renderer|Info    ]: Bind 280
// //        0.844934 [                Renderer|Info    ]: SetPipeline 48: 3
// //        0.844936 [                Renderer|Info    ]: Draw 16
// //        0.844938 [                Renderer|Info    ]: Submit 1
// //        0.844940 [                Renderer|Info    ]: EndFrame 1
//
// #if 1
// #ifdef TEST_R2D
// //            1.099167 [                Renderer|Info    ]: BeginFrame 1
// //            1.099327 [                Renderer|Info    ]: Bind 280
// //            1.099355 [                Renderer|Info    ]: SetPipeline 48
// //            1.099363 [                Renderer|Info    ]: Draw 16
//             r2d->BeginFrame();
//             r2d->ClearFrame();
// //            r2d->DrawTriangle2d(
// //                           {location.x - 0.5f, -0.5f},
// //                           {location.x + 0.5f, -0.5f},
// //                           {location.x,  0.5f}, 0.0f);
//             float scale = 1.0f;
//             r2d->DrawTexturedQuad2d(
//                        {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset,  -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset,  -1.0f * scale + yOffset},
//                        0.0f, state.textureHandle);
//
//             r2d->DrawTexturedQuad2d(
//                        {-0.75f  + xOffset,  -0.5f + yOffset},
//                        {-0.5f   + xOffset,  -0.5f + yOffset},
//                        {-0.5f   + xOffset, -0.75f + yOffset},
//                        {-0.75f  + xOffset, -0.75f + yOffset},
//                        0.0f, state.textureHandle);
//
//             auto bitsEnd = r2d->DrawTexturedQuad2d(
//                        { -scale,scale },
//                        {scale, scale },
//                        {scale, -scale },
//                        {-scale, -scale },
//                        0.0f, state.textureHandle);
//
// //            auto bitsEnd = 0;
//
//             const float xSpookyGirlSize = 0.714f;
//             const float ySpookyGirlSize = 2.0f;
//             Vec2 spookyStart = {xSpookyOffset, ySpookyOffset};
//             Vec2 spookyEnd = { xSpookyGirlSize   + xSpookyOffset, -ySpookyGirlSize + ySpookyOffset};
//             auto spookyGirlEnd = r2d->DrawTexturedQuad2d(
//                     spookyStart, { spookyEnd.x, spookyStart.y},
//                     spookyEnd, {spookyStart.x, spookyEnd.y},
//                      0.0f, state.spookyGirl);
//             auto spookyGirlSize = spookyGirlEnd - bitsEnd;
//
//             r2d->DrawRect2d({35, 40}, {25, 64}, 0.0);
//
//             r2d->EndFrame(); // state.textureHandle
//
//             r2d->BeginFrame();
//
//             float b_xOffset = 2.0 + radius * sin(time_mod * stepSize);
//             float b_yOffset = radius * cos(time_mod * stepSize);
//
//             r2d->DrawTexturedQuad2d(
//
//                     {-1.0f * scale + b_xOffset, -1.0f * scale + b_yOffset},
//                     {-1.0f * scale + b_xOffset, -1.0f * scale + b_yOffset},
//                     {-1.0f * scale + b_xOffset,  -1.0f * scale + b_yOffset},
//                     {-1.0f * scale + b_xOffset,  -1.0f * scale + b_yOffset},
//                     0.0f, state.spookyGirl);
//             // Platform::SetLogLevel(Rockit::Platform::LogLevel::All);
//             r2d->EndFrameSkip(176);
//             // Platform::SetLogLevel(Rockit::Platform::LogLevel::Info);
// #else
//             renderer->BeginFrame(state.commandBuffer);
// //            r2d->DrawTriangle2d(
// //                           {location.x - 0.5f, -0.5f},
// //                           {location.x + 0.5f, -0.5f},
// //                           {location.x,  0.5f}, 0.0f);
//             float scale = 1.0f;
//             DrawTexturedQuad(state.drawArray,
//                        {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset, -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset,  -1.0f * scale + yOffset},
//                        {-1.0f * scale + xOffset,  -1.0f * scale + yOffset}, 0.0f,
//                              state.textureHandle);
//
//             DrawTexturedQuad(state.drawArray,
//                        {-0.75f  + xOffset,  -0.5f + yOffset},
//                        {-0.5f   + xOffset,  -0.5f + yOffset},
//                        {-0.5f   + xOffset, -0.75f + yOffset},
//                        {-0.75f  + xOffset, -0.75f + yOffset},
//                        0.0f, state.textureHandle);
//
//             auto bitsEnd = DrawTexturedQuad(state.drawArray,
//                        { -scale,scale },
//                        {scale, scale },
//                        {scale, -scale },
//                        {-scale, -scale },
//                        0.0f, state.textureHandle);
//
//             const float xSpookyGirlSize = 0.714f;
//             const float ySpookyGirlSize = 2.0f;
//             auto spookyGirlEnd = DrawTexturedQuad(state.drawArray,
//                      {                     xSpookyOffset, ySpookyOffset},
//                      { xSpookyGirlSize   + xSpookyOffset, ySpookyOffset},
//                      { xSpookyGirlSize   + xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                      {                     xSpookyOffset, -ySpookyGirlSize + ySpookyOffset},
//                      0.0f, state.spookyGirl);
//             auto spookyGirlSize = spookyGirlEnd - bitsEnd;
//             //
//             renderer->ResetCommandBuffer(state.commandBuffer);
//             renderer->UpdateBuffer(
//                     state.commandBuffer,
//                     state.vertexBuffer,
//                     static_cast<uint32_t>(sizeof(::DrawingElement) * state.drawArray.size()),
//                     static_cast<void *>(&state.drawArray[0]));
//             renderer->BeginFrame(state.commandBuffer);
//
//             //
//             renderer->Bind(state.commandBuffer, {
//                 .vertexBuffers = { state.vertexBuffer },
//                 .textures = { state.textureHandle },
//                 .elementSize = 5 * sizeof(float),
//                 .elementType = Rockit::Renderer::Vec3_Uv2,
//             });
//             renderer->SetPipeline(state.commandBuffer, {
//                 .shader = state.defaultShader
//             });
//             renderer->Draw(state.commandBuffer, 0, bitsEnd, 1);
//             renderer->Submit(state.commandBuffer);
//
//             //
//             renderer->Bind(state.commandBuffer, {
//                 .vertexBuffers = { state.vertexBuffer },
//                 .textures = { state.spookyGirl },
//                 .elementSize = 5 * sizeof(float),
//                 .elementType = Rockit::Renderer::Vec3_Uv2,
//             });
//             renderer->SetPipeline(state.commandBuffer, { .shader = state.defaultShader });
//             renderer->Draw(state.commandBuffer, bitsEnd, spookyGirlSize, 1);
//             renderer->Submit(state.commandBuffer);
//
//             renderer->EndFrame(state.commandBuffer);
//
//             renderer->ExecuteCommandBuffer(state.commandBuffer);
// #endif
// #endif
            state.framesSinceReset++;
        }
    });

    application.Run();

    return 0;
}

#include <iostream>
#include <rockit/core/application.h>
#include <rockit/core/coroutine.h>
#include <rockit/core/pointer.h>
#include <rockit/core/array.h>
#include <rockit/platform/platform.h>
#include <rockit/core/actor.h>
#include <rockit/math/math.h>
#include <vector>
#include <filesystem>
#include <cmath>
#include "shaders.h"
#include "rockit/graphics/renderer_cmds.h"

#include <zero/zero_jobs.h>

#define CUTE_PNG_IMPLEMENTATION
#include <cute_png.h>

using namespace Rockit;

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

    auto entrypoint = [stringArray](Coroutine &co, Coroutine::UserData userData) -> void *
    {
        return nullptr;
    };

    threads[0] = std::thread();

    double globalTimer = 0.0;
    double timer = 0.0;
    Actor testActor;

    int count = 0;

    struct {
        Renderer::CommandBuffer commandBuffer;
        Renderer::ShaderHandle defaultShader;
        Renderer::ShaderHandle defaultShaderNoTex;
        Renderer::BufferHandle vertexBuffer;
        Renderer::BufferHandle uvBuffer;
        Renderer::TextureHandle textureHandle;
        Renderer::TextureHandle spookyGirl;

        Renderer::BufferHandle objTestBuffer;

        uint32_t framesSinceReset = 0;
        bool shouldMoveBackwards = false;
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

                                        state.defaultShader = renderer->CreateShader({
                                                                                             .vertexShader = { .source = vertShaderSource },
                                                                                             .fragmentShader = { .source = fragShaderSource },
                                                                                             .uniforms = {
                                                                                                     {.name = "aPos", .size = sizeof(Vec3)},
                                                                                             }
                                                                                     });

                                        state.defaultShaderNoTex = renderer->CreateShader({
                                                                                                  .vertexShader = { .source = vertShaderSourceNoTex },
                                                                                                  .fragmentShader = { .source = fragShaderSourceNoTex },
                                                                                                  .uniforms = {
                                                                                                          {.name = "aPos", .size = sizeof(Vec3)},
                                                                                                  }
                                                                                          });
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
                                    }
                            });

    application.Run();

    return 0;
}

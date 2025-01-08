#pragma once

#include <rockit/core/function.h>
#include <rockit/core/pointer.h>
#include <rockit/platform/window.h>
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer2d.h>
#include <rockit/graphics/rendertarget.h>
#include <rockit/core/coroutine.h>

#include <cstdint>
#include "rockit/graphics/resourcemanager.h"

namespace Rockit
{
    class Application
    {
    public:
        using OnLoadMethod = TFunction<void()>;
        using OnUnloadMethod = TFunction<void()>;
        using OnStartMethod = TFunction<void()>;
        using OnStopMethod = TFunction<void()>;
        using OnPauseMethod = TFunction<void()>;
        using OnResumeMethod = TFunction<void()>;
        using OnUpdateMethod = TFunction<void(double deltaTime)>;
        using OnFixedUpdateMethod = TFunction<void(double deltaTime)>;
        using OnDisplaySwapMethod = TFunction<void(double deltaTime)>;
        using OnRenderGuiMethod = TFunction<void()>;
        using OnSoundProcessMethod = TFunction<void()>;

    protected:
        bool shouldQuit = false;

        SharedPointer<Window> windowPtr;
        SharedPointer<Renderer> rendererPtr;
        SharedPointer<Renderer2D> renderer2dPtr;
        SharedPointer<RenderTarget> backBuffer;

        SharedPointer<ResourceManager> resourceManager;

        OnLoadMethod onLoad;
        OnUnloadMethod onUnload;
        OnStartMethod onStart;
        OnStopMethod onStop;
        OnPauseMethod onPause;
        OnResumeMethod onResume;
        OnUpdateMethod onUpdate;
        OnFixedUpdateMethod onFixedUpdate;
        OnDisplaySwapMethod onDisplaySwap;
        OnRenderGuiMethod onRenderGui;
        OnSoundProcessMethod onSoundProcess;

        Scheduler scheduler;

        static Application *applicationInstance;

    public:
        struct Description
        {
            const char* name = "";
            int32_t width = 0;
            int32_t height = 0;

            OnLoadMethod onLoad;
            OnUnloadMethod onUnload;
            OnStartMethod onStart;
            OnStopMethod onStop;
            OnPauseMethod onPause;
            OnResumeMethod onResume;
            OnUpdateMethod onUpdate;
            OnFixedUpdateMethod onFixedUpdate;
            OnDisplaySwapMethod onDisplaySwap;
            OnSoundProcessMethod onSoundProcess;
        };

        explicit Application(Description description);
        ~Application();
        bool Run();
        bool Quit();

        static Application *GetApplicationInstance() { return applicationInstance; };

        SharedPointer<Window> GetWindow() { return windowPtr; };
        SharedPointer<Renderer> GetRenderer() { return rendererPtr; };
        SharedPointer<Renderer2D> GetRenderer2D() { return renderer2dPtr; };
        SharedPointer<RenderTarget> GetBackBuffer() { return backBuffer; };
        SharedPointer<ResourceManager> GetResourceManager() { return resourceManager; };
    };

    class FrameTimer {
    public:
        using clock = std::chrono::steady_clock;
        using duration = std::chrono::nanoseconds;
        using time_point = std::chrono::time_point<clock, duration>;

    private:
        double frames_per_second;
        double framerate;
        duration frame_length;
        time_point starting_frame_time;
        time_point next_frame_time;
    public:
        explicit FrameTimer(double frames_per_second = 120.0) :
                frames_per_second(frames_per_second),
                framerate(1.0 / frames_per_second),
                frame_length((uint64_t) (1.0/frames_per_second * duration::period::den)) {};

        void start();
        bool sleep_until_next();
        double elapsed_time_in_seconds();
    };
}
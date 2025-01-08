#include <rockit/core/application.h>
#include <rockit/platform/platform.h>
#include <iostream>
#include <Tracy/Tracy.hpp>

#include <cstdint>
#include <thread>
#include <chrono>
#include <iostream>
#include <iomanip>
#include <Users/zerotri/Development/rockit/third_party/imgui/imgui_impl_renderer.h>

namespace Rockit {
    void FrameTimer::start() {
        starting_frame_time = next_frame_time = std::chrono::steady_clock::now();
//        std::cout << std::fixed << std::setprecision(std::numeric_limits<long double>::digits10 + 1) << " Time: " << elapsed_time_in_seconds() << "\n";
    }

    bool FrameTimer::sleep_until_next() {
        next_frame_time += frame_length;
        std::this_thread::sleep_until(next_frame_time);
        return true;
    }
    double FrameTimer::elapsed_time_in_seconds() {
        auto now = std::chrono::steady_clock::now();
        auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(now - starting_frame_time).count();
        auto time = static_cast<double>(nanos) / duration::period::den;

        return time;
    }

    Application *Application::applicationInstance = nullptr;

    Application::Application(Application::Description description)
    : onLoad(description.onLoad), onUnload(description.onUnload),
      onStart(description.onStart), onStop(description.onStop),
      onPause(description.onPause), onResume(description.onResume),
      onUpdate(description.onUpdate), onFixedUpdate(description.onFixedUpdate),
      onDisplaySwap(description.onDisplaySwap), onSoundProcess(description.onSoundProcess)
    {
        if(!Application::applicationInstance)
        {
            Platform::LogDebug("Application", "Setting applicationInstance to this");
            Application::applicationInstance = this;
        }

        if(!Platform::Init())
        {
            // Todo(Wynter): we need to handle the error case here
        }



        windowPtr = Platform::CreateWindow(description);
        rendererPtr = Platform::CreateRenderer(description, windowPtr);
        resourceManager = new ResourceManager(rendererPtr);
        renderer2dPtr = Platform::CreateRenderer2D(rendererPtr, resourceManager);

        ImGui::CreateContext();
        ImGui_ImplRockit_Init(rendererPtr);
    }

    Application::~Application()
    {
        ImGui_ImplRockit_Shutdown();
        if(!Platform::Shutdown())
        {
            // Todo(Wynter): we need to handle the error case here
        }

    }

    bool Application::Run()
    {
        ZoneScopedN("Run");
        FrameTimer timer(120);
        timer.start();
        double currentTime = 0.0;
        double lastTime = Platform::Time();

//        Platform::Sleep(10.0f);
        if(onLoad)
        {
            onLoad();
        }

        if(onStart)
        {
            onStart();
        }

        while(!shouldQuit)
        {
            {
                ZoneScopedNC("Idle", 0xfffaf0);
                timer.sleep_until_next();
            }
            //ZoneScopedN("Frame");
            FrameMarkStart("Frame");
            Platform::PumpEvents(*this);

            currentTime = Platform::Time();
            double deltaTime = currentTime - lastTime;
            lastTime = currentTime;

            if(onUpdate)
            {
                ZoneScopedNC("OnUpdate", 0x2e8b57);
                onUpdate(deltaTime);
            }

            if(onDisplaySwap)
            {
                ZoneScopedNC("DisplaySwap", 0xe6e6fa);
                onDisplaySwap(deltaTime);
            }
            bool show = true;
            ImGui_ImplRockit_NewFrame();
            ImGui::NewFrame();
            ImGui::ShowDemoWindow(&show);
            if(onRenderGui)
            {
                onRenderGui();
            }
            ImGui::Render();
//            ImGui_ImplRockit_RenderDrawData(ImGui::GetDrawData(), rendererPtr);
            Platform::Swap(*this);

            const double currentTime = Platform::Time();
            scheduler.Run(currentTime);
            FrameMarkStart("End");
        }

        if(onUnload)
        {
            onUnload();
        }
        return false;
    }

    bool Application::Quit()
    {
        auto previousState = shouldQuit;
        shouldQuit = true;
        return previousState;
    }
}
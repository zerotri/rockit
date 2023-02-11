#include <rockit/core/application.h>
#include <rockit/platform/platform.h>
#include <iostream>

#include <cstdint>
#include <thread>
#include <chrono>
#include <iostream>
#include <iomanip>

class FrameTimer {
public:
    using clock = std::chrono::steady_clock;
    using duration = std::chrono::nanoseconds;
    using time_point = std::chrono::time_point<clock, duration>;

private:
    int frames_per_second;
    double framerate;
    duration frame_length;
    time_point starting_frame_time;
    time_point next_frame_time;
public:
    FrameTimer(int frames_per_second = 120) :
            frames_per_second(frames_per_second),
            framerate(1.0 / static_cast<double>(frames_per_second)),
            frame_length((uint64_t) (1.0/120.0 * duration::period::den)) {};

    void start() {
        starting_frame_time = next_frame_time = std::chrono::steady_clock::now();
        std::cout << std::fixed << std::setprecision(std::numeric_limits<long double>::digits10 + 1) << " Time: " << elapsed_time_in_seconds() << "\n";
    }
    bool sleep_until_next() {
        next_frame_time += frame_length;
        std::this_thread::sleep_until(next_frame_time);
        return true;
    }
    double elapsed_time_in_seconds() {
        auto now = std::chrono::steady_clock::now();
        auto nanos = std::chrono::duration_cast<std::chrono::nanoseconds>(now - starting_frame_time).count();
        auto time = static_cast<double>(nanos) / duration::period::den;

        return time;
    }
};

namespace Rockit {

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
    }

    Application::~Application()
    {
        if(!Platform::Shutdown())
        {
            // Todo(Wynter): we need to handle the error case here
        }

    }

    bool Application::Run()
    {
        FrameTimer timer(120);
        timer.start();
        double currentTime = 0.0;
        double lastTime = Platform::Time();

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
            timer.sleep_until_next();
            Platform::PumpEvents(*this);

            currentTime = Platform::Time();
            double deltaTime = currentTime - lastTime;
            lastTime = currentTime;

            if(onUpdate)
            {
                onUpdate(deltaTime);
            }

            if(onDisplaySwap)
            {
                onDisplaySwap(deltaTime);
                Platform::Swap(*this);
            }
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
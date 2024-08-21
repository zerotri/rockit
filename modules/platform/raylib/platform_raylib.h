#pragma once

#include <rockit/platform/window.h>

#include <raylib.h>

#include <memory>


namespace Rockit
{
    class RaylibWindow : public Window
    {
    public:
        RaylibWindow(int32_t width, int32_t height, const char* title)
        {
            auto windowFlags = FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI;
            SetConfigFlags(windowFlags);
            InitWindow(width, height, title);
            SetTargetFPS(120);


            Platform::LogInfo("Application", "Video Driver: Raylib");

        }

        virtual ~RaylibWindow() override
        {
            CloseWindow();
        }

        virtual void Swap() override
        {

        }
    };
}
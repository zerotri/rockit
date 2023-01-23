#pragma once

namespace Rockit
{
    class Window
    {
    public:
        virtual ~Window() = 0;
        virtual void Swap() = 0;
    };
}
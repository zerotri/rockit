#pragma once
#include <stdexcept>

namespace Rockit
{
    class Bindable
    {
    public:
        virtual ~Bindable() {};
        virtual void Bind() {
            throw std::runtime_error("Called Bind on base Bindable implementation");
        };
    };
}
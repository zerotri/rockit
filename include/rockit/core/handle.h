#pragma once
#include <cstdint>

namespace Rockit {
    template<typename T>
    struct Handle {
        uint16_t index;
        uint16_t generation;
        uint32_t data;
    };
}
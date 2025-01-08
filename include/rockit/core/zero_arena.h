#pragma once
#include <cstdint>
#include <cstddef>

struct Zero_Arena {
    uintptr_t next;
    size_t capacity;
    char* address;
};
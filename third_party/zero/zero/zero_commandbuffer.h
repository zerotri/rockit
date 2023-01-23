#ifndef ZERO_COMMANDBUFFER_INCLUDED
#define ZERO_COMMANDBUFFER_INCLUDED (1)
#include <stdint.h>
#include "zero_atomic.h"

#ifdef __cplusplus
// extern "C" {
#endif // __cplusplus

#if defined(_MSC_VER)
#define ALIGN(x) __declspec(align(x))
#elif defined(__GNUC__)
#define ALIGN(x) __attribute__ ((aligned(x)))
#endif

int test() {
    std::atomic<int> value;
    value.load(std::memory_order_acquire);
}

struct zero_command_t {

};

struct zero_commandmessage_t {

};

struct zero_commandbuffer_t {
    uint32_t index;
};

extern void zero_commandbuffer_init(void* address);

#ifdef ZERO_COMMANDBUFFER_IMPL
#ifndef ZERO_COMMANDBUFFER_PRIVATE
    #if defined(__GNUC__) || defined(__clang__)
        #define ZERO_COMMANDBUFFER_PRIVATE __attribute__((unused)) static
    #else
        #define ZERO_COMMANDBUFFER_PRIVATE static
    #endif
#endif // ZERO_COMMANDBUFFER_PRIVATE

void zero_commandbuffer_init(void* address)
{
    zero_commandbuffer_t* buffer = (zero_commandbuffer_t*)address;

}

#endif // ZERO_COMMANDBUFFER_IMPL

#ifdef __cplusplus
// }
#endif // __cplusplus
#endif // ZERO_COMMANDBUFFER_INCLUDED
#ifndef ZERO_MATH_INCLUDED
#define ZERO_MATH_INCLUDED (1)
#include <stdint.h>

#ifdef __cplusplus
// extern "C" {
#endif // __cplusplus

#if defined(_MSC_VER)
#define ALIGN(x) __declspec(align(x))
#elif defined(__GNUC__)
#define ALIGN(x) __attribute__ ((aligned(x)))
#endif

struct zero_vec2_t {
    float x, y;
};

struct ALIGN(16) zero_vec3_t {
    float x, y, z;
};

struct ALIGN(16) zero_vec4_t {
    float x, y, z, w;
};

struct ALIGN(16) zero_rect_t {
    float x, y, w, h;
};

struct ALIGN(16) zero_mat4_t {
    float m00, m01, m02, m03;
    float m10, m11, m12, m13;
    float m20, m21, m22, m23;
    float m30, m31, m32, m33;
};

struct ALIGN(16) zero_quat_t {
    float x, y, z, w;
};

struct ALIGN(16) zero_transform_t {
    zero_vec3_t position;
    zero_vec4_t rotation;
    zero_vec3_t scale;
};

extern zero_vec2_t zero_vec2_add_vec2      ( zero_vec2_t a, zero_vec2_t b );
extern zero_vec2_t zero_vec2_sub_vec2      ( zero_vec2_t a, zero_vec2_t b );
extern zero_vec2_t zero_vec2_multiply_vec2 ( zero_vec2_t a, zero_vec2_t b );
extern zero_vec2_t zero_vec2_divide_vec2   ( zero_vec2_t a, zero_vec2_t b );
extern zero_vec2_t zero_vec2_multiply_float( zero_vec2_t a, float b );
extern zero_vec2_t zero_vec2_divide_float  ( zero_vec2_t a, float b );

extern zero_vec3_t zero_vec3_add_vec3      ( zero_vec3_t a, zero_vec3_t b );
extern zero_vec3_t zero_vec3_sub_vec3      ( zero_vec3_t a, zero_vec3_t b );
extern zero_vec3_t zero_vec3_multiply_vec3 ( zero_vec3_t a, zero_vec3_t b );
extern zero_vec3_t zero_vec3_divide_vec3   ( zero_vec3_t a, zero_vec3_t b );
extern zero_vec3_t zero_vec3_multiply_float( zero_vec3_t a, float b );
extern zero_vec3_t zero_vec3_divide_float  ( zero_vec3_t a, float b );

extern zero_vec4_t zero_vec4_add_vec4      ( zero_vec4_t a, zero_vec4_t b );
extern zero_vec4_t zero_vec4_sub_vec4      ( zero_vec4_t a, zero_vec4_t b );
extern zero_vec4_t zero_vec4_multiply_vec4 ( zero_vec4_t a, zero_vec4_t b );
extern zero_vec4_t zero_vec4_divide_vec4   ( zero_vec4_t a, zero_vec4_t b );
extern zero_vec4_t zero_vec4_multiply_float( zero_vec4_t a, float b );
extern zero_vec4_t zero_vec4_divide_float  ( zero_vec4_t a, float b );

#ifdef ZERO_MATH_IMPL
#ifndef ZERO_MATH_PRIVATE
    #if defined(__GNUC__) || defined(__clang__)
        #define ZERO_MATH_PRIVATE __attribute__((unused)) static
    #else
        #define ZERO_MATH_PRIVATE static
    #endif
#endif // ZERO_MATH_PRIVATE

// Vec2 operators
zero_vec2_t zero_vec2_add_vec2      ( zero_vec2_t a, zero_vec2_t b ){ return zero_vec2_t { a.x + b.x, a.y + b.y }; }
zero_vec2_t zero_vec2_sub_vec2      ( zero_vec2_t a, zero_vec2_t b ){ return zero_vec2_t { a.x - b.x, a.y - b.y }; }
zero_vec2_t zero_vec2_multiply_vec2 ( zero_vec2_t a, zero_vec2_t b ){ return zero_vec2_t { a.x * b.x, a.y * b.y }; }
zero_vec2_t zero_vec2_divide_vec2   ( zero_vec2_t a, zero_vec2_t b ){ return zero_vec2_t { a.x / b.x, a.y / b.y }; }
zero_vec2_t zero_vec2_multiply_float( zero_vec2_t a, float b )      { return zero_vec2_t { a.x * b, a.y * b }; }
zero_vec2_t zero_vec2_divide_float  ( zero_vec2_t a, float b )      { return zero_vec2_t { a.x / b, a.y / b }; }

zero_vec3_t zero_vec3_add_vec3      ( zero_vec3_t a, zero_vec3_t b ){ return zero_vec3_t { a.x + b.x, a.y + b.y, a.z + b.z }; }
zero_vec3_t zero_vec3_sub_vec3      ( zero_vec3_t a, zero_vec3_t b ){ return zero_vec3_t { a.x - b.x, a.y - b.y, a.z - b.z }; }
zero_vec3_t zero_vec3_multiply_vec3 ( zero_vec3_t a, zero_vec3_t b ){ return zero_vec3_t { a.x * b.x, a.y * b.y, a.z * b.z }; }
zero_vec3_t zero_vec3_divide_vec3   ( zero_vec3_t a, zero_vec3_t b ){ return zero_vec3_t { a.x / b.x, a.y / b.y, a.z / b.z }; }
zero_vec3_t zero_vec3_multiply_float( zero_vec3_t a, float b )      { return zero_vec3_t { a.x * b, a.y * b, a.z * b }; }
zero_vec3_t zero_vec3_divide_float  ( zero_vec3_t a, float b )      { return zero_vec3_t { a.x / b, a.y / b, a.z / b }; }

zero_vec4_t zero_vec4_add_vec4      ( zero_vec4_t a, zero_vec4_t b ){ return zero_vec4_t { a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
zero_vec4_t zero_vec4_sub_vec4      ( zero_vec4_t a, zero_vec4_t b ){ return zero_vec4_t { a.x - b.x, a.y - b.y, a.z + b.z, a.w - b.w }; }
zero_vec4_t zero_vec4_multiply_vec4 ( zero_vec4_t a, zero_vec4_t b ){ return zero_vec4_t { a.x * b.x, a.y * b.y, a.z + b.z, a.w * b.w }; }
zero_vec4_t zero_vec4_divide_vec4   ( zero_vec4_t a, zero_vec4_t b ){ return zero_vec4_t { a.x / b.x, a.y / b.y, a.z + b.z, a.w / b.w }; }
zero_vec4_t zero_vec4_multiply_float( zero_vec4_t a, float b )      { return zero_vec4_t { a.x * b, a.y * b, a.z * b, a.w * b }; }
zero_vec4_t zero_vec4_divide_float  ( zero_vec4_t a, float b )      { return zero_vec4_t { a.x / b, a.y / b, a.z / b, a.w * b }; }

#endif // ZERO_MATH_IMPL

#ifdef __cplusplus
// }
#endif // __cplusplus
#endif // ZERO_MATH_INCLUDED
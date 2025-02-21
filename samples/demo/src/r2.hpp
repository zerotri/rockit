#pragma once
#ifdef __APPLE__
# define GL_DO_NOT_WARN_IF_MULTI_GL_VERSION_HEADERS_INCLUDED
#define GL_SILENCE_DEPRECATION
#ifdef ROCKIT_USE_MGL
    #include <OpenGL/gl3.h>
    #include <OpenGL/gl.h>
    extern "C" { #include "MGLContext.h" }
    #include "MGLRenderer.h"
#else
    #include <GL/glew.h>
#endif
#else
#include <GL/glew.h>
    #include <GL/gl.h>
#endif

using Float2 = float[2];
using Float3 = float[3];
using Float4 = float[4];

using Mat3x3 = float[9];
using Mat4x4 = float[16];

using Color = Float4;

//Color Color_Red;
//Color Color_Orange;
//Color Color_Yellow;
//Color Color_Green;
//Color Color_Blue;
//Color Color_Indigo;
//Color Color_Violet;


typedef struct Renderer_Vertex {
    Float2 pos;
    Color color;
    Float2 uv;
} Renderer_Vertex;

typedef struct R2_Renderer {
    uint32_t vao;
    uint32_t vbo;
    uint32_t shader;
} R2_Renderer;

struct r2_api {
    void (*Init)();
};

r2_api r2_Get();
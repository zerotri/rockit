#pragma once

#include <rockit/platform/window.h>

#define SDL_MAIN_HANDLED
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#if defined(SDL_PLATFORM_MACOS)
//#include <AppKit/NSWindow.h>
#endif

#if ROCKIT_RENDERER_OPENGL == 1
#include <SDL3/SDL_opengl.h>

#ifdef ROCKIT_USE_MGL
    extern "C" {
    #include <MGLContext.h>
    }
    #include "MGLRenderer.h"
    #endif
#endif

#include <memory>


namespace Rockit
{
    class SDL2Window : public Window
    {
    public:
        SDL_Window* windowPtr = nullptr;
#if ROCKIT_RENDERER_OPENGL == 1
        SDL_GLContext glContext = nullptr;
#endif

        SDL2Window(int32_t width, int32_t height, const char* title)
        {
            // Todo(Wynter): I'm not happy with the dependency on knowing graphics API here but coming up with a
            // solution that will actually make me happy isn't productive right now.
            auto windowFlags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY;

//            auto applicationInstance = Application::GetApplicationInstance();
//            if(!applicationInstance)
//            {
//                // Todo(Wynter): Error handling
//            }

            // Todo(Wynter): we have to disable this code until we create a renderer object
//             auto renderer = applicationInstance->GetRenderer();
//             if(renderer->GetBackendApi() == Renderer::OpenGL)
//             {
//                 windowFlags |= SDL_WINDOW_OPENGL;
//             }

#if ROCKIT_RENDERER_OPENGL == 1
            windowFlags |= SDL_WINDOW_OPENGL;
#endif

            windowPtr = SDL_CreateWindow(
                            title,
                            width,
                            height,
                            windowFlags);

#ifdef ROCKIT_USE_MGL
            GLMContext glm_ctx = createGLMContext(GL_BGRA, GL_UNSIGNED_INT_8_8_8_8_REV, GL_DEPTH_COMPONENT, GL_FLOAT, 0, 0);
            MGLsetCurrentContext(glm_ctx);
#endif
            Platform::LogInfo("Application", "Video Driver: %s", SDL_GetCurrentVideoDriver());

#if ROCKIT_RENDERER_OPENGL == 1
#ifndef ROCKIT_USE_MGL
            SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 3 );
            SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 1 );
            SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE );
            glContext = SDL_GL_CreateContext( windowPtr);
            if(glContext == NULL)
            {
                Platform::LogError("Application", "Error initializing GL Context");
            }
            else
            {
                Platform::LogInfo("Application", "Successfully initialized GL Context");
            }
#endif
#if 0
            void *nswindow = SDL_GetPointerProperty(SDL_GetWindowProperties(windowPtr),
                                                    SDL_PROP_WINDOW_COCOA_WINDOW_POINTER,
                                                    nullptr);

            assert (nswindow != nullptr);
#endif
#ifdef ROCKIT_USE_MGL
            void * renderer = CppCreateMGLRendererAndBindToContext (nswindow, glm_ctx);
            if (!renderer)
            {
                fprintf(stderr, "Couldn't create MGL renderer\n");
                exit(EXIT_FAILURE);
            }
//            SDL_SetWindowData (windowPtr, "MGLRenderer", glm_ctx);
            SDL_GL_SetSwapInterval(0);
#endif
#endif

        }

        virtual ~SDL2Window() override
        {
            if(windowPtr)
            {
                SDL_DestroyWindow(windowPtr);
            }
        }

        virtual void Swap() override
        {
#if ROCKIT_RENDERER_OPENGL == 1
            SDL_GL_SwapWindow(windowPtr);
#endif
        }
    };
}
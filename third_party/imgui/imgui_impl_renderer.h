#pragma once
#include "imgui.h"      // IMGUI_IMPL_API
#ifndef IMGUI_DISABLE

#include <rockit/graphics/renderer.h>


// Follow "Getting Started" link and check examples/ folder to learn about using backends!
IMGUI_IMPL_API bool     ImGui_ImplRockit_Init(Rockit::SharedPointer<Rockit::Renderer> renderer);
IMGUI_IMPL_API void     ImGui_ImplRockit_Shutdown();
IMGUI_IMPL_API void     ImGui_ImplRockit_NewFrame();
IMGUI_IMPL_API void     ImGui_ImplRockit_RenderDrawData(ImDrawData* draw_data, Rockit::SharedPointer<Rockit::Renderer> renderer);

// Called by Init/NewFrame/Shutdown
IMGUI_IMPL_API bool     ImGui_ImplRockit_CreateFontsTexture();
IMGUI_IMPL_API void     ImGui_ImplRockit_DestroyFontsTexture();
IMGUI_IMPL_API bool     ImGui_ImplRockit_CreateDeviceObjects();
IMGUI_IMPL_API void     ImGui_ImplRockit_DestroyDeviceObjects();

// [BETA] Selected render state data shared with callbacks.
// This is temporarily stored in GetPlatformIO().Renderer_RenderState during the ImGui_ImplRockit_RenderDrawData() call.
// (Please open an issue if you feel you need access to more data)
struct ImGui_ImplRockit_RenderState
{
    Rockit::Renderer::TextureHandle currentTexture = {0};
    Rockit::SharedPointer<Rockit::Renderer> renderer;
};

#endif // #ifndef IMGUI_DISABLE
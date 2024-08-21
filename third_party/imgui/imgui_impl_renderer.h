#pragma once
#include "imgui.h"      // IMGUI_IMPL_API
#ifndef IMGUI_DISABLE

#include <rockit/graphics/renderer.h>

// Backend API
IMGUI_IMPL_API bool     ImGui_ImplRockit_Init(Rockit::SharedPointer<Rockit::Renderer> renderer);
IMGUI_IMPL_API void     ImGui_ImplRockit_Shutdown();
IMGUI_IMPL_API void     ImGui_ImplRockit_NewFrame();
IMGUI_IMPL_API void     ImGui_ImplRockit_RenderDrawData(ImDrawData* draw_data);

// (Optional) Called by Init/NewFrame/Shutdown
IMGUI_IMPL_API bool     ImGui_ImplRockit_CreateFontsTexture();
IMGUI_IMPL_API void     ImGui_ImplRockit_DestroyFontsTexture();
IMGUI_IMPL_API bool     ImGui_ImplRockit_CreateDeviceObjects();
IMGUI_IMPL_API void     ImGui_ImplRockit_DestroyDeviceObjects();

#endif // #ifndef IMGUI_DISABLE
#include "imgui.h"
#ifndef IMGUI_DISABLE
#include "imgui_impl_renderer.h"
#include <cstdint>

// Clang warnings with -Weverything
#if defined(__clang__)
#pragma clang diagnostic push
#pragma clang diagnostic ignored "-Wsign-conversion"    // warning: implicit conversion changes signedness
#endif

#include <rockit/core/application.h>
#include <rockit/graphics/renderer.h>

// SDL_Renderer data
struct ImGui_ImplRockit_Data
{
    Rockit::Renderer*                       renderer;       // Main viewport's renderer
    Rockit::Renderer::TextureHandle         FontTexture;
    Rockit::Renderer::CommandBuffer         commandBuffer;
    Rockit::Renderer::BufferHandle          dataBuffer;
    Rockit::Renderer::BufferHandle          indexBuffer;
    Rockit::Renderer::ShaderHandle          shader;
    Rockit::Renderer::PipelineHandle        pipeline;

    ImVector<Rockit::Renderer::Color32>       ColorBuffer;

    ImGui_ImplRockit_Data()   { memset((void*)this, 0, sizeof(*this)); }
};

// Backend data stored in io.BackendRendererUserData to allow support for multiple Dear ImGui contexts
// It is STRONGLY preferred that you use docking branch with multi-viewports (== single Dear ImGui context + multiple windows) instead of multiple Dear ImGui contexts.
static ImGui_ImplRockit_Data* ImGui_ImplRockit_GetBackendData()
{
    return ImGui::GetCurrentContext() ? (ImGui_ImplRockit_Data*)ImGui::GetIO().BackendRendererUserData : nullptr;
}

// Functions
bool ImGui_ImplRockit_Init(Rockit::SharedPointer<Rockit::Renderer> renderer)
{
    ImGuiIO& io = ImGui::GetIO();
    IMGUI_CHECKVERSION();
    IM_ASSERT(io.BackendRendererUserData == nullptr && "Already initialized a renderer backend!");
    IM_ASSERT(renderer && "SDL_Renderer not initialized!");

    // Setup backend capabilities flags
    ImGui_ImplRockit_Data* bd = IM_NEW(ImGui_ImplRockit_Data)();
    io.BackendRendererUserData = (void*)bd;
    io.BackendRendererName = "imgui_impl_rockit";
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;  // We can honor the ImDrawCmd::VtxOffset field, allowing for large meshes.

    io.DisplaySize = ImVec2((float)1280, (float)720);

    bd->renderer = renderer.Get();

    bd->commandBuffer = renderer->CreateCommandBuffer();
    bd->dataBuffer = renderer->CreateBuffer({
        .name = "Imgui Data",
        .format = Rockit::Renderer::VertexType::Float32,
        .type = Rockit::Renderer::BufferType::Vertex,
        .size = static_cast<uint32_t>(sizeof(ImDrawVert) * 65535),
        .data = static_cast<void *>(nullptr)
    });
    bd->indexBuffer = renderer->CreateBuffer({
        .name = "Imgui Index Buffer",
        .format = Rockit::Renderer::VertexType::Int16,
        .type = Rockit::Renderer::BufferType::Index,
        .size = static_cast<uint32_t>(sizeof(ImDrawIdx ) * 65535),
        .data = static_cast<void *>(nullptr)
    });

    bd->pipeline = renderer->CreatePipeline({
            .shader = bd->shader,
            .blend = {
                    .enabled = true,
                    .operationRgb = Rockit::Renderer::BlendOperationType::Add,
                    .sourceRgb = Rockit::Renderer::BlendFactorType::SourceAlpha,
                    .destinationRgb = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha,
                    .operationAlpha = Rockit::Renderer::BlendOperationType::Add,
                    .sourceAlpha = Rockit::Renderer::BlendFactorType::One,
                    .destinationAlpha = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha
            },
            .bindings = {
                    .vertexBuffers = { bd->dataBuffer },
                    .indexBuffers = { bd->indexBuffer },
                    .textures = { {0} },
                    .attributes = {
                            {.format = Rockit::Renderer::AttributeFormat::Vec3},
                            {.format = Rockit::Renderer::AttributeFormat::Color},
                            {.format = Rockit::Renderer::AttributeFormat::Uv2},
                    },
                    .attributeCount = 3,
            },
            .primitiveType = Rockit::PrimitiveType::TriangleList
    });

    return true;
}

void ImGui_ImplRockit_Shutdown()
{
    ImGui_ImplRockit_Data* bd = ImGui_ImplRockit_GetBackendData();
    IM_ASSERT(bd != nullptr && "No renderer backend to shutdown, or already shutdown?");
    ImGuiIO& io = ImGui::GetIO();

    ImGui_ImplRockit_DestroyDeviceObjects();

    io.BackendRendererName = nullptr;
    io.BackendRendererUserData = nullptr;
    io.BackendFlags &= ~ImGuiBackendFlags_RendererHasVtxOffset;
    IM_DELETE(bd);
}

static void ImGui_ImplRockit_SetupRenderState(Rockit::Renderer* renderer)
{
    // Clear out any viewports and cliprect set by the user
    // FIXME: Technically speaking there are lots of other things we could backup/setup/restore during our render process.
//    SDL_SetRenderViewport(renderer, nullptr);
//    SDL_SetRenderClipRect(renderer, nullptr);
}

void ImGui_ImplRockit_NewFrame()
{
    ImGui_ImplRockit_Data* bd = ImGui_ImplRockit_GetBackendData();
    IM_ASSERT(bd != nullptr && "Context or backend not initialized! Did you call ImGui_ImplRockit_Init()?");

    if (!bd->FontTexture.handle)
        ImGui_ImplRockit_CreateDeviceObjects();
}

// https://github.com/libsdl-org/SDL/issues/9009
//static int SDL_RenderGeometryRaw8BitColor(SDL_Renderer* renderer, ImVector<SDL_FColor>& colors_out, SDL_Texture* texture, const float* xy, int xy_stride, const SDL_Color* color, int color_stride, const float* uv, int uv_stride, int num_vertices, const void* indices, int num_indices, int size_indices)
//{
//    const Uint8* color2 = (const Uint8*)color;
//    colors_out.resize(num_vertices);
//    SDL_FColor* color3 = colors_out.Data;
//    for (int i = 0; i < num_vertices; i++)
//    {
//        color3[i].r = color->r / 255.0f;
//        color3[i].g = color->g / 255.0f;
//        color3[i].b = color->b / 255.0f;
//        color3[i].a = color->a / 255.0f;
//        color2 += color_stride;
//        color = (const SDL_Color*)color2;
//    }
//    return SDL_RenderGeometryRaw(renderer, texture, xy, xy_stride, color3, sizeof(*color3), uv, uv_stride, num_vertices, indices, num_indices, size_indices);
//}

void ImGui_ImplRockit_RenderDrawData(ImDrawData* draw_data, Rockit::SharedPointer<Rockit::Renderer> renderer)
{
    ImGui_ImplRockit_Data* bd = ImGui_ImplRockit_GetBackendData();

    // If there's a scale factor set by the user, use that instead
    // If the user has specified a scale factor to SDL_Renderer already via SDL_RenderSetScale(), SDL will scale whatever we pass
    // to SDL_RenderGeometryRaw() by that scale factor. In that case we don't want to be also scaling it ourselves here.
    float rsx = 1.0f;
    float rsy = 1.0f;
//    SDL_GetRenderScale(renderer, &rsx, &rsy);
    ImVec2 render_scale;
    render_scale.x = (rsx == 1.0f) ? draw_data->FramebufferScale.x : 1.0f;
    render_scale.y = (rsy == 1.0f) ? draw_data->FramebufferScale.y : 1.0f;

    // Avoid rendering when minimized, scale coordinates for retina displays (screen coordinates != framebuffer coordinates)
    int fb_width = (int)(draw_data->DisplaySize.x * render_scale.x);
    int fb_height = (int)(draw_data->DisplaySize.y * render_scale.y);
    if (fb_width == 0 || fb_height == 0)
        return;

    // Backup SDL_Renderer state that will be modified to restore it afterwards
//    struct BackupSDLRendererState
//    {
//        SDL_Rect    Viewport;
//        bool        ViewportEnabled;
//        bool        ClipEnabled;
//        SDL_Rect    ClipRect;
//    };
//    BackupSDLRendererState old = {};
//    old.ViewportEnabled = SDL_RenderViewportSet(renderer);
//    old.ClipEnabled = SDL_RenderClipEnabled(renderer);
//    SDL_GetRenderViewport(renderer, &old.Viewport);
//    SDL_GetRenderClipRect(renderer, &old.ClipRect);

    // Setup desired state
    ImGui_ImplRockit_SetupRenderState(renderer.Get());

//    renderer->Bind(bd->commandBuffer, );
    renderer->Bind(bd->commandBuffer, bd->pipeline);

    // Setup render state structure (for callbacks and custom texture bindings)
    ImGuiPlatformIO& platform_io = ImGui::GetPlatformIO();
    ImGui_ImplRockit_RenderState render_state;
    render_state.renderer = renderer;
    platform_io.Renderer_RenderState = &render_state;

    // Will project scissor/clipping rectangles into framebuffer space
    ImVec2 clip_off = draw_data->DisplayPos;         // (0,0) unless using multi-viewports
    ImVec2 clip_scale = render_scale;

    // Render command lists
    for (int n = 0; n < draw_data->CmdListsCount; n++)
    {
        const ImDrawList* draw_list = draw_data->CmdLists[n];
        const ImDrawVert* vtx_buffer = draw_list->VtxBuffer.Data;
        const ImDrawIdx* idx_buffer = draw_list->IdxBuffer.Data;

        for (int cmd_i = 0; cmd_i < draw_list->CmdBuffer.Size; cmd_i++)
        {
            const ImDrawCmd* pcmd = &draw_list->CmdBuffer[cmd_i];
            if (pcmd->UserCallback)
            {
                // User callback, registered via ImDrawList::AddCallback()
                // (ImDrawCallback_ResetRenderState is a special callback value used by the user to request the renderer to reset render state.)
                if (pcmd->UserCallback == ImDrawCallback_ResetRenderState)
                    ImGui_ImplRockit_SetupRenderState(renderer.Get());
                else
                    pcmd->UserCallback(draw_list, pcmd);
            }
            else
            {
#if 0
                // Project scissor/clipping rectangles into framebuffer space
                ImVec2 clip_min((pcmd->ClipRect.x - clip_off.x) * clip_scale.x, (pcmd->ClipRect.y - clip_off.y) * clip_scale.y);
                ImVec2 clip_max((pcmd->ClipRect.z - clip_off.x) * clip_scale.x, (pcmd->ClipRect.w - clip_off.y) * clip_scale.y);
                if (clip_min.x < 0.0f) { clip_min.x = 0.0f; }
                if (clip_min.y < 0.0f) { clip_min.y = 0.0f; }
                if (clip_max.x > (float)fb_width) { clip_max.x = (float)fb_width; }
                if (clip_max.y > (float)fb_height) { clip_max.y = (float)fb_height; }
                if (clip_max.x <= clip_min.x || clip_max.y <= clip_min.y)
                    continue;

                SDL_Rect r = { (int)(clip_min.x), (int)(clip_min.y), (int)(clip_max.x - clip_min.x), (int)(clip_max.y - clip_min.y) };
                SDL_SetRenderClipRect(renderer, &r);
#endif
                const float* xy = (const float*)(const void*)((const char*)(vtx_buffer + pcmd->VtxOffset) + offsetof(ImDrawVert, pos));
                const float* uv = (const float*)(const void*)((const char*)(vtx_buffer + pcmd->VtxOffset) + offsetof(ImDrawVert, uv));
//                const Rockit::Renderer::ColorF32* color =
                const Rockit::Renderer::Color32* color = (const Rockit::Renderer::Color32*)(const void*)((const char*)(vtx_buffer + pcmd->VtxOffset) + offsetof(ImDrawVert, col)); // SDL 2.0.19+

                // Bind texture, Draw
                Rockit::Renderer::TextureHandle tex = { (uint32_t)pcmd->GetTexID() };
                auto num_verts = draw_list->VtxBuffer.Size;
                auto num_indices = draw_list->IdxBuffer.Size;
                renderer->UpdateBuffer(bd->commandBuffer, bd->dataBuffer, num_verts * (int)sizeof(ImDrawVert), (void*)vtx_buffer);
                renderer->UpdateBuffer(bd->commandBuffer, bd->indexBuffer, num_indices * (int)sizeof(ImDrawIdx), (void*)idx_buffer);
                renderer->DrawIndexed(bd->commandBuffer, bd->indexBuffer, 0, num_indices, 1);
                renderer->EndFrame(bd->commandBuffer);
                renderer->Submit(bd->commandBuffer);
                renderer->ExecuteCommandBuffer(bd->commandBuffer);
//                SDL_RenderGeometryRaw8BitColor(renderer, bd->ColorBuffer, tex,
//                                               xy, (int)sizeof(ImDrawVert),
//                                               color, (int)sizeof(ImDrawVert),
//                                               uv, (int)sizeof(ImDrawVert),
//                                               draw_list->VtxBuffer.Size - pcmd->VtxOffset,
//                                               idx_buffer + pcmd->IdxOffset, pcmd->ElemCount, sizeof(ImDrawIdx));

            }
        }
    }
    platform_io.Renderer_RenderState = nullptr;

    // Restore modified SDL_Renderer state
//    SDL_SetRenderViewport(renderer, old.ViewportEnabled ? &old.Viewport : nullptr);
//    SDL_SetRenderClipRect(renderer, old.ClipEnabled ? &old.ClipRect : nullptr);
}

// Called by Init/NewFrame/Shutdown
bool ImGui_ImplRockit_CreateFontsTexture()
{
    ImGuiPlatformIO& platform_io = ImGui::GetPlatformIO();
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplRockit_Data* bd = ImGui_ImplRockit_GetBackendData();

    Rockit::Renderer* renderer = bd->renderer;

    // Build texture atlas
    unsigned char* pixels;
    int width, height;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);   // Load as RGBA 32-bit (75% of the memory is wasted, but default font is so small) because it is more likely to be compatible with user's existing shaders. If your ImTextureId represent a higher-level concept than just a GL texture id, consider calling GetTexDataAsAlpha8() instead to save on GPU memory.

    // Upload texture to graphics system
    // (Bilinear sampling is required by default. Set 'io.Fonts->Flags |= ImFontAtlasFlags_NoBakedLines' or 'style.AntiAliasedLinesUseTex = false' to allow point/nearest sampling)
    auto texture = renderer->CreateTexture({
        .name = "Imgui Font Atlas",
        .width = width,
        .height = height,
        .format = Rockit::Texture::Format::RGBA8U,
        .pixels = pixels,
    });
//    bd->FontTexture = SDL_CreateTexture(bd->Renderer, SDL_PIXELFORMAT_ABGR8888, SDL_TEXTUREACCESS_STATIC, width, height);
    bd->FontTexture = texture;
    if (bd->FontTexture.handle == 0)
    {
        throw std::runtime_error("error creating texture");
    }
//    SDL_UpdateTexture(bd->FontTexture, nullptr, pixels, 4 * width);
//    SDL_SetTextureBlendMode(bd->FontTexture, SDL_BLENDMODE_BLEND);
//    SDL_SetTextureScaleMode(bd->FontTexture, SDL_SCALEMODE_LINEAR);

    // Store our identifier
    io.Fonts->SetTexID((ImTextureID)(intptr_t)bd->FontTexture.handle);

    return true;
}

void ImGui_ImplRockit_DestroyFontsTexture()
{
    ImGuiIO& io = ImGui::GetIO();
    ImGui_ImplRockit_Data* bd = ImGui_ImplRockit_GetBackendData();
    Rockit::Renderer* renderer = bd->renderer;
    if (bd->FontTexture.handle)
    {
//        io.Fonts->SetTexID(0);
//        SDL_DestroyTexture(bd->FontTexture);
//        bd->FontTexture = nullptr;
    }
}

bool ImGui_ImplRockit_CreateDeviceObjects()
{
    return ImGui_ImplRockit_CreateFontsTexture();
}

void ImGui_ImplRockit_DestroyDeviceObjects()
{
    ImGui_ImplRockit_DestroyFontsTexture();
}

//-----------------------------------------------------------------------------

#if defined(__clang__)
#pragma clang diagnostic pop
#endif

#endif // #ifndef IMGUI_DISABLE
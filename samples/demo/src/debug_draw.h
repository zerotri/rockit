#pragma once
#include <rockit/graphics/renderer.h>
#include <rockit/graphics/renderer2d.h>
#include <rockit/platform/platform.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <limits>
#include <rockit/math/vec2.h>

class DebugDraw
{
public:
    using FColor = Rockit::Float[4];
    struct DrawingElement {
        Rockit::Float3 vertex; //Vec3
//        Rockit::Float2 uv; //Vec2
        Rockit::UByte4 color;
    };
    // static_assert(sizeof(DrawingElement) == sizeof(float)*7, "DrawingElement must be tightly packed (7 floats)");
    using DrawArray = std::vector<DrawingElement>;
    using RendererPtr = Rockit::SharedPointer<Rockit::Renderer>;
    using ResourceManagerPtr = Rockit::SharedPointer<Rockit::ResourceManager>;
    using Shader = Rockit::Renderer::ShaderHandle;
private:
    RendererPtr renderer;
    ResourceManagerPtr resourceManager;

    Shader nullHandle = {0};
    Shader debugShader;

    Rockit::Renderer::BufferHandle vertexBuffer;
//    Rockit::Renderer::CommandBuffer inputCommands;
    Rockit::Renderer::CommandBuffer mainCommandBuffer;
    Rockit::Renderer::PipelineHandle pipeline;

    uint32_t currentBufferHead = 0;
    uint32_t currentVertices = 0;

    DrawArray drawArray;
    struct Rect { float x, y, w, h; };
    std::vector<Rect> clipStack;

    static inline Rockit::UByte toByte(float v) {
        return (Rockit::UByte) std::clamp(v * 255.0f, 0.0f, 255.0f);
    }

    static inline void packColor(const Rockit::Float *color, Rockit::UByte4 &out) {
        out[0] = toByte(color[0]);
        out[1] = toByte(color[1]);
        out[2] = toByte(color[2]);
        out[3] = toByte(color[3]);
    }

    static inline bool rectEmpty(const Rect &r) { return r.w <= 0.0f || r.h <= 0.0f; }
    static inline Rect rectIntersect(const Rect &a, const Rect &b) {
        float x1 = std::max(a.x, b.x);
        float y1 = std::max(a.y, b.y);
        float x2 = std::min(a.x + a.w, b.x + b.w);
        float y2 = std::min(a.y + a.h, b.y + b.h);
        return { x1, y1, x2 - x1, y2 - y1 };
    }

    inline bool hasClip() const { return !clipStack.empty(); }
    inline Rect currentClip() const { return clipStack.back(); }

    // Sutherland–Hodgman polygon clipping against axis-aligned rect
    static std::vector<Rockit::Vec2> clipPolygonWithRect(const std::vector<Rockit::Vec2> &poly, const Rect &r) {
        if (poly.empty() || rectEmpty(r)) return {};
        auto clipEdge = [](const std::vector<Rockit::Vec2> &in, auto inside, auto intersect) {
            std::vector<Rockit::Vec2> out;
            if (in.empty()) return out;
            Rockit::Vec2 S = in.back();
            bool S_in = inside(S);
            for (const auto &E : in) {
                bool E_in = inside(E);
                if (E_in) {
                    if (!S_in) out.push_back(intersect(S, E));
                    out.push_back(E);
                } else if (S_in) {
                    out.push_back(intersect(S, E));
                }
                S = E; S_in = E_in;
            }
            return out;
        };

        // Left: x >= r.x
        auto poly1 = clipEdge(poly,
            [&](const Rockit::Vec2 &p){ return p.x >= r.x; },
            [&](const Rockit::Vec2 &S, const Rockit::Vec2 &E){
                float t = (r.x - S.x) / (E.x - S.x);
                return Rockit::Vec2{ r.x, S.y + t * (E.y - S.y) };
            });
        // Right: x <= r.x + r.w
        auto poly2 = clipEdge(poly1,
            [&](const Rockit::Vec2 &p){ return p.x <= r.x + r.w; },
            [&](const Rockit::Vec2 &S, const Rockit::Vec2 &E){
                float xr = r.x + r.w;
                float t = (xr - S.x) / (E.x - S.x);
                return Rockit::Vec2{ xr, S.y + t * (E.y - S.y) };
            });
        // Top: y >= r.y
        auto poly3 = clipEdge(poly2,
            [&](const Rockit::Vec2 &p){ return p.y >= r.y; },
            [&](const Rockit::Vec2 &S, const Rockit::Vec2 &E){
                float t = (r.y - S.y) / (E.y - S.y);
                return Rockit::Vec2{ S.x + t * (E.x - S.x), r.y };
            });
        // Bottom: y <= r.y + r.h
        auto poly4 = clipEdge(poly3,
            [&](const Rockit::Vec2 &p){ return p.y <= r.y + r.h; },
            [&](const Rockit::Vec2 &S, const Rockit::Vec2 &E){
                float yb = r.y + r.h;
                float t = (yb - S.y) / (E.y - S.y);
                return Rockit::Vec2{ S.x + t * (E.x - S.x), yb };
            });
        return poly4;
    }

    void emitTriangle(const Rockit::Vec2 &a, const Rockit::Vec2 &b, const Rockit::Vec2 &c, FColor color) {
        Rockit::UByte4 packed{}; packColor(color, packed);
        float z = 0.5f;
        drawArray.insert(drawArray.end(), {
            { a.x, a.y, z, packed[0], packed[1], packed[2], packed[3] },
            { b.x, b.y, z, packed[0], packed[1], packed[2], packed[3] },
            { c.x, c.y, z, packed[0], packed[1], packed[2], packed[3] },
        });
        currentVertices += 3;
    }

    void emitTriangleClipped(const Rockit::Vec2 &a, const Rockit::Vec2 &b, const Rockit::Vec2 &c, FColor color) {
        if (!hasClip()) { emitTriangle(a, b, c, color); return; }
        std::vector<Rockit::Vec2> poly = { a, b, c };
        auto clipped = clipPolygonWithRect(poly, currentClip());
        if (clipped.size() < 3) return;
        for (size_t i = 2; i < clipped.size(); ++i) {
            emitTriangle(clipped[0], clipped[i-1], clipped[i], color);
        }
    }

    void emitQuadClipped(const Rockit::Vec2 &a, const Rockit::Vec2 &b, const Rockit::Vec2 &c, const Rockit::Vec2 &d, FColor color) {
        emitTriangleClipped(a, b, c, color);
        emitTriangleClipped(a, c, d, color);
    }
public:
    DebugDraw(RendererPtr renderer, ResourceManagerPtr resourceManager)
    : renderer(renderer), resourceManager(resourceManager) {

        std::vector<Rockit::Renderer::ShaderUniformDescription> uniforms{
                {.name = "aPos", .size = sizeof(Rockit::Vec3)},
                {.name = "aVertexColor", .size = sizeof(Rockit::Float4)},
        };

//        debugShader = resourceManager->loadShaderFromMemory(debugVertShader, debugFragShader, uniforms).value_or(nullHandle);
        debugShader = resourceManager->loadShaderByName("defaultNoTexture", uniforms).value_or(nullHandle);

        vertexBuffer = renderer->CreateBuffer({
              .format = Rockit::Renderer::VertexType::Float32,
              .type = Rockit::Renderer::BufferType::Vertex,
              .size = static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
              .data = static_cast<void *>(&drawArray[0])
                                              });
        pipeline = renderer->CreatePipeline({
                 .shader = debugShader,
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
                         .vertexBuffers = { vertexBuffer },
                         .textures = { {0} },
                         .attributes = {
                                 {.format = Rockit::Renderer::AttributeFormat::Vec3},
                                 {.format = Rockit::Renderer::AttributeFormat::Color}
                         },
                         .attributeCount = 2,
                 },
                 .primitiveType = Rockit::PrimitiveType::TriangleList,
         });
//        inputCommands = renderer->CreateCommandBuffer();
        mainCommandBuffer = renderer->CreateCommandBuffer();
    }
    ~DebugDraw() {}
    void begin()
    {
        //        0.842051 [                Renderer|Info    ]: BeginFrame 1
        currentBufferHead = 0;
        currentVertices = 0;

        drawArray.clear();
        renderer->ResetCommandBuffer(mainCommandBuffer);
        renderer->BeginFrame(mainCommandBuffer);

        // Lines will add vertices; keep existing draw list behavior

        // Defer binding until after vertex upload in end()
//        renderer->Bind(mainCommandBuffer, {
//                .vertexBuffers = { vertexBuffer },
//                .textures = { 0 },
//                .attributes = {
//                        Rockit::Renderer::AttributeType::Vec3,
//                        Rockit::Renderer::AttributeType::Color
//                },
//                .attributeCount = 2,
//        });
    }

    void end()
    {
        renderer->UpdateBuffer(
                mainCommandBuffer,
                vertexBuffer,
                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
                static_cast<void *>(&drawArray[0]));
        // Begin a render pass with clear color after upload (upload ends any active pass)
        renderer->ClearFrame(mainCommandBuffer);
        // Using default viewport in shader; no uniforms pushed here
        // Bind pipeline and draw the triangles we pushed
        Rockit::Platform::LogDebug("DebugDraw", "currentVertices=%u", currentVertices);
        renderer->Bind(mainCommandBuffer, pipeline);
        renderer->Draw(mainCommandBuffer, 0, currentVertices, 1);
        renderer->EndFrame(mainCommandBuffer);
        renderer->ExecuteCommandBuffer(mainCommandBuffer);
//        //        0.842192 [                Renderer|Info    ]: UpdateBuffer 48
//        renderer->UpdateBuffer(
//                mainCommandBuffer,
//                vertexBuffer,
//                static_cast<uint32_t>(sizeof(DrawingElement) * drawArray.size()),
//                static_cast<void *>(&drawArray[0]));
//
//        //        0.843699 [                Renderer|Info    ]: SetPipeline 48: 9
//        renderer->SetPipeline(mainCommandBuffer, {
//                .shader = debugShader,
//                .blend = {
//                        .enabled = true,
//                        .operationRgb = Rockit::Renderer::BlendOperationType::Add,
//                        .sourceRgb = Rockit::Renderer::BlendFactorType::SourceAlpha,
//                        .destinationRgb = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha,
//                        .operationAlpha = Rockit::Renderer::BlendOperationType::Add,
//                        .sourceAlpha = Rockit::Renderer::BlendFactorType::One,
//                        .destinationAlpha = Rockit::Renderer::BlendFactorType::OneMinusSourceAlpha
//                },
//        });
//
//        //        0.843703 [                Renderer|Info    ]: Draw 16
//        //        0.843719 [                Renderer|Info    ]: Submit 1
//        //        0.843721 [                Renderer|Info    ]: EndFrame 1
//        renderer->Draw(Rockit::PrimitiveType::TriangleStrip, mainCommandBuffer, currentBufferHead, currentVertices, 1);
//        renderer->Submit(mainCommandBuffer);
//
//        currentBufferHead += currentVertices;
//
//        renderer->EndFrame(mainCommandBuffer);
//        renderer->ExecuteCommandBuffer(mainCommandBuffer);

    }
    void drawLine(int x1, int y1, int x2, int y2, FColor color)
    {
        drawLine((float)x1, (float)y1, (float)x2, (float)y2, color, 12.0f);
    }
    // Overload with line thickness (pixels)
    void drawLine(float x1, float y1, float x2, float y2, FColor color, float thickness = 12.0f) {
        float dx = x2 - x1;
        float dy = y2 - y1;
        float len = std::sqrt(dx*dx + dy*dy);
        if (len < 0.0001f) return;
        float nx = -dy / len;
        float ny =  dx / len;
        float halfThickness = thickness * 0.5f;
        float ox = nx * halfThickness;
        float oy = ny * halfThickness;
        Rockit::Vec2 a{ x1 + ox, y1 + oy };
        Rockit::Vec2 b{ x1 - ox, y1 - oy };
        Rockit::Vec2 c{ x2 + ox, y2 + oy };
        Rockit::Vec2 d{ x2 - ox, y2 - oy };
        emitQuadClipped(a, b, d, c, color);
    }

    // Clipping API
    void pushClip(float x, float y, float w, float h) {
        Rect r{ x, y, w, h };
        if (clipStack.empty()) clipStack.push_back(r);
        else clipStack.push_back(rectIntersect(clipStack.back(), r));
    }
    void popClip() { if (!clipStack.empty()) clipStack.pop_back(); }

    // Triangle
    void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3, FColor color, bool filled, float lineWidth = 12.0f) {
        if (filled) {
            emitTriangleClipped({x1,y1}, {x2,y2}, {x3,y3}, color);
        } else {
            drawLine(x1, y1, x2, y2, color, lineWidth);
            drawLine(x2, y2, x3, y3, color, lineWidth);
            drawLine(x3, y3, x1, y1, color, lineWidth);
        }
    }

    // Rect
    void drawRect(float x, float y, float w, float h, FColor color, bool filled, float lineWidth = 12.0f) {
        if (filled) {
            Rockit::Vec2 a{ x, y };
            Rockit::Vec2 b{ x + w, y };
            Rockit::Vec2 c{ x + w, y + h };
            Rockit::Vec2 d{ x, y + h };
            emitQuadClipped(a, b, c, d, color);
        } else {
            drawLine(x, y, x + w, y, color, lineWidth);
            drawLine(x + w, y, x + w, y + h, color, lineWidth);
            drawLine(x + w, y + h, x, y + h, color, lineWidth);
            drawLine(x, y + h, x, y, color, lineWidth);
        }
    }

    // Circle
    void drawCircle(float cx, float cy, float radius, FColor color, bool filled, int segments = 32, float lineWidth = 12.0f) {
        if (segments < 3) segments = 3;
        const float step = (2.0f * (float)M_PI) / segments;
        if (filled) {
            for (int i = 0; i < segments; ++i) {
                float a0 = i * step;
                float a1 = (i + 1) * step;
                Rockit::Vec2 p0{ cx + radius * std::cos(a0), cy + radius * std::sin(a0) };
                Rockit::Vec2 p1{ cx + radius * std::cos(a1), cy + radius * std::sin(a1) };
                emitTriangleClipped({cx,cy}, p0, p1, color);
            }
        } else {
            Rockit::Vec2 prev{ cx + radius, cy };
            for (int i = 1; i <= segments; ++i) {
                float a = i * step;
                Rockit::Vec2 cur{ cx + radius * std::cos(a), cy + radius * std::sin(a) };
                drawLine(prev.x, prev.y, cur.x, cur.y, color, lineWidth);
                prev = cur;
            }
        }
    }

    // Arc (angles in degrees)
    void drawArc(float cx, float cy, float radius, float startAngle, float endAngle, FColor color, bool filled, int segments = 32, float lineWidth = 12.0f) {
        if (segments < 1) segments = 1;
        // Normalize degrees ordering by wrapping end to be >= start
        while (endAngle < startAngle) endAngle += 360.0f;
        float totalDeg = endAngle - startAngle;
        int steps = std::max(1, (int)std::ceil((totalDeg / 360.0f) * segments));
        float stepDeg = totalDeg / steps;
        auto deg2rad = [](float d){ return d * (float)M_PI / 180.0f; };
        float startRad = deg2rad(startAngle);
        float stepRad = deg2rad(stepDeg);
        if (filled) {
            Rockit::Vec2 center{ cx, cy };
            Rockit::Vec2 prev{ cx + radius * std::cos(startRad), cy + radius * std::sin(startRad) };
            for (int i = 1; i <= steps; ++i) {
                float a = startRad + i * stepRad;
                Rockit::Vec2 cur{ cx + radius * std::cos(a), cy + radius * std::sin(a) };
                emitTriangleClipped(center, prev, cur, color);
                prev = cur;
            }
        } else {
            float half = std::max(0.0f, lineWidth * 0.5f);
            float innerR = std::max(0.0f, radius - half);
            float outerR = radius + half;
            for (int i = 0; i < steps; ++i) {
                float a0 = startRad + i * stepRad;
                float a1 = startRad + (i + 1) * stepRad;
                Rockit::Vec2 in0{ cx + innerR * std::cos(a0), cy + innerR * std::sin(a0) };
                Rockit::Vec2 out0{ cx + outerR * std::cos(a0), cy + outerR * std::sin(a0) };
                Rockit::Vec2 in1{ cx + innerR * std::cos(a1), cy + innerR * std::sin(a1) };
                Rockit::Vec2 out1{ cx + outerR * std::cos(a1), cy + outerR * std::sin(a1) };
                // Quad between radii -> two triangles
                emitTriangleClipped(in0, out0, out1, color);
                emitTriangleClipped(in0, out1, in1, color);
            }
        }
    }

    // Rounded rectangle
    void drawRoundedRect(float x, float y, float w, float h, float r, FColor color, bool filled, int segmentsPerCorner = 8, float lineWidth = 12.0f) {
        r = std::max(0.0f, std::min(r, std::min(w, h) * 0.5f));
        if (r == 0.0f) { drawRect(x, y, w, h, color, filled); return; }
        float left = x, right = x + w, top = y, bottom = y + h;
        // Corner centers
        Rockit::Vec2 tl{ left + r, top + r };
        Rockit::Vec2 tr{ right - r, top + r };
        Rockit::Vec2 br{ right - r, bottom - r };
        Rockit::Vec2 bl{ left + r, bottom - r };

        if (filled) {
            // Build convex polygon around the rounded rectangle perimeter
            std::vector<Rockit::Vec2> pts;
            auto emitArcPoints = [&](const Rockit::Vec2 &c, float a0, float a1){
                int steps = std::max(1, segmentsPerCorner);
                float step = (a1 - a0) / steps;
                for (int i = 0; i <= steps; ++i) {
                    float a = a0 + i * step;
                    pts.push_back({ c.x + r * std::cos(a), c.y + r * std::sin(a) });
                }
            };
            emitArcPoints(tr, (float)-M_PI/2.0f, 0.0f);              // top-right
            emitArcPoints(br, 0.0f, (float)M_PI/2.0f);               // bottom-right
            emitArcPoints(bl, (float)M_PI/2.0f, (float)M_PI);        // bottom-left
            emitArcPoints(tl, (float)M_PI, (float)M_PI*1.5f);        // top-left

            // Fan triangulation from first vertex
            if (pts.size() >= 3) {
                for (size_t i = 2; i < pts.size(); ++i) {
                    emitTriangleClipped(pts[0], pts[i-1], pts[i], color);
                }
            }
        } else {
            // Edges
            drawLine(tl.x, top, tr.x, top, color, lineWidth);
            drawLine(tr.x, bottom, br.x, bottom, color, lineWidth);
            drawLine(tl.x, bottom, bl.x, bottom, color, lineWidth);
            drawLine(left, tl.y, left, bl.y, color, lineWidth);
            drawLine(right, tr.y, right, br.y, color, lineWidth);
            drawLine(left, tl.y, left, bl.y, color, lineWidth);
            // Corners (degrees)
            drawArc(tr.x, tr.y, r, -90.0f, 0.0f, color, false, segmentsPerCorner, lineWidth);
            drawArc(br.x, br.y, r, 0.0f, 90.0f, color, false, segmentsPerCorner, lineWidth);
            drawArc(bl.x, bl.y, r, 90.0f, 180.0f, color, false, segmentsPerCorner, lineWidth);
            drawArc(tl.x, tl.y, r, 180.0f, 270.0f, color, false, segmentsPerCorner, lineWidth);
        }
    }

    // Polygon (expects convex or simple polygons; triangulated via fan)
    void drawPolygon(const std::vector<Rockit::Vec2> &points, FColor color, bool filled, float lineWidth = 12.0f) {
        if (points.size() < 2) return;
        if (filled) {
            for (size_t i = 2; i < points.size(); ++i) {
                emitTriangleClipped(points[0], points[i-1], points[i], color);
            }
        } else {
            for (size_t i = 0; i < points.size(); ++i) {
                const auto &a = points[i];
                const auto &b = points[(i + 1) % points.size()];
                drawLine(a.x, a.y, b.x, b.y, color, lineWidth);
            }
        }
    }
};
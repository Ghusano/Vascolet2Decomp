// Renderer: Direct3D 9. Draws at the game's size and scales the finished picture to the window.
#pragma once
#include "engine/DisplayObject.h"
#include "engine/ImageMap.h"
#include "engine/Settings.h"

struct IDirect3D9;
struct IDirect3DDevice9;
struct IDirect3DSurface9;
struct IDirect3DVertexBuffer9;

namespace bat {

class Renderer {
public:
    explicit Renderer(const RendererSettings& settings);    // 0x4ca870, 0x4ca9d0
    ~Renderer();                                            // 0x4ca910
    static Renderer& instance() { return *current; }
    static bool exists() { return current != nullptr; }

    bool begin(bool clear);                                 // 0x4caea0
    void end();                                             // 0x4caf60
    void drawImage(const Image& image, const Transform& world, float alpha, const Color& color, ColorMode colorMode,
                   BlendMode blendMode, bool smooth);       // 0x4cb190
    void drawLine(const Vec2& from, const Vec2& to, const Transform& world, const Color& color,
                  BlendMode blendMode);                     // 0x4cb3d0
    bool releaseDevice();                                   // 0x4cb0e0
    bool restoreDevice();                                   // 0x4cb140

    Rect outputRect() const;                                // 0x4ba4a0: where the picture lands in the window

    IDirect3DDevice9* device() const { return d3dDevice; }

    bool vsync;                                             // +0x08
    bool keepAspect;                                        // +0x09: false = stretch over the whole window
    Color borderColor;                                      // +0x0c
    Color clearColor;                                       // +0x1c
    bool sharpScaling;                                      // +0x2c

private:
    bool createDevice();                                    // 0x4ca9d0
    void createRenderTarget();                              // 0x4cab00
    void createVertexBuffers();                             // 0x4cab80
    void setInitialState();                                 // 0x4cacd0
    void setBlendMode(BlendMode mode);                      // 0x4cb550

    IDirect3D9* d3d = nullptr;                              // +0x40
    IDirect3DDevice9* d3dDevice = nullptr;                  // +0x44
    IDirect3DSurface9* sceneTarget = nullptr;               // +0x48: null if the window has the game's size
    IDirect3DSurface9* windowTarget = nullptr;              // +0x4c
    IDirect3DVertexBuffer9* quadBuffer = nullptr;           // +0x50
    IDirect3DVertexBuffer9* lineBuffer = nullptr;           // +0x54
    static Renderer* current;                               // 0x5abfb8
};

}  // namespace bat

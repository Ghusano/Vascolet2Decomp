#include "engine/Renderer.h"
#include <cstring>
#include <windows.h>
#include <d3d9.h>
#include "engine/App.h"
#include "engine/Display.h"
#include "engine/Log.h"
#include "engine/MathUtil.h"
#include "engine/TestHooks.h"

namespace bat {

namespace {

constexpr DWORD kQuadFormat = D3DFVF_XYZ | D3DFVF_TEX1;
constexpr DWORD kLineFormat = D3DFVF_XYZ | D3DFVF_DIFFUSE;

struct QuadVertex { float x, y, z, u, v; };
struct LineVertex { float x, y, z; DWORD color; };

D3DMATRIX identityMatrix() {
    D3DMATRIX m = {};
    m._11 = m._22 = m._33 = m._44 = 1.0f;
    return m;
}

// 0x4cb630: 0..1 -> 0..255 by cutting off the decimals
DWORD packColor(const Color& color, float alpha) {
    auto channel = [](float v) { return static_cast<DWORD>(static_cast<int>(v * 255.0f)) & 0xff; };
    return channel(alpha) << 24 | channel(color.r) << 16 | channel(color.g) << 8 | channel(color.b);
}

// 0x4cb6e0
DWORD packOpaqueColor(const Color& color) { return packColor(color, 1.0f); }

// 0x4caa90
D3DPRESENT_PARAMETERS presentParameters(bool vsync) {
    const Display& display = Display::instance();
    D3DPRESENT_PARAMETERS p = {};
    p.BackBufferWidth = display.outputWidth;
    p.BackBufferHeight = display.outputHeight;
    p.BackBufferFormat = D3DFMT_X8R8G8B8;
    p.BackBufferCount = 1;
    p.SwapEffect = D3DSWAPEFFECT_DISCARD;
    p.hDeviceWindow = display.window;
    p.Windowed = !display.fullscreen;
    p.PresentationInterval = vsync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE;
    return p;
}

template <class T> void releaseAndClear(T*& object) {
    if (object) object->Release();
    object = nullptr;
}

}  // namespace

Renderer* Renderer::current = nullptr;

// 0x4ca870
Renderer::Renderer(const RendererSettings& settings)
    : vsync(settings.vsync), keepAspect(settings.keepAspect), borderColor(settings.borderColor),
      clearColor(settings.clearColor), sharpScaling(settings.sharpScaling) {
    current = this;
    if (!createDevice()) logWarning(L"Direct3D 9 could not be started");
}

// 0x4ca910
Renderer::~Renderer() {
    releaseDevice();
    releaseAndClear(d3dDevice);
    releaseAndClear(d3d);
    current = nullptr;
}

// 0x4ca9d0
bool Renderer::createDevice() {
    d3d = Direct3DCreate9(D3D_SDK_VERSION);
    if (!d3d) return false;
    D3DCAPS9 caps = {};
    d3d->GetDeviceCaps(0, D3DDEVTYPE_HAL, &caps);
    // The original does not ask for FPU_PRESERVE, which leaves the x87 unit in float precision. This build calculates
    // with SSE floats, and only the C library still uses x87: there full precision is wanted.
    DWORD flags = caps.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT ? D3DCREATE_HARDWARE_VERTEXPROCESSING
                                                                : D3DCREATE_SOFTWARE_VERTEXPROCESSING;
    flags |= D3DCREATE_FPU_PRESERVE;
    D3DPRESENT_PARAMETERS parameters = presentParameters(vsync);
    if (FAILED(d3d->CreateDevice(0, D3DDEVTYPE_HAL, Display::instance().window, flags, &parameters, &d3dDevice))) {
        d3dDevice = nullptr;
        return false;
    }
    createRenderTarget();
    createVertexBuffers();
    setInitialState();
    return true;
}

// 0x4cab00
void Renderer::createRenderTarget() {
    const Display& display = Display::instance();
    if (display.outputWidth == display.gameWidth && display.outputHeight == display.gameHeight) return;
    if (FAILED(d3dDevice->GetRenderTarget(0, &windowTarget))) return;
    D3DSURFACE_DESC desc;
    windowTarget->GetDesc(&desc);
    d3dDevice->CreateRenderTarget(display.gameWidth, display.gameHeight, desc.Format, desc.MultiSampleType,
                                  desc.MultiSampleQuality, FALSE, &sceneTarget, nullptr);
}

// 0x4cab80
void Renderer::createVertexBuffers() {
    // A square of size 1 around the origin; y points up, as Direct3D has it.
    static const QuadVertex quad[4] = {
        { 0.5f,  0.5f, 0.0f, 1.0f, 0.0f},
        { 0.5f, -0.5f, 0.0f, 1.0f, 1.0f},
        {-0.5f,  0.5f, 0.0f, 0.0f, 0.0f},
        {-0.5f, -0.5f, 0.0f, 0.0f, 1.0f},
    };
    static const LineVertex line[2] = {};
    void* data;
    d3dDevice->CreateVertexBuffer(sizeof quad, D3DUSAGE_WRITEONLY, kQuadFormat, D3DPOOL_DEFAULT, &quadBuffer, nullptr);
    if (quadBuffer && SUCCEEDED(quadBuffer->Lock(0, 0, &data, 0))) {
        std::memcpy(data, quad, sizeof quad);
        quadBuffer->Unlock();
    }
    d3dDevice->CreateVertexBuffer(sizeof line, D3DUSAGE_WRITEONLY, kLineFormat, D3DPOOL_DEFAULT, &lineBuffer, nullptr);
    if (lineBuffer && SUCCEEDED(lineBuffer->Lock(0, 0, &data, 0))) {
        std::memcpy(data, line, sizeof line);
        lineBuffer->Unlock();
    }
}

// 0x4cacd0
void Renderer::setInitialState() {
    d3dDevice->SetFVF(kQuadFormat);
    d3dDevice->SetRenderState(D3DRS_LIGHTING, FALSE);
    d3dDevice->SetRenderState(D3DRS_ZENABLE, FALSE);
    d3dDevice->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE);
    d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_MODULATE);
    d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
    d3dDevice->SetTextureStageState(0, D3DTSS_ALPHAARG2, D3DTA_TFACTOR);
    d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE);
    d3dDevice->SetTextureStageState(0, D3DTSS_COLORARG2, D3DTA_TFACTOR);
    d3dDevice->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_COUNT2);
    d3dDevice->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE);
    d3dDevice->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);

    D3DMATRIX m = identityMatrix();
    d3dDevice->SetTransform(D3DTS_WORLD, &m);
    d3dDevice->SetTransform(D3DTS_VIEW, &m);
    // Centre of the picture = (0, 0), one unit = one pixel.
    m._11 = 1.0f / Display::instance().halfGameWidth();
    m._22 = 1.0f / Display::instance().halfGameHeight();
    m._33 = -1.0f;
    d3dDevice->SetTransform(D3DTS_PROJECTION, &m);
}

// 0x4cb0e0
bool Renderer::releaseDevice() {
    releaseAndClear(lineBuffer);
    releaseAndClear(quadBuffer);
    releaseAndClear(sceneTarget);
    releaseAndClear(windowTarget);
    return true;
}

// 0x4cb140
bool Renderer::restoreDevice() {
    if (!d3dDevice) return false;
    D3DPRESENT_PARAMETERS parameters = presentParameters(vsync);
    if (FAILED(d3dDevice->Reset(&parameters))) return false;
    createRenderTarget();
    createVertexBuffers();
    setInitialState();
    return true;
}

// 0x4caea0
bool Renderer::begin(bool clear) {
    if (!d3dDevice) return false;
    const HRESULT status = d3dDevice->TestCooperativeLevel();
    if (FAILED(status)) {
        if (status != D3DERR_DEVICENOTRESET) return false;
        App::instance().releaseDevice();
        if (!App::instance().restoreDevice()) return false;
    }
    if (sceneTarget) d3dDevice->SetRenderTarget(0, sceneTarget);
    if (clear) d3dDevice->Clear(0, nullptr, D3DCLEAR_TARGET, packOpaqueColor(clearColor), 1.0f, 0);
    d3dDevice->BeginScene();
    d3dDevice->SetStreamSource(0, quadBuffer, 0, sizeof(QuadVertex));
    return true;
}

// 0x4caf60
void Renderer::end() {
    if (sceneTarget) {
        d3dDevice->SetRenderTarget(0, windowTarget);
        const Rect area = outputRect();
        const Display& display = Display::instance();
        if (area.x != 0.0f || area.y != 0.0f || area.w != static_cast<float>(display.outputWidth) ||
            area.h != static_cast<float>(display.outputHeight))
            d3dDevice->Clear(0, nullptr, D3DCLEAR_TARGET, packOpaqueColor(borderColor), 1.0f, 0);
        const RECT target = {static_cast<LONG>(area.x), static_cast<LONG>(area.y), static_cast<LONG>(area.x + area.w),
                             static_cast<LONG>(area.y + area.h)};
        IDirect3DSurface9* backBuffer = nullptr;
        if (SUCCEEDED(d3dDevice->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuffer))) {
            d3dDevice->StretchRect(sceneTarget, nullptr, backBuffer, &target,
                                   sharpScaling ? D3DTEXF_POINT : D3DTEXF_LINEAR);
            backBuffer->Release();
        }
    }
    d3dDevice->EndScene();
    testhooks::beforePresent(d3dDevice);
    d3dDevice->Present(nullptr, nullptr, nullptr, nullptr);
}

// 0x4ba4a0
Rect Renderer::outputRect() const {
    const Display& display = Display::instance();
    const float outputWidth = static_cast<float>(display.outputWidth);
    const float outputHeight = static_cast<float>(display.outputHeight);
    Rect area;
    if (!keepAspect) {
        area.w = outputWidth;
        area.h = outputHeight;
        return area;
    }
    const float aspect = static_cast<float>(display.gameWidth) / static_cast<float>(display.gameHeight);
    if (aspect < outputWidth / outputHeight) {
        const float w = outputHeight * aspect < outputWidth ? outputHeight * aspect : outputWidth;
        area.x = math::floor(static_cast<float>(display.outputWidth >> 1) - w * 0.5f + 0.5f);
        area.w = math::floor(w + 0.5f);
        area.h = outputHeight;
    } else {
        const float h = outputWidth / aspect < outputHeight ? outputWidth / aspect : outputHeight;
        area.y = math::floor(static_cast<float>(display.outputHeight >> 1) - h * 0.5f + 0.5f);
        area.w = outputWidth;
        area.h = math::floor(h + 0.5f);
    }
    return area;
}

// 0x4cb190
void Renderer::drawImage(const Image& image, const Transform& world, float alpha, const Color& color,
                         ColorMode colorMode, BlendMode blendMode, bool smooth) {
    setBlendMode(blendMode);
    d3dDevice->SetRenderState(D3DRS_TEXTUREFACTOR, packColor(color, alpha));
    DWORD operation = colorMode == ColorMode::Multiply ? D3DTOP_MODULATE : D3DTOP_ADD;
    if (blendMode == BlendMode::Silhouette) operation = D3DTOP_SELECTARG2;
    d3dDevice->SetTextureStageState(0, D3DTSS_COLOROP, operation);
    d3dDevice->SetTexture(0, image.texture->handle);
    const DWORD filter = smooth ? D3DTEXF_LINEAR : D3DTEXF_POINT;
    d3dDevice->SetSamplerState(0, D3DSAMP_MINFILTER, filter);
    d3dDevice->SetSamplerState(0, D3DSAMP_MAGFILTER, filter);

    Transform square;       // the unit square -> the picture, with its registration point at (0, 0)
    square.a = image.rect.w;
    square.d = image.rect.h;
    square.tx = image.rect.w * 0.5f - image.registration.x;
    square.ty = image.rect.h * 0.5f - image.registration.y;
    const Transform t = math::combine(world, square);

    // Half a pixel of offset puts the texture's pixels exactly on the screen's. y is turned upside down.
    D3DMATRIX m = identityMatrix();
    m._11 = t.a;
    m._12 = -t.b;
    m._21 = -t.c;
    m._22 = t.d;
    m._41 = t.tx - 0.5f;
    m._42 = 0.5f - t.ty;
    d3dDevice->SetTransform(D3DTS_WORLD, &m);

    const float textureWidth = static_cast<float>(image.texture->width);
    const float textureHeight = static_cast<float>(image.texture->height);
    m = identityMatrix();
    m._11 = image.rect.w / textureWidth;
    m._22 = image.rect.h / textureHeight;
    m._31 = image.rect.x / textureWidth;
    m._32 = image.rect.y / textureHeight;
    d3dDevice->SetTransform(D3DTS_TEXTURE0, &m);
    d3dDevice->DrawPrimitive(D3DPT_TRIANGLESTRIP, 0, 2);
}

// 0x4cb3d0
void Renderer::drawLine(const Vec2& from, const Vec2& to, const Transform& world, const Color& color,
                        BlendMode blendMode) {
    d3dDevice->SetFVF(kLineFormat);
    d3dDevice->SetStreamSource(0, lineBuffer, 0, sizeof(LineVertex));
    setBlendMode(blendMode);
    // original quirk: the colour operation of the last picture stays in use
    d3dDevice->SetTexture(0, nullptr);

    D3DMATRIX m = identityMatrix();
    m._11 = world.a;
    m._12 = -world.b;
    m._21 = world.c;
    m._22 = -world.d;
    m._41 = world.tx - 0.5f;
    m._42 = 0.5f - world.ty;
    d3dDevice->SetTransform(D3DTS_WORLD, &m);

    const DWORD packed = packColor(color, color.a);
    const LineVertex line[2] = {{from.x, from.y, 0.0f, packed}, {to.x, to.y, 0.0f, packed}};
    void* data;
    if (SUCCEEDED(lineBuffer->Lock(0, 0, &data, 0))) {
        std::memcpy(data, line, sizeof line);
        lineBuffer->Unlock();
    }
    d3dDevice->DrawPrimitive(D3DPT_LINELIST, 0, 1);
    d3dDevice->SetFVF(kQuadFormat);
    d3dDevice->SetStreamSource(0, quadBuffer, 0, sizeof(QuadVertex));
}

// 0x4cb550
void Renderer::setBlendMode(BlendMode mode) {
    if (mode == BlendMode::Opaque) {
        d3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE);
        return;
    }
    const bool additive = mode == BlendMode::Additive0 || mode == BlendMode::Additive;
    d3dDevice->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE);
    d3dDevice->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_SRCALPHA);
    d3dDevice->SetRenderState(D3DRS_DESTBLEND, additive ? D3DBLEND_ONE : D3DBLEND_INVSRCALPHA);
}

}  // namespace bat

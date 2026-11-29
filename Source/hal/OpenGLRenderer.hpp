#pragma once

#include "IRenderer.hpp"
#include <unordered_map>
#include <vector>

namespace gta2::hal {

// Cross-platform OpenGL 2.1 / OpenGL ES 2.0 / WebGL 1.0 renderer.
//
// No OpenGL headers are included here: the GL entry points and constants are
// declared in OpenGLRenderer.cpp and resolved at runtime through a proc loader
// (e.g. SDL_GL_GetProcAddress). This keeps the renderer buildable on any
// platform, including Emscripten/WebGL where there is no native GL library.
class OpenGLRenderer : public IRenderer {
public:
    bool Initialize(IWindowSystem* pWindow) override;
    void Shutdown() override;

    void BeginScene() override;
    void EndScene() override;
    void Clear(u32 colorARGB) override;
    void SetViewport(s32 x, s32 y, s32 width, s32 height) override;

    void DrawTriangle(const HalVertex* verts, TextureHandle texture, u32 flags, u32 diffuseColor) override;
    void DrawQuad(const HalVertex* verts, TextureHandle texture, u32 flags, u32 diffuseColor) override;

    void SetAmbient(f32 ambient) override;
    void DrawLights(const HalLight* lights, size_t count) override;

    TextureHandle RegisterTexture(const TextureDesc& desc) override;
    void UpdateTexture(TextureHandle handle, const void* pPixels, const u16* pPalette,
                       const u32* pPaletteRGBA = nullptr, u16 width = 0, u16 height = 0) override;
    void UnregisterTexture(TextureHandle handle) override;

    void SetPalette(TextureHandle texture, const u16* pPalette, const u32* pPaletteRGBA = nullptr) override;
    void SetGamma(f32 gamma) override;

    bool CaptureScreenshot(const char* ppmPath) override;

    // Provide the GL entry-point resolver (e.g. SDL_GL_GetProcAddress). Must be
    // called after the GL context is current and before Initialize/rendering.
    static void SetProcLoader(void* (*pLoader)(const char* name));

private:
    void DrawPrimitive(const HalVertex* verts, int count, unsigned int mode,
                       TextureHandle texture, u32 flags);

    IWindowSystem* mWindow = nullptr;
    bool mReady = false;

    unsigned int mProgram = 0;
    int mPositionAttrib = -1;
    int mColorAttrib = -1;
    int mTexCoordAttrib = -1;
    int mLightAttrib = -1;
    int mProjUniform = -1;
    int mTextureUniform = -1;
    int mUseTextureUniform = -1;
    int mBlendModeUniform = -1;
    int mAmbientLoc = -1;
    int mLightEnabledLoc = -1;
    f32 mAmbient = 1.0f;

    unsigned int mVbo = 0;
    unsigned int mLightTex = 0;

    struct TexInfo {
        unsigned int glId = 0;
        u16 width = 0;
        u16 height = 0;
        u8 bitsPerPixel = 0;
        bool bTransparent = false;
        const u16* pPalette = nullptr;
        const u32* pPaletteRGBA = nullptr;
        const void* pPixels = nullptr;
        u32 srcStride = 0;
    };
    std::unordered_map<TextureHandle, TexInfo> mTextures;
    TextureHandle mNextTextureHandle = 1;
};

} // namespace gta2::hal
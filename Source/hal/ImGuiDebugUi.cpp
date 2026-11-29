#include "ImGuiDebugUi.hpp"

#if defined(GTA2_IMGUI)
#include "MenuOptionsGui.hpp"
#include "DevWindow.hpp"
#endif

#include "imgui.h"
#include "imgui_backends/imgui_impl_sdl2.h"
#include "imgui_backends/imgui_impl_opengl3.h"
#include "types.hpp"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <cstdio>

namespace gta2::hal {

namespace {

// SDL_opengl.h only exposes OpenGL 1.1 declarations. The entry points used
// in Render() are resolved at runtime via SDL_GL_GetProcAddress, mirroring the
// OpenGLRenderer approach (Source/hal/OpenGLRenderer.cpp:187). This avoids
// needing to link libGL directly, keeping the modern portable build able to run
// on any platform with an SDL-provided GL context.
static void (*glGetIntegervPtr)(GLenum pname, GLint* data) = nullptr;
static GLboolean (*glIsEnabledPtr)(GLenum cap) = nullptr;
static void (*glBindTexturePtr)(GLenum target, GLuint texture) = nullptr;
static void (*glViewportPtr)(GLint x, GLint y, GLsizei width, GLsizei height) = nullptr;
static void (*glScissorPtr)(GLint x, GLint y, GLsizei width, GLsizei height) = nullptr;
static void (*glEnablePtr)(GLenum cap) = nullptr;
static void (*glDisablePtr)(GLenum cap) = nullptr;
static void (*glUseProgramPtr)(GLuint program) = nullptr;
static void (*glBindSamplerPtr)(GLuint unit, GLuint sampler) = nullptr;
static void (*glBindBufferPtr)(GLenum target, GLuint buffer) = nullptr;
static void (*glBindVertexArrayPtr)(GLuint array) = nullptr;
static void (*glBlendFuncSeparatePtr)(GLenum srcRgb, GLenum dstRgb, GLenum srcAlpha, GLenum dstAlpha) = nullptr;
static void (*glBlendEquationSeparatePtr)(GLenum modeRgb, GLenum modeAlpha) = nullptr;

} // namespace

ImGuiDebugUi::ImGuiDebugUi() = default;

ImGuiDebugUi::~ImGuiDebugUi() {
    Shutdown();
#if defined(GTA2_IMGUI)
    delete mOptionsGui;
    delete mDevWindow;
#endif
}

bool ImGuiDebugUi::Initialize(void* sdlWindow, void* glContext) {
    mSdlWindow = sdlWindow;
    mGlContext = glContext;

    // Create ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;
    io.IniFilename = nullptr; // Don't save imgui.ini

    // Setup style
    ImGui::StyleColorsDark();

    // Initialize SDL2 backend
    if (!ImGui_ImplSDL2_InitForOpenGL(static_cast<SDL_Window*>(mSdlWindow), static_cast<SDL_GLContext>(mGlContext))) {
        GTA2_VLOG("[ImGui] Failed to initialize SDL2 backend\n");
        return false;
    }

    // Initialize OpenGL3 backend
    // Use GLSL 120 for OpenGL 2.1 compatibility
    const char* glsl_version = "#version 120";
    if (!ImGui_ImplOpenGL3_Init(glsl_version)) {
        GTA2_VLOG("[ImGui] Failed to initialize OpenGL3 backend\n");
        ImGui_ImplSDL2_Shutdown();
        return false;
    }

#if defined(GTA2_IMGUI)
    // Create options GUI
    mOptionsGui = new MenuOptionsGui();
    // Create dev window
    mDevWindow = new DevWindow();
#endif

    mInitialized = true;
    GTA2_VLOG("[ImGui] Initialized successfully (version %s)\n", IMGUI_VERSION);

    // Resolve OpenGL entry points SDL_opengl.h does not provide, so no direct
    // libGL link is required (mirrors OpenGLRenderer). The GL context is current
    // here (EngineRunner.cpp initializes the renderer before ImGui).
    glGetIntegervPtr = reinterpret_cast<decltype(glGetIntegervPtr)>(SDL_GL_GetProcAddress("glGetIntegerv"));
    glIsEnabledPtr = reinterpret_cast<decltype(glIsEnabledPtr)>(SDL_GL_GetProcAddress("glIsEnabled"));
    glBindTexturePtr = reinterpret_cast<decltype(glBindTexturePtr)>(SDL_GL_GetProcAddress("glBindTexture"));
    glViewportPtr = reinterpret_cast<decltype(glViewportPtr)>(SDL_GL_GetProcAddress("glViewport"));
    glScissorPtr = reinterpret_cast<decltype(glScissorPtr)>(SDL_GL_GetProcAddress("glScissor"));
    glEnablePtr = reinterpret_cast<decltype(glEnablePtr)>(SDL_GL_GetProcAddress("glEnable"));
    glDisablePtr = reinterpret_cast<decltype(glDisablePtr)>(SDL_GL_GetProcAddress("glDisable"));
    glUseProgramPtr = reinterpret_cast<decltype(glUseProgramPtr)>(SDL_GL_GetProcAddress("glUseProgram"));
    glBindSamplerPtr = reinterpret_cast<decltype(glBindSamplerPtr)>(SDL_GL_GetProcAddress("glBindSampler"));
    glBindBufferPtr = reinterpret_cast<decltype(glBindBufferPtr)>(SDL_GL_GetProcAddress("glBindBuffer"));
    glBindVertexArrayPtr = reinterpret_cast<decltype(glBindVertexArrayPtr)>(SDL_GL_GetProcAddress("glBindVertexArray"));
    glBlendFuncSeparatePtr = reinterpret_cast<decltype(glBlendFuncSeparatePtr)>(SDL_GL_GetProcAddress("glBlendFuncSeparate"));
    glBlendEquationSeparatePtr = reinterpret_cast<decltype(glBlendEquationSeparatePtr)>(SDL_GL_GetProcAddress("glBlendEquationSeparate"));

    return true;
}

void ImGuiDebugUi::Shutdown() {
    if (!mInitialized) return;

#if defined(GTA2_IMGUI)
    delete mOptionsGui;
    mOptionsGui = nullptr;
    delete mDevWindow;
    mDevWindow = nullptr;
#endif

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplSDL2_Shutdown();
    ImGui::DestroyContext();

    mInitialized = false;
    mVisible = false;
    GTA2_VLOG("[ImGui] Shutdown complete\n");
}

void ImGuiDebugUi::ShowOptionsGui() {
#if defined(GTA2_IMGUI)
    mShowOptionsGui = true;
#endif
}

void ImGuiDebugUi::ToggleDevWindow() {
#if defined(GTA2_IMGUI)
    if (mDevWindow) {
        mDevWindow->Toggle();
    }
#endif
}

bool ImGuiDebugUi::IsDevWindowVisible() const {
#if defined(GTA2_IMGUI)
    return mDevWindow ? mDevWindow->IsVisible() : false;
#else
    return false;
#endif
}

void ImGuiDebugUi::NewFrame() {
    if (!mInitialized) return;

    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplSDL2_NewFrame();
    ImGui::NewFrame();

    // Show demo window for testing (toggle with mShowDemoWindow)
    if (mShowDemoWindow) {
        ImGui::ShowDemoWindow(&mShowDemoWindow);
    }

#if defined(GTA2_IMGUI)
    // Show options GUI if requested
    if (mShowOptionsGui && mOptionsGui) {
        if (!mOptionsGui->Show()) {
            mShowOptionsGui = false;
        }
    }

    // Show dev window if visible
    if (mDevWindow && mDevWindow->IsVisible()) {
        mDevWindow->Render();
    }
#endif
}

void ImGuiDebugUi::Render() {
    if (!mInitialized) return;

    ImGui::Render();

    // Save GL state
    GLint last_program; glGetIntegervPtr(GL_CURRENT_PROGRAM, &last_program);
    GLint last_texture; glGetIntegervPtr(GL_TEXTURE_BINDING_2D, &last_texture);
    GLint last_sampler; glGetIntegervPtr(GL_SAMPLER_BINDING, &last_sampler);
    GLint last_array_buffer; glGetIntegervPtr(GL_ARRAY_BUFFER_BINDING, &last_array_buffer);
    GLint last_element_array_buffer; glGetIntegervPtr(GL_ELEMENT_ARRAY_BUFFER_BINDING, &last_element_array_buffer);
    GLint last_vertex_array; glGetIntegervPtr(GL_VERTEX_ARRAY_BINDING, &last_vertex_array);
    GLint last_blend_src_rgb; glGetIntegervPtr(GL_BLEND_SRC_RGB, &last_blend_src_rgb);
    GLint last_blend_dst_rgb; glGetIntegervPtr(GL_BLEND_DST_RGB, &last_blend_dst_rgb);
    GLint last_blend_src_alpha; glGetIntegervPtr(GL_BLEND_SRC_ALPHA, &last_blend_src_alpha);
    GLint last_blend_dst_alpha; glGetIntegervPtr(GL_BLEND_DST_ALPHA, &last_blend_dst_alpha);
    GLint last_blend_equation_rgb; glGetIntegervPtr(GL_BLEND_EQUATION_RGB, &last_blend_equation_rgb);
    GLint last_blend_equation_alpha; glGetIntegervPtr(GL_BLEND_EQUATION_ALPHA, &last_blend_equation_alpha);
    GLint last_viewport[4]; glGetIntegervPtr(GL_VIEWPORT, last_viewport);
    GLint last_scissor_box[4]; glGetIntegervPtr(GL_SCISSOR_BOX, last_scissor_box);
    GLboolean last_enable_blend = glIsEnabledPtr(GL_BLEND);
    GLboolean last_enable_cull_face = glIsEnabledPtr(GL_CULL_FACE);
    GLboolean last_enable_depth_test = glIsEnabledPtr(GL_DEPTH_TEST);
    GLboolean last_enable_scissor_test = glIsEnabledPtr(GL_SCISSOR_TEST);
    GLboolean last_enable_primitive_restart = glIsEnabledPtr(GL_PRIMITIVE_RESTART);

    // Setup render state for ImGui
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    // Restore GL state
    glUseProgramPtr(last_program);
    glBindTexturePtr(GL_TEXTURE_2D, last_texture);
    glBindSamplerPtr(0, last_sampler);
    glBindBufferPtr(GL_ARRAY_BUFFER, last_array_buffer);
    glBindBufferPtr(GL_ELEMENT_ARRAY_BUFFER, last_element_array_buffer);
    glBindVertexArrayPtr(last_vertex_array);
    glBlendFuncSeparatePtr(last_blend_src_rgb, last_blend_dst_rgb, last_blend_src_alpha, last_blend_dst_alpha);
    glBlendEquationSeparatePtr(last_blend_equation_rgb, last_blend_equation_alpha);
    glViewportPtr(last_viewport[0], last_viewport[1], last_viewport[2], last_viewport[3]);
    glScissorPtr(last_scissor_box[0], last_scissor_box[1], last_scissor_box[2], last_scissor_box[3]);

    if (last_enable_blend) glEnablePtr(GL_BLEND); else glDisablePtr(GL_BLEND);
    if (last_enable_cull_face) glEnablePtr(GL_CULL_FACE); else glDisablePtr(GL_CULL_FACE);
    if (last_enable_depth_test) glEnablePtr(GL_DEPTH_TEST); else glDisablePtr(GL_DEPTH_TEST);
    if (last_enable_scissor_test) glEnablePtr(GL_SCISSOR_TEST); else glDisablePtr(GL_SCISSOR_TEST);
    if (last_enable_primitive_restart) glEnablePtr(GL_PRIMITIVE_RESTART); else glDisablePtr(GL_PRIMITIVE_RESTART);
}

void ImGuiDebugUi::ProcessEvent(const void* sdlEvent) {
    if (!mInitialized) return;
    ImGui_ImplSDL2_ProcessEvent(static_cast<const SDL_Event*>(sdlEvent));
}

bool ImGuiDebugUi::WantCaptureKeyboard() const {
    if (!mInitialized) return false;
    return ImGui::GetIO().WantCaptureKeyboard;
}

bool ImGuiDebugUi::WantCaptureMouse() const {
    if (!mInitialized) return false;
    return ImGui::GetIO().WantCaptureMouse;
}

void ImGuiDebugUi::SetVisible(bool visible) {
    mVisible = visible;
    if (mInitialized) {
        ImGui::GetIO().ConfigFlags &= ~ImGuiConfigFlags_NoMouseCursorChange;
    }
}

bool ImGuiDebugUi::IsVisible() const {
    return mVisible;
}

} // namespace gta2::hal
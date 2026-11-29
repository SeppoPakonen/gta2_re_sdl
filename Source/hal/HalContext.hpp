#pragma once

#include "IWindowSystem.hpp"
#include "IEventSystem.hpp"
#include "IRenderer.hpp"
#include "IAudioBackend.hpp"
#include "IInputBackend.hpp"
#include "IFileSystem.hpp"
#include "IConfigBackend.hpp"
#include "ITimeSystem.hpp"
#include "IMoviePlayer.hpp"
#include "IDebugUi.hpp"
#include <string>

namespace gta2::hal {

struct HalContext {
    IWindowSystem*  pWindow     = nullptr;
    IEventSystem*   pEvents     = nullptr;
    IRenderer*      pRenderer   = nullptr;
    IAudioBackend*  pAudio      = nullptr;
    IInputBackend*  pInput      = nullptr;
    IFileSystem*    pFileSystem = nullptr;
    IConfigBackend* pConfig     = nullptr;
    ITimeSystem*    pTime       = nullptr;
    IMoviePlayer*   pMovie      = nullptr;
    IDebugUi*       pDebugUi    = nullptr;

    bool Initialize(const char* backendName);
    void Shutdown();
};

HalContext& GetHal();

// Returns the platform-appropriate config file path for the INI backend.
// Linux/FreeBSD: ~/.config/gta2/gta2.ini
// Windows: %APPDATA%/GTA2/gta2.ini
// Android: <externalFilesDir>/gta2.ini
// Emscripten: /user/gta2.ini
std::string GetConfigFilePath();

// Get the ImGui log sink instance (for GTA2_VLOG integration)
#if defined(GTA2_IMGUI)
class ImguiLogSink;
ImguiLogSink* GetImguiLogSink();
#endif

// Milliseconds since the process started (steady clock); for diagnostic logs.
u64 UptimeMs();

} // namespace gta2::hal
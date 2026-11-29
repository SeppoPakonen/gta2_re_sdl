#include "HalContext.hpp"
#include "types.hpp"
#include "NullMoviePlayer.hpp"
#if defined(GTA2_HAVE_FFMPEG)
#include "FFmpegMoviePlayer.hpp"
#endif
#include "VfsFileSystem.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <string>

#if defined(_WIN32)
#include <shlobj.h>
#elif defined(__ANDROID__)
#include <android_native_app_glue.h>
#include <jni.h>
#endif

#if defined(GTA2_IMGUI)
#include "ImguiLogSink.hpp"
#endif

namespace gta2::hal {

u64 UptimeMs() {
    static const std::chrono::steady_clock::time_point sStart = std::chrono::steady_clock::now();
    return static_cast<u64>(std::chrono::duration_cast<std::chrono::milliseconds>(
        std::chrono::steady_clock::now() - sStart).count());
}

std::string GetConfigFilePath() {
    std::string path;

#if defined(_WIN32)
    // Windows: %APPDATA%/GTA2/gta2.ini
    PWSTR appDataPath = nullptr;
    if (SUCCEEDED(SHGetKnownFolderPath(FOLDERID_RoamingAppData, 0, nullptr, &appDataPath))) {
        char buf[MAX_PATH];
        WideCharToMultiByte(CP_UTF8, 0, appDataPath, -1, buf, MAX_PATH, nullptr, nullptr);
        path = buf;
        CoTaskMemFree(appDataPath);
        path += "/GTA2";
    } else {
        // Fallback
        const char* appData = std::getenv("APPDATA");
        if (appData) {
            path = appData;
            path += "/GTA2";
        } else {
            path = ".";
        }
    }
#elif defined(__ANDROID__)
    // Android: <externalFilesDir>/gta2.ini
    // This requires JNI to get the context. For now, use a fallback.
    // The actual implementation would need to be called from Java/Kotlin side.
    path = "/data/user/0/com.gta2.re/files"; // Typical path, but not reliable
    // Note: Proper implementation needs JNI bridge from SDLActivity
#elif defined(__EMSCRIPTEN__)
    // Emscripten: /user/gta2.ini (synced to IndexedDB via Emscripten's IDBFS)
    path = "/user";
#else
    // Linux/FreeBSD/others: ~/.config/gta2/gta2.ini
    const char* home = std::getenv("HOME");
    if (home) {
        path = home;
        path += "/.config/gta2";
    } else {
        // Fallback to current directory
        path = ".";
    }
#endif

    // Create directory if it doesn't exist
#if !defined(__EMSCRIPTEN__)
    // Create directory recursively
    std::string cmd = "mkdir -p \"" + path + "\"";
    std::system(cmd.c_str());
#endif

    path += "/gta2.ini";
    return path;
}

#if defined(GTA2_IMGUI)
ImguiLogSink* GetImguiLogSink() {
    static ImguiLogSink sLogSink;
    return &sLogSink;
}
#endif

static HalContext sHalInstance;
static NullMoviePlayer sDefaultMovie;
#if defined(GTA2_HAVE_FFMPEG)
static FFmpegMoviePlayer sFFmpegMovie;
#endif
static VfsFileSystem sDefaultVfs;

HalContext& GetHal() {
    return sHalInstance;
}

bool HalContext::Initialize(const char* backendName) {
    GTA2_VLOG("[HAL] Initializing backend: %s\n", backendName ? backendName : "Default");
    if (!pMovie) {
#if defined(GTA2_HAVE_FFMPEG)
        pMovie = &sFFmpegMovie;
#else
        pMovie = &sDefaultMovie;
#endif
    }
    if (!pFileSystem) {
        sDefaultVfs.Initialize(".", ".");
        pFileSystem = &sDefaultVfs;
    }
    return true;
}

void HalContext::Shutdown() {
    if (pMovie)      { pMovie->Close(); }
    if (pAudio)      { pAudio->Shutdown(); }
    if (pRenderer)   { pRenderer->Shutdown(); }
    if (pInput)      { pInput->Shutdown(); }
    if (pWindow)     { pWindow->Shutdown(); }
    if (pFileSystem) { pFileSystem->Shutdown(); }
    GTA2_VLOG("[HAL] Shutdown complete.\n");
}

} // namespace gta2::hal
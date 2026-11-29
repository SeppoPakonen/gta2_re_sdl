#pragma once

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include <string>

namespace gta2 {

class MenuOptionsGui {
public:
    MenuOptionsGui();
    ~MenuOptionsGui();

    // Show the options GUI. Returns true if the GUI should continue to be shown,
    // false if the user closed it (clicked "OK" or "Cancel" or pressed Escape).
    bool Show();

    // Check if the GUI is currently open
    bool IsOpen() const { return mOpen; }

private:
    bool mOpen = false;
    int mCurrentTab = 0;

    // Tab rendering functions
    void RenderWelcomeTab();
    void RenderVideoTab();
    void RenderAudioTab();
    void RenderControlTab();
    void RenderNetworkTab();

    // Helper functions
    void LoadSettings();
    void SaveSettings();

    // Registry access helpers
    int GetInt(const char* section, const char* key, int defaultValue);
    void SetInt(const char* section, const char* key, int value);
    std::string GetString(const char* section, const char* key, const char* defaultValue);
    void SetString(const char* section, const char* key, const char* value);
    bool HasKey(const char* section, const char* key);
};

} // namespace gta2

#endif // GTA2_IMGUI
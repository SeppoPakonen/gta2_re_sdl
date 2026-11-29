#if defined(GTA2_IMGUI)

#include "MenuOptionsGui.hpp"
#include "hal/HalContext.hpp"
#include "registry.hpp"
#include "imgui.h"
#include <cstdio>

namespace gta2 {

MenuOptionsGui::MenuOptionsGui() {
    LoadSettings();
}

MenuOptionsGui::~MenuOptionsGui() = default;

bool MenuOptionsGui::Show() {
    if (!mOpen) {
        mOpen = true;
        mCurrentTab = 0;
        LoadSettings();
    }

    // Center the window
    ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->GetCenter(), ImGuiCond_Appearing, ImVec2(0.5f, 0.5f));
    ImGui::SetNextWindowSize(ImVec2(520, 440), ImGuiCond_FirstUseEver);

    ImGuiWindowFlags flags = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize;
    if (ImGui::Begin("Options", &mOpen, flags)) {
        if (ImGui::BeginTabBar("OptionsTabs")) {
            if (ImGui::BeginTabItem("Welcome")) {
                mCurrentTab = 0;
                RenderWelcomeTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Video")) {
                mCurrentTab = 1;
                RenderVideoTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Audio")) {
                mCurrentTab = 2;
                RenderAudioTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Control")) {
                mCurrentTab = 3;
                RenderControlTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Network")) {
                mCurrentTab = 4;
                RenderNetworkTab();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }

        // Bottom buttons
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 5));
        float buttonWidth = 80.0f;
        float windowWidth = ImGui::GetWindowWidth();
        float startX = windowWidth - buttonWidth * 2 - ImGui::GetStyle().ItemSpacing.x - ImGui::GetStyle().WindowPadding.x;

        ImGui::SetCursorPosX(startX);
        if (ImGui::Button("OK", ImVec2(buttonWidth, 0))) {
            SaveSettings();
            mOpen = false;
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(buttonWidth, 0))) {
            mOpen = false;
        }
    }
    ImGui::End();

    // Handle Escape key to close
    if (mOpen && ImGui::IsKeyPressed(ImGuiKey_Escape)) {
        mOpen = false;
    }

    return mOpen;
}

void MenuOptionsGui::LoadSettings() {
    // Settings are loaded on demand from registry
}

void MenuOptionsGui::SaveSettings() {
    // Settings are auto-saved via registry.cpp Set* functions
    // Force save the INI file
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        std::string configPath = gta2::hal::GetConfigFilePath();
        hal.pConfig->Save(configPath.c_str());
    }
}

int MenuOptionsGui::GetInt(const char* section, const char* key, int defaultValue) {
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        return hal.pConfig->GetInt(section, key, defaultValue);
    }
    return defaultValue;
}

void MenuOptionsGui::SetInt(const char* section, const char* key, int value) {
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        hal.pConfig->SetInt(section, key, value);
    }
}

std::string MenuOptionsGui::GetString(const char* section, const char* key, const char* defaultValue) {
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        return hal.pConfig->GetString(section, key, defaultValue);
    }
    return defaultValue ? defaultValue : "";
}

void MenuOptionsGui::SetString(const char* section, const char* key, const char* value) {
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        hal.pConfig->SetString(section, key, value);
    }
}

bool MenuOptionsGui::HasKey(const char* section, const char* key) {
    auto& hal = gta2::hal::GetHal();
    if (hal.pConfig) {
        return hal.pConfig->HasKey(section, key);
    }
    return false;
}

void MenuOptionsGui::RenderWelcomeTab() {
    ImGui::Text("Welcome to GTA2 Options");
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0, 10));

    // Language selector
    static int languageIdx = 0;
    const char* languages[] = { "English", "Spanish" };
    // The game reads only the first letter (TextTable ctor): 'e' English, 's' Spanish (data/e.gxt, s.gxt).
    languageIdx = (GetString("Option", "language", "e").c_str()[0] == 's') ? 1 : 0;

    ImGui::Text("Language:");
    ImGui::SameLine(150);
    if (ImGui::Combo("##Language", &languageIdx, languages, IM_ARRAYSIZE(languages))) {
        SetString("Option", "language", languageIdx == 0 ? "e" : "s");
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Text Speed
    int textSpeed = GetInt("Option", "text_speed", 3);
    ImGui::Text("Text Speed:");
    ImGui::SameLine(150);
    if (ImGui::SliderInt("##TextSpeed", &textSpeed, 1, 5)) {
        SetInt("Option", "text_speed", textSpeed);
    }
    ImGui::SameLine();
    ImGui::Text("(1=Slow, 5=Fast)");
}

void MenuOptionsGui::RenderVideoTab() {
    ImGui::Text("Video Options");
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0, 10));

    // Frame Rate Control
    int maxFrameRate = GetInt("Screen", "max_frame_rate", 60);
    int minFrameRate = GetInt("Screen", "min_frame_rate", 30);
    bool frameRateLimiter = (maxFrameRate > 0);

    if (ImGui::Checkbox("Frame Rate Limiter", &frameRateLimiter)) {
        if (frameRateLimiter) {
            SetInt("Screen", "max_frame_rate", maxFrameRate);
            SetInt("Screen", "min_frame_rate", minFrameRate);
        } else {
            SetInt("Screen", "max_frame_rate", 0);
            SetInt("Screen", "min_frame_rate", 0);
        }
    }
    if (frameRateLimiter) {
        ImGui::Indent();
        ImGui::Text("Max FPS:");
        ImGui::SameLine(150);
        if (ImGui::SliderInt("##MaxFPS", &maxFrameRate, 10, 120)) {
            SetInt("Screen", "max_frame_rate", maxFrameRate);
        }
        ImGui::Text("Min FPS:");
        ImGui::SameLine(150);
        if (ImGui::SliderInt("##MinFPS", &minFrameRate, 10, 120)) {
            SetInt("Screen", "min_frame_rate", minFrameRate);
        }
        ImGui::Unindent();
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Lighting
    int lighting = GetInt("Screen", "lighting", 1); // 0=Noon, 1=Dusk
    ImGui::Text("Lighting:");
    ImGui::SameLine(150);
    const char* lightingOptions[] = { "Noon", "Dusk" };
    if (ImGui::Combo("##Lighting", &lighting, lightingOptions, IM_ARRAYSIZE(lightingOptions))) {
        SetInt("Screen", "lighting", lighting);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Gamma
    int gamma = GetInt("Screen", "gamma", 10);
    ImGui::Text("Gamma Value:");
    ImGui::SameLine(150);
    if (ImGui::SliderInt("##Gamma", &gamma, 0, 30)) {
        SetInt("Screen", "gamma", gamma);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Display Options
    int explodingOn = GetInt("Screen", "exploding_on", 1);
    int doPlayMovie = GetInt("Screen", "do_play_movie", 1);
    ImGui::Text("Display Options:");
    if (ImGui::Checkbox("Exploding Scores", (bool*)&explodingOn)) {
        SetInt("Screen", "exploding_on", explodingOn);
    }
    if (ImGui::Checkbox("Play Movie", (bool*)&doPlayMovie)) {
        SetInt("Screen", "do_play_movie", doPlayMovie);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Screen Mode (read-only in modern build)
    ImGui::Text("Screen Mode:");
    ImGui::Indent();
    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Renderer: OpenGL (SDL)");
    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "Video: Default");
    ImGui::Unindent();
    ImGui::Dummy(ImVec2(0, 10));

    // Display Mode
    int startMode = GetInt("Screen", "start_mode", 0); // 0=Window, 1=Fullscreen
    ImGui::Text("Display Mode:");
    ImGui::SameLine(150);
    const char* displayModes[] = { "Window", "Full Screen" };
    if (ImGui::Combo("##DisplayMode", &startMode, displayModes, IM_ARRAYSIZE(displayModes))) {
        SetInt("Screen", "start_mode", startMode);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Special Recognition (compat flag)
    int specialRecog = GetInt("Screen", "special_recognition", 0);
    ImGui::Text("Having video problems?");
    ImGui::SameLine(150);
    if (ImGui::Checkbox("Special Recognition", (bool*)&specialRecog)) {
        SetInt("Screen", "special_recognition", specialRecog);
    }
}

void MenuOptionsGui::RenderAudioTab() {
    ImGui::Text("Audio Options");
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0, 10));

    // Effects Volume (0-13)
    int sfxVol = GetInt("Sound", "SFXVol", 10);
    ImGui::Text("Effects Volume:");
    ImGui::SameLine(150);
    if (ImGui::SliderInt("##SFXVol", &sfxVol, 0, 13)) {
        SetInt("Sound", "SFXVol", sfxVol);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Music Volume (0-13)
    int cdVol = GetInt("Sound", "CDVol", 10);
    ImGui::Text("Music Volume:");
    ImGui::SameLine(150);
    if (ImGui::SliderInt("##CDVol", &cdVol, 0, 13)) {
        SetInt("Sound", "CDVol", cdVol);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // 3D Sound
    int do3dSound = GetInt("Sound", "do_3d_sound", 1);
    if (ImGui::Checkbox("3D Sound Enabled", (bool*)&do3dSound)) {
        SetInt("Sound", "do_3d_sound", do3dSound);
    }
}

void MenuOptionsGui::RenderControlTab() {
    ImGui::Text("Control Options");
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0, 10));

    ImGui::Text("Current Control: Keyboard");
    ImGui::Dummy(ImVec2(0, 5));

    // Control table placeholder
    if (ImGui::BeginTable("ControlTable", 2, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Command", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Key", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableHeadersRow();

        // Sample control entries (in a real implementation, iterate all controls)
        const char* commands[] = { "Forward", "Backward", "Left", "Right", "Enter/Exit Vehicle",
                                   "Fire", "Brake", "Handbrake", "Look Back", "Change Weapon",
                                   "Previous Weapon", "Next Weapon", "Horn", "Special 1",
                                   "Special 2", "Pause" };
        const char* keys[] = { "Up", "Down", "Left", "Right", "Enter", "L-Ctrl", "Space",
                               "L-Shift", "Backspace", "Tab", "Q", "E", "H", "F", "G", "Esc" };

        for (int i = 0; i < 16; i++) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%s", commands[i]);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextColored(ImVec4(0.8f, 0.8f, 0.4f, 1.0f), "%s", keys[i]);
        }
        ImGui::EndTable();
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Preset buttons
    if (ImGui::Button("Default Keyboard")) {
        // Reset to default keyboard controls
    }
    ImGui::SameLine();
    if (ImGui::Button("\"Classic\" Keyboard")) {
        // Load classic keyboard preset
    }
    ImGui::SameLine();
    if (ImGui::Button("Controller")) {
        // Switch to controller layout
    }
}

void MenuOptionsGui::RenderNetworkTab() {
    ImGui::Text("Network Options");
    ImGui::Separator();
    ImGui::Dummy(ImVec2(0, 10));

    ImGui::Text("Protocols:");
    ImGui::Indent();
    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "TCP/IP");
    ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "IPX (not supported)");
    ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Modem (not supported)");
    ImGui::TextColored(ImVec4(0.5f, 0.5f, 0.5f, 1.0f), "Serial (not supported)");
    ImGui::Unindent();
    ImGui::Dummy(ImVec2(0, 10));

    // Connection data
    std::string connection = GetString("Network", "connection", "");
    char connBuf[256];
    strcpy(connBuf, connection.c_str());
    ImGui::Text("Connection Data:");
    ImGui::SameLine(150);
    ImGui::SetNextItemWidth(300);
    if (ImGui::InputText("##Connection", connBuf, sizeof(connBuf))) {
        SetString("Network", "connection", connBuf);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Show Player Names
    int showNames = GetInt("Network", "show_names", 1);
    if (ImGui::Checkbox("Show Player Names", (bool*)&showNames)) {
        SetInt("Network", "show_names", showNames);
    }
    ImGui::Dummy(ImVec2(0, 10));

    // Start Network Game (disabled)
    ImGui::BeginDisabled();
    if (ImGui::Button("Start Network Game")) {}
    ImGui::EndDisabled();
    ImGui::SameLine();
    ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1.0f), "(Not implemented in modern build)");
}

} // namespace gta2

#endif // GTA2_IMGUI
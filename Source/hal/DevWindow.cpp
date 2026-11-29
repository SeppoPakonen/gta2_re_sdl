#if defined(GTA2_IMGUI)

#include "DevWindow.hpp"
#include "ImguiLogSink.hpp"
#include "SoundTab.hpp"
#include "DevToolsGame.hpp"
#include "DevToolsScriptVm.hpp"
#include "DevToolsDemo.hpp"
#include "DevToolsEntities.hpp"
#include "hal/HalContext.hpp"
#include "hal/IConfigBackend.hpp"
#include "imgui.h"
#include <cstring>

namespace gta2::hal {

DevWindow::DevWindow() {
    mLogSink = GetImguiLogSink();
    mSoundTab = nullptr;
}

DevWindow::~DevWindow() {
    delete mSoundTab;
}

void DevWindow::Render() {
    if (!mVisible) return;

    ImGui::SetNextWindowSize(ImVec2(800, 600), ImGuiCond_FirstUseEver);
    ImGuiWindowFlags flags = ImGuiWindowFlags_MenuBar;

    if (ImGui::Begin("Developer Tools", &mVisible, flags)) {
        RenderToolbar();

        ImGui::Separator();

        if (ImGui::BeginTabBar("DevTabs")) {
            if (ImGui::BeginTabItem("Log")) {
                mCurrentTab = TAB_LOG;
                RenderLogTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Save/Load")) {
                mCurrentTab = TAB_SAVE_LOAD;
                gta2::devtools::RenderSaveLoadTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Developer")) {
                mCurrentTab = TAB_DEVELOPER;
                gta2::devtools::RenderDeveloperTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Script VM")) {
                mCurrentTab = TAB_SCRIPT_VM;
                gta2::devtools::RenderScriptVmTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Sound")) {
                mCurrentTab = TAB_SOUND;
                if (!mSoundTab) {
                    mSoundTab = new SoundTab(gta2::hal::GetHal().pAudio);
                }
                ImGui::Text("Sound tab - active");
                mSoundTab->Render();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Entity")) {
                mCurrentTab = TAB_ENTITY;
                gta2::devtools::RenderEntitiesTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Script Vars")) {
                mCurrentTab = TAB_SCRIPT_VARS;
                gta2::devtools::RenderScriptVarsTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Cheats")) {
                mCurrentTab = TAB_CHEATS;
                gta2::devtools::RenderCheatsTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Render")) {
                mCurrentTab = TAB_RENDER;
                gta2::devtools::RenderRenderTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Profiler")) {
                mCurrentTab = TAB_PROFILER;
                RenderProfilerTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Demo")) {
                mCurrentTab = TAB_DEMO;
                gta2::devtools::RenderDemoTab();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }
    ImGui::End();
}

void DevWindow::RenderToolbar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Log", nullptr, mCurrentTab == TAB_LOG)) mCurrentTab = TAB_LOG;
            if (ImGui::MenuItem("Save/Load", nullptr, mCurrentTab == TAB_SAVE_LOAD)) mCurrentTab = TAB_SAVE_LOAD;
            if (ImGui::MenuItem("Developer", nullptr, mCurrentTab == TAB_DEVELOPER)) mCurrentTab = TAB_DEVELOPER;
            if (ImGui::MenuItem("Script VM", nullptr, mCurrentTab == TAB_SCRIPT_VM)) mCurrentTab = TAB_SCRIPT_VM;
            if (ImGui::MenuItem("Sound", nullptr, mCurrentTab == TAB_SOUND)) mCurrentTab = TAB_SOUND;
            if (ImGui::MenuItem("Entity", nullptr, mCurrentTab == TAB_ENTITY)) mCurrentTab = TAB_ENTITY;
            if (ImGui::MenuItem("Script Vars", nullptr, mCurrentTab == TAB_SCRIPT_VARS)) mCurrentTab = TAB_SCRIPT_VARS;
            if (ImGui::MenuItem("Cheats", nullptr, mCurrentTab == TAB_CHEATS)) mCurrentTab = TAB_CHEATS;
            if (ImGui::MenuItem("Render", nullptr, mCurrentTab == TAB_RENDER)) mCurrentTab = TAB_RENDER;
            if (ImGui::MenuItem("Profiler", nullptr, mCurrentTab == TAB_PROFILER)) mCurrentTab = TAB_PROFILER;
            if (ImGui::MenuItem("Demo", nullptr, mCurrentTab == TAB_DEMO)) mCurrentTab = TAB_DEMO;
            ImGui::EndMenu();
        }

        ImGui::Dummy(ImVec2(200, 0));
        ImGui::SameLine();

        // Language selector in toolbar
        RenderLanguageSelector();

        if (ImGui::Button("Clear Log")) {
            if (mLogSink) mLogSink->Clear();
        }
        ImGui::SameLine();
        if (ImGui::Button("Close")) {
            mVisible = false;
        }
        ImGui::EndMenuBar();
    }
}

void DevWindow::RenderProfilerTab() {
    // Frame time over the last ~4 seconds at 60 Hz.
    mFrameMs[mFrameIdx] = ImGui::GetIO().DeltaTime * 1000.0f;
    mFrameIdx = (mFrameIdx + 1) % kFrameSamples;

    float last = mFrameMs[(mFrameIdx + kFrameSamples - 1) % kFrameSamples];
    ImGui::Text("Frame time: %.2f ms (%.1f FPS)", last, last > 0.0f ? 1000.0f / last : 0.0f);
    ImGui::PlotLines("##frametime", mFrameMs, kFrameSamples, mFrameIdx, "ms", 0.0f, 40.0f,
                     ImVec2(-1, 120));
    ImGui::Separator();
    gta2::devtools::RenderPoolsTab();
}

void DevWindow::RenderLanguageSelector() {
    static const char* const kLanguages[] = { "English", "Spanish" };
    IConfigBackend* pConfig = GetHal().pConfig;
    // The game reads only the first letter of this value: 'e' English, 's' Spanish.
    std::string lang = pConfig ? pConfig->GetString("Option", "language", "e") : std::string("e");
    int languageIdx = (!lang.empty() && lang[0] == 's') ? 1 : 0;

    ImGui::SetNextItemWidth(120);
    if (ImGui::Combo("##Language", &languageIdx, kLanguages, IM_ARRAYSIZE(kLanguages))) {
        if (pConfig) {
            pConfig->SetString("Option", "language", languageIdx == 0 ? "e" : "s");
        }
    }
    ImGui::SameLine();
    ImGui::TextDisabled("(Restart required)");
}

void DevWindow::RenderLogTab() {
    if (!mLogSink) return;

    // Filter controls
    static bool showTrace = true;
    static bool showDebug = true;
    static bool showInfo = true;
    static bool showWarn = true;
    static bool showError = true;
    static bool autoScroll = true;

    ImGui::Checkbox("Trace", &showTrace); ImGui::SameLine();
    ImGui::Checkbox("Debug", &showDebug); ImGui::SameLine();
    ImGui::Checkbox("Info", &showInfo); ImGui::SameLine();
    ImGui::Checkbox("Warn", &showWarn); ImGui::SameLine();
    ImGui::Checkbox("Error", &showError); ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &autoScroll);

    ImGui::Separator();

    // Get log entries
    std::vector<LogEntry> entries;
    mLogSink->GetEntries(entries);

    // Filter and display
    ImGui::BeginChild("LogEntries", ImVec2(0, 0), true);
    for (const auto& entry : entries) {
        bool show = false;
        switch (entry.severity) {
            case 0: show = showTrace; break;
            case 1: show = showDebug; break;
            case 2: show = showInfo; break;
            case 3: show = showWarn; break;
            case 4: show = showError; break;
        }
        if (!show) continue;

        ImVec4 color;
        switch (entry.severity) {
            case 0: color = ImVec4(0.5f, 0.5f, 0.5f, 1.0f); break; // Gray
            case 1: color = ImVec4(0.0f, 0.7f, 1.0f, 1.0f); break; // Blue
            case 2: color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); break; // White
            case 3: color = ImVec4(1.0f, 1.0f, 0.0f, 1.0f); break; // Yellow
            case 4: color = ImVec4(1.0f, 0.3f, 0.3f, 1.0f); break; // Red
            default: color = ImVec4(1.0f, 1.0f, 1.0f, 1.0f); break;
        }

        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextUnformatted(entry.message.c_str());
        ImGui::PopStyleColor();
    }

    if (autoScroll) {
        ImGui::SetScrollHereY(1.0f);
    }
    ImGui::EndChild();
}

} // namespace gta2::hal

#endif // GTA2_IMGUI
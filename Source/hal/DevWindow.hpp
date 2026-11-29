#pragma once

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include <string>

namespace gta2::hal {

class ImguiLogSink;
class SoundTab;

class DevWindow {
public:
    DevWindow();
    ~DevWindow();

    void Toggle() { mVisible = !mVisible; }
    bool IsVisible() const { return mVisible; }
    void SetVisible(bool visible) { mVisible = visible; }

    void Render();

private:
    enum Tab {
        TAB_LOG,
        TAB_SAVE_LOAD,
        TAB_DEVELOPER,
        TAB_SCRIPT_VM,
        TAB_SOUND,
        TAB_ENTITY,
        TAB_SCRIPT_VARS,
        TAB_CHEATS,
        TAB_RENDER,
        TAB_PROFILER,
        TAB_DEMO,
        TAB_COUNT
    };

    bool mVisible = false;
    Tab mCurrentTab = TAB_LOG;
    ImguiLogSink* mLogSink = nullptr;
    SoundTab* mSoundTab = nullptr;

    static constexpr int kFrameSamples = 240;
    float mFrameMs[kFrameSamples] = {};
    int mFrameIdx = 0;

    void RenderLogTab();
    void RenderProfilerTab();
    void RenderToolbar();
    void RenderLanguageSelector();
};

} // namespace gta2::hal

#endif // GTA2_IMGUI
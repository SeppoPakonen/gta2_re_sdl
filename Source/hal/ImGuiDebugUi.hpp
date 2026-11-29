#pragma once

#include "IDebugUi.hpp"
#include "HalTypes.hpp"
#include <string>

namespace gta2 { class MenuOptionsGui; }
namespace gta2::hal { class DevWindow; }

namespace gta2::hal {

class ImGuiDebugUi : public IDebugUi {
public:
    ImGuiDebugUi();
    ~ImGuiDebugUi() override;

    bool Initialize(void* sdlWindow, void* glContext) override;
    void Shutdown() override;

    void NewFrame() override;
    void Render() override;
    void ProcessEvent(const void* sdlEvent) override;

    bool WantCaptureKeyboard() const override;
    bool WantCaptureMouse() const override;

    void SetVisible(bool visible) override;
    bool IsVisible() const override;

    // Show the options GUI (modal)
    void ShowOptionsGui();

    // Toggle the developer window
    void ToggleDevWindow();
    bool IsDevWindowVisible() const;

private:
    void* mSdlWindow = nullptr;
    void* mGlContext = nullptr;
    bool mVisible = false;
    bool mInitialized = false;
    bool mShowDemoWindow = false; // For testing

#if defined(GTA2_IMGUI)
    ::gta2::MenuOptionsGui* mOptionsGui = nullptr;
    DevWindow* mDevWindow = nullptr;
    bool mShowOptionsGui = false;
#endif
};

} // namespace gta2::hal
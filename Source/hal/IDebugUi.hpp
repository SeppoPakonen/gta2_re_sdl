#pragma once

#include "HalTypes.hpp"
#include <cstdint>

namespace gta2::hal {

class IDebugUi {
public:
    virtual ~IDebugUi() = default;

    // Initialize with SDL window and OpenGL context
    virtual bool Initialize(void* sdlWindow, void* glContext) = 0;

    // Shutdown and cleanup
    virtual void Shutdown() = 0;

    // Start a new ImGui frame
    virtual void NewFrame() = 0;

    // Render ImGui draw data
    virtual void Render() = 0;

    // Process SDL event for ImGui
    virtual void ProcessEvent(const void* sdlEvent) = 0;

    // Check if ImGui wants to capture keyboard input
    virtual bool WantCaptureKeyboard() const = 0;

    // Check if ImGui wants to capture mouse input
    virtual bool WantCaptureMouse() const = 0;

    // Set visibility of the debug UI
    virtual void SetVisible(bool visible) = 0;

    // Get visibility of the debug UI
    virtual bool IsVisible() const = 0;

    // Toggle the developer tools window
    virtual void ToggleDevWindow() = 0;

    // Check if developer tools window is visible
    virtual bool IsDevWindowVisible() const = 0;

    // Show the options GUI (modal)
    virtual void ShowOptionsGui() {}
};

} // namespace gta2::hal
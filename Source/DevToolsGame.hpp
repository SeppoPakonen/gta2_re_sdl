#pragma once

// Game-side panels for the in-game developer window (Source/hal/DevWindow.cpp).
// They read and change game state, so they live in gta2_core. Modern build only.
#if defined(GTA2_IMGUI)

namespace gta2::devtools {

// True while a game is loaded (the script manager exists).
bool IsGameRunning();

void RenderSaveLoadTab();      // task 13-05
void RenderDeveloperTab();     // task 13-06 (stage stats, unlock, stage selection)
void RenderScriptThreadsTab(); // task 13-07 (read-only thread list)
void RenderRenderTab();        // task 13-13 (light intensity)

} // namespace gta2::devtools

#endif // GTA2_IMGUI

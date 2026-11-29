#pragma once

// Demo/replay and pool usage panels for the in-game developer window (Source/hal/DevWindow.cpp).
// They read and change game state, so they live in gta2_core. Modern build only.
#if defined(GTA2_IMGUI)

namespace gta2::devtools {

void RenderDemoTab();  // task 13-15 (recorder status, save, stop playback)
void RenderPoolsTab(); // task 13-14 (used/total per Pool<> / PoolBasic<> global)

} // namespace gta2::devtools

#endif // GTA2_IMGUI

#pragma once

// Entity inspectors (task 13-10) and cheats (task 13-12) for the in-game developer window
// (Source/hal/DevWindow.cpp). They read and change game state, so they live in gta2_core.
// Modern build only.
#if defined(GTA2_IMGUI)

namespace gta2::devtools {

// Read-only peds, cars, objects and pool usage (sub-tabs).
void RenderEntitiesTab();

// State-changing cheats: teleport, god mode, cash, wanted level, spawn car.
void RenderCheatsTab();

} // namespace gta2::devtools

#endif // GTA2_IMGUI

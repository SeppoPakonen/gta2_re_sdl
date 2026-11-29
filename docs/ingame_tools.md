# In-game ImGui tools (modern build)

The modern SDL/OpenGL build has a Dear ImGui layer. It provides the Options screen and a tabbed
developer window. Everything is inside `GTA2_MODERN_BUILD` code or `Source/hal/`, so the 32-bit VC6
matching build is unaffected.

## Building

```bash
cmake -S . -B build_debug -DGTA2_IMGUI=ON     # ON by default when the imgui package is found
./scripts/build_linux64.sh                    # must end with "Done: build_debug/gta2"
```

- ImGui comes from the system package (`pkg-config imgui`, 1.92.8; headers in `/usr/include/imgui`).
- The SDL2 and OpenGL3 backends are vendored in `Source/hal/imgui_backends/` (the system package does
  not ship them). They are version-matched to 1.92.8.
- If the package is missing, CMake prints a warning and builds without the tools.
- Windows (vcpkg) is not supported yet (task 13-17, deferred).

## Settings file

Settings are stored in an INI file by `IniConfigBackend`, which is attached to the registry layer
(`GetHal().pConfig`). The path comes from `hal::GetConfigFilePath()`:

- Linux: `~/.config/gta2/gta2.ini`

The file is loaded at startup and saved on exit.

## Options screen

Select **Options** in the main menu. It replaces the original `gta2 manager.exe`, which is not
installed with this port. Tabs follow the original manager: Welcome (language, text speed), Video
(frame rate limiter, lighting, gamma, exploding scores, play movie, special recognition), Audio
(effects and music volume, 3D sound), Control and Network. Control lists sample entries, not the real key bindings. Network is layout only: "Start Network Game" does nothing yet.

Language is stored as a single letter, because the game reads only the first character of
`Option/language`: `e` = English, `s` = Spanish (`data/e.gxt`, `data/s.gxt`). The change takes effect
after a restart.

## Developer window

Press **F1** during gameplay to show or hide the "Developer Tools" window. Tabs:

| Tab | State | Notes |
|---|---|---|
| Log | done | Ring buffer of the last 2000 `GTA2_VLOG` lines; filters per severity; Clear Log. |
| Save/Load | done | Save or load the player slot file (`player\plyslotN.svg`) through the game's save code. Loading mid-stage is not verified. |
| Developer | partial | Per-slot stage stats, Unlock all, set the stage indices. Starting a mission is not wired. |
| Script VM | partial | Pause, resume, step (one command), breakpoints, disassembly around the PC and the trace of executed commands. Commands inside EXEC/WHILE_EXEC blocks are not checked individually (task 13-07). |
| Script Vars | partial | Read-only counter viewer for the active script. |
| Sound | done | Mixer channels: active, sound id, volume, pan, loop, progress bar. |
| Entity | done (read-only) | Peds, cars, objects, pool usage. |
| Cheats | partial | Teleport, god mode, give cash, wanted level, spawn car. Weapons and spawn ped are left out. God mode's effect on health is unconfirmed in game. |
| Render | partial | Live light intensity scale (default 1/6). Noon/dusk is chosen at startup. |
| Profiler | partial | Frame-time plot and pool usage. Per-system timings not done. |
| Demo | partial | Recorder status, start recording, save recording, stop playback. Stop recording and load-and-play mid-game are not wired. |

The window reads and changes live game state. Use it with care: loading a save or changing the stage
can leave the current level in an unexpected state.

## Hook points

- `SDLEventSystem::PumpEvents` passes SDL events to ImGui first.
- `GameLoop_StepFrame` toggles the window on F1.
- `OpenGLRenderer::EndScene` draws the UI before `SDLWindowSystem::SwapBuffers`.
- Game-side panels are in `Source/DevToolsGame.cpp` (gta2_core). The HAL window calls them.

## Verifying

```bash
./build_debug/gta2 --skipintro     # the window opens; press F1 in game
```

The VC6 match count (`python3 build.py`) could not be run in this environment because the VC6
toolchain is not installed here. Changes to matched code: none. The new modern-only accessors in
`gbh_graphics.cpp` are not part of any `MATCH_FUNC`.

## Open questions

- Starting a mission from the Developer tab: which level-start path to reuse (see task 13-06).
- Script VM pause, step and breakpoints are hooked in `ScriptThread::PoolUpdate` (modern build only). Tested in a running game with a temporary, uncommitted instrumentation: a breakpoint at PC 795 (a repeating wait) froze the thread; a step ran exactly one command; resuming ran the breakpointed command once and paused again. The on-screen tab was not exercised.
- Whether loading a save mid-stage is safe (task 13-05).
- Language change after restart: confirm on screen with the Spanish text table.

#pragma once

// Script VM debugger and script counter viewer for the in-game developer window
// (Source/hal/DevWindow.cpp). Modern build only. Nothing here is referenced by a
// MATCH_FUNC; the hook API below is inert until a caller in modern-only, non-matched
// code invokes it (see docs/ingame_tools.md, task 13-07).

#if defined(GTA2_MODERN_BUILD)

#include "types.hpp"

namespace gta2 {

namespace devtools::scriptvm {

// Maximum number of breakpoints and trace entries kept.
constexpr int kMaxBreakpoints = 32;
constexpr int kTraceSize = 128;

struct Breakpoint
{
    u16 pc;
    bool enabled;
};

struct TraceEntry
{
    u32 frame;
    s16 threadId;
    u16 pc;
    u16 opcode;
};

struct VmState
{
    bool paused;
    bool stepPending;
    u32 frame;
    // Breakpoint that was just resumed from. It is skipped once so the VM does not stop on
    // the same command again.
    bool skipValid;
    s16 skipThreadId;
    u16 skipPc;
    int bpCount;
    Breakpoint bps[kMaxBreakpoints];
    int traceNext; // index of the slot the next entry is written to
    int traceCount;
    TraceEntry trace[kTraceSize];
};

// ---- Hook API. Call sites must be modern-only and outside MATCH_FUNC bodies. ----

// Returns true when the script threads should run this frame. While paused it returns
// false, unless a single step was requested; the step is consumed by the call.
bool FrameAllowed();

// Called before a thread executes its command at `pc`. Returns true when a breakpoint
// stops the VM here (the caller must not run that command this frame). Otherwise records
// the command in the trace ring and returns false.
bool BeforeCommand(s16 threadId, u16 pc, u16 opcode);

// ---- State and controls for the dev window. ----

VmState& State();
bool IsBreakpoint(u16 pc);
int FindBreakpoint(u16 pc);
bool AddBreakpoint(u16 pc);
void RemoveBreakpointAt(int idx);
void SetPaused(bool paused);
void RequestStep();
const char* OpcodeNameOf(u16 opcode);

} // namespace devtools::scriptvm
} // namespace gta2

#if defined(GTA2_IMGUI)

namespace gta2::devtools {

void RenderScriptVmTab();   // task 13-07 (pause, step, breakpoints, disassembly, trace)
void RenderScriptVarsTab(); // task 13-11 (read-only script counter viewer)

} // namespace gta2::devtools

#endif // GTA2_IMGUI

#endif // GTA2_MODERN_BUILD

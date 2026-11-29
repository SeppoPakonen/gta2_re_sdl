#include "DevToolsScriptVm.hpp"

#if defined(GTA2_MODERN_BUILD)

#include "ScriptCodec.hpp"
#include "ScriptManager.hpp"
#include "ScriptThread.hpp"
#include <string>

namespace gta2::devtools::scriptvm {

namespace {

// True once ScriptThread::PoolUpdate calls BeforeCommand().
constexpr bool kHookConnected = true;

VmState gVm = {};

} // namespace

VmState& State()
{
    return gVm;
}

int FindBreakpoint(u16 pc)
{
    for (int i = 0; i < gVm.bpCount; ++i)
    {
        if (gVm.bps[i].pc == pc)
        {
            return i;
        }
    }
    return -1;
}

bool IsBreakpoint(u16 pc)
{
    const int idx = FindBreakpoint(pc);
    return idx >= 0 && gVm.bps[idx].enabled;
}

bool AddBreakpoint(u16 pc)
{
    if (FindBreakpoint(pc) >= 0 || gVm.bpCount >= kMaxBreakpoints)
    {
        return false;
    }
    gVm.bps[gVm.bpCount].pc = pc;
    gVm.bps[gVm.bpCount].enabled = true;
    gVm.bpCount++;
    return true;
}

void RemoveBreakpointAt(int idx)
{
    if (idx < 0 || idx >= gVm.bpCount)
    {
        return;
    }
    for (int i = idx; i + 1 < gVm.bpCount; ++i)
    {
        gVm.bps[i] = gVm.bps[i + 1];
    }
    gVm.bpCount--;
}

void SetPaused(bool paused)
{
    gVm.paused = paused;
    gVm.stepPending = false;
}

void RequestStep()
{
    gVm.paused = true;
    gVm.stepPending = true;
}

const char* OpcodeNameOf(u16 opcode)
{
    const ScriptOpcodeInfo* pInfo = FindOpcodeInfo(opcode);
    return pInfo ? pInfo->name : "?";
}

bool BeforeCommand(s16 threadId, u16 pc, u16 opcode)
{
    if (gVm.paused && !gVm.stepPending)
    {
        return false;
    }

    if (gVm.stepPending)
    {
        // A step runs this command even if a breakpoint is here, then the VM is paused again.
        gVm.stepPending = false;
        gVm.skipValid = false;
        gVm.paused = true;
    }
    else if (IsBreakpoint(pc))
    {
        if (gVm.skipValid && gVm.skipThreadId == threadId && gVm.skipPc == pc)
        {
            // Resumed from this breakpoint: run it once.
            gVm.skipValid = false;
        }
        else
        {
            gVm.paused = true;
            gVm.skipValid = true;
            gVm.skipThreadId = threadId;
            gVm.skipPc = pc;
            return false;
        }
    }

    gVm.frame++;
    TraceEntry& entry = gVm.trace[gVm.traceNext];
    entry.frame = gVm.frame;
    entry.threadId = threadId;
    entry.pc = pc;
    entry.opcode = opcode;
    gVm.traceNext = (gVm.traceNext + 1) % kTraceSize;
    if (gVm.traceCount < kTraceSize)
    {
        gVm.traceCount++;
    }
    return true;
}

} // namespace gta2::devtools::scriptvm

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include <cstdio>

namespace gta2::devtools {

namespace {

using scriptvm::State;

// Thread whose PC is shown and disassembled. Picked from the combo box.
s16 gSelectedThreadId = -1;
// Input for adding a breakpoint by command index.
int gBreakpointInput = 0;
// Hide counters whose value is zero.
bool gCountersNonZeroOnly = false;

ScriptThread* FindThreadById(s16 threadId)
{
    if (!miss2_0x11C_Pool_6F8064)
    {
        return nullptr;
    }
    for (ScriptThread* pThread = miss2_0x11C_Pool_6F8064->field_0_pool.field_4_pPrev; pThread; pThread = pThread->mpNext)
    {
        if (pThread->field_11A_thread_id == threadId)
        {
            return pThread;
        }
    }
    return nullptr;
}

// Byte offset of a command index in the active script, or -1 when the index is unused.
long CmdByteOffset(u16 cmdIdx)
{
    if (cmdIdx >= GTA2_COUNTOF(gScriptManager_6F8060->field_46C_base_pointers))
    {
        return -1;
    }
    const u16 off = gScriptManager_6F8060->field_46C_base_pointers[cmdIdx];
    return off ? static_cast<long>(off) : -1;
}

void RenderDisassembly(u16 pc)
{
    const long start = CmdByteOffset(pc);
    if (start < 0)
    {
        ImGui::TextDisabled("Command %u has no record in the active script.", static_cast<unsigned>(pc));
        return;
    }

    const u8* pScript = gScriptManager_6F8060->field_334C_script_data;
    const size_t scriptSize = sizeof(gScriptManager_6F8060->field_334C_script_data);
    size_t off = static_cast<size_t>(start);

    if (ImGui::BeginChild("Disasm", ImVec2(0, 240), ImGuiChildFlags_Borders))
    {
        // Records are read forward from the PC. Walking backwards is not possible because
        // records are variable sized.
        for (int line = 0; line < 24 && off < scriptSize; ++line)
        {
            DecodedRecord rec;
            std::string err;
            if (!DecodeRecord(pScript + off, scriptSize - off, rec, err))
            {
                ImGui::TextDisabled("(undecodable record at byte %u: %s)", static_cast<unsigned>(off), err.c_str());
                break;
            }

            const bool isCurrent = line == 0;
            const bool isBreak = scriptvm::IsBreakpoint(static_cast<u16>(rec.cmd_this));
            ImGui::TextColored(isBreak ? ImVec4(1.0f, 0.3f, 0.3f, 1.0f) : ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
                               isBreak ? "*" : " ");
            ImGui::SameLine();
            ImGui::TextColored(isCurrent ? ImVec4(1.0f, 0.85f, 0.2f, 1.0f) : ImVec4(0.85f, 0.85f, 0.85f, 1.0f),
                               "%s%s", isCurrent ? ">" : " ", FormatRecord(rec).c_str());

            if (rec.record_size == 0)
            {
                break;
            }
            off += rec.record_size;
        }
    }
    ImGui::EndChild();
}

void RenderTrace()
{
    scriptvm::VmState& vm = State();
    ImGui::Text("Trace: last %d commands (newest first)", vm.traceCount);
    ImGui::SameLine();
    if (ImGui::SmallButton("Clear trace"))
    {
        vm.traceCount = 0;
        vm.traceNext = 0;
    }

    if (ImGui::BeginTable("Trace", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY,
                          ImVec2(0, 180)))
    {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Frame");
        ImGui::TableSetupColumn("Thread");
        ImGui::TableSetupColumn("PC");
        ImGui::TableSetupColumn("Opcode");
        ImGui::TableHeadersRow();
        for (int i = 0; i < vm.traceCount; ++i)
        {
            const int idx = (vm.traceNext - 1 - i + scriptvm::kTraceSize) % scriptvm::kTraceSize;
            const scriptvm::TraceEntry& entry = vm.trace[idx];
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%u", static_cast<unsigned>(entry.frame));
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%d", static_cast<int>(entry.threadId));
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%u", static_cast<unsigned>(entry.pc));
            ImGui::TableSetColumnIndex(3);
            ImGui::TextUnformatted(scriptvm::OpcodeNameOf(entry.opcode));
        }
        ImGui::EndTable();
    }
}

} // namespace

void RenderScriptVmTab()
{
    if (!gScriptManager_6F8060 || !miss2_0x11C_Pool_6F8064)
    {
        ImGui::TextDisabled("The script VM is available once a game is running.");
        return;
    }

    scriptvm::VmState& vm = State();

    if (!scriptvm::kHookConnected)
    {
        ImGui::TextColored(ImVec4(1.0f, 0.7f, 0.2f, 1.0f),
                           "Frame hook not connected: pause, step and breakpoints do not affect the game yet.");
    }

    // Run state.
    ImGui::Text("State: %s (commands run: %u)", vm.paused ? "paused" : "running", static_cast<unsigned>(vm.frame));
    if (ImGui::Button(vm.paused ? "Resume" : "Pause"))
    {
        scriptvm::SetPaused(!vm.paused);
    }
    ImGui::SameLine();
    if (ImGui::Button("Step command"))
    {
        scriptvm::RequestStep();
    }
    ImGui::Separator();

    // Thread selection.
    if (!miss2_0x11C_Pool_6F8064->field_0_pool.field_4_pPrev)
    {
        ImGui::TextDisabled("No script threads are active.");
    }
    else
    {
        ScriptThread* pSelected = FindThreadById(gSelectedThreadId);
        if (!pSelected)
        {
            pSelected = miss2_0x11C_Pool_6F8064->field_0_pool.field_4_pPrev;
            gSelectedThreadId = pSelected->field_11A_thread_id;
        }

        ImGui::SetNextItemWidth(200);
        if (ImGui::BeginCombo("Thread", std::to_string(gSelectedThreadId).c_str()))
        {
            for (ScriptThread* pThread = miss2_0x11C_Pool_6F8064->field_0_pool.field_4_pPrev; pThread; pThread = pThread->mpNext)
            {
                const s16 id = pThread->field_11A_thread_id;
                if (ImGui::Selectable(std::to_string(id).c_str(), id == gSelectedThreadId))
                {
                    gSelectedThreadId = id;
                }
            }
            ImGui::EndCombo();
        }
        pSelected = FindThreadById(gSelectedThreadId);

        if (pSelected)
        {
            const u16 pc = pSelected->field_4_next_cmd;
            ImGui::Text("Next command (PC): %u (0x%04X)", static_cast<unsigned>(pc), static_cast<unsigned>(pc));
            ImGui::SameLine();
            if (ImGui::SmallButton("Break here"))
            {
                scriptvm::AddBreakpoint(pc);
            }
            RenderDisassembly(pc);
        }
    }

    // Breakpoints.
    ImGui::Separator();
    ImGui::SetNextItemWidth(120);
    ImGui::InputInt("Command index", &gBreakpointInput, 1, 16);
    ImGui::SameLine();
    if (ImGui::Button("Add breakpoint"))
    {
        scriptvm::AddBreakpoint(static_cast<u16>(gBreakpointInput < 0 ? 0 : gBreakpointInput));
    }
    if (vm.bpCount == 0)
    {
        ImGui::TextDisabled("No breakpoints.");
    }
    else if (ImGui::BeginTable("Breakpoints", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders))
    {
        ImGui::TableSetupColumn("Command");
        ImGui::TableSetupColumn("Enabled");
        ImGui::TableSetupColumn("Remove");
        ImGui::TableHeadersRow();
        int removeIdx = -1;
        for (int i = 0; i < vm.bpCount; ++i)
        {
            ImGui::PushID(i);
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%u", static_cast<unsigned>(vm.bps[i].pc));
            ImGui::TableSetColumnIndex(1);
            ImGui::Checkbox("##en", &vm.bps[i].enabled);
            ImGui::TableSetColumnIndex(2);
            if (ImGui::SmallButton("Remove"))
            {
                removeIdx = i;
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
        if (removeIdx >= 0)
        {
            scriptvm::RemoveBreakpointAt(removeIdx);
        }
    }

    // Trace.
    ImGui::Separator();
    RenderTrace();
}

void RenderScriptVarsTab()
{
    if (!gScriptManager_6F8060)
    {
        ImGui::TextDisabled("Script counters are available once a game is running.");
        return;
    }

    ImGui::Checkbox("Non-zero only", &gCountersNonZeroOnly);
    ImGui::Separator();

    // Counters are the SCRCMD_COUNTER_SAVE / SCRCMD_COUNTER_SET_SAVE commands in the active
    // script. The port keeps no other script variable table, so only these are listed.
    int shown = 0;
    if (ImGui::BeginTable("ScriptCounters", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY,
                          ImVec2(0, 400)))
    {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Index");
        ImGui::TableSetupColumn("Command");
        ImGui::TableSetupColumn("Kind");
        ImGui::TableSetupColumn("Value");
        ImGui::TableHeadersRow();

        const u16 count = static_cast<u16>(GTA2_COUNTOF(gScriptManager_6F8060->field_46C_base_pointers));
        for (u16 idx = 1; idx < count; ++idx)
        {
            SCR_CMD_HEADER* pHdr = gScriptManager_6F8060->GetBasePointer_512770(idx);
            if (!pHdr || (pHdr->field_2_type != SCRCMD_COUNTER_SAVE && pHdr->field_2_type != SCRCMD_COUNTER_SET_SAVE))
            {
                continue;
            }
            const SCR_POINTER* pCounter = static_cast<const SCR_POINTER*>(pHdr);
            if (gCountersNonZeroOnly && pCounter->field_8_counter == 0)
            {
                continue;
            }

            ++shown;
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%u", static_cast<unsigned>(idx));
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("%d", static_cast<int>(pHdr->field_0_cmd_this));
            ImGui::TableSetColumnIndex(2);
            ImGui::TextUnformatted(pHdr->field_2_type == SCRCMD_COUNTER_SAVE ? "saved" : "set, saved");
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%d", static_cast<int>(pCounter->field_8_counter));
        }
        ImGui::EndTable();
    }
    ImGui::TextDisabled("%d counter(s) shown. Read-only.", shown);
}

} // namespace gta2::devtools

#endif // GTA2_IMGUI

#endif // GTA2_MODERN_BUILD

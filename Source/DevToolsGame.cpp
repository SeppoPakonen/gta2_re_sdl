#include "DevToolsGame.hpp"

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include "GameSession.hpp"
#include "PlyDat.hpp"
#include "ScriptManager.hpp"
#include "ScriptThread.hpp"
#include "gbh_graphics.hpp"
#include <cstdio>
#include <string>

namespace gta2::devtools {

namespace {

// Last result of a save/load action, shown under the buttons.
std::string gSaveLoadStatus;

// Stage names in the order of PlySlot::field_0_plyr_stage_stats[main][sub].
const char* const kMainStageNames[3] = { "Main stage 1", "Main stage 2", "Main stage 3" };
const char* const kSubStageNames[4] = { "Main", "Bonus 1", "Bonus 2", "Bonus 3" };

} // namespace

bool IsGameRunning() {
    return gScriptManager_6F8060 != nullptr;
}

void RenderSaveLoadTab() {
    if (!IsGameRunning()) {
        ImGui::TextDisabled("Save and load are available once a game is running.");
        return;
    }

    static int slot = 0;
    slot = gGameSession_67E8E0.GetPlySlotIdx_4C59B0();
    if (ImGui::SliderInt("Player slot", &slot, 0, 7)) {
        gGameSession_67E8E0.SetPlySlotIdx_4C5920(static_cast<char_type>(slot));
    }

    char fileName[64];
    std::snprintf(fileName, sizeof(fileName), "player\\plyslot%d.svg", slot);
    ImGui::Text("File: %s", fileName);
    ImGui::Separator();

    if (ImGui::Button("Save game")) {
        gScriptManager_6F8060->SaveGame_511E10(fileName);
        gSaveLoadStatus = std::string("Saved to ") + fileName;
    }
    ImGui::SameLine();
    if (ImGui::Button("Load game")) {
        // The load replaces the current script and player state.
        gScriptManager_6F8060->LoadSave_511F80(fileName);
        gSaveLoadStatus = std::string("Loaded ") + fileName;
    }
    if (!gSaveLoadStatus.empty()) {
        ImGui::TextUnformatted(gSaveLoadStatus.c_str());
    }
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::TextDisabled("Loading mid-stage has not been verified yet; save/load uses the game's own save format.");
}

void RenderDeveloperTab() {
    if (!IsGameRunning()) {
        ImGui::TextDisabled("Stage tools are available once a game is running.");
        return;
    }

    GameSession& session = gGameSession_67E8E0;
    ImGui::Text("Current: main %d, stage %d, bonus %d", static_cast<int>(session.GetMainStageIdx_4C5980()),
                static_cast<int>(session.GetStage_4C5990()), static_cast<int>(session.IsBonusStage_4C59A0()));
    ImGui::Text("Map: %s", session.GetMapName_4C5940());
    ImGui::Text("Script: %s", session.GetScriptName_4C5960());
    ImGui::Separator();

    if (!gPlyDat_6FEAC0) {
        ImGui::TextDisabled("Player data is not loaded.");
        return;
    }

    static int viewSlot = 0;
    ImGui::SliderInt("Stats for slot", &viewSlot, 0, 7);
    const PlySlot& ply = gPlyDat_6FEAC0->field_26A0_plyr_stats[viewSlot];

    if (ImGui::BeginTable("StageStats", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders)) {
        ImGui::TableSetupColumn("Stage");
        ImGui::TableSetupColumn("Part");
        ImGui::TableSetupColumn("Unlocked");
        ImGui::TableSetupColumn("Best score");
        ImGui::TableSetupColumn("Latest score");
        ImGui::TableHeadersRow();
        for (int main = 0; main < 3; ++main) {
            for (int sub = 0; sub < 4; ++sub) {
                const StageStats& st = ply.field_0_plyr_stage_stats[main][sub];
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::TextUnformatted(kMainStageNames[main]);
                ImGui::TableSetColumnIndex(1);
                ImGui::TextUnformatted(kSubStageNames[sub]);
                ImGui::TableSetColumnIndex(2);
                ImGui::TextColored(st.field_0_is_stage_unlocked ? ImVec4(0.3f, 1.0f, 0.3f, 1.0f)
                                                               : ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
                                   st.field_0_is_stage_unlocked ? "yes" : "no");
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%u", static_cast<unsigned>(st.field_4_stage_best_score));
                ImGui::TableSetColumnIndex(4);
                ImGui::Text("%d", static_cast<int>(st.field_8_stage_latest_score));
            }
        }
        ImGui::EndTable();
    }

    if (ImGui::Button("Unlock all stages")) {
        gPlyDat_6FEAC0->UnlockAllStages_56BC40();
    }

    ImGui::Separator();
    ImGui::TextUnformatted("Select the stage to play next:");
    static int selMain = 0;
    static int selSub = 0;
    ImGui::SetNextItemWidth(160);
    ImGui::Combo("Main stage", &selMain, kMainStageNames, 3);
    ImGui::SetNextItemWidth(160);
    ImGui::Combo("Part", &selSub, kSubStageNames, 4);
    if (ImGui::Button("Set selected stage")) {
        session.SetMainStageIdx_4C58F0(static_cast<char_type>(selMain));
        session.SetStage_4C5900(static_cast<char_type>(selSub));
        session.SetBonusStage_4C5910(static_cast<char_type>(selSub != 0 ? 1 : 0));
    }
    ImGui::TextDisabled("Sets the stage indices only. Starting a mission from here is not wired up yet (see task 13-06 open questions).");
}

void RenderScriptThreadsTab() {
    ScriptThreadPool* pPool = miss2_0x11C_Pool_6F8064;
    if (!pPool) {
        ImGui::TextDisabled("No script threads (no game running).");
        return;
    }

    int count = 0;
    for (ScriptThread* pThread = pPool->field_0_pool.field_4_pPrev; pThread; pThread = pThread->mpNext) {
        ++count;
    }
    ImGui::Text("Active threads: %d / 8", count);
    ImGui::Separator();

    if (ImGui::BeginTable("ScriptThreads", 6, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders)) {
        ImGui::TableSetupColumn("Id");
        ImGui::TableSetupColumn("Next cmd");
        ImGui::TableSetupColumn("Flags");
        ImGui::TableSetupColumn("Stopped");
        ImGui::TableSetupColumn("Start level");
        ImGui::TableSetupColumn("Name");
        ImGui::TableHeadersRow();
        for (ScriptThread* pThread = pPool->field_0_pool.field_4_pPrev; pThread; pThread = pThread->mpNext) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", static_cast<int>(pThread->field_11A_thread_id));
            ImGui::TableSetColumnIndex(1);
            ImGui::Text("0x%04X", static_cast<unsigned>(pThread->field_4_next_cmd));
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("0x%02X", static_cast<unsigned>(static_cast<unsigned char>(pThread->field_6_flags)));
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%s", pThread->field_10_stopped ? "yes" : "no");
            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%s", pThread->field_118_in_level_start ? "yes" : "no");
            ImGui::TableSetColumnIndex(5);
            ImGui::TextUnformatted(pThread->field_14_str);
        }
        ImGui::EndTable();
    }
    ImGui::Dummy(ImVec2(0, 4));
    ImGui::TextDisabled("Pause, step and breakpoints need a hook in ScriptThread::PoolUpdate (task 13-07, not done).");
}

void RenderRenderTab() {
    f32 scale = GbhGetLightIntensityScale();
    if (ImGui::SliderFloat("Light intensity", &scale, 0.0f, 1.0f, "%.3f")) {
        GbhSetLightIntensityScale(scale);
    }
    ImGui::SameLine();
    if (ImGui::Button("Reset")) {
        GbhSetLightIntensityScale(1.0f / 6.0f);
    }
    ImGui::TextDisabled("Scales the per-vertex light strength (default 1/6). Noon/dusk is still chosen at startup.");
}

} // namespace gta2::devtools

#endif // GTA2_IMGUI

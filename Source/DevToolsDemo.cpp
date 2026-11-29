#include "DevToolsDemo.hpp"

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include "DevToolsGame.hpp"
#include "Pool.hpp"
#include "InputRecorder_67F8B0.hpp"
#include "debug.hpp"
#include "rng.hpp"
#include "Game.hpp"
#include "hal/HalContext.hpp"
#include "ParticleManager.hpp"
#include "ObjectPool.hpp"
#include "Object_3C_Pool.hpp"
#include "Object_8_Pool.hpp"
#include "Char_Pool.hpp"
#include "Car.hpp"
#include "CarAI.hpp"
#include "CarPhysics.hpp"
#include "DoorPool.hpp"
#include "LightPool.hpp"
#include "TaxiList.hpp"
#include "collide.hpp"
#include "sprite.hpp"
#include "ScriptThread.hpp"
#include "ScriptStackFramePool.hpp"
#include "WeaponManager.hpp"
#include "TileAnimManager.hpp"
#include "ExplodingScore_100.hpp"
#include <cfloat>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <string>
#include <system_error>
#include <vector>

// Pool globals whose headers do not declare them (they are DEFINE_GLOBAL in the .cpp files).
EXTERN_GLOBAL(DoorDataPool*, gDoor_10_Pool_67BD28);
EXTERN_GLOBAL(GridCell_Pool*, gGridCell_Pool_679204);
EXTERN_GLOBAL(GridSpriteLink_Pool*, gGridSpriteLink_Pool_679200);
EXTERN_GLOBAL(TaxiListPool*, gTaxi_4_Pool_6783F8);
EXTERN_GLOBAL(TileAnimPool*, gTileAnimPool_7052C8);

namespace gta2::devtools {

namespace {

// The recorder always writes and reads this one file (see InputRecorder_67F8B0.cpp).
const char* const kReplayFile = "test\\replay.rep";

// Set by the Start button in this session; the recorder itself has no "recording" flag.
bool gRecordingStarted = false;
u64 gRecordStartMs = 0;
// Records already written by the Save button since Start (SaveReplay_4CDED0 always writes the whole buffer).
s32 gSavedRecords = 0;
std::string gDemoStatus;

const char* ModeName(s32 state) {
    switch (state) {
        case Live_0: return "Live input";
        case Playback_1: return "Playing (replay file)";
        case Disabled_2: return "Disabled (no input recording)";
        case Attract_3: return "Playing (attract demo)";
        default: return "Unknown";
    }
}

// Mirrors the guard in InputRecorder_67F8B0::SaveReplay_4CDED0. Returns nullptr when a save would write.
const char* SaveBlockReason(const InputRecorder_67F8B0& rec) {
    if (!bDo_release_replay_67D4EB) {
        return "Needs the debug setting do_release_replay; the file is only written when it is set.";
    }
    if (bConstant_replay_save_67D5C4 == 1) {
        return "constant_replay_save is set, so records are already written as they happen.";
    }
    if (rec.field_38_replay_state == Disabled_2) {
        return "Recording is disabled.";
    }
    if (rec.field_75340_rec_buf_idx == 0) {
        return "Nothing recorded yet.";
    }
    if (rec.IsPlayingBack_4CEDF0()) {
        return "A replay is playing.";
    }
    return nullptr;
}

std::string ReplayFileInfo() {
    if (!gta2::hal::GetHal().pFileSystem) {
        return "No file system.";
    }
    std::string resolved = gta2::hal::GetHal().pFileSystem->ResolvePath(kReplayFile);
    std::error_code ec;
    if (!std::filesystem::exists(resolved, ec)) {
        return std::string("Not found: ") + resolved;
    }
    const std::uintmax_t size = std::filesystem::file_size(resolved, ec);
    char buf[512];
    std::snprintf(buf, sizeof(buf), "%s (%llu bytes)", resolved.c_str(), static_cast<unsigned long long>(ec ? 0 : size));
    return buf;
}

// Number of Pool<> / PoolBasic<> entries in use, and the capacity (the template argument).
struct PoolUsage {
    bool bLoaded = false;
    bool bConsistent = true;
    s32 used = 0;
    s32 total = 0;
};

// Pool<>: the active list is walked from field_4_pPrev and the free list from field_0_pStart.
// Both walks are bounded by the capacity, so a broken list cannot hang the UI.
template <typename T, s32 N>
PoolUsage UsageOf(const Pool<T, N>& pool) {
    PoolUsage u;
    u.bLoaded = true;
    u.total = N;
    s32 active = 0;
    for (const T* p = pool.field_4_pPrev; p && active <= N; p = p->mpNext) {
        ++active;
    }
    s32 freeCount = 0;
    for (const T* p = pool.field_0_pStart; p && freeCount <= N; p = p->mpNext) {
        ++freeCount;
    }
    u.used = active;
    u.bConsistent = (active + freeCount == N);
    return u;
}

// PoolBasic<>: only the free list (field_0_pHead) exists, so used = total - free.
template <typename T, s32 N>
PoolUsage UsageOf(const PoolBasic<T, N>& pool) {
    PoolUsage u;
    u.bLoaded = true;
    u.total = N;
    s32 freeCount = 0;
    for (const T* p = pool.field_0_pHead; p && freeCount <= N; p = p->mpNext) {
        ++freeCount;
    }
    u.used = N - freeCount;
    u.bConsistent = freeCount <= N;
    return u;
}

struct PoolRow {
    const char* label;
    const char* global;
    PoolUsage usage;
};

// Adds one row. The usage expression is only evaluated when the global is loaded.
#define DEVTOOLS_POOL_ROW(label, ptr, expr) \
    rows.push_back(PoolRow{label, #ptr, (ptr) ? UsageOf(expr) : PoolUsage()})

std::vector<PoolRow> CollectPools() {
    std::vector<PoolRow> rows;
    rows.reserve(32);
    DEVTOOLS_POOL_ROW("Ped", gPedPool_6787B8, gPedPool_6787B8->field_0_pool);
    DEVTOOLS_POOL_ROW("Char", gChar_B4_Pool_6FDB44, gChar_B4_Pool_6FDB44->field_0_pool);
    DEVTOOLS_POOL_ROW("Ped list node", gChar_8_Pool_678b50, gChar_8_Pool_678b50->field_0_pool);
    DEVTOOLS_POOL_ROW("Car", gCar_BC_Pool_67792C, gCar_BC_Pool_67792C->field_0_pool);
    DEVTOOLS_POOL_ROW("Trailer", gTrailerPool_66AC80, gTrailerPool_66AC80->field_0_pool);
    DEVTOOLS_POOL_ROW("Car AI", gCarAI_78_Pool_677CF8, gCarAI_78_Pool_677CF8->field_0_pool);
    DEVTOOLS_POOL_ROW("Car physics", gCarPhysicsPool_6FE3E0, *gCarPhysicsPool_6FE3E0);
    DEVTOOLS_POOL_ROW("Object", gObject_2C_Pool_6F8F80, *gObject_2C_Pool_6F8F80);
    DEVTOOLS_POOL_ROW("Object 3C", gObject_3C_Pool_6F8F7C, *gObject_3C_Pool_6F8F7C);
    DEVTOOLS_POOL_ROW("Object 8", gObject_8_Pool_6F8F78, *gObject_8_Pool_6F8F78);
    DEVTOOLS_POOL_ROW("Door data", gDoor_10_Pool_67BD28, gDoor_10_Pool_67BD28->field_0_pool);
    DEVTOOLS_POOL_ROW("Light", gLight_1D4CC_6F5520, gLight_1D4CC_6F5520->field_0_pool);
    DEVTOOLS_POOL_ROW("Particle", gParticle_4C_Pool_6FD5E4, *gParticle_4C_Pool_6FD5E4);
    DEVTOOLS_POOL_ROW("Sprite", gSpritePool_703818, gSpritePool_703818->field_0_pool);
    DEVTOOLS_POOL_ROW("Sprite shape", gSpriteShapePool_70381C, gSpriteShapePool_70381C->field_0_pool);
    DEVTOOLS_POOL_ROW("Attached sprite", gAttachedSpritePool_703B80, gAttachedSpritePool_703B80->field_0_pool);
    DEVTOOLS_POOL_ROW("Grid cell", gGridCell_Pool_679204, *gGridCell_Pool_679204);
    DEVTOOLS_POOL_ROW("Grid sprite link", gGridSpriteLink_Pool_679200, *gGridSpriteLink_Pool_679200);
    DEVTOOLS_POOL_ROW("Taxi list", gTaxi_4_Pool_6783F8, *gTaxi_4_Pool_6783F8);
    DEVTOOLS_POOL_ROW("Script thread", miss2_0x11C_Pool_6F8064, miss2_0x11C_Pool_6F8064->field_0_pool);
    DEVTOOLS_POOL_ROW("Script stack frame", gScriptStackFramePool_6F8068, gScriptStackFramePool_6F8068->field_0_pool);
    DEVTOOLS_POOL_ROW("Weapon", gWeapon_30_Pool_707014, gWeapon_30_Pool_707014->field_0_pool);
    DEVTOOLS_POOL_ROW("Tile anim", gTileAnimPool_7052C8, gTileAnimPool_7052C8->field_0_pool);
    DEVTOOLS_POOL_ROW("Exploding score", gExplodingScorePool, gExplodingScorePool->field_4_pool);
    return rows;
}

#undef DEVTOOLS_POOL_ROW

} // namespace

void RenderDemoTab() {
    if (!IsGameRunning()) {
        gRecordingStarted = false; // a new game starts with live input and no Start pressed
        ImGui::TextDisabled("The recorder runs during a game. Start a game first.");
        return;
    }

    InputRecorder_67F8B0& rec = gInputRecorder_67F8B0;
    const s32 state = rec.field_38_replay_state;
    const u32 recCount = rec.field_75340_rec_buf_idx;
    const s32 ticks = gpRng_67AB34 ? gpRng_67AB34->get_cur_rng_41CFE0() : 0;

    // Status
    const char* mode = "Idle";
    if (state == Playback_1 || state == Attract_3) {
        mode = "Playing";
    } else if (state == Live_0 && gRecordingStarted) {
        mode = "Recording";
    }
    ImGui::Text("Mode: %s", mode);
    ImGui::Text("Recorder state: %s", ModeName(state));
    ImGui::Text("Game ticks (rng cycle): %d", ticks);
    ImGui::Text("Input changes in buffer: %u / %d", recCount, static_cast<int>(InputRecorder_67F8B0::k_max_records));
    if (recCount > 0) {
        const s32 first = rec.field_3C_rec_buff[0].field_0_rng_idx;
        const s32 last = rec.field_3C_rec_buff[recCount - 1].field_0_rng_idx;
        ImGui::Text("Buffer covers ticks %d to %d (%d ticks)", first, last, last - first);
    }
    if (gRecordingStarted) {
        const u64 nowMs = gta2::hal::GetHal().pTime ? gta2::hal::GetHal().pTime->GetTicksMs() : gRecordStartMs;
        ImGui::Text("Elapsed since Start: %.1f s", static_cast<double>(nowMs - gRecordStartMs) / 1000.0);
    }
    ImGui::Separator();

    // Recording
    ImGui::TextUnformatted("Recording");
    const bool canStart = state == Live_0 && !gRecordingStarted;
    ImGui::BeginDisabled(!canStart);
    if (ImGui::Button("Start recording")) {
        // Empties the buffer so the next Save only holds inputs from now on.
        std::memset(rec.field_3C_rec_buff, 0, sizeof(rec.field_3C_rec_buff));
        rec.field_75340_rec_buf_idx = 0;
        gRecordingStarted = true;
        gRecordStartMs = gta2::hal::GetHal().pTime ? gta2::hal::GetHal().pTime->GetTicksMs() : 0;
        gSavedRecords = 0;
        gDemoStatus = "Recording started. The buffer was cleared.";
    }
    ImGui::EndDisabled();
    if (!canStart && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("Available in live input when not already recording.");
    }

    ImGui::SameLine();
    ImGui::BeginDisabled(true);
    ImGui::Button("Stop recording");
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered()) {
        ImGui::SetTooltip("No control path: InputRecorder has no stop. See open questions.");
    }

    const char* saveBlock = SaveBlockReason(rec);
    const bool canSave = saveBlock == nullptr && gSavedRecords == 0;
    ImGui::BeginDisabled(!canSave);
    if (ImGui::Button("Save recording")) {
        // SaveReplay_4CDED0 appends the whole buffer to test\replay.rep through the VFS.
        const s32 count = static_cast<s32>(recCount);
        rec.SaveReplay_4CDED0();
        gSavedRecords = count;
        gDemoStatus = std::string("Saved ") + std::to_string(count) + " input changes to " + kReplayFile + ".";
    }
    ImGui::EndDisabled();
    if (!canSave && ImGui::IsItemHovered()) {
        ImGui::SetTooltip("%s", gSavedRecords != 0 ? "Already saved. Start recording again to save a new buffer."
                                                    : saveBlock);
    }
    if (saveBlock) {
        ImGui::TextDisabled("Save: %s", saveBlock);
    }

    ImGui::Separator();

    // Playback
    ImGui::TextUnformatted("Playback");
    ImGui::TextWrapped("Recording file: %s", ReplayFileInfo().c_str());
    ImGui::BeginDisabled(true);
    ImGui::Button("Load recording");
    ImGui::SameLine();
    ImGui::Button("Play recording");
    ImGui::EndDisabled();
    ImGui::TextDisabled("Playback starts only when the game boots (play_replay debug setting or --demo). "
                        "No mid-game load path exists.");

    ImGui::BeginDisabled(state != Playback_1);
    if (ImGui::Button("Stop playback")) {
        // The same state change the recorder makes when a replay reaches its end.
        rec.field_38_replay_state = Live_0;
        gDemoStatus = "Playback stopped; live input resumes.";
    }
    ImGui::EndDisabled();
    ImGui::TextDisabled("Speed control: not available (no hook in the playback loop).");

    ImGui::Separator();
    ImGui::Text("Debug flags: play_replay=%d do_release_replay=%d constant_replay_save=%d do_exit_after_replay=%d",
                bPlay_replay_67D4F4 ? 1 : 0, bDo_release_replay_67D4EB ? 1 : 0,
                bConstant_replay_save_67D5C4 ? 1 : 0, bDo_exit_after_replay_67D6E4 ? 1 : 0);
    if (!gDemoStatus.empty()) {
        ImGui::TextWrapped("%s", gDemoStatus.c_str());
    }
}

void RenderPoolsTab() {
    if (!IsGameRunning()) {
        ImGui::TextDisabled("Pools are filled once a game is running.");
        return;
    }

    const std::vector<PoolRow> rows = CollectPools();
    ImGui::Text("%d pools (Pool<> and PoolBasic<> globals). Counts are read from the pool lists each frame.",
                static_cast<int>(rows.size()));
    ImGui::Separator();

    const ImGuiTableFlags flags = ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchProp;
    if (ImGui::BeginTable("PoolUsage", 6, flags)) {
        ImGui::TableSetupColumn("Pool");
        ImGui::TableSetupColumn("Global");
        ImGui::TableSetupColumn("Used");
        ImGui::TableSetupColumn("Total");
        ImGui::TableSetupColumn("Usage");
        ImGui::TableSetupColumn("Check");
        ImGui::TableHeadersRow();
        for (const PoolRow& row : rows) {
            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::TextUnformatted(row.label);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextUnformatted(row.global);
            if (!row.usage.bLoaded) {
                ImGui::TableSetColumnIndex(2);
                ImGui::TextDisabled("not loaded");
                continue;
            }
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%d", row.usage.used);
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%d", row.usage.total);
            ImGui::TableSetColumnIndex(4);
            const float fraction = row.usage.total > 0 ? static_cast<float>(row.usage.used) / static_cast<float>(row.usage.total) : 0.0f;
            char overlay[32];
            std::snprintf(overlay, sizeof(overlay), "%.0f%%", static_cast<double>(fraction * 100.0f));
            ImGui::ProgressBar(fraction, ImVec2(-FLT_MIN, 0), overlay);
            ImGui::TableSetColumnIndex(5);
            if (row.usage.bConsistent) {
                ImGui::TextUnformatted("ok");
            } else {
                ImGui::TextColored(ImVec4(1.0f, 0.6f, 0.2f, 1.0f), "list mismatch");
            }
        }
        ImGui::EndTable();
    }
    ImGui::TextDisabled("Not listed: pools without Pool<> or PoolBasic<> storage (for example Gang, Crane, Crusher, Firefighter).");
}

} // namespace gta2::devtools

#endif // GTA2_IMGUI

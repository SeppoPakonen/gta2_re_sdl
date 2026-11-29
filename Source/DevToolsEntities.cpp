#include "DevToolsEntities.hpp"

#if defined(GTA2_IMGUI)

#include "imgui.h"
#include "Car.hpp"
#include "Char_Pool.hpp"
#include "Game.hpp"
#include "ObjectPool.hpp"
#include "Object_5C.hpp"
#include "Player.hpp"
#include "Ped.hpp"
#include "Pool.hpp"
#include "enums.hpp"
#include "sprite.hpp"
#include <cstdio>
#include <vector>

namespace gta2::devtools {

namespace {

// Pool capacities: Pool<Ped, 200> (PedPool::field_0_pool), Pool<Car, 306> (CarPool), Pool<Object, 3825>.
const int kPedPoolSize = 200;
const int kCarPoolSize = 306;
const int kObjectPoolSize = 3825;

// Model names indexed by car_model_enum (enums.hpp). The game's own car_info table is the real source.
const char* const kCarModelNames[87] = {
    "alfa", "allard", "amdb4", "apc", "bank_van", "bmw", "boxcar", "boxtruck", "bug",
    "CAR9", "BUICK", "BUS", "COPCAR", "DART", "EDSEL", "CAR15", "FIAT", "FIRETRUK",
    "GRAHAM", "GT24640", "CAR20", "GTRUCK", "GUNJEEP", "HOTDOG", "HOTDOG_D1", "HOTDOG_D2", "HOTDOG_D3",
    "ICECREAM", "ISETLIMO", "ISETTA", "JEEP", "JEFFREY", "LIMO", "LIMO2", "MEDICAR", "MERC",
    "MESSER", "MIURA", "MONSTER", "MORGAN", "MORRIS", "PICKUP", "RTYPE", "CAR43", "SPIDER",
    "SPRITE", "STINGRAY", "STRATOS", "STRATOSB", "STRIPETB", "STYPE", "STYPECAB", "SWATVAN", "T2000GT",
    "TANK", "TANKER", "TAXI", "TBIRD", "TOWTRUCK", "TRAIN", "TRAINCAB", "TRAINFB", "TRANCEAM",
    "TRUKCAB1", "TRUKCAB2", "TRUKCONT", "TRUKTRNS", "TVVAN", "VAN", "VESPA", "VTYPE", "WBTWIN",
    "WRECK0", "WRECK1", "WRECK2", "WRECK3", "WRECK4", "WRECK5", "WRECK6", "WRECK7", "WRECK8",
    "WRECK9", "XK120", "ZCX5", "EDSELFBI", "HOTDOG_D4", "KRSNABUS",
};
const int kCarModelCount = static_cast<int>(sizeof(kCarModelNames) / sizeof(kCarModelNames[0]));

const char* CarModelName(s32 model) {
    if (model < 0 || model >= kCarModelCount) {
        return "?";
    }
    return kCarModelNames[model];
}

bool IsEntityGameRunning() {
    return gGame_0x40_67E008 != nullptr && gGame_0x40_67E008->field_38_local_player != nullptr;
}

Player* GetLocalPlayer() {
    return IsEntityGameRunning() ? gGame_0x40_67E008->field_38_local_player : nullptr;
}

Ped* GetPlayerPed() {
    Player* pPlayer = GetLocalPlayer();
    return pPlayer ? pPlayer->field_2C4_player_ped : nullptr;
}

// World position of a ped: its sprite when it has a Char, else the ped's own copy.
void GetPedPos(const Ped* pPed, Fix16& x, Fix16& y, Fix16& z) {
    if (pPed->field_168_game_object && pPed->field_168_game_object->field_80_sprite_ptr) {
        const Sprite* pSprite = pPed->field_168_game_object->field_80_sprite_ptr;
        x = pSprite->field_14_xy.x;
        y = pSprite->field_14_xy.y;
        z = pSprite->field_1C_zpos;
    } else {
        x = pPed->field_1AC_cam.x;
        y = pPed->field_1AC_cam.y;
        z = pPed->field_1AC_cam.z;
    }
}

bool GetCarPos(const Car* pCar, Fix16& x, Fix16& y, Fix16& z) {
    if (!pCar->field_50_car_sprite) {
        return false;
    }
    x = pCar->field_50_car_sprite->field_14_xy.x;
    y = pCar->field_50_car_sprite->field_14_xy.y;
    z = pCar->field_50_car_sprite->field_1C_zpos;
    return true;
}

bool GetObjectPos(const Object* pObj, Fix16& x, Fix16& y, Fix16& z) {
    if (!pObj->field_4_sprite) {
        return false;
    }
    x = pObj->field_4_sprite->field_14_xy.x;
    y = pObj->field_4_sprite->field_14_xy.y;
    z = pObj->field_4_sprite->field_1C_zpos;
    return true;
}

// Text for a position, or "-" when the entity has no sprite.
void PosText(bool bValid, const Fix16& x, const Fix16& y, const Fix16& z, char* out, size_t size) {
    if (!bValid) {
        std::snprintf(out, size, "-");
        return;
    }
    std::snprintf(out, size, "%.1f, %.1f, %.1f", x.ToFloat(), y.ToFloat(), z.ToFloat());
}

template <typename T>
s32 CountList(const T* pFirst) {
    s32 n = 0;
    for (const T* p = pFirst; p; p = p->mpNext) {
        ++n;
    }
    return n;
}

// Pool usage (walks the lists, so the numbers are never stale).
template <typename ItemT, typename PoolT>
void PoolUsage(const PoolT& pool, s32& used, s32& freeCount) {
    used = CountList<ItemT>(pool.field_4_pPrev);
    freeCount = CountList<ItemT>(pool.field_0_pStart);
}

void RowLabel(const char* text, int row, bool selected, bool& clicked) {
    ImGui::PushID(row);
    if (ImGui::Selectable(text, selected, ImGuiSelectableFlags_SpanAllColumns)) {
        clicked = true;
    }
    ImGui::PopID();
}

// Entity pointers collected for the current frame. Selection is kept as a pointer and only shown
// while it is still in the active list, so a freed entity is never read.
std::vector<Ped*> gPeds;
std::vector<Car*> gCars;
std::vector<Object*> gObjects;
void* gSelected = nullptr;

void CollectPeds() {
    gPeds.clear();
    if (!gPedPool_6787B8) {
        return;
    }
    for (Ped* p = gPedPool_6787B8->field_0_pool.field_4_pPrev; p; p = p->mpNext) {
        gPeds.push_back(p);
    }
}

void CollectCars() {
    gCars.clear();
    if (!gCar_BC_Pool_67792C) {
        return;
    }
    for (Car* p = gCar_BC_Pool_67792C->field_0_pool.field_4_pPrev; p; p = p->mpNext) {
        gCars.push_back(p);
    }
}

void CollectObjects() {
    gObjects.clear();
    if (!gObject_2C_Pool_6F8F80) {
        return;
    }
    for (Object* p = gObject_2C_Pool_6F8F80->field_4_pPrev; p; p = p->mpNext) {
        gObjects.push_back(p);
    }
}

template <typename T>
bool IsSelectedActive(const std::vector<T*>& list) {
    for (T* p : list) {
        if (static_cast<void*>(p) == gSelected) {
            return true;
        }
    }
    return false;
}

void TextRowPed(const Ped* pPed, bool& clicked, int row, bool selected) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%u##p%d", static_cast<unsigned>(pPed->field_200_id), row);
    ImGui::TableNextRow();
    ImGui::TableSetColumnIndex(0);
    RowLabel(buf, row, selected, clicked);
    ImGui::TableSetColumnIndex(1);
    ImGui::Text("%d", static_cast<int>(pPed->field_238_ped_type));
    ImGui::TableSetColumnIndex(2);
    Fix16 x, y, z;
    GetPedPos(pPed, x, y, z);
    PosText(true, x, y, z, buf, sizeof(buf));
    ImGui::TextUnformatted(buf);
    ImGui::TableSetColumnIndex(3);
    ImGui::Text("%d", static_cast<int>(pPed->field_216_health));
    ImGui::TableSetColumnIndex(4);
    ImGui::Text("%d", static_cast<int>(pPed->field_278_ped_state_1));
}

void DetailsPed(const Ped* pPed) {
    Fix16 x, y, z;
    GetPedPos(pPed, x, y, z);
    char pos[64];
    PosText(true, x, y, z, pos, sizeof(pos));
    ImGui::Text("Pointer %p, id %u, ped type %d", static_cast<const void*>(pPed), static_cast<unsigned>(pPed->field_200_id),
                static_cast<int>(pPed->field_238_ped_type));
    ImGui::Text("Position %s", pos);
    ImGui::Text("Health %d, invulnerability %u, wanted points %d (stars %u)", static_cast<int>(pPed->field_216_health),
                static_cast<unsigned>(pPed->field_208_invulnerability), static_cast<int>(pPed->field_20A_wanted_points),
                static_cast<unsigned>(pPed->get_wanted_star_count_46EF00()));
    ImGui::Text("State 1 %d, state 2 %d, objective %u", static_cast<int>(pPed->field_278_ped_state_1),
                static_cast<int>(pPed->field_27C_ped_state_2), static_cast<unsigned>(pPed->field_225_objective_status));
    ImGui::Text("Car %p, player %s", static_cast<const void*>(pPed->field_16C_car),
                pPed->field_15C_player ? "yes" : "no");
}

void DetailsCar(const Car* pCar) {
    Fix16 x, y, z;
    bool bPos = GetCarPos(pCar, x, y, z);
    char pos[64];
    PosText(bPos, x, y, z, pos, sizeof(pos));
    ImGui::Text("Pointer %p, id %d, model %d (%s)", static_cast<const void*>(pCar), static_cast<int>(pCar->field_6C_car_id),
                static_cast<int>(pCar->field_84_car_info_idx), CarModelName(pCar->field_84_car_info_idx));
    ImGui::Text("Position %s", pos);
    ImGui::Text("Damage %d, damage level %u, despawn status %d", static_cast<int>(pCar->field_74_damage),
                static_cast<unsigned>(pCar->field_8C_damage_level), static_cast<int>(pCar->field_88_despawn_status));
    ImGui::Text("Driver %p", static_cast<const void*>(pCar->field_54_driver));
}

void DetailsObject(const Object* pObj) {
    Fix16 x, y, z;
    bool bPos = GetObjectPos(pObj, x, y, z);
    char pos[64];
    PosText(bPos, x, y, z, pos, sizeof(pos));
    ImGui::Text("Pointer %p, id %d, model %d", static_cast<const void*>(pObj), static_cast<int>(pObj->field_14_id),
                static_cast<int>(pObj->field_18_model));
    ImGui::Text("Position %s", pos);
    ImGui::Text("Removal state %u, touched result %u, pool list state %d", static_cast<unsigned>(pObj->field_25_removal_state),
                static_cast<unsigned>(pObj->field_24_touched_result), static_cast<int>(pObj->field_20_pool_list_state));
}

void RenderPedsSubTab() {
    CollectPeds();
    ImGui::Text("Active peds: %d / %d", static_cast<int>(gPeds.size()), kPedPoolSize);
    if (ImGui::BeginTable("PedsTable", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY |
                                              ImGuiTableFlags_Resizable,
                          ImVec2(0, 260))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Id");
        ImGui::TableSetupColumn("Type");
        ImGui::TableSetupColumn("Position");
        ImGui::TableSetupColumn("Health");
        ImGui::TableSetupColumn("State 1");
        ImGui::TableHeadersRow();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(gPeds.size()));
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                bool clicked = false;
                TextRowPed(gPeds[i], clicked, i, gSelected == gPeds[i]);
                if (clicked) {
                    gSelected = gPeds[i];
                }
            }
        }
        ImGui::EndTable();
    }
    ImGui::Separator();
    if (gSelected && IsSelectedActive(gPeds)) {
        DetailsPed(static_cast<const Ped*>(gSelected));
    } else {
        ImGui::TextDisabled("Click a row to see all of its fields.");
    }
}

void RenderCarsSubTab() {
    CollectCars();
    ImGui::Text("Active cars: %d / %d", static_cast<int>(gCars.size()), kCarPoolSize);
    if (ImGui::BeginTable("CarsTable", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY |
                                              ImGuiTableFlags_Resizable,
                          ImVec2(0, 260))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Id");
        ImGui::TableSetupColumn("Model");
        ImGui::TableSetupColumn("Position");
        ImGui::TableSetupColumn("Damage");
        ImGui::TableSetupColumn("Driver");
        ImGui::TableHeadersRow();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(gCars.size()));
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                const Car* pCar = gCars[i];
                char buf[64];
                std::snprintf(buf, sizeof(buf), "%d##c%d", static_cast<int>(pCar->field_6C_car_id), i);
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                bool clicked = false;
                RowLabel(buf, i, gSelected == gCars[i], clicked);
                if (clicked) {
                    gSelected = gCars[i];
                }
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%d %s", static_cast<int>(pCar->field_84_car_info_idx), CarModelName(pCar->field_84_car_info_idx));
                ImGui::TableSetColumnIndex(2);
                Fix16 x, y, z;
                bool bPos = GetCarPos(pCar, x, y, z);
                PosText(bPos, x, y, z, buf, sizeof(buf));
                ImGui::TextUnformatted(buf);
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%d", static_cast<int>(pCar->field_74_damage));
                ImGui::TableSetColumnIndex(4);
                ImGui::TextUnformatted(pCar->field_54_driver ? "yes" : "no");
            }
        }
        ImGui::EndTable();
    }
    ImGui::Separator();
    if (gSelected && IsSelectedActive(gCars)) {
        DetailsCar(static_cast<const Car*>(gSelected));
    } else {
        ImGui::TextDisabled("Click a row to see all of its fields.");
    }
}

void RenderObjectsSubTab() {
    CollectObjects();
    ImGui::Text("Active objects: %d / %d", static_cast<int>(gObjects.size()), kObjectPoolSize);
    if (ImGui::BeginTable("ObjectsTable", 4, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_ScrollY |
                                                 ImGuiTableFlags_Resizable,
                          ImVec2(0, 260))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("Id");
        ImGui::TableSetupColumn("Model");
        ImGui::TableSetupColumn("Position");
        ImGui::TableSetupColumn("Removal");
        ImGui::TableHeadersRow();
        ImGuiListClipper clipper;
        clipper.Begin(static_cast<int>(gObjects.size()));
        while (clipper.Step()) {
            for (int i = clipper.DisplayStart; i < clipper.DisplayEnd; ++i) {
                const Object* pObj = gObjects[i];
                char buf[64];
                std::snprintf(buf, sizeof(buf), "%d##o%d", static_cast<int>(pObj->field_14_id), i);
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                bool clicked = false;
                RowLabel(buf, i, gSelected == gObjects[i], clicked);
                if (clicked) {
                    gSelected = gObjects[i];
                }
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%d", static_cast<int>(pObj->field_18_model));
                ImGui::TableSetColumnIndex(2);
                Fix16 x, y, z;
                bool bPos = GetObjectPos(pObj, x, y, z);
                PosText(bPos, x, y, z, buf, sizeof(buf));
                ImGui::TextUnformatted(buf);
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%u", static_cast<unsigned>(pObj->field_25_removal_state));
            }
        }
        ImGui::EndTable();
    }
    ImGui::Separator();
    if (gSelected && IsSelectedActive(gObjects)) {
        DetailsObject(static_cast<const Object*>(gSelected));
    } else {
        ImGui::TextDisabled("Click a row to see all of its fields.");
    }
}

void PoolBar(const char* name, s32 used, s32 freeCount, s32 capacity) {
    ImGui::Text("%s: %d used, %d free, %d capacity", name, static_cast<int>(used), static_cast<int>(freeCount), capacity);
    const float fraction = capacity > 0 ? static_cast<float>(used) / static_cast<float>(capacity) : 0.0f;
    char overlay[32];
    std::snprintf(overlay, sizeof(overlay), "%d / %d", static_cast<int>(used), capacity);
    ImGui::ProgressBar(fraction, ImVec2(-1, 0), overlay);
}

void RenderPoolsSubTab() {
    if (gPedPool_6787B8) {
        s32 used = 0, freeCount = 0;
        PoolUsage<Ped>(gPedPool_6787B8->field_0_pool, used, freeCount);
        PoolBar("Peds", used, freeCount, kPedPoolSize);
    }
    if (gCar_BC_Pool_67792C) {
        s32 used = 0, freeCount = 0;
        PoolUsage<Car>(gCar_BC_Pool_67792C->field_0_pool, used, freeCount);
        PoolBar("Cars", used, freeCount, kCarPoolSize);
    }
    if (gObject_2C_Pool_6F8F80) {
        s32 used = 0, freeCount = 0;
        PoolUsage<Object>(*gObject_2C_Pool_6F8F80, used, freeCount);
        PoolBar("Objects", used, freeCount, kObjectPoolSize);
    }
    if (!gPedPool_6787B8 && !gCar_BC_Pool_67792C && !gObject_2C_Pool_6F8F80) {
        ImGui::TextDisabled("Pools are not allocated (no game running).");
    }
}

} // namespace

void RenderEntitiesTab() {
    if (!IsEntityGameRunning()) {
        ImGui::TextDisabled("Entity inspectors are available once a game is running.");
        return;
    }
    if (ImGui::BeginTabBar("EntityKinds")) {
        if (ImGui::BeginTabItem("Peds")) {
            RenderPedsSubTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Cars")) {
            RenderCarsSubTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Objects")) {
            RenderObjectsSubTab();
            ImGui::EndTabItem();
        }
        if (ImGui::BeginTabItem("Pools")) {
            RenderPoolsSubTab();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}

void RenderCheatsTab() {
    if (!IsEntityGameRunning()) {
        ImGui::TextDisabled("Cheats are available once a game is running.");
        return;
    }
    Player* pPlayer = GetLocalPlayer();
    Ped* pPed = GetPlayerPed();
    if (!pPed) {
        ImGui::TextDisabled("No player ped (the player is not spawned).");
        return;
    }

    // Teleport. Ped::TeleportToCoord_45BC10 finds the ground height and moves the car when the
    // player is driving (the same call the debug camera teleport uses).
    ImGui::TextUnformatted("Teleport (X, Y in world units; Z comes from the ground)");
    static float sTeleportX = 0.0f;
    static float sTeleportY = 0.0f;
    if (ImGui::Button("Use current position")) {
        Fix16 x, y, z;
        GetPedPos(pPed, x, y, z);
        sTeleportX = x.ToFloat();
        sTeleportY = y.ToFloat();
    }
    ImGui::InputFloat("X##teleport", &sTeleportX, 1.0f, 10.0f, "%.2f");
    ImGui::InputFloat("Y##teleport", &sTeleportY, 1.0f, 10.0f, "%.2f");
    const bool bCanTeleport = pPed->field_168_game_object != nullptr || pPed->get_car_416B60() != nullptr;
    ImGui::BeginDisabled(!bCanTeleport);
    if (ImGui::Button("Teleport")) {
        pPed->TeleportToCoord_45BC10(Fix16(static_cast<f32>(sTeleportX)), Fix16(static_cast<f32>(sTeleportY)));
    }
    ImGui::EndDisabled();
    ImGui::Separator();

    // God mode is the game's own invulnerability (the same call the invulnerability power-up uses).
    // The checkbox reads the ped's counter, so it always shows the real state.
    bool bGodMode = pPed->field_208_invulnerability == 9999;
    if (ImGui::Checkbox("God mode (invulnerable)", &bGodMode)) {
        if (bGodMode) {
            pPed->SetInvulnerable();
        } else {
            pPed->ClearInvulnerable_45C050();
        }
    }
    ImGui::Separator();

    if (pPlayer) {
        static int sCash = 1000;
        ImGui::InputInt("Cash amount", &sCash, 100, 1000);
        if (sCash < 1) {
            sCash = 1;
        }
        if (ImGui::Button("Give cash")) {
            pPlayer->AddCash_421990(sCash);
        }
    }
    ImGui::Separator();

    static int sStars = 0;
    ImGui::Text("Current wanted level: %u stars", static_cast<unsigned>(pPed->get_wanted_star_count_46EF00()));
    ImGui::SliderInt("Wanted stars", &sStars, 0, 6);
    if (ImGui::Button("Set wanted level")) {
        pPed->set_wanted_star_count_46F070(static_cast<u8>(sStars));
    }
    ImGui::SameLine();
    if (ImGui::Button("Clear wanted level")) {
        pPed->ClearWantedPoints_420B80();
    }
    ImGui::Separator();

    static int sCarModel = 0;
    ImGui::Combo("Car model", &sCarModel, kCarModelNames, kCarModelCount);
    const bool bCanSpawn = gCarManager_6C_677930 != nullptr && gCar_BC_Pool_67792C != nullptr &&
                           gCar_BC_Pool_67792C->field_0_pool.field_0_pStart != nullptr;
    ImGui::BeginDisabled(!bCanSpawn);
    if (ImGui::Button("Spawn car at player")) {
        Fix16 x, y, z;
        GetPedPos(pPed, x, y, z);
        Fix16 offset;
        offset.FromInt(1);
        Fix16 scale;
        scale.FromInt(1);
        // Same spawn as the old debug menu: one unit to the side, the car is marked as recycled so it
        // can be entered (IncrementCarStats_443D70 is the old debug code's workaround, see ImGuiDebug.cpp).
        Car* pNewCar = gCarManager_6C_677930->SpawnCarAt_446230(x + offset, y, z, 0, sCarModel, scale);
        if (pNewCar) {
            pNewCar->IncrementCarStats_443D70(car_kind::recycled_1);
        }
    }
    ImGui::EndDisabled();
    ImGui::Separator();

    ImGui::TextDisabled("Not added (no verified field or function yet): weapons, spawn ped, mission start teleport.");
}

} // namespace gta2::devtools

#endif // GTA2_IMGUI

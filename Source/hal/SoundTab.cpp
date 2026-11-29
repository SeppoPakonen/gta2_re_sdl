#if defined(GTA2_IMGUI)

#include "SoundTab.hpp"
#include "imgui.h"
#include <algorithm>
#include <cstdio>

namespace gta2::hal {

void SoundTab::Render() {
    if (!mAudio) {
        ImGui::TextColored(ImVec4(1.0f, 0.3f, 0.3f, 1.0f), "Audio backend not available");
        return;
    }

    mAudio->GetChannelSnapshot(mSnapshot.data(), static_cast<int>(mSnapshot.size()));

    int activeCount = 0;
    for (const auto& ch : mSnapshot) {
        if (ch.active) ++activeCount;
    }
    ImGui::Text("Channels: %d active / %d total", activeCount, static_cast<int>(mSnapshot.size()));
    ImGui::SameLine();
    if (ImGui::Button("Stop All")) {
        mAudio->StopAllChannels();
    }

    ImGui::Separator();

    if (ImGui::BeginTable("SoundChannels", 7, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders)) {
        ImGui::TableSetupColumn("Ch#", ImGuiTableColumnFlags_WidthFixed);
        ImGui::TableSetupColumn("Active");
        ImGui::TableSetupColumn("Sound ID");
        ImGui::TableSetupColumn("Volume");
        ImGui::TableSetupColumn("Pan");
        ImGui::TableSetupColumn("Loop");
        ImGui::TableSetupColumn("Progress");
        ImGui::TableHeadersRow();

        for (int i = 0; i < static_cast<int>(mSnapshot.size()); ++i) {
            const ChannelInfo& ch = mSnapshot[static_cast<size_t>(i)];

            ImGui::TableNextRow();
            ImGui::TableSetColumnIndex(0);
            ImGui::Text("%d", i);
            ImGui::TableSetColumnIndex(1);
            ImGui::TextColored(ch.active ? ImVec4(0.3f, 1.0f, 0.3f, 1.0f)
                                          : ImVec4(0.5f, 0.5f, 0.5f, 1.0f),
                               ch.active ? "Yes" : "No");
            ImGui::TableSetColumnIndex(2);
            ImGui::Text("%d", ch.active ? ch.soundId : -1);
            ImGui::TableSetColumnIndex(3);
            ImGui::Text("%.2f", ch.active ? ch.volume : 0.0f);
            ImGui::TableSetColumnIndex(4);
            ImGui::Text("%.2f", ch.active ? ch.pan : 0.0f);
            ImGui::TableSetColumnIndex(5);
            ImGui::Text(ch.active && ch.looping ? "Loop" : ch.active ? "Once" : "-");
            ImGui::TableSetColumnIndex(6);
            if (ch.active) {
                ImGui::PushItemWidth(-1);
                ImGui::ProgressBar(ch.progress, ImVec2(-1, 0));
                ImGui::PopItemWidth();
            }
        }
        ImGui::EndTable();
    }

    ImGui::Dummy(ImVec2(0, 4));
    ImGui::TextDisabled("(Channel snapshot reflects the SDL audio mixer state at this frame.)");
}

} // namespace gta2::hal

#endif // GTA2_IMGUI

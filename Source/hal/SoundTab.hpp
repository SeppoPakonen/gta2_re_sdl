#pragma once

#if defined(GTA2_IMGUI)

#include "IAudioBackend.hpp"
#include <vector>

namespace gta2::hal {

// Sound diagnostics tab: shows a locked snapshot of the active voice channels.
class SoundTab {
public:
    explicit SoundTab(IAudioBackend* audio) : mAudio(audio), mSnapshot(64) {}

    void Render();

private:
    IAudioBackend* mAudio = nullptr;
    std::vector<ChannelInfo> mSnapshot;
};

} // namespace gta2::hal

#endif // GTA2_IMGUI

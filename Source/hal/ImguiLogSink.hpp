#pragma once

#if defined(GTA2_IMGUI)

#include <string>
#include <vector>
#include <mutex>
#include <cstdarg>

namespace gta2::hal {

struct LogEntry {
    double timestamp;
    int severity; // 0=trace, 1=debug, 2=info, 3=warn, 4=error
    std::string message;
};

class ImguiLogSink {
public:
    static constexpr size_t MAX_ENTRIES = 2000;

    ImguiLogSink() = default;
    ~ImguiLogSink() = default;

    void Add(int severity, const char* fmt, ...) __attribute__((format(printf, 3, 4)));
    void AddV(int severity, const char* fmt, va_list args);

    void GetEntries(std::vector<LogEntry>& out) const;
    void Clear();

private:
    LogEntry mEntries[MAX_ENTRIES];
    size_t mHead = 0;
    size_t mCount = 0;
    mutable std::mutex mMutex;
};

// Process-wide sink that GTA2_VLOG feeds (created on first use).
ImguiLogSink* GetImguiLogSink();

} // namespace gta2::hal

#endif // GTA2_IMGUI
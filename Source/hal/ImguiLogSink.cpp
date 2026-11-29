#if defined(GTA2_IMGUI)

#include "ImguiLogSink.hpp"
#include "types.hpp"
#include <chrono>
#include <cstdio>
#include <cstdarg>
#include <algorithm>

namespace gta2::hal {

void ImguiLogSink::Add(int severity, const char* fmt, ...) {
    va_list args;
    va_start(args, fmt);
    AddV(severity, fmt, args);
    va_end(args);
}

void ImguiLogSink::AddV(int severity, const char* fmt, va_list args) {
    char buffer[2048];
    int len = vsnprintf(buffer, sizeof(buffer), fmt, args);
    if (len <= 0) return;

    std::lock_guard<std::mutex> lock(mMutex);

    LogEntry entry;
    entry.timestamp = std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count();
    entry.severity = severity;
    entry.message = std::string(buffer, static_cast<size_t>(len));

    mEntries[mHead] = std::move(entry);
    mHead = (mHead + 1) % MAX_ENTRIES;
    if (mCount < MAX_ENTRIES) {
        ++mCount;
    }
}

void ImguiLogSink::GetEntries(std::vector<LogEntry>& out) const {
    std::lock_guard<std::mutex> lock(mMutex);
    out.clear();
    out.reserve(mCount);

    if (mCount < MAX_ENTRIES) {
        // Buffer not wrapped yet
        for (size_t i = 0; i < mCount; ++i) {
            out.push_back(mEntries[i]);
        }
    } else {
        // Buffer wrapped, start from head (oldest entry)
        for (size_t i = 0; i < MAX_ENTRIES; ++i) {
            size_t idx = (mHead + i) % MAX_ENTRIES;
            out.push_back(mEntries[idx]);
        }
    }
}

void ImguiLogSink::Clear() {
    std::lock_guard<std::mutex> lock(mMutex);
    mHead = 0;
    mCount = 0;
}

} // namespace gta2::hal

#endif // GTA2_IMGUI
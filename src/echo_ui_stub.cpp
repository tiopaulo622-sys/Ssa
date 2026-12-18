#include "echo_ui_api.h"
#include <algorithm>
#include <cstring>
#include <string>
#include <unordered_map>
#include <vector>

namespace {
struct Entry {
    EchoSetting meta;
    double value;
};

std::vector<Entry> g_entries;
std::vector<EchoSetting> g_settings;
std::unordered_map<std::string, size_t> g_index;
std::vector<uint32_t> g_buffer;
bool g_initialized = false;
bool g_preview = true;

void seedDefaults() {
    if (!g_entries.empty()) return;
    g_entries.reserve(36);
    g_settings.reserve(36);
    static std::vector<std::string> keys;
    keys.resize(36);
    for (int i = 0; i < 36; ++i) {
        keys[i] = "setting_" + std::to_string(i);
        EchoSetting meta{keys[i].c_str(), (i % 3 == 0) ? EchoKind::Flag : EchoKind::Range, 0.0, 100.0};
        g_entries.push_back(Entry{meta, 0.0});
        g_settings.push_back(meta);
        g_index[keys[i]] = static_cast<size_t>(i);
    }
}
} // namespace

extern "C" {
const EchoSetting* echoSettings(size_t* count) {
    seedDefaults();
    if (count) *count = g_settings.size();
    return g_settings.data();
}

double echoRead(const char* key) {
    seedDefaults();
    if (!key) return 0.0;
    auto it = g_index.find(key);
    return (it == g_index.end()) ? 0.0 : g_entries[it->second].value;
}

void echoWrite(const char* key, double value) {
    seedDefaults();
    if (!key) return;
    auto it = g_index.find(key);
    if (it == g_index.end()) return;
    auto& e = g_entries[it->second];
    e.value = std::clamp(value, e.meta.low, e.meta.high);
}

bool echoInitialize() {
    seedDefaults();
    g_initialized = true;
    g_preview = true;
    return true;
}

bool echoFrame(int width, int height, EchoInput input, const uint32_t** outPixels) {
    if (!g_initialized || width <= 0 || height <= 0 || !outPixels) return false;
    const size_t total = static_cast<size_t>(width) * static_cast<size_t>(height);
    g_buffer.assign(total, 0x00000000u);

    if (input.buttons[0] && input.cursor.x >= 875 && input.cursor.x <= 1075 &&
        input.cursor.y >= 180 && input.cursor.y <= 220) {
        g_preview = !g_preview;
    }

    const int panelW = std::min(width, 640);
    const int panelH = std::min(height, 420);
    for (int y = 120; y < 120 + panelH && y < height; ++y) {
        for (int x = 180; x < 180 + panelW && x < width; ++x) {
            g_buffer[static_cast<size_t>(y) * static_cast<size_t>(width) + static_cast<size_t>(x)] = 0xE6181A24u;
        }
    }
    *outPixels = g_buffer.data();
    return true;
}

bool echoPreviewEnabled() {
    return g_preview;
}

void echoShutdown() {
    g_buffer.clear();
    g_initialized = false;
}
}

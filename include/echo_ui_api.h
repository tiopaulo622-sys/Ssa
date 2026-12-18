#pragma once
#include <cstddef>
#include <cstdint>

enum class EchoKind { Flag, Range, Choice };

struct EchoSetting {
    const char* key;
    EchoKind kind;
    double low;
    double high;
};

struct EchoCursor {
    int x = 0;
    int y = 0;
};

struct EchoInput {
    EchoCursor cursor{};
    bool buttons[4]{};
};

extern "C" {
const EchoSetting* echoSettings(size_t* count);
double echoRead(const char* key);
void echoWrite(const char* key, double value);
bool echoInitialize();
bool echoFrame(int width, int height, EchoInput input, const uint32_t** outPixels);
bool echoPreviewEnabled();
void echoShutdown();
}

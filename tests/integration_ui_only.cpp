#include "../include/echo_ui_api.h"
#include "gdiplus_guard.h"
#include <cassert>
#include <cmath>
#include <cstdio>

int main() {
    GdiplusGuard gdi;
    assert(gdi.status == Gdiplus::Ok);

    size_t count = 0;
    const EchoSetting* fields = echoSettings(&count);
    assert(count == 36 && fields != nullptr);

    for (size_t i = 0; i < count; ++i) {
        const auto& f = fields[i];
        const double oldVal = echoRead(f.key);
        const double sample = (f.kind == EchoKind::Flag)
            ? (oldVal == 0.0 ? 1.0 : 0.0)
            : std::floor((f.low + f.high) * 0.5);
        echoWrite(f.key, sample);
        assert(echoRead(f.key) == sample);
        echoWrite(f.key, oldVal);
    }

    assert(echoInitialize());

    const uint32_t* pixels = nullptr;
    EchoInput input{};
    input.cursor = {50, 50};
    assert(echoFrame(1280, 720, input, &pixels));
    assert(pixels != nullptr && (pixels[0] >> 24) == 0);

    input.cursor = {975, 200};
    input.buttons[0] = true;
    assert(echoFrame(1280, 720, input, &pixels));
    assert(!echoPreviewEnabled());

    input.buttons[0] = false;
    assert(echoFrame(1024, 768, input, &pixels));
    assert(pixels != nullptr);

    echoShutdown();
    std::printf("PASS: UI contract and frame buffer checks.\n");
    return 0;
}

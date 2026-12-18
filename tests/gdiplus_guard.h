#pragma once
#include <windows.h>
#include <gdiplus.h>

struct GdiplusGuard {
    ULONG_PTR token = 0;
    Gdiplus::Status status = Gdiplus::GenericError;

    GdiplusGuard() {
        Gdiplus::GdiplusStartupInput input;
        status = Gdiplus::GdiplusStartup(&token, &input, nullptr);
    }

    ~GdiplusGuard() {
        if (status == Gdiplus::Ok) {
            Gdiplus::GdiplusShutdown(token);
        }
    }

    GdiplusGuard(const GdiplusGuard&) = delete;
    GdiplusGuard& operator=(const GdiplusGuard&) = delete;
};

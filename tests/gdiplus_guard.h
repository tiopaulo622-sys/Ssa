#pragma once

#ifndef NOMINMAX
#define NOMINMAX
#endif

// Garante que o GDI+ não apanha WIN32_LEAN_AND_MEAN antes de objidl/gdiplus.
#ifdef WIN32_LEAN_AND_MEAN
#undef WIN32_LEAN_AND_MEAN
#endif

#include <windows.h>
#include <objidl.h>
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

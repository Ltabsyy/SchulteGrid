#pragma once
#ifndef _WIN32
#include <graphics.h>
#include <cstdint>
#if defined(__APPLE__)
#include <CoreGraphics/CoreGraphics.h>
#include <objc/message.h>
#include <objc/runtime.h>
#elif defined(__linux__)
#include <X11/Xlib.h>
#else
#error "Native desktop support requires macOS or Linux with X11."
#endif

namespace native_desktop {
#if defined(__linux__)
inline Display* display() {
    struct Connection {
        Display* value = XOpenDisplay(nullptr);
        ~Connection() { if (value) XCloseDisplay(value); }
    };
    static Connection connection;
    return connection.value;
}
#endif

inline bool screen_size(int& width, int& height) {
#if defined(__APPLE__)
    const CGDirectDisplayID displayId = CGMainDisplayID();
    if (!CGDisplayIsActive(displayId)) return false;
    // Logical desktop coordinates, not backing pixel dimensions.
    const CGRect bounds = CGDisplayBounds(displayId);
    width = static_cast<int>(bounds.size.width);
    height = static_cast<int>(bounds.size.height);
    return width > 0 && height > 0;
#elif defined(__linux__)
    if (Display* d = display()) {
        // Match the default X11 screen used by EGE to create its window.
        width = DisplayWidth(d, DefaultScreen(d));
        height = DisplayHeight(d, DefaultScreen(d));
        return width > 0 && height > 0;
    }
#endif
    return false;
}

inline bool pointer_outside(HWND window) {
#if defined(__APPLE__)
    if (!window) return true;
    CGRect frame{};
    const SEL selector = sel_registerName("frame");
#if defined(__x86_64__)
    // NSRect is a large structure returned via stret on Intel macOS.
    reinterpret_cast<void(*)(CGRect*, void*, SEL)>(objc_msgSend_stret)(&frame, window, selector);
#else
    frame = reinterpret_cast<CGRect(*)(void*, SEL)>(objc_msgSend)(window, selector);
#endif
    const CGPoint cursor = reinterpret_cast<CGPoint(*)(Class, SEL)>(objc_msgSend)(
        objc_getClass("NSEvent"), sel_registerName("mouseLocation"));
    return !CGRectContainsPoint(frame, cursor);
#elif defined(__linux__)
    Display* d = display();
    if (!d || !window) return true;
    const Window xwindow = static_cast<Window>(reinterpret_cast<std::uintptr_t>(window));
    Window root{}, child{};
    int root_x{}, root_y{}, x{}, y{};
    unsigned int buttons{};
    XWindowAttributes attrs{};
    if (!XGetWindowAttributes(d, xwindow, &attrs) ||
        !XQueryPointer(d, xwindow, &root, &child, &root_x, &root_y, &x, &y, &buttons)) return true;
    return x < 0 || y < 0 || x >= attrs.width || y >= attrs.height;
#endif
}

} // namespace native_desktop
#endif // !_WIN32

// DitDesktop / include/dit_desktop_common.h
// Cross-platform C ABI contract shared by macOS (AppKit), Linux (GTK4/Cairo), and Windows (Win32).

#ifndef DIT_DESKTOP_COMMON_H
#define DIT_DESKTOP_COMMON_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int32_t x, y, w, h;
} DDRect;

typedef struct {
    uint8_t r, g, b;
} DDRGB;

static inline DDRGB dd_unpack_rgb(int32_t rgb) {
    DDRGB c;
    c.r = (uint8_t)((rgb >> 16) & 0xFF);
    c.g = (uint8_t)((rgb >> 8) & 0xFF);
    c.b = (uint8_t)(rgb & 0xFF);
    return c;
}

static inline int32_t dd_file_badge_hex(const char *name) {
    if (!name) return 0x888888;
    const char *dot = name;
    for (const char *p = name; *p; p++) {
        if (*p == '.') dot = p;
    }
    if (dot[0] == '.' && dot[1] == 'd' && dot[2] == 't' && dot[3] == '\0') return 0x4FC1FF;
    if (dot[0] == '.' && dot[1] == 'm' && dot[2] == '\0') return 0xC586C0;
    if (dot[0] == '.' && dot[1] == 'm' && dot[2] == 'd' && dot[3] == '\0') return 0xDCDCAA;
    if (dot[0] == '.' && dot[1] == 'j' && dot[2] == 's' && dot[3] == 'o' && dot[4] == 'n' && dot[5] == '\0') return 0xB5CEA8;
    return 0x888888;
}

// Callback signature for custom drawing inside DitDesktop cross-platform window
typedef void (*DDDrawCallback)(void *ctx, int32_t width, int32_t height);

// Cross-platform shell functions
int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb);
int dd_platform_clipboard_set(const char *text);
int dd_platform_clipboard_get(char *out, int out_cap);
int dd_platform_run_shell(const char *cmd, char *out, int out_cap);

#ifdef __cplusplus
}
#endif

#endif

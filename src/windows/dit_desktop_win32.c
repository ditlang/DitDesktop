// DitDesktop / src/windows/dit_desktop_win32.c
// Native Windows Win32 API backend for DitDesktop (zero external runtime).
// Build: clang -O2 src/windows/dit_desktop_win32.c -Iinclude -lgdi32 -luser32 -o DitDesktop.exe

#include "../../include/dit_desktop_common.h"
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef struct {
    const char *title;
    DDCallbacks cbs;
    HWND hwnd;
} DDWinState;

static DDWinState g_win_state;

static LRESULT CALLBACK dd_wnd_proc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            RECT rc;
            GetClientRect(hwnd, &rc);
            HBRUSH bg = CreateSolidBrush(RGB(0x1E, 0x1E, 0x1E));
            FillRect(hdc, &rc, bg);
            DeleteObject(bg);
            if (g_win_state.cbs.on_draw) {
                g_win_state.cbs.on_draw(hdc, (int32_t)(rc.right - rc.left), (int32_t)(rc.bottom - rc.top));
            } else {
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(0xEE, 0xEE, 0xEE));
                const char *txt = g_win_state.title ? g_win_state.title : "DitDesktop (Win32)";
                TextOutA(hdc, 48, 48, txt, (int)strlen(txt));
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_KEYDOWN:
            if (g_win_state.cbs.on_key) {
                int32_t mods = (GetKeyState(VK_SHIFT) < 0 ? 0x01 : 0) | (GetKeyState(VK_CONTROL) < 0 ? 0x04 : 0);
                g_win_state.cbs.on_key((int32_t)wp, mods);
            }
            return 0;
        case WM_LBUTTONDOWN:
            if (g_win_state.cbs.on_mouse_down) {
                g_win_state.cbs.on_mouse_down((int32_t)(short)LOWORD(lp), (int32_t)(short)HIWORD(lp), 1);
            }
            return 0;
        case WM_MBUTTONDOWN:
            if (g_win_state.cbs.on_mouse_down) {
                g_win_state.cbs.on_mouse_down((int32_t)(short)LOWORD(lp), (int32_t)(short)HIWORD(lp), 2);
            }
            return 0;
        case WM_RBUTTONDOWN:
            if (g_win_state.cbs.on_mouse_down) {
                g_win_state.cbs.on_mouse_down((int32_t)(short)LOWORD(lp), (int32_t)(short)HIWORD(lp), 3);
            }
            return 0;
        case WM_MOUSEMOVE:
            if (g_win_state.cbs.on_mouse_move) {
                g_win_state.cbs.on_mouse_move((int32_t)(short)LOWORD(lp), (int32_t)(short)HIWORD(lp), 0);
            }
            return 0;
        case WM_MOUSEWHEEL:
            if (g_win_state.cbs.on_scroll) {
                g_win_state.cbs.on_scroll(0, (int32_t)GET_WHEEL_DELTA_WPARAM(wp));
            }
            return 0;
        case WM_SIZE:
            if (g_win_state.cbs.on_resize) {
                g_win_state.cbs.on_resize((int32_t)LOWORD(lp), (int32_t)HIWORD(lp));
            }
            return 0;
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wp, lp);
    }
}

int dd_platform_run_app(const char *title, int32_t width, int32_t height, const DDCallbacks *cbs) {
    memset(&g_win_state, 0, sizeof(g_win_state));
    g_win_state.title = title ? title : "DitDesktop";
    if (cbs) g_win_state.cbs = *cbs;
    HINSTANCE hInst = GetModuleHandleA(NULL);
    WNDCLASSA wc = {0};
    wc.lpfnWndProc = dd_wnd_proc;
    wc.hInstance = hInst;
    wc.lpszClassName = "DitDesktopWindow";
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    RegisterClassA(&wc);

    HWND hwnd = CreateWindowExA(
        0, wc.lpszClassName, g_win_state.title,
        WS_OVERLAPPEDWINDOW | WS_VISIBLE,
        CW_USEDEFAULT, CW_USEDEFAULT,
        width > 0 ? width : 1080,
        height > 0 ? height : 680,
        NULL, NULL, hInst, NULL
    );
    if (!hwnd) return -1;
    g_win_state.hwnd = hwnd;

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    g_win_state.hwnd = NULL;
    return 0;
}

int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    DDCallbacks cbs;
    memset(&cbs, 0, sizeof(cbs));
    cbs.on_draw = draw_cb;
    return dd_platform_run_app(title, width, height, &cbs);
}

void dd_platform_request_redraw(void) {
    if (g_win_state.hwnd) {
        InvalidateRect(g_win_state.hwnd, NULL, FALSE);
    }
}

int dd_blit_rgb24(void *ctx, const uint8_t *rgb24, int32_t width, int32_t height) {
    if (!ctx || !rgb24 || width <= 0 || height <= 0) return -1;
    HDC hdc = (HDC)ctx;
    int stride = (width * 3 + 3) & ~3;
    uint8_t *bgr = (uint8_t *)HeapAlloc(GetProcessHeap(), 0, (SIZE_T)stride * (SIZE_T)height);
    if (!bgr) return -1;
    for (int32_t y = 0; y < height; y++) {
        const uint8_t *src = rgb24 + y * width * 3;
        uint8_t *dst = bgr + y * stride;
        for (int32_t x = 0; x < width; x++) {
            dst[x * 3 + 0] = src[x * 3 + 2];
            dst[x * 3 + 1] = src[x * 3 + 1];
            dst[x * 3 + 2] = src[x * 3 + 0];
        }
    }
    BITMAPINFO bmi;
    memset(&bmi, 0, sizeof(bmi));
    bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
    bmi.bmiHeader.biWidth = width;
    bmi.bmiHeader.biHeight = -height;
    bmi.bmiHeader.biPlanes = 1;
    bmi.bmiHeader.biBitCount = 24;
    bmi.bmiHeader.biCompression = BI_RGB;
    StretchDIBits(hdc, 0, 0, width, height, 0, 0, width, height, bgr, &bmi, DIB_RGB_COLORS, SRCCOPY);
    HeapFree(GetProcessHeap(), 0, bgr);
    return 0;
}

int dd_platform_clipboard_set(const char *text) {
    if (!text || !OpenClipboard(NULL)) return -1;
    EmptyClipboard();
    size_t len = strlen(text) + 1;
    HGLOBAL mem = GlobalAlloc(GMEM_MOVEABLE, len);
    if (mem) {
        memcpy(GlobalLock(mem), text, len);
        GlobalUnlock(mem);
        SetClipboardData(CF_TEXT, mem);
    }
    CloseClipboard();
    return 0;
}

int dd_platform_clipboard_get(char *out, int out_cap) {
    if (!out || out_cap <= 0 || !OpenClipboard(NULL)) return -1;
    HANDLE h = GetClipboardData(CF_TEXT);
    int rc = -1;
    if (h) {
        const char *p = (const char *)GlobalLock(h);
        if (p) {
            strncpy(out, p, (size_t)(out_cap - 1));
            out[out_cap - 1] = '\0';
            rc = 0;
        }
        GlobalUnlock(h);
    }
    CloseClipboard();
    return rc;
}

int dd_platform_run_shell(const char *cmd, char *out, int out_cap) {
    if (!cmd || !out || out_cap <= 0) return -1;
    FILE *fp = _popen(cmd, "r");
    if (!fp) return -1;
    size_t n = fread(out, 1, (size_t)(out_cap - 1), fp);
    out[n] = '\0';
    return _pclose(fp);
}

#else
int dd_platform_run_app(const char *title, int32_t width, int32_t height, const DDCallbacks *cbs) {
    (void)title; (void)width; (void)height; (void)cbs;
    fprintf(stderr, "DitDesktop Windows backend requires Windows (Win32 API).\n");
    return -1;
}
int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    (void)title; (void)width; (void)height; (void)draw_cb;
    fprintf(stderr, "DitDesktop Windows backend requires Windows (Win32 API).\n");
    return -1;
}
void dd_platform_request_redraw(void) {}
int dd_blit_rgb24(void *ctx, const uint8_t *rgb24, int32_t width, int32_t height) {
    (void)ctx; (void)rgb24; (void)width; (void)height; return -1;
}
int dd_platform_clipboard_set(const char *text) { (void)text; return -1; }
int dd_platform_clipboard_get(char *out, int out_cap) { (void)out; (void)out_cap; return -1; }
int dd_platform_run_shell(const char *cmd, char *out, int out_cap) { (void)cmd; (void)out; (void)out_cap; return -1; }
#endif

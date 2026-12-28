// DitDesktop / src/windows/dit_desktop_win32.c
// Native Windows Win32 API backend for DitDesktop (zero external runtime).
// Build: clang -O2 src/windows/dit_desktop_win32.c -Iinclude -lgdi32 -luser32 -o DitDesktop.exe

#include "../include/dit_desktop_common.h"
#include <stdio.h>
#include <string.h>

#if defined(_WIN32)
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>

typedef struct {
    const char *title;
    DDDrawCallback draw_cb;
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
            if (g_win_state.draw_cb) {
                g_win_state.draw_cb(hdc, (int32_t)(rc.right - rc.left), (int32_t)(rc.bottom - rc.top));
            } else {
                SetBkMode(hdc, TRANSPARENT);
                SetTextColor(hdc, RGB(0xEE, 0xEE, 0xEE));
                const char *txt = g_win_state.title ? g_win_state.title : "DitDesktop (Win32)";
                TextOutA(hdc, 48, 48, txt, (int)strlen(txt));
            }
            EndPaint(hwnd, &ps);
            return 0;
        }
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
        default:
            return DefWindowProcA(hwnd, msg, wp, lp);
    }
}

int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    g_win_state.title = title ? title : "DitDesktop";
    g_win_state.draw_cb = draw_cb;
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

    MSG msg;
    while (GetMessageA(&msg, NULL, 0, 0) > 0) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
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
int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    (void)title; (void)width; (void)height; (void)draw_cb;
    fprintf(stderr, "DitDesktop Windows backend requires Windows (Win32 API).\n");
    return -1;
}
int dd_platform_clipboard_set(const char *text) { (void)text; return -1; }
int dd_platform_clipboard_get(char *out, int out_cap) { (void)out; (void)out_cap; return -1; }
int dd_platform_run_shell(const char *cmd, char *out, int out_cap) { (void)cmd; (void)out; (void)out_cap; return -1; }
#endif

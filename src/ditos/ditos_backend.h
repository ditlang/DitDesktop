// DitDesktop / src/ditos/ditos_backend.h
// Bare-metal DitOS platform backend contract (4th backend alongside macOS, Linux, Windows).
// Targets VirtIO-GPU v2 (2D scanout) + VirtIO-Input v2 (keyboard/tablet) with zero libc/OS.
// Header-only contract; existing host build files are unchanged.

#ifndef DIT_DESKTOP_DITOS_BACKEND_H
#define DIT_DESKTOP_DITOS_BACKEND_H

#include "../../include/dit_desktop_common.h"

#ifdef __cplusplus
extern "C" {
#endif

// VirtIO-MMIO v2 identity and default RV32 scanout constants (mirrors DitOS/boot/riscv/gpu_start.S)
#define DD_DITOS_VIRTIO_MAGIC         0x74726976u
#define DD_DITOS_VIRTIO_GPU_ID        16u
#define DD_DITOS_VIRTIO_INPUT_ID      18u

#define DD_DITOS_DEFAULT_FB_BASE      0x80300000u
#define DD_DITOS_DEFAULT_FB_WIDTH     640
#define DD_DITOS_DEFAULT_FB_HEIGHT    480
#define DD_DITOS_DEFAULT_REFRESH_HZ   60
#define DD_DITOS_GPU_FMT_B8G8R8A8     1u

// VirtIO-GPU 2D command opcodes
#define DD_DITOS_GPU_CMD_RES_CREATE_2D  0x0101u
#define DD_DITOS_GPU_CMD_SET_SCANOUT    0x0103u
#define DD_DITOS_GPU_CMD_RES_FLUSH      0x0104u
#define DD_DITOS_GPU_CMD_TRANSFER_HOST  0x0105u
#define DD_DITOS_GPU_CMD_ATTACH_BACKING 0x0106u

// Linux evdev constants emitted by VirtIO-Input v2
#define DD_DITOS_EV_KEY               1u
#define DD_DITOS_EV_ABS               3u
#define DD_DITOS_ABS_X                0u
#define DD_DITOS_ABS_Y                1u
#define DD_DITOS_BTN_LEFT             272u

// Configuration for attaching DitDesktop to DitOS bare-metal VirtIO devices
typedef struct {
    uint32_t *fb_bgra32;          // Main BGRA32 scanout framebuffer (e.g. 0x80300000)
    int32_t   width;              // Scanout width in pixels (default: 640)
    int32_t   height;             // Scanout height in pixels (default: 480)
    int32_t   stride_bytes;       // Row stride in bytes (width * 4 for tightly packed BGRA32)
    uint32_t  virtio_gpu_mmio;    // VirtIO-GPU v2 MMIO base address
    uint32_t  virtio_input0_mmio; // Primary VirtIO-Input v2 MMIO base (keyboard/tablet)
    uint32_t  virtio_input1_mmio; // Secondary VirtIO-Input v2 MMIO base (0 if absent)
    int32_t   refresh_hz;         // Target refresh rate (e.g. 60 or 120)
} DDDitOSConfig;

// Mirrors DitOS/src/ui/os_compositor.dt 9-slot layer node (f235..f239)
typedef struct {
    int32_t x;
    int32_t y;
    int32_t w;
    int32_t h;
    int32_t z_index;
    int32_t corner_r;  // Squircle corner radius (default: 16)
    int32_t blur;      // Frosted-glass blur level (0..4)
    int32_t alpha;     // Layer opacity (0..255)
    int32_t visible;   // Visibility flag (0/1)
} DDDitOSLayer;

// Mirrors DitOS/src/ui/os_wm.dt 6-slot window manager state (f1..f5)
typedef struct {
    int32_t screen_w;
    int32_t screen_h;
    int32_t focused_app; // 1=Files, 2=Term, 3=Agent, 4=Maps, 5=Notes, 6=Settings
    int32_t dirty;       // 1 if a frame flush is pending
    int32_t dirty_w;
    int32_t dirty_h;
} DDDitOSWmState;

// Decoded VirtIO-Input v2 event record
typedef struct {
    uint16_t type;   // DD_DITOS_EV_KEY or DD_DITOS_EV_ABS
    uint16_t code;   // Keycode, DD_DITOS_ABS_X/Y, or DD_DITOS_BTN_LEFT
    int32_t  value;  // Press/release or absolute coordinate
} DDDitOSInputEvent;

// DitOS bare-metal backend lifecycle & VirtIO bridge API
int dd_ditos_init(const DDDitOSConfig *cfg, const DDCallbacks *cbs);
int dd_ditos_poll_input(DDDitOSInputEvent *out_event);
int dd_ditos_present_rect(const DDRect *dirty_rect);
int dd_ditos_present_full(void);
int dd_ditos_set_layer(int32_t slot, const DDDitOSLayer *layer);
int dd_ditos_get_wm_state(DDDitOSWmState *out_state);
int dd_ditos_frame_budget_ok(int32_t frame_us, int32_t refresh_hz);

// Standard DitDesktop platform ABI (declared in include/dit_desktop_common.h):
//   dd_platform_run_app, dd_platform_run_window, dd_platform_request_redraw,
//   dd_blit_rgb24, dd_platform_clipboard_set, dd_platform_clipboard_get,
//   dd_platform_run_shell.
// On bare-metal DitOS, clipboard/shell return -1 unless wired to DitOS IPC/shell.

#ifdef __cplusplus
}
#endif

#endif // DIT_DESKTOP_DITOS_BACKEND_H

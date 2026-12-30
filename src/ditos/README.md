# DitDesktop `DitOS` Backend Contract

`src/ditos/ditos_backend.h` defines the 4th platform backend contract for
`DitDesktop` alongside:

- `src/macos/` — AppKit
- `src/linux/` — GTK4 + Cairo
- `src/windows/` — Win32 API
- `src/ditos/` — bare-metal `DitOS` (`VirtIO-GPU` v2 + `VirtIO-Input` v2)

This directory is currently a header-only ABI contract so existing host build
files remain untouched.

## Connection to `DitOS`

| `DitOS` File | Role | Mapping in `ditos_backend.h` |
|--------------|------|------------------------------|
| `boot/riscv/gpu_start.S` | Bare-metal RV32 `VirtIO-GPU` v2 (device ID `16`) and `VirtIO-Input` v2 (device ID `18`) MMIO driver with a `640x480` `BGRA32` scanout at `0x80300000` | `DD_DITOS_VIRTIO_*`, `DD_DITOS_DEFAULT_FB_*`, `DD_DITOS_GPU_CMD_*`, `DD_DITOS_EV_*`, `DDDitOSConfig`, `DDDitOSInputEvent`, `dd_ditos_poll_input`, `dd_ditos_present_rect`, `dd_ditos_present_full` |
| `src/ui/os_compositor.dt` | Pure-Dit compositor contracts (`f235..f244`): 9-slot layer node, fixed-point spring physics, and VSync frame budget guard | `DDDitOSLayer` (mirrors `[0..8]`: `x, y, w, h, z_index, corner_r, blur, alpha, visible`), `dd_ditos_set_layer`, `dd_ditos_frame_budget_ok` |
| `src/ui/os_wm.dt` | Pure-Dit window manager (`f1..f5`): 6-slot WM state, dirty-rect tracking, and dock app launcher (`1=Files..6=Settings`) | `DDDitOSWmState` (mirrors `[0..5]`: `screen_w, screen_h, focused_app, dirty, dirty_w, dirty_h`), `dd_ditos_get_wm_state` |

## Shared `DitDesktop` ABI

The bare-metal backend plugs into the existing callback and shell contract in
`include/dit_desktop_common.h`:

- `dd_platform_run_app` / `dd_platform_run_window` — drive the poll-render-flush loop via `dd_ditos_poll_input` and `dd_ditos_present_*`
- `dd_platform_request_redraw` — mark the `DDDitOSWmState` dirty flag (`wm_mark_dirty`)
- `dd_blit_rgb24` — convert packed RGB24 into the `BGRA32` scanout framebuffer (`fb_bgra32`)
- `dd_platform_clipboard_*` / `dd_platform_run_shell` — optional stubs returning `-1` on freestanding builds until wired to `DitOS` IPC/shell

## Frame Presentation Flow

1. Initialize `DDDitOSConfig` with the `BGRA32` framebuffer and `VirtIO-MMIO` bases discovered by `boot/riscv/gpu_start.S`.
2. Call `dd_ditos_init(&cfg, &cbs)`.
3. On each tick: drain `dd_ditos_poll_input` into `DDCallbacks.on_key` / `on_mouse_down` / `on_mouse_move`, render dirty regions when `DDDitOSWmState.dirty == 1`, then issue `TRANSFER_HOST` + `RES_FLUSH` via `dd_ditos_present_rect` or `dd_ditos_present_full`.
4. Guard frame time against `refresh_hz` using `dd_ditos_frame_budget_ok` (matching `os_frame_budget_ok` / `f244`: `60Hz = 16666us`, `120Hz = 8333us`).

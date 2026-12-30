# DitDesktop

An ultra-compact, reusable desktop windowing & OS shell framework for **[Dit](https://github.com/ditlang/Dit)** applications — keeping desktop chrome cleanly separated from **[DitNative](https://github.com/ditlang/DitNative)** (cross-platform mobile / React Native / Flutter alternative) and apps like **[DitEditor](https://github.com/ditlang/DitEditor)**.

## Ecosystem Architecture

```text
ditlang/Dit          → Compiler & language (ARM64 bootstrap, LLVM IR, C-ABI --lib)
ditlang/DitOS        → Universal bare-metal microkernel OS (`src/ditos/ditos_backend.h`)
ditlang/DitShield    → Bare-metal security microkernel & 9-language SDK
ditlang/DitNative    → Cross-platform UI framework (React Native / Flutter alternative)
ditlang/DitDesktop   → Desktop windowing & OS shell (macOS AppKit, Linux GTK4, Windows Win32)
ditlang/DitEditor    → VS Code alternative built on Dit + DitDesktop
```

## Backends

- **`include/dit_desktop_common.h`**: Shared cross-platform C-ABI contract (`DDRect`, `DDRGB`, `dd_unpack_rgb`, `dd_file_badge_hex`, `dd_platform_run_window`, clipboard, shell).
- **`src/dit_desktop.dt`** (`f10..f17`): Pure-Dit window state, size, fullscreen toggle, clamping, and hit-testing helpers (identical across all OSes).
- **`src/macos/dit_desktop_macos.m`** (`include/dit_desktop.h`): Native macOS **AppKit/CoreGraphics** backend:
  - Color conversion & rounded-box drawing (`dd_color_rgb`, `dd_draw_rounded_box`, `dd_file_badge_color`)
  - 12 crisp `NSBezierPath` vector icons (`files`, `search`, `git`, `extensions`, `bolt`, `palette`, `theme`, `play`, `plus`, `folder`, `trash`, `pencil`)
  - Native OS file/folder/save dialogs, clipboard, shell runner, and window bootstrapper
- **`src/linux/dit_desktop_linux.c`**: Native Linux **GTK4 + Cairo** backend (Wayland & X11, clipboard, shell runner).
- **`src/windows/dit_desktop_win32.c`**: Native Windows **Win32 API** backend (zero external runtime, clipboard, shell runner).
- **`examples/hello_window.m`**: Minimal native macOS window demo linked against `dit_desktop.o`.
- **`tests/core_test.dt`**: 12/12 deterministic pure-Dit unit assertions.

## Quickstart

### macOS (AppKit + CoreGraphics)

```sh
./ditdesktop check   # Check pure-Dit modules & tests
./ditdesktop test    # Run 12/12 assertions
./ditdesktop build   # Compile build/hello_window (native macOS AppKit + pure-Dit state)
./ditdesktop run     # Build & launch demo window
```

### Linux (GTK4 + Cairo)

```sh
clang -O2 src/linux/dit_desktop_linux.c $(pkg-config --cflags --libs gtk4) -Iinclude -c -o build/dit_desktop_linux.o
```

### Windows (Win32 API)

```sh
clang -O2 src/windows/dit_desktop_win32.c -Iinclude -lgdi32 -luser32 -c -o build/dit_desktop_win32.obj
```

## Roadmap

- [x] Pure-Dit window state & hit-test core (`src/dit_desktop.dt`)
- [x] Cross-platform C-ABI header (`include/dit_desktop_common.h`)
- [x] Reusable macOS AppKit/CoreGraphics backend (`include/dit_desktop.h`, `src/macos/dit_desktop_macos.m`)
- [x] 12 crisp vector `NSBezierPath` icons
- [x] Linux (**GTK4 + Cairo**) backend (`src/linux/dit_desktop_linux.c`)
- [x] Windows (**Win32 API**) backend (`src/windows/dit_desktop_win32.c`)
- [x] Minimal example window & 12/12 tests
- [ ] GPU surface backend (Metal / `wgpu`) similar to Rust's `winit` + `GPUI`

## License

Licensed under either of:

- Apache License, Version 2.0 ([LICENSE-APACHE](LICENSE-APACHE) or https://www.apache.org/licenses/LICENSE-2.0)
- MIT License ([LICENSE-MIT](LICENSE-MIT) or https://opensource.org/licenses/MIT)

at your option (`MIT OR Apache-2.0`).

# DitDesktop

An ultra-compact, reusable desktop windowing & OS shell framework for **[Dit](https://github.com/ditlang/Dit)** applications — keeping desktop chrome cleanly separated from **[DitNative](https://github.com/ditlang/DitNative)** (cross-platform mobile/React Native/Flutter alternative) and apps like **[DitEditor](https://github.com/ditlang/DitEditor)**.

## Ecosystem Architecture

```text
ditlang/Dit          → Compiler & language (ARM64 bootstrap, LLVM IR, C-ABI --lib)
ditlang/DitNative    → Cross-platform UI framework (React Native / Flutter alternative)
ditlang/DitDesktop   → Desktop windowing & OS shell (window, icons, dialogs, clipboard, shell)
ditlang/DitEditor    → VS Code alternative built on Dit + DitDesktop
```

## What's Inside

- **`src/dit_desktop.dt`** (`f10..f17`): Pure-Dit window state, size, fullscreen toggle, clamping, and hit-testing helpers.
- **`include/dit_desktop.h`** & **`src/macos/dit_desktop_macos.m`**: Thin native macOS AppKit/CoreGraphics implementation:
  - Color conversion & rounded-rect drawing (`dd_color_rgb`, `dd_draw_rounded_box`, `dd_file_badge_color`)
  - 12 crisp `NSBezierPath` vector icons (`files`, `search`, `git`, `extensions`, `bolt`, `palette`, `theme`, `play`, `plus`, `folder`, `trash`, `pencil`)
  - Native OS file/folder/save dialogs (`dd_open_file_dialog`, `dd_open_folder_dialog`, `dd_save_file_dialog`)
  - Clipboard (`dd_clipboard_get`, `dd_clipboard_set`) & shell runner (`dd_run_shell`)
  - Single-window app bootstrapper (`dd_run_window_app`)
- **`examples/hello_window.m`**: Minimal native macOS window demo linked against `dit_desktop.o`.
- **`tests/core_test.dt`**: 12/12 deterministic pure-Dit unit assertions.

## Quickstart

```sh
./ditdesktop check   # Check pure-Dit modules & tests
./ditdesktop test    # Run 12/12 assertions
./ditdesktop build   # Compile build/hello_window (native macOS AppKit + pure-Dit state)
./ditdesktop run     # Build & launch demo window
```

## Roadmap

- [x] Pure-Dit window state & hit-test core (`src/dit_desktop.dt`)
- [x] Reusable macOS AppKit/CoreGraphics C-ABI shell (`include/dit_desktop.h`, `src/macos/dit_desktop_macos.m`)
- [x] 12 crisp vector `NSBezierPath` icons
- [x] Minimal example window & 12/12 tests
- [ ] Linux (GTK4 / Wayland) & Windows (Win32) backends
- [ ] GPU surface backend (Metal / `wgpu`) similar to Rust's `winit` + `GPUI`

## License

MIT — see [LICENSE](LICENSE).

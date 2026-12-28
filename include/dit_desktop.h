// DitDesktop / include/dit_desktop.h
// Reusable macOS AppKit / CoreGraphics desktop shell helpers for pure-Dit apps.
// Links cleanly against any `dit build --lib` object (`dit_f*` C-ABI symbols).

#ifndef DIT_DESKTOP_H
#define DIT_DESKTOP_H

#import <Cocoa/Cocoa.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

// Color & shape primitives
NSColor *dd_color_rgb(int32_t rgb);
void dd_draw_rounded_box(NSRect r, CGFloat radius, NSColor *fill, NSColor *stroke);
NSColor *dd_file_badge_color(NSString *name);

// Crisp NSBezierPath vector icons (zero blurry Unicode glyphs)
void dd_icon_files(NSPoint origin, NSColor *color);
void dd_icon_search(NSPoint origin, NSColor *color);
void dd_icon_git(NSPoint origin, NSColor *color);
void dd_icon_extensions(NSPoint origin, NSColor *color);
void dd_icon_bolt(NSPoint origin, NSColor *color);
void dd_icon_palette(NSPoint origin, NSColor *color);
void dd_icon_theme(NSPoint origin, NSColor *color);
void dd_icon_play(NSPoint origin, NSColor *color);
void dd_icon_plus(NSPoint origin, NSColor *color);
void dd_icon_folder(NSPoint origin, NSColor *color);
void dd_icon_trash(NSPoint origin, NSColor *color);
void dd_icon_pencil(NSPoint origin, NSColor *color);

// OS dialogs, clipboard & shell helpers
NSString *dd_open_file_dialog(void);
NSString *dd_open_folder_dialog(void);
NSString *dd_save_file_dialog(NSString *defaultName);
NSString *dd_clipboard_get(void);
void dd_clipboard_set(NSString *text);
NSString *dd_run_shell(NSString *cmd, NSString *cwd);

// Minimal single-window app bootstrapper
void dd_run_window_app(NSString *title, CGFloat width, CGFloat height, NSView *contentView);

#ifdef __cplusplus
}
#endif

#endif

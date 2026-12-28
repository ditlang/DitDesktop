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
void dd_icon_settings(NSPoint origin, NSColor *color);
void dd_icon_terminal(NSPoint origin, NSColor *color);
void dd_icon_warning(NSPoint origin, NSColor *color);
void dd_icon_check(NSPoint origin, NSColor *color);
void dd_icon_close(NSPoint origin, NSColor *color);
void dd_icon_refresh(NSPoint origin, NSColor *color);
void dd_icon_home(NSPoint origin, NSColor *color);
void dd_icon_star(NSPoint origin, NSColor *color);
void dd_icon_heart(NSPoint origin, NSColor *color);
void dd_icon_lock(NSPoint origin, NSColor *color);
void dd_icon_unlock(NSPoint origin, NSColor *color);
void dd_icon_bell(NSPoint origin, NSColor *color);
void dd_icon_download(NSPoint origin, NSColor *color);
void dd_icon_upload(NSPoint origin, NSColor *color);
void dd_icon_copy(NSPoint origin, NSColor *color);
void dd_icon_menu(NSPoint origin, NSColor *color);

// Ready-to-use desktop UI components
void dd_draw_button(NSRect r, NSString *label, BOOL primary, BOOL hovered);
void dd_draw_badge(NSPoint origin, NSString *text, NSColor *bg, NSColor *fg);
void dd_draw_card(NSRect r, NSString *title, NSString *body);
void dd_draw_progress_bar(NSRect r, int32_t pct, NSColor *accent);
void dd_draw_toggle_switch(NSPoint origin, BOOL isOn, NSColor *accent);
void dd_draw_input_box(NSRect r, NSString *text, NSString *placeholder, BOOL focused);
void dd_draw_toast(NSRect bounds, NSString *text, NSColor *accent);
void dd_draw_divider_h(CGFloat x, CGFloat y, CGFloat width, NSColor *color);
void dd_draw_divider_v(CGFloat x, CGFloat y, CGFloat height, NSColor *color);
void dd_draw_tooltip(NSPoint origin, NSString *text);
void dd_draw_modal(NSRect bounds, CGFloat w, CGFloat h, NSString *title);
void dd_draw_checkbox(NSPoint origin, BOOL checked, NSString *label);
void dd_draw_radio(NSPoint origin, BOOL selected, NSString *label);
void dd_draw_slider(NSRect r, int32_t pct, NSColor *accent);
void dd_draw_dropdown(NSRect r, NSString *value, BOOL open);
void dd_draw_avatar(NSPoint origin, CGFloat size, NSString *initials, NSColor *bg);
void dd_draw_chip(NSPoint origin, NSString *text, BOOL active, NSColor *accent);
void dd_draw_spinner(NSPoint center, CGFloat radius, CGFloat phase, NSColor *color);
void dd_draw_skeleton(NSRect r);
void dd_draw_banner(NSRect r, NSString *text, NSColor *color);
void dd_draw_breadcrumb(NSPoint origin, NSArray<NSString *> *items);
void dd_draw_tab_bar(NSRect r, NSArray<NSString *> *titles, NSInteger activeIdx);
void dd_draw_stat_card(NSRect r, NSString *label, NSString *value, NSString *delta, NSColor *accent);
void dd_draw_stepper(NSPoint origin, NSInteger total, NSInteger current, NSColor *accent);
void dd_draw_kbd(NSPoint origin, NSString *shortcut);
void dd_draw_empty_state(NSRect r, NSString *title, NSString *subtitle);

// OS dialogs, alerts, clipboard & shell helpers
void dd_alert(NSString *title, NSString *message);
BOOL dd_confirm(NSString *title, NSString *message);
NSString *dd_prompt(NSString *title, NSString *defaultValue);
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

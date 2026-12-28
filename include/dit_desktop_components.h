/* DitDesktop / include/dit_desktop_components.h
 * 50 cross-platform UI components written in pure standard C99.
 * Works identically on macOS (CoreGraphics), Linux (Cairo), Windows (GDI/Direct2D), and Wasm.
 */
#ifndef DIT_DESKTOP_COMPONENTS_H
#define DIT_DESKTOP_COMPONENTS_H

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    void *ctx;
    void (*fill_rect)(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, int32_t radius, uint32_t rgb);
    void (*stroke_rect)(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, int32_t radius, uint32_t rgb);
    void (*fill_circle)(void *ctx, int32_t cx, int32_t cy, int32_t r, uint32_t rgb);
    void (*draw_text)(void *ctx, int32_t x, int32_t y, const char *text, uint32_t rgb, int32_t size);
} DDCanvas;

/* 50 cross-platform ready-to-use UI components */
void dd_ui_accordion(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t open);
void dd_ui_alert_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *msg, uint32_t accent);
void dd_ui_app_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title);
void dd_ui_audio_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t level_pct, uint32_t accent);
void dd_ui_badge_dot(const DDCanvas *c, int32_t cx, int32_t cy, int32_t r, uint32_t color);
void dd_ui_battery_indicator(const DDCanvas *c, int32_t x, int32_t y, int32_t pct);
void dd_ui_calendar_day(const DDCanvas *c, int32_t x, int32_t y, int32_t size, const char *day, int32_t active);
void dd_ui_callout(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text, uint32_t accent);
void dd_ui_chart_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t pct, uint32_t color);
void dd_ui_chart_sparkline(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const int32_t *vals, int32_t n, uint32_t color);
void dd_ui_code_block(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *code);
void dd_ui_color_swatch(const DDCanvas *c, int32_t x, int32_t y, int32_t size, uint32_t rgb);
void dd_ui_command_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *shortcut, int32_t selected);
void dd_ui_context_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t hovered);
void dd_ui_counter_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_text, uint32_t bg);
void dd_ui_date_pill(const DDCanvas *c, int32_t x, int32_t y, const char *date_text);
void dd_ui_diff_line(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text, int32_t kind);
void dd_ui_drawer_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title);
void dd_ui_file_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, uint32_t badge_rgb, int32_t active);
void dd_ui_filter_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *placeholder);
void dd_ui_gauge_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t pct);
void dd_ui_heatmap_cell(const DDCanvas *c, int32_t x, int32_t y, int32_t size, int32_t level);
void dd_ui_inline_hint(const DDCanvas *c, int32_t x, int32_t y, const char *hint);
void dd_ui_key_value_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key, const char *val);
void dd_ui_list_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t selected);
void dd_ui_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct, uint32_t color);
void dd_ui_metric_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label, const char *value);
void dd_ui_nav_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t active);
void dd_ui_notification_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t unread);
void dd_ui_number_stepper(const DDCanvas *c, int32_t x, int32_t y, const char *val_text);
void dd_ui_pagination(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t active);
void dd_ui_password_field(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t dots);
void dd_ui_pin_box(const DDCanvas *c, int32_t x, int32_t y, int32_t digits, int32_t filled);
void dd_ui_popover(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text);
void dd_ui_quota_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_range_slider(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t lo_pct, int32_t hi_pct);
void dd_ui_rating_stars(const DDCanvas *c, int32_t x, int32_t y, int32_t max_stars, int32_t filled);
void dd_ui_search_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *query);
void dd_ui_segmented_control(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t count, int32_t active);
void dd_ui_sidebar_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title);
void dd_ui_signal_bars(const DDCanvas *c, int32_t x, int32_t y, int32_t level);
void dd_ui_split_handle(const DDCanvas *c, int32_t x, int32_t y, int32_t h);
void dd_ui_status_dot(const DDCanvas *c, int32_t cx, int32_t cy, uint32_t rgb);
void dd_ui_status_pill(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t rgb);
void dd_ui_table_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *c1, const char *c2);
void dd_ui_table_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *c1, const char *c2, int32_t alt);
void dd_ui_tag(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t bg);
void dd_ui_timeline_node(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active);
void dd_ui_toolbar_button(const DDCanvas *c, int32_t x, int32_t y, int32_t size, const char *glyph, int32_t hovered);
void dd_ui_tree_node(const DDCanvas *c, int32_t x, int32_t y, int32_t depth, const char *label, int32_t expanded);

#ifdef __cplusplus
}
#endif

#endif

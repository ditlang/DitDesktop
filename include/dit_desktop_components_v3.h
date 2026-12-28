/* DitDesktop / include/dit_desktop_components_v3.h
 * 50 additional cross-platform UI components (#101..#150) in pure standard C99.
 * Works identically on macOS (CoreGraphics), Linux (Cairo), Windows (GDI/Direct2D), and Wasm.
 */
#ifndef DIT_DESKTOP_COMPONENTS_V3_H
#define DIT_DESKTOP_COMPONENTS_V3_H

#include "dit_desktop_components.h"

#ifdef __cplusplus
extern "C" {
#endif

void dd_ui_address_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *url);
void dd_ui_api_method_pill(const DDCanvas *c, int32_t x, int32_t y, const char *method, uint32_t color);
void dd_ui_aspect_frame(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label);
void dd_ui_auth_button(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *provider);
void dd_ui_badge_outline(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t color);
void dd_ui_bottom_sheet_handle(const DDCanvas *c, int32_t x, int32_t y, int32_t w);
void dd_ui_breakpoint_dot(const DDCanvas *c, int32_t cx, int32_t cy, int32_t enabled);
void dd_ui_browser_tab(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t active);
void dd_ui_build_status(const DDCanvas *c, int32_t x, int32_t y, int32_t passing);
void dd_ui_callout_info(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text);
void dd_ui_chip_removable(const DDCanvas *c, int32_t x, int32_t y, const char *label);
void dd_ui_code_gutter(const DDCanvas *c, int32_t x, int32_t y, int32_t h, const char *ln, int32_t active);
void dd_ui_collapse_chevron(const DDCanvas *c, int32_t x, int32_t y, int32_t open);
void dd_ui_color_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, uint32_t rgb);
void dd_ui_console_prompt(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *cmd);
void dd_ui_coverage_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_cron_pill(const DDCanvas *c, int32_t x, int32_t y, const char *expr);
void dd_ui_cursor_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t h, uint32_t color);
void dd_ui_data_cell(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *val);
void dd_ui_debug_toolbar(const DDCanvas *c, int32_t x, int32_t y);
void dd_ui_device_pill(const DDCanvas *c, int32_t x, int32_t y, const char *device);
void dd_ui_dialog_footer(const DDCanvas *c, int32_t x, int32_t y, int32_t w);
void dd_ui_diff_gutter(const DDCanvas *c, int32_t x, int32_t y, int32_t h, int32_t kind);
void dd_ui_dock_item(const DDCanvas *c, int32_t x, int32_t y, int32_t running);
void dd_ui_drag_handle(const DDCanvas *c, int32_t x, int32_t y);
void dd_ui_empty_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t w);
void dd_ui_endpoint_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *method, const char *path);
void dd_ui_extension_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *ver);
void dd_ui_file_badge(const DDCanvas *c, int32_t x, int32_t y, const char *ext, uint32_t color);
void dd_ui_fold_marker(const DDCanvas *c, int32_t x, int32_t y, int32_t folded);
void dd_ui_font_preview(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sample);
void dd_ui_fps_badge(const DDCanvas *c, int32_t x, int32_t y, const char *fps_text);
void dd_ui_git_graph_node(const DDCanvas *c, int32_t x, int32_t y, int32_t h, uint32_t color);
void dd_ui_header_pill(const DDCanvas *c, int32_t x, int32_t y, const char *text);
void dd_ui_hex_input(const DDCanvas *c, int32_t x, int32_t y, const char *hex, uint32_t rgb);
void dd_ui_http_status_pill(const DDCanvas *c, int32_t x, int32_t y, const char *code, int32_t ok);
void dd_ui_icon_square(const DDCanvas *c, int32_t x, int32_t y, int32_t size, uint32_t bg);
void dd_ui_kbd_pair(const DDCanvas *c, int32_t x, int32_t y, const char *k1, const char *k2);
void dd_ui_lang_pill(const DDCanvas *c, int32_t x, int32_t y, const char *lang);
void dd_ui_latency_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ms_text);
void dd_ui_link_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label);
void dd_ui_minimap_line(const DDCanvas *c, int32_t x, int32_t y, int32_t len, uint32_t color);
void dd_ui_mode_pill(const DDCanvas *c, int32_t x, int32_t y, const char *mode);
void dd_ui_path_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *path);
void dd_ui_port_pill(const DDCanvas *c, int32_t x, int32_t y, const char *port);
void dd_ui_rss_badge(const DDCanvas *c, int32_t x, int32_t y, const char *rss_text);
void dd_ui_scrollbar_thumb(const DDCanvas *c, int32_t x, int32_t y, int32_t h);
void dd_ui_search_result_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *loc, const char *snippet);
void dd_ui_selection_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h);
void dd_ui_zoom_pill(const DDCanvas *c, int32_t x, int32_t y, const char *pct_text);

#ifdef __cplusplus
}
#endif

#endif

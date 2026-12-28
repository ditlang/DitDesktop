/* DitDesktop / src/dit_desktop_components_v3.c
 * 50 additional cross-platform UI components (#101..#150) in pure standard C99.
 * Zero platform headers — works identically on macOS, Linux, Windows, and Wasm.
 */
#include "../include/dit_desktop_components_v3.h"

static int32_t clamp_v3(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void dd_ui_address_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *url) {
    c->fill_rect(c->ctx, x, y, w, 28, 14, 0x1B1B1D);
    c->stroke_rect(c->ctx, x, y, w, 28, 14, 0x3E3E42);
    c->draw_text(c->ctx, x + 14, y + 7, url, 0xCCCCCC, 11);
}

void dd_ui_api_method_pill(const DDCanvas *c, int32_t x, int32_t y, const char *method, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 48, 20, 4, color);
    c->draw_text(c->ctx, x + 8, y + 3, method, 0x111111, 10);
}

void dd_ui_aspect_frame(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label) {
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x202024);
    c->stroke_rect(c->ctx, x, y, w, h, 8, 0x3E3E42);
    c->draw_text(c->ctx, x + 12, y + 12, label, 0x888888, 11);
}

void dd_ui_auth_button(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *provider) {
    c->fill_rect(c->ctx, x, y, w, 34, 7, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, w, 34, 7, 0x4A4A52);
    c->draw_text(c->ctx, x + 16, y + 10, provider, 0xFFFFFF, 12);
}

void dd_ui_badge_outline(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t color) {
    c->stroke_rect(c->ctx, x, y, 68, 20, 10, color);
    c->draw_text(c->ctx, x + 10, y + 3, label, color, 10);
}

void dd_ui_bottom_sheet_handle(const DDCanvas *c, int32_t x, int32_t y, int32_t w) {
    c->fill_rect(c->ctx, x + (w - 40) / 2, y, 40, 4, 2, 0x55555A);
}

void dd_ui_breakpoint_dot(const DDCanvas *c, int32_t cx, int32_t cy, int32_t enabled) {
    c->fill_circle(c->ctx, cx, cy, 5, enabled ? 0xE51400 : 0x66666A);
}

void dd_ui_browser_tab(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t active) {
    c->fill_rect(c->ctx, x, y, w, 30, 6, active ? 0x2D2D32 : 0x202022);
    c->draw_text(c->ctx, x + 12, y + 8, title, active ? 0xFFFFFF : 0x999999, 11);
}

void dd_ui_build_status(const DDCanvas *c, int32_t x, int32_t y, int32_t passing) {
    uint32_t col = passing ? 0x4EC9B0 : 0xF14C4C;
    c->fill_rect(c->ctx, x, y, 76, 20, 4, 0x252526);
    c->stroke_rect(c->ctx, x, y, 76, 20, 4, col);
    c->draw_text(c->ctx, x + 10, y + 3, passing ? "PASS" : "FAIL", col, 10);
}

void dd_ui_callout_info(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text) {
    c->fill_rect(c->ctx, x, y, w, 32, 6, 0x1E2F42);
    c->fill_rect(c->ctx, x, y, 3, 32, 1, 0x4FC1FF);
    c->draw_text(c->ctx, x + 12, y + 8, text, 0x9CDCFE, 11);
}

void dd_ui_chip_removable(const DDCanvas *c, int32_t x, int32_t y, const char *label) {
    c->fill_rect(c->ctx, x, y, 82, 24, 12, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 5, label, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + 66, y + 5, "x", 0x999999, 11);
}

void dd_ui_code_gutter(const DDCanvas *c, int32_t x, int32_t y, int32_t h, const char *ln, int32_t active) {
    c->fill_rect(c->ctx, x, y, 42, h, 0, active ? 0x28282C : 0x1E1E1E);
    c->draw_text(c->ctx, x + 10, y + 3, ln, active ? 0xFFFFFF : 0x777777, 11);
}

void dd_ui_collapse_chevron(const DDCanvas *c, int32_t x, int32_t y, int32_t open) {
    c->draw_text(c->ctx, x, y, open ? "v" : ">", 0xAAAAAA, 11);
}

void dd_ui_color_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, uint32_t rgb) {
    c->fill_rect(c->ctx, x, y, w, 24, 4, 0x222225);
    c->fill_rect(c->ctx, x + 8, y + 5, 14, 14, 3, rgb);
    c->draw_text(c->ctx, x + 28, y + 5, name, 0xEEEEEE, 11);
}

void dd_ui_console_prompt(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *cmd) {
    c->fill_rect(c->ctx, x, y, w, 26, 5, 0x18181A);
    c->stroke_rect(c->ctx, x, y, w, 26, 5, 0x3A3A3E);
    c->draw_text(c->ctx, x + 8, y + 6, ">", 0x4EC9B0, 12);
    c->draw_text(c->ctx, x + 22, y + 6, cmd, 0xEEEEEE, 11);
}

void dd_ui_coverage_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_v3(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 8, 4, 0x3A2424);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 8, 4, p >= 80 ? 0x4EC9B0 : 0xDCDCAA);
}

void dd_ui_cron_pill(const DDCanvas *c, int32_t x, int32_t y, const char *expr) {
    c->fill_rect(c->ctx, x, y, 92, 20, 4, 0x252526);
    c->stroke_rect(c->ctx, x, y, 92, 20, 4, 0x3E3E42);
    c->draw_text(c->ctx, x + 8, y + 3, expr, 0xC586C0, 10);
}

void dd_ui_cursor_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t h, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 2, h, 1, color);
}

void dd_ui_data_cell(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *val) {
    c->fill_rect(c->ctx, x, y, w, 24, 0, 0x1E1E1E);
    c->stroke_rect(c->ctx, x, y, w, 24, 0, 0x2F2F34);
    c->draw_text(c->ctx, x + 8, y + 5, val, 0xDDDDDD, 11);
}

void dd_ui_debug_toolbar(const DDCanvas *c, int32_t x, int32_t y) {
    c->fill_rect(c->ctx, x, y, 148, 28, 6, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, 148, 28, 6, 0x45454A);
    c->fill_circle(c->ctx, x + 22, y + 14, 5, 0x4EC9B0);
    c->fill_circle(c->ctx, x + 52, y + 14, 5, 0x4FC1FF);
    c->fill_circle(c->ctx, x + 82, y + 14, 5, 0xDCDCAA);
    c->fill_circle(c->ctx, x + 112, y + 14, 5, 0xF14C4C);
}

void dd_ui_device_pill(const DDCanvas *c, int32_t x, int32_t y, const char *device) {
    c->fill_rect(c->ctx, x, y, 86, 22, 11, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 4, device, 0xCCCCCC, 10);
}

void dd_ui_dialog_footer(const DDCanvas *c, int32_t x, int32_t y, int32_t w) {
    c->fill_rect(c->ctx, x, y, w, 44, 0, 0x222225);
    c->fill_rect(c->ctx, x + w - 168, y + 8, 74, 28, 6, 0x333338);
    c->draw_text(c->ctx, x + w - 150, y + 15, "Cancel", 0xEEEEEE, 11);
    c->fill_rect(c->ctx, x + w - 86, y + 8, 74, 28, 6, 0x007ACC);
    c->draw_text(c->ctx, x + w - 62, y + 15, "OK", 0xFFFFFF, 11);
}

void dd_ui_diff_gutter(const DDCanvas *c, int32_t x, int32_t y, int32_t h, int32_t kind) {
    uint32_t col = kind > 0 ? 0x587C0C : (kind < 0 ? 0x94151B : 0x0C7D9D);
    c->fill_rect(c->ctx, x, y, 3, h, 1, col);
}

void dd_ui_dock_item(const DDCanvas *c, int32_t x, int32_t y, int32_t running) {
    c->fill_rect(c->ctx, x, y, 40, 40, 9, 0x2D2D32);
    if (running) c->fill_circle(c->ctx, x + 20, y + 46, 2, 0xFFFFFF);
}

void dd_ui_drag_handle(const DDCanvas *c, int32_t x, int32_t y) {
    for (int32_t r = 0; r < 3; r++) {
        c->fill_circle(c->ctx, x, y + r * 5, 1, 0x66666A);
        c->fill_circle(c->ctx, x + 5, y + r * 5, 1, 0x66666A);
    }
}

void dd_ui_empty_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t w) {
    c->stroke_rect(c->ctx, x, y, w, 20, 10, 0x3E3E42);
}

void dd_ui_endpoint_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *method, const char *path) {
    c->fill_rect(c->ctx, x, y, w, 28, 5, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 7, method, 0x4EC9B0, 10);
    c->draw_text(c->ctx, x + 52, y + 7, path, 0xEEEEEE, 11);
}

void dd_ui_extension_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *ver) {
    c->fill_rect(c->ctx, x, y, w, 46, 7, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 46, 7, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 8, name, 0xFFFFFF, 12);
    c->draw_text(c->ctx, x + 12, y + 26, ver, 0x888888, 10);
}

void dd_ui_file_badge(const DDCanvas *c, int32_t x, int32_t y, const char *ext, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 36, 18, 4, color);
    c->draw_text(c->ctx, x + 6, y + 2, ext, 0x111111, 10);
}

void dd_ui_fold_marker(const DDCanvas *c, int32_t x, int32_t y, int32_t folded) {
    c->draw_text(c->ctx, x, y, folded ? ">" : "v", 0x888888, 10);
}

void dd_ui_font_preview(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sample) {
    c->fill_rect(c->ctx, x, y, w, 34, 6, 0x1B1B1D);
    c->draw_text(c->ctx, x + 12, y + 10, sample, 0xFFFFFF, 14);
}

void dd_ui_fps_badge(const DDCanvas *c, int32_t x, int32_t y, const char *fps_text) {
    c->fill_rect(c->ctx, x, y, 56, 20, 4, 0x1E3A24);
    c->draw_text(c->ctx, x + 8, y + 3, fps_text, 0x89D185, 10);
}

void dd_ui_git_graph_node(const DDCanvas *c, int32_t x, int32_t y, int32_t h, uint32_t color) {
    c->fill_rect(c->ctx, x + 5, y, 2, h, 0, color);
    c->fill_circle(c->ctx, x + 6, y + h / 2, 4, color);
}

void dd_ui_header_pill(const DDCanvas *c, int32_t x, int32_t y, const char *text) {
    c->fill_rect(c->ctx, x, y, 88, 22, 11, 0x2D2D32);
    c->draw_text(c->ctx, x + 12, y + 4, text, 0xEEEEEE, 11);
}

void dd_ui_hex_input(const DDCanvas *c, int32_t x, int32_t y, const char *hex, uint32_t rgb) {
    c->fill_rect(c->ctx, x, y, 100, 26, 5, 0x1B1B1D);
    c->stroke_rect(c->ctx, x, y, 100, 26, 5, 0x45454A);
    c->fill_rect(c->ctx, x + 6, y + 6, 14, 14, 3, rgb);
    c->draw_text(c->ctx, x + 26, y + 6, hex, 0xEEEEEE, 11);
}

void dd_ui_http_status_pill(const DDCanvas *c, int32_t x, int32_t y, const char *code, int32_t ok) {
    uint32_t col = ok ? 0x4EC9B0 : 0xF14C4C;
    c->fill_rect(c->ctx, x, y, 48, 20, 4, ok ? 0x1E3A24 : 0x422022);
    c->draw_text(c->ctx, x + 10, y + 3, code, col, 10);
}

void dd_ui_icon_square(const DDCanvas *c, int32_t x, int32_t y, int32_t size, uint32_t bg) {
    c->fill_rect(c->ctx, x, y, size, size, 6, bg);
}

void dd_ui_kbd_pair(const DDCanvas *c, int32_t x, int32_t y, const char *k1, const char *k2) {
    c->fill_rect(c->ctx, x, y, 36, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, k1, 0xEEEEEE, 10);
    c->draw_text(c->ctx, x + 40, y + 3, "+", 0x888888, 10);
    c->fill_rect(c->ctx, x + 52, y, 36, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 60, y + 3, k2, 0xEEEEEE, 10);
}

void dd_ui_lang_pill(const DDCanvas *c, int32_t x, int32_t y, const char *lang) {
    c->fill_rect(c->ctx, x, y, 56, 20, 4, 0x1E3A5F);
    c->draw_text(c->ctx, x + 10, y + 3, lang, 0x4FC1FF, 10);
}

void dd_ui_latency_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ms_text) {
    c->fill_rect(c->ctx, x, y, 60, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, ms_text, 0x89D185, 10);
}

void dd_ui_link_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label) {
    c->draw_text(c->ctx, x, y + 4, label, 0x4FC1FF, 12);
    c->fill_rect(c->ctx, x, y + 22, w, 1, 0, 0x2D2D32);
}

void dd_ui_minimap_line(const DDCanvas *c, int32_t x, int32_t y, int32_t len, uint32_t color) {
    c->fill_rect(c->ctx, x, y, len, 2, 1, color);
}

void dd_ui_mode_pill(const DDCanvas *c, int32_t x, int32_t y, const char *mode) {
    c->fill_rect(c->ctx, x, y, 64, 20, 10, 0x007ACC);
    c->draw_text(c->ctx, x + 10, y + 3, mode, 0xFFFFFF, 10);
}

void dd_ui_path_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *path) {
    c->fill_rect(c->ctx, x, y, w, 24, 4, 0x202022);
    c->draw_text(c->ctx, x + 10, y + 5, path, 0xAAAAAA, 11);
}

void dd_ui_port_pill(const DDCanvas *c, int32_t x, int32_t y, const char *port) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, port, 0xDCDCAA, 10);
}

void dd_ui_rss_badge(const DDCanvas *c, int32_t x, int32_t y, const char *rss_text) {
    c->fill_rect(c->ctx, x, y, 68, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, rss_text, 0xC586C0, 10);
}

void dd_ui_scrollbar_thumb(const DDCanvas *c, int32_t x, int32_t y, int32_t h) {
    c->fill_rect(c->ctx, x, y, 8, h, 4, 0x55555A);
}

void dd_ui_search_result_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *loc, const char *snippet) {
    c->fill_rect(c->ctx, x, y, w, 34, 4, 0x222225);
    c->draw_text(c->ctx, x + 8, y + 4, loc, 0x4EC9B0, 10);
    c->draw_text(c->ctx, x + 8, y + 18, snippet, 0xCCCCCC, 11);
}

void dd_ui_selection_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h) {
    c->fill_rect(c->ctx, x, y, w, h, 2, 0x264F78);
    c->stroke_rect(c->ctx, x, y, w, h, 2, 0x007ACC);
}

void dd_ui_zoom_pill(const DDCanvas *c, int32_t x, int32_t y, const char *pct_text) {
    c->fill_rect(c->ctx, x, y, 54, 20, 10, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 3, pct_text, 0xEEEEEE, 10);
}

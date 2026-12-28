/* DitDesktop / src/dit_desktop_components.c
 * 50 cross-platform ready-to-use UI components in pure standard C99.
 * Zero platform headers — renders identically via any DDCanvas backend
 * (macOS CoreGraphics, Linux Cairo, Windows GDI/Direct2D, Wasm Canvas2D).
 */
#include "../include/dit_desktop_components.h"

static int32_t clamp_i(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void dd_ui_accordion(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t open) {
    c->fill_rect(c->ctx, x, y, w, 30, 6, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 30, 6, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 8, open ? "v" : ">", 0xAAAAAA, 12);
    c->draw_text(c->ctx, x + 28, y + 8, title, 0xEEEEEE, 12);
}

void dd_ui_alert_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *msg, uint32_t accent) {
    if (!c || !c->fill_rect || !c->stroke_rect || !c->draw_text || w <= 0 || h <= 0) return;
    int32_t bar_h = h > 12 ? h - 12 : h;
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, h, 8, accent);
    c->fill_rect(c->ctx, x, y + (h > 12 ? 6 : 0), 4, bar_h, 2, accent);
    c->draw_text(c->ctx, x + 16, y + 12, msg ? msg : "", 0xEEEEEE, 12);
}

void dd_ui_app_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title) {
    c->fill_rect(c->ctx, x, y, w, h, 0, 0x2C2C2E);
    c->fill_rect(c->ctx, x, y + h - 1, w, 1, 0, 0x1B1B1C);
    c->draw_text(c->ctx, x + 16, y + (h - 14) / 2, title, 0xFFFFFF, 14);
}

void dd_ui_audio_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t level_pct, uint32_t accent) {
    if (!c || !c->fill_rect || w <= 0 || h <= 0) return;
    int32_t p = clamp_i(level_pct, 0, 100);
    int32_t bars = clamp_i(w / 6, 0, 128);
    int32_t lit = (bars * p) / 100;
    for (int32_t i = 0; i < bars; i++) {
        c->fill_rect(c->ctx, x + i * 6, y, 4, h, 1, i < lit ? accent : 0x333337);
    }
}

void dd_ui_badge_dot(const DDCanvas *c, int32_t cx, int32_t cy, int32_t r, uint32_t color) {
    c->fill_circle(c->ctx, cx, cy, r, color);
}

void dd_ui_battery_indicator(const DDCanvas *c, int32_t x, int32_t y, int32_t pct) {
    int32_t p = clamp_i(pct, 0, 100);
    uint32_t col = p < 20 ? 0xF14C4C : (p < 50 ? 0xDCDCAA : 0x4EC9B0);
    c->stroke_rect(c->ctx, x, y, 28, 14, 3, 0x999999);
    c->fill_rect(c->ctx, x + 28, y + 4, 3, 6, 1, 0x999999);
    c->fill_rect(c->ctx, x + 2, y + 2, (24 * p) / 100, 10, 2, col);
}

void dd_ui_calendar_day(const DDCanvas *c, int32_t x, int32_t y, int32_t size, const char *day, int32_t active) {
    c->fill_rect(c->ctx, x, y, size, size, 6, active ? 0x007ACC : 0x252526);
    c->stroke_rect(c->ctx, x, y, size, size, 6, active ? 0x007ACC : 0x3A3A3E);
    c->draw_text(c->ctx, x + 8, y + (size - 12) / 2, day, active ? 0xFFFFFF : 0xCCCCCC, 12);
}

void dd_ui_callout(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text, uint32_t accent) {
    c->fill_rect(c->ctx, x, y, w, h, 6, 0x252526);
    c->fill_rect(c->ctx, x, y, 3, h, 1, accent);
    c->draw_text(c->ctx, x + 12, y + 10, text, 0xDDDDDD, 12);
}

void dd_ui_chart_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t pct, uint32_t color) {
    int32_t p = clamp_i(pct, 0, 100);
    int32_t bh = (h * p) / 100;
    c->fill_rect(c->ctx, x, y, w, h, 3, 0x2A2A2E);
    if (bh > 0) c->fill_rect(c->ctx, x, y + h - bh, w, bh, 3, color);
}

void dd_ui_chart_sparkline(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const int32_t *vals, int32_t n, uint32_t color) {
    if (!c || !c->fill_rect || !vals || n <= 0 || w <= 0 || h <= 0) return;
    int32_t bw = w / n;
    if (bw <= 0) bw = 1;
    for (int32_t i = 0; i < n; i++) {
        int32_t p = clamp_i(vals[i], 0, 100);
        int32_t bh = (int32_t)(((int64_t)h * p) / 100);
        c->fill_rect(c->ctx, x + i * bw + 1, y + h - bh, bw > 2 ? bw - 2 : 1, bh > 0 ? bh : 1, 1, color);
    }
}

void dd_ui_code_block(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *code) {
    c->fill_rect(c->ctx, x, y, w, h, 6, 0x18181A);
    c->stroke_rect(c->ctx, x, y, w, h, 6, 0x35353A);
    c->draw_text(c->ctx, x + 12, y + 10, code, 0x9CDCFE, 12);
}

void dd_ui_color_swatch(const DDCanvas *c, int32_t x, int32_t y, int32_t size, uint32_t rgb) {
    c->fill_rect(c->ctx, x, y, size, size, 4, rgb);
    c->stroke_rect(c->ctx, x, y, size, size, 4, 0x666666);
}

void dd_ui_command_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *shortcut, int32_t selected) {
    if (selected) c->fill_rect(c->ctx, x, y, w, 26, 5, 0x007ACC);
    c->draw_text(c->ctx, x + 10, y + 6, label, selected ? 0xFFFFFF : 0xDDDDDD, 12);
    if (shortcut) c->draw_text(c->ctx, x + w - 76, y + 6, shortcut, selected ? 0xE6F3FF : 0x888888, 11);
}

void dd_ui_context_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t hovered) {
    if (hovered) c->fill_rect(c->ctx, x, y, w, 24, 4, 0x094771);
    c->draw_text(c->ctx, x + 10, y + 5, label, hovered ? 0xFFFFFF : 0xDDDDDD, 12);
}

void dd_ui_counter_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_text, uint32_t bg) {
    c->fill_rect(c->ctx, x, y, 28, 18, 9, bg);
    c->draw_text(c->ctx, x + 8, y + 3, count_text, 0xFFFFFF, 11);
}

void dd_ui_date_pill(const DDCanvas *c, int32_t x, int32_t y, const char *date_text) {
    c->fill_rect(c->ctx, x, y, 88, 22, 11, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, 88, 22, 11, 0x45454A);
    c->draw_text(c->ctx, x + 10, y + 4, date_text, 0xCCCCCC, 11);
}

void dd_ui_diff_line(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text, int32_t kind) {
    uint32_t bg = kind > 0 ? 0x1E3A24 : (kind < 0 ? 0x422022 : 0x1E1E1E);
    uint32_t fg = kind > 0 ? 0x89D185 : (kind < 0 ? 0xF48771 : 0xCCCCCC);
    c->fill_rect(c->ctx, x, y, w, 20, 0, bg);
    c->draw_text(c->ctx, x + 10, y + 3, text, fg, 12);
}

void dd_ui_drawer_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title) {
    c->fill_rect(c->ctx, x, y, w, 34, 0, 0x252526);
    c->fill_rect(c->ctx, x, y + 33, w, 1, 0, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 10, title, 0xFFFFFF, 12);
}

void dd_ui_file_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, uint32_t badge_rgb, int32_t active) {
    if (active) c->fill_rect(c->ctx, x, y, w, 24, 5, 0x37373D);
    c->fill_circle(c->ctx, x + 12, y + 12, 3, badge_rgb);
    c->draw_text(c->ctx, x + 22, y + 5, name, active ? 0xFFFFFF : 0xBBBBBB, 12);
}

void dd_ui_filter_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *placeholder) {
    c->fill_rect(c->ctx, x, y, w, 28, 6, 0x1B1B1D);
    c->stroke_rect(c->ctx, x, y, w, 28, 6, 0x3E3E42);
    c->draw_text(c->ctx, x + 10, y + 7, placeholder, 0x888888, 12);
}

void dd_ui_gauge_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, int32_t pct) {
    if (!c || !c->fill_rect || w <= 0 || h <= 0) return;
    int32_t p = clamp_i(pct, 0, 100);
    int32_t r = h / 2;
    uint32_t col = p > 80 ? 0xF14C4C : (p > 50 ? 0xDCDCAA : 0x4EC9B0);
    c->fill_rect(c->ctx, x, y, w, h, r, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (int32_t)(((int64_t)w * p) / 100), h, r, col);
}

void dd_ui_heatmap_cell(const DDCanvas *c, int32_t x, int32_t y, int32_t size, int32_t level) {
    uint32_t cols[5] = {0x242428, 0x1B4332, 0x2D6A4F, 0x40916C, 0x74C69D};
    c->fill_rect(c->ctx, x, y, size, size, 3, cols[clamp_i(level, 0, 4)]);
}

void dd_ui_inline_hint(const DDCanvas *c, int32_t x, int32_t y, const char *hint) {
    c->fill_rect(c->ctx, x, y, 44, 16, 4, 0x2B2B30);
    c->draw_text(c->ctx, x + 6, y + 2, hint, 0x9A9AA0, 10);
}

void dd_ui_key_value_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key, const char *val) {
    c->draw_text(c->ctx, x, y, key, 0x888888, 12);
    c->draw_text(c->ctx, x + w / 2, y, val, 0xEEEEEE, 12);
}

void dd_ui_list_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t selected) {
    if (selected) c->fill_rect(c->ctx, x, y, w, 26, 5, 0x2F3640);
    c->draw_text(c->ctx, x + 10, y + 6, label, selected ? 0xFFFFFF : 0xCCCCCC, 12);
}

void dd_ui_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct, uint32_t color) {
    int32_t p = clamp_i(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 6, 3, 0x333338);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 6, 3, color);
}

void dd_ui_metric_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label, const char *value) {
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, h, 8, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 10, label, 0x888888, 11);
    c->draw_text(c->ctx, x + 12, y + 28, value, 0xFFFFFF, 20);
}

void dd_ui_nav_item(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t active) {
    if (active) {
        c->fill_rect(c->ctx, x, y, w, 30, 6, 0x37373D);
        c->fill_rect(c->ctx, x, y + 6, 3, 18, 1, 0x007ACC);
    }
    c->draw_text(c->ctx, x + 14, y + 8, label, active ? 0xFFFFFF : 0xAAAAAA, 12);
}

void dd_ui_notification_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t unread) {
    c->fill_rect(c->ctx, x, y, w, 34, 6, unread ? 0x28323C : 0x252526);
    if (unread) c->fill_circle(c->ctx, x + 12, y + 17, 3, 0x007ACC);
    c->draw_text(c->ctx, x + 22, y + 10, title, unread ? 0xFFFFFF : 0xAAAAAA, 12);
}

void dd_ui_number_stepper(const DDCanvas *c, int32_t x, int32_t y, const char *val_text) {
    c->fill_rect(c->ctx, x, y, 86, 26, 6, 0x252526);
    c->stroke_rect(c->ctx, x, y, 86, 26, 6, 0x45454A);
    c->draw_text(c->ctx, x + 10, y + 6, "-", 0xCCCCCC, 12);
    c->draw_text(c->ctx, x + 36, y + 6, val_text, 0xFFFFFF, 12);
    c->draw_text(c->ctx, x + 70, y + 6, "+", 0xCCCCCC, 12);
}

void dd_ui_pagination(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t active) {
    if (!c || !c->fill_rect || total <= 0) return;
    int32_t n = clamp_i(total, 0, 32);
    int32_t act = clamp_i(active, 0, n - 1);
    for (int32_t i = 0; i < n; i++) {
        c->fill_rect(c->ctx, x + i * 28, y, 22, 22, 5, i == act ? 0x007ACC : 0x2D2D32);
    }
}

void dd_ui_password_field(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t dots) {
    if (!c || !c->fill_rect || !c->stroke_rect || !c->fill_circle || w <= 0) return;
    int32_t n = clamp_i(dots, 0, 64);
    c->fill_rect(c->ctx, x, y, w, 28, 6, 0x1B1B1D);
    c->stroke_rect(c->ctx, x, y, w, 28, 6, 0x3E3E42);
    for (int32_t i = 0; i < n && (14 + i * 10) < w - 10; i++) {
        c->fill_circle(c->ctx, x + 14 + i * 10, y + 14, 3, 0xDDDDDD);
    }
}

void dd_ui_pin_box(const DDCanvas *c, int32_t x, int32_t y, int32_t digits, int32_t filled) {
    if (!c || !c->fill_rect || !c->stroke_rect || !c->fill_circle || digits <= 0) return;
    int32_t n = clamp_i(digits, 0, 16);
    int32_t f = clamp_i(filled, 0, n);
    for (int32_t i = 0; i < n; i++) {
        c->fill_rect(c->ctx, x + i * 38, y, 30, 36, 6, 0x1B1B1D);
        c->stroke_rect(c->ctx, x + i * 38, y, 30, 36, 6, i < f ? 0x007ACC : 0x45454A);
        if (i < f) c->fill_circle(c->ctx, x + i * 38 + 15, y + 18, 4, 0xFFFFFF);
    }
}

void dd_ui_popover(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text) {
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, w, h, 8, 0x4A4A52);
    c->draw_text(c->ctx, x + 12, y + 10, text, 0xEEEEEE, 12);
}

void dd_ui_quota_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_i(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 10, 5, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 10, 5, p > 85 ? 0xF14C4C : 0x007ACC);
}

void dd_ui_range_slider(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t lo_pct, int32_t hi_pct) {
    int32_t lo = clamp_i(lo_pct, 0, 100);
    int32_t hi = clamp_i(hi_pct, lo, 100);
    int32_t sx = x + (w * lo) / 100;
    int32_t ex = x + (w * hi) / 100;
    c->fill_rect(c->ctx, x, y + 5, w, 4, 2, 0x3E3E42);
    c->fill_rect(c->ctx, sx, y + 5, ex - sx, 4, 2, 0x007ACC);
    c->fill_circle(c->ctx, sx, y + 7, 6, 0xFFFFFF);
    c->fill_circle(c->ctx, ex, y + 7, 6, 0xFFFFFF);
}

void dd_ui_rating_stars(const DDCanvas *c, int32_t x, int32_t y, int32_t max_stars, int32_t filled) {
    if (!c || !c->fill_circle || max_stars <= 0) return;
    int32_t n = clamp_i(max_stars, 0, 20);
    int32_t f = clamp_i(filled, 0, n);
    for (int32_t i = 0; i < n; i++) {
        c->fill_circle(c->ctx, x + i * 18 + 6, y + 6, 5, i < f ? 0xFFD700 : 0x3E3E42);
    }
}

void dd_ui_search_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *query) {
    c->fill_rect(c->ctx, x, y, w, 30, 8, 0x1B1B1D);
    c->stroke_rect(c->ctx, x, y, w, 30, 8, 0x45454A);
    c->draw_text(c->ctx, x + 12, y + 8, query && query[0] ? query : "Search...", query && query[0] ? 0xFFFFFF : 0x777777, 12);
}

void dd_ui_segmented_control(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t count, int32_t active) {
    if (!c || !c->fill_rect || count <= 0 || w <= 0) return;
    c->fill_rect(c->ctx, x, y, w, 28, 7, 0x252526);
    int32_t sw = w / count;
    int32_t act = clamp_i(active, 0, count - 1);
    int32_t inner = sw > 4 ? sw - 4 : sw;
    if (inner > 0) {
        c->fill_rect(c->ctx, x + act * sw + (sw > 4 ? 2 : 0), y + 2, inner, 24, 5, 0x007ACC);
    }
}

void dd_ui_sidebar_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title) {
    c->fill_rect(c->ctx, x, y, w, 26, 0, 0x252526);
    c->draw_text(c->ctx, x + 12, y + 7, title, 0x888888, 11);
}

void dd_ui_signal_bars(const DDCanvas *c, int32_t x, int32_t y, int32_t level) {
    for (int32_t i = 0; i < 4; i++) {
        int32_t bh = (i + 1) * 4;
        c->fill_rect(c->ctx, x + i * 6, y + 16 - bh, 4, bh, 1, i < level ? 0x4EC9B0 : 0x3E3E42);
    }
}

void dd_ui_split_handle(const DDCanvas *c, int32_t x, int32_t y, int32_t h) {
    c->fill_rect(c->ctx, x, y, 2, h, 1, 0x3E3E42);
    c->fill_rect(c->ctx, x - 1, y + h / 2 - 12, 4, 24, 2, 0x66666A);
}

void dd_ui_status_dot(const DDCanvas *c, int32_t cx, int32_t cy, uint32_t rgb) {
    c->fill_circle(c->ctx, cx, cy, 4, rgb);
}

void dd_ui_status_pill(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t rgb) {
    c->fill_rect(c->ctx, x, y, 78, 22, 11, 0x252526);
    c->stroke_rect(c->ctx, x, y, 78, 22, 11, rgb);
    c->fill_circle(c->ctx, x + 10, y + 11, 3, rgb);
    c->draw_text(c->ctx, x + 20, y + 5, label, 0xEEEEEE, 11);
}

void dd_ui_table_header(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *c1, const char *c2) {
    c->fill_rect(c->ctx, x, y, w, 26, 0, 0x2B2B30);
    c->draw_text(c->ctx, x + 10, y + 6, c1, 0xAAAAAA, 11);
    c->draw_text(c->ctx, x + w / 2, y + 6, c2, 0xAAAAAA, 11);
}

void dd_ui_table_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *c1, const char *c2, int32_t alt) {
    c->fill_rect(c->ctx, x, y, w, 24, 0, alt ? 0x222225 : 0x1E1E1E);
    c->draw_text(c->ctx, x + 10, y + 5, c1, 0xDDDDDD, 12);
    c->draw_text(c->ctx, x + w / 2, y + 5, c2, 0xCCCCCC, 12);
}

void dd_ui_tag(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t bg) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, bg);
    c->draw_text(c->ctx, x + 8, y + 3, label, 0xFFFFFF, 11);
}

void dd_ui_timeline_node(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active) {
    c->fill_rect(c->ctx, x + 5, y + 12, 2, 18, 0, 0x3E3E42);
    c->fill_circle(c->ctx, x + 6, y + 6, 5, active ? 0x007ACC : 0x66666A);
    c->draw_text(c->ctx, x + 18, y, label, active ? 0xFFFFFF : 0xAAAAAA, 12);
}

void dd_ui_toolbar_button(const DDCanvas *c, int32_t x, int32_t y, int32_t size, const char *glyph, int32_t hovered) {
    c->fill_rect(c->ctx, x, y, size, size, 6, hovered ? 0x3A3D41 : 0x252526);
    c->draw_text(c->ctx, x + size / 3, y + (size - 12) / 2, glyph, 0xEEEEEE, 12);
}

void dd_ui_tree_node(const DDCanvas *c, int32_t x, int32_t y, int32_t depth, const char *label, int32_t expanded) {
    if (!c || !c->draw_text) return;
    int32_t ix = x + clamp_i(depth, 0, 16) * 14;
    c->draw_text(c->ctx, ix, y, expanded ? "v" : ">", 0x888888, 11);
    c->draw_text(c->ctx, ix + 14, y, label ? label : "", 0xDDDDDD, 12);
}

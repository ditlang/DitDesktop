/* DitDesktop / src/dit_desktop_components_v5.c
 * 50 additional cross-platform UI components (#201..#250) in pure standard C99.
 * Zero platform headers — works identically on macOS, Linux, Windows, and Wasm.
 */
#include "../include/dit_desktop_components_v5.h"

static int32_t clamp_v5(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void dd_ui_audio_level_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_v5(pct, 0, 100);
    int32_t fill = (w * p) / 100;
    uint32_t col = p > 85 ? 0xF14C4C : (p > 60 ? 0xDCDCAA : 0x4EC9B0);
    c->fill_rect(c->ctx, x, y, w, 10, 3, 0x1E1E22);
    c->fill_rect(c->ctx, x, y, fill, 10, 3, col);
}

void dd_ui_bar_chart_pair(const DDCanvas *c, int32_t x, int32_t y, int32_t h, int32_t a_pct, int32_t b_pct) {
    int32_t ah = (h * clamp_v5(a_pct, 0, 100)) / 100;
    int32_t bh = (h * clamp_v5(b_pct, 0, 100)) / 100;
    c->fill_rect(c->ctx, x, y + (h - ah), 14, ah, 3, 0x4FC1FF);
    c->fill_rect(c->ctx, x + 18, y + (h - bh), 14, bh, 3, 0xC586C0);
}

void dd_ui_battery_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t pct, int32_t charging) {
    int32_t p = clamp_v5(pct, 0, 100);
    uint32_t col = charging ? 0x4EC9B0 : (p < 20 ? 0xF14C4C : 0x89D185);
    c->fill_rect(c->ctx, x, y, 42, 18, 4, 0x252526);
    c->stroke_rect(c->ctx, x, y, 42, 18, 4, 0x66666A);
    c->fill_rect(c->ctx, x + 3, y + 3, (36 * p) / 100, 12, 2, col);
    c->fill_rect(c->ctx, x + 43, y + 5, 3, 8, 1, 0x66666A);
}

void dd_ui_bell_counter(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt) {
    c->fill_rect(c->ctx, x, y, 46, 22, 11, 0x2D2D32);
    c->fill_circle(c->ctx, x + 12, y + 11, 4, 0xDCDCAA);
    c->draw_text(c->ctx, x + 22, y + 4, count_txt, 0xEEEEEE, 10);
}

void dd_ui_saved_link_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, const char *hint) {
    c->fill_rect(c->ctx, x, y, w, 28, 4, 0x252526);
    c->fill_rect(c->ctx, x + 8, y + 7, 4, 14, 1, 0x4FC1FF);
    c->draw_text(c->ctx, x + 20, y + 7, title, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 72, y + 7, hint, 0x888888, 10);
}

void dd_ui_branch_tag(const DDCanvas *c, int32_t x, int32_t y, const char *branch) {
    c->fill_rect(c->ctx, x, y, 92, 20, 10, 0x1E2F42);
    c->fill_circle(c->ctx, x + 10, y + 10, 3, 0x4FC1FF);
    c->draw_text(c->ctx, x + 18, y + 3, branch, 0x9CDCFE, 10);
}

void dd_ui_calendar_day_cell(const DDCanvas *c, int32_t x, int32_t y, const char *day_num, int32_t selected) {
    c->fill_rect(c->ctx, x, y, 28, 28, 6, selected ? 0x007ACC : 0x252526);
    c->draw_text(c->ctx, x + 7, y + 7, day_num, selected ? 0xFFFFFF : 0xCCCCCC, 11);
}

void dd_ui_captcha_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *prompt) {
    c->fill_rect(c->ctx, x, y, w, 38, 6, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 38, 6, 0x3C3C42);
    c->stroke_rect(c->ctx, x + 10, y + 10, 18, 18, 3, 0x888888);
    c->draw_text(c->ctx, x + 36, y + 12, prompt, 0xDDDDDD, 11);
}

void dd_ui_cell_boolean(const DDCanvas *c, int32_t x, int32_t y, int32_t val) {
    c->fill_rect(c->ctx, x, y, 48, 20, 10, val ? 0x1E3A24 : 0x422022);
    c->draw_text(c->ctx, x + 10, y + 3, val ? "true" : "false", val ? 0x89D185 : 0xF48771, 10);
}

void dd_ui_changelog_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *ver, const char *note) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x202024);
    c->draw_text(c->ctx, x + 8, y + 6, ver, 0x4EC9B0, 10);
    c->draw_text(c->ctx, x + 64, y + 6, note, 0xDDDDDD, 10);
}

void dd_ui_chat_typing(const DDCanvas *c, int32_t x, int32_t y) {
    c->fill_rect(c->ctx, x, y, 54, 24, 12, 0x2D2D32);
    c->fill_circle(c->ctx, x + 15, y + 12, 3, 0xAAAAAA);
    c->fill_circle(c->ctx, x + 27, y + 12, 3, 0x888888);
    c->fill_circle(c->ctx, x + 39, y + 12, 3, 0x666666);
}

void dd_ui_clip_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label) {
    c->fill_rect(c->ctx, x, y, 76, 22, 6, 0x2B2B30);
    c->stroke_rect(c->ctx, x, y, 76, 22, 6, 0x4EC9B0);
    c->draw_text(c->ctx, x + 10, y + 4, label, 0xEEEEEE, 10);
}

void dd_ui_wall_clock_pill(const DDCanvas *c, int32_t x, int32_t y, const char *hhmm) {
    c->fill_rect(c->ctx, x, y, 60, 20, 10, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 3, hhmm, 0xEEEEEE, 10);
}

void dd_ui_color_dot_pair(const DDCanvas *c, int32_t x, int32_t y, uint32_t c1, uint32_t c2) {
    c->fill_circle(c->ctx, x + 7, y + 7, 7, c1);
    c->fill_circle(c->ctx, x + 25, y + 7, 7, c2);
}

void dd_ui_git_sha_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sha, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 6, sha, 0xDCDCAA, 10);
    c->draw_text(c->ctx, x + 68, y + 6, msg, 0xEEEEEE, 10);
}

void dd_ui_compass_badge(const DDCanvas *c, int32_t x, int32_t y, const char *dir) {
    c->fill_circle(c->ctx, x + 14, y + 14, 14, 0x252526);
    c->draw_text(c->ctx, x + 9, y + 7, dir, 0x4FC1FF, 10);
}

void dd_ui_context_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *accel) {
    c->fill_rect(c->ctx, x, y, w, 24, 3, 0x2B2B30);
    c->draw_text(c->ctx, x + 10, y + 5, label, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 58, y + 5, accel, 0x888888, 10);
}

void dd_ui_cookie_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text) {
    c->fill_rect(c->ctx, x, y, w, 34, 6, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 34, 6, 0x3C3C42);
    c->draw_text(c->ctx, x + 12, y + 10, text, 0xDDDDDD, 10);
    c->fill_rect(c->ctx, x + w - 58, y + 7, 48, 20, 4, 0x007ACC);
    c->draw_text(c->ctx, x + w - 49, y + 10, "Allow", 0xFFFFFF, 10);
}

void dd_ui_countdown_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rem_txt) {
    c->fill_rect(c->ctx, x, y, 66, 20, 10, 0x42351A);
    c->draw_text(c->ctx, x + 10, y + 3, rem_txt, 0xDCDCAA, 10);
}

void dd_ui_crop_frame(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h) {
    c->stroke_rect(c->ctx, x, y, w, h, 0, 0x4FC1FF);
    c->fill_rect(c->ctx, x - 2, y - 2, 6, 6, 0, 0xFFFFFF);
    c->fill_rect(c->ctx, x + w - 4, y - 2, 6, 6, 0, 0xFFFFFF);
    c->fill_rect(c->ctx, x - 2, y + h - 4, 6, 6, 0, 0xFFFFFF);
    c->fill_rect(c->ctx, x + w - 4, y + h - 4, 6, 6, 0, 0xFFFFFF);
}

void dd_ui_money_pill(const DDCanvas *c, int32_t x, int32_t y, const char *amount) {
    c->fill_rect(c->ctx, x, y, 74, 22, 11, 0x1E3A24);
    c->draw_text(c->ctx, x + 10, y + 4, amount, 0x89D185, 10);
}

void dd_ui_transfer_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *file, int32_t pct) {
    if (!c || !c->fill_rect || !c->draw_text || w <= 0) return;
    int32_t p = clamp_v5(pct, 0, 100);
    int32_t bw = w > 20 ? w - 20 : 0;
    c->fill_rect(c->ctx, x, y, w, 34, 5, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 5, file ? file : "", 0xEEEEEE, 10);
    if (bw > 0) {
        c->fill_rect(c->ctx, x + 10, y + 22, bw, 5, 2, 0x1B1B1D);
        c->fill_rect(c->ctx, x + 10, y + 22, (int32_t)(((int64_t)bw * p) / 100), 5, 2, 0x007ACC);
    }
}

void dd_ui_emoji_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label) {
    c->fill_rect(c->ctx, x, y, 56, 22, 11, 0x2B2B30);
    c->draw_text(c->ctx, x + 10, y + 4, label, 0xFFFFFF, 10);
}

void dd_ui_stage_badge(const DDCanvas *c, int32_t x, int32_t y, const char *env, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x252526);
    c->stroke_rect(c->ctx, x, y, 64, 20, 4, color);
    c->draw_text(c->ctx, x + 8, y + 3, env, color, 10);
}

void dd_ui_file_tree_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t depth, const char *name, int32_t is_dir) {
    int32_t indent = clamp_v5(depth, 0, 6) * 14;
    c->fill_rect(c->ctx, x, y, w, 22, 2, 0x1E1E22);
    c->fill_rect(c->ctx, x + indent + 8, y + 7, 8, 8, 2, is_dir ? 0xDCDCAA : 0x4FC1FF);
    c->draw_text(c->ctx, x + indent + 22, y + 4, name, 0xDDDDDD, 10);
}

void dd_ui_gauge_meter_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct) {
    int32_t p = clamp_v5(pct, 0, 100);
    c->draw_text(c->ctx, x, y, label, 0xCCCCCC, 10);
    c->fill_rect(c->ctx, x, y + 15, w, 6, 3, 0x2A2A2E);
    c->fill_rect(c->ctx, x, y + 15, (w * p) / 100, 6, 3, 0x4EC9B0);
}

void dd_ui_heat_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t size, int32_t level) {
    static const uint32_t cols[5] = { 0x1B1B1D, 0x0E4429, 0x006D32, 0x26A641, 0x39D353 };
    int32_t idx = clamp_v5(level, 0, 4);
    c->fill_rect(c->ctx, x, y, size, size, 2, cols[idx]);
}

void dd_ui_keymap_entry(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *action, const char *keys) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, action, 0xEEEEEE, 10);
    c->fill_rect(c->ctx, x + w - 70, y + 4, 60, 18, 4, 0x333338);
    c->draw_text(c->ctx, x + w - 62, y + 6, keys, 0xCCCCCC, 10);
}

void dd_ui_image_caption(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *caption) {
    c->fill_rect(c->ctx, x, y, w, 22, 3, 0x18181A);
    c->draw_text(c->ctx, x + 8, y + 4, caption, 0xBBBBBB, 10);
}

void dd_ui_ticket_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *id, const char *title, int32_t open) {
    c->fill_rect(c->ctx, x, y, w, 28, 4, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 14, 4, open ? 0x4EC9B0 : 0xC586C0);
    c->draw_text(c->ctx, x + 22, y + 7, id, 0x888888, 10);
    c->draw_text(c->ctx, x + 64, y + 7, title, 0xEEEEEE, 10);
}

void dd_ui_json_kv_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key, const char *val) {
    c->fill_rect(c->ctx, x, y, w, 22, 2, 0x1B1B1D);
    c->draw_text(c->ctx, x + 8, y + 4, key, 0x9CDCFE, 10);
    c->draw_text(c->ctx, x + 96, y + 4, val, 0xCE9178, 10);
}

void dd_ui_locale_pill(const DDCanvas *c, int32_t x, int32_t y, const char *code) {
    c->fill_rect(c->ctx, x, y, 52, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 9, y + 3, code, 0x4FC1FF, 10);
}

void dd_ui_lock_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t locked) {
    c->fill_rect(c->ctx, x, y, 66, 20, 10, locked ? 0x422022 : 0x1E3A24);
    c->draw_text(c->ctx, x + 10, y + 3, locked ? "Locked" : "Open", locked ? 0xF48771 : 0x89D185, 10);
}

void dd_ui_media_controls(const DDCanvas *c, int32_t x, int32_t y, int32_t playing) {
    c->fill_rect(c->ctx, x, y, 88, 28, 14, 0x252526);
    c->fill_circle(c->ctx, x + 18, y + 14, 4, 0xCCCCCC);
    c->fill_circle(c->ctx, x + 44, y + 14, 8, playing ? 0x4EC9B0 : 0x007ACC);
    c->fill_circle(c->ctx, x + 70, y + 14, 4, 0xCCCCCC);
}

void dd_ui_member_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *role) {
    c->fill_rect(c->ctx, x, y, w, 30, 5, 0x252526);
    c->fill_circle(c->ctx, x + 16, y + 15, 8, 0x007ACC);
    c->draw_text(c->ctx, x + 32, y + 8, name, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 70, y + 8, role, 0x9CDCFE, 10);
}

void dd_ui_milestone_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t pct) {
    if (!c || !c->fill_rect || !c->draw_text || w <= 0) return;
    int32_t p = clamp_v5(pct, 0, 100);
    int32_t bw = w > 20 ? w - 20 : 0;
    c->fill_rect(c->ctx, x, y, w, 36, 5, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, title ? title : "", 0xFFFFFF, 10);
    if (bw > 0) {
        c->fill_rect(c->ctx, x + 10, y + 23, bw, 6, 3, 0x1B1B1D);
        c->fill_rect(c->ctx, x + 10, y + 23, (int32_t)(((int64_t)bw * p) / 100), 6, 3, 0x4EC9B0);
    }
}

void dd_ui_mute_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t muted) {
    c->fill_rect(c->ctx, x, y, 60, 20, 10, muted ? 0x422022 : 0x252526);
    c->draw_text(c->ctx, x + 10, y + 3, muted ? "Muted" : "Live", muted ? 0xF48771 : 0x4EC9B0, 10);
}

void dd_ui_network_bars(const DDCanvas *c, int32_t x, int32_t y, int32_t strength) {
    int32_t s = clamp_v5(strength, 0, 4);
    for (int32_t i = 0; i < 4; i++) {
        int32_t bh = 5 + i * 4;
        uint32_t col = i < s ? 0x4EC9B0 : 0x333338;
        c->fill_rect(c->ctx, x + i * 6, y + (17 - bh), 4, bh, 1, col);
    }
}

void dd_ui_note_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, const char *body) {
    c->fill_rect(c->ctx, x, y, w, 46, 6, 0x2D2A1E);
    c->stroke_rect(c->ctx, x, y, w, 46, 6, 0x6E6130);
    c->draw_text(c->ctx, x + 10, y + 7, title, 0xDCDCAA, 11);
    c->draw_text(c->ctx, x + 10, y + 25, body, 0xCCCCCC, 10);
}

void dd_ui_ocr_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label) {
    c->stroke_rect(c->ctx, x, y, w, h, 2, 0x4EC9B0);
    c->fill_rect(c->ctx, x, y - 14, 52, 14, 2, 0x4EC9B0);
    c->draw_text(c->ctx, x + 4, y - 13, label, 0x111111, 9);
}

void dd_ui_offline_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x422022);
    c->fill_circle(c->ctx, x + 12, y + 13, 4, 0xF14C4C);
    c->draw_text(c->ctx, x + 24, y + 6, "Offline mode - changes queued locally", 0xF48771, 10);
}

void dd_ui_page_indicator(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t active) {
    if (!c || !c->fill_circle || total <= 0) return;
    int32_t t = clamp_v5(total, 1, 12);
    int32_t act = clamp_v5(active, 0, t - 1);
    for (int32_t i = 0; i < t; i++) {
        uint32_t col = (i == act) ? 0x007ACC : 0x44444A;
        c->fill_circle(c->ctx, x + i * 12 + 4, y + 4, 3, col);
    }
}

void dd_ui_pin_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t pinned) {
    c->fill_rect(c->ctx, x, y, 56, 20, 10, pinned ? 0x1E2F42 : 0x252526);
    c->draw_text(c->ctx, x + 9, y + 3, pinned ? "Pinned" : "Pin", pinned ? 0x4FC1FF : 0x999999, 10);
}

void dd_ui_playback_pill(const DDCanvas *c, int32_t x, int32_t y, const char *speed_txt) {
    c->fill_rect(c->ctx, x, y, 52, 20, 10, 0x2B2B30);
    c->draw_text(c->ctx, x + 10, y + 3, speed_txt, 0xEEEEEE, 10);
}

void dd_ui_price_tag(const DDCanvas *c, int32_t x, int32_t y, const char *price) {
    c->fill_rect(c->ctx, x, y, 68, 22, 4, 0x2B2440);
    c->stroke_rect(c->ctx, x, y, 68, 22, 4, 0xC586C0);
    c->draw_text(c->ctx, x + 10, y + 4, price, 0xFFFFFF, 10);
}

void dd_ui_reaction_chip(const DDCanvas *c, int32_t x, int32_t y, const char *txt, int32_t active) {
    c->fill_rect(c->ctx, x, y, 52, 22, 11, active ? 0x1E2F42 : 0x252526);
    c->stroke_rect(c->ctx, x, y, 52, 22, 11, active ? 0x4FC1FF : 0x3C3C42);
    c->draw_text(c->ctx, x + 10, y + 4, txt, active ? 0x9CDCFE : 0xCCCCCC, 10);
}

void dd_ui_review_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *user, const char *state) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, user, 0xEEEEEE, 10);
    c->draw_text(c->ctx, x + w - 72, y + 6, state, 0x4EC9B0, 10);
}

void dd_ui_shortcut_pill(const DDCanvas *c, int32_t x, int32_t y, const char *keys) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, 64, 20, 4, 0x55555A);
    c->draw_text(c->ctx, x + 8, y + 3, keys, 0xDDDDDD, 10);
}

void dd_ui_cloud_sync_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t synced) {
    c->fill_rect(c->ctx, x, y, 68, 20, 10, synced ? 0x1E3A24 : 0x42351A);
    c->draw_text(c->ctx, x + 10, y + 3, synced ? "Synced" : "Syncing", synced ? 0x89D185 : 0xDCDCAA, 10);
}

void dd_ui_weather_pill(const DDCanvas *c, int32_t x, int32_t y, const char *temp_txt) {
    c->fill_rect(c->ctx, x, y, 64, 22, 11, 0x1E2F42);
    c->fill_circle(c->ctx, x + 12, y + 11, 4, 0xDCDCAA);
    c->draw_text(c->ctx, x + 22, y + 4, temp_txt, 0xFFFFFF, 10);
}

/* DitDesktop / src/dit_desktop_components_ext.c
 * 50 additional cross-platform UI components (#51..#100) in pure standard C99.
 * Zero platform headers — works identically on macOS, Linux, Windows, and Wasm.
 */
#include "../include/dit_desktop_components_ext.h"

static int32_t clamp_e(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void dd_ui_activity_icon(const DDCanvas *c, int32_t x, int32_t y, int32_t active) {
    if (active) {
        c->fill_rect(c->ctx, x, y, 36, 36, 8, 0x37373D);
        c->fill_rect(c->ctx, x - 4, y + 8, 3, 20, 1, 0x007ACC);
    }
    c->fill_circle(c->ctx, x + 18, y + 18, 6, active ? 0xFFFFFF : 0x888888);
}

void dd_ui_avatar_stack(const DDCanvas *c, int32_t x, int32_t y, int32_t count) {
    uint32_t cols[4] = {0x007ACC, 0x4EC9B0, 0xC586C0, 0xDCDCAA};
    for (int32_t i = 0; i < count && i < 4; i++) {
        c->fill_circle(c->ctx, x + i * 16 + 12, y + 12, 12, cols[i]);
    }
}

void dd_ui_bookmark_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t saved) {
    c->fill_rect(c->ctx, x, y, w, 26, 5, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 13, 4, saved ? 0xFFD700 : 0x55555A);
    c->draw_text(c->ctx, x + 24, y + 6, label, 0xEEEEEE, 12);
}

void dd_ui_branch_pill(const DDCanvas *c, int32_t x, int32_t y, const char *branch) {
    c->fill_rect(c->ctx, x, y, 88, 22, 11, 0x1E3A5F);
    c->draw_text(c->ctx, x + 10, y + 4, branch, 0x4FC1FF, 11);
}

void dd_ui_chat_bubble(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text, int32_t mine) {
    c->fill_rect(c->ctx, x, y, w, h, 10, mine ? 0x007ACC : 0x2D2D32);
    c->draw_text(c->ctx, x + 12, y + 10, text, 0xFFFFFF, 12);
}

void dd_ui_checklist_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t done) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x222225);
    c->fill_rect(c->ctx, x + 8, y + 6, 14, 14, 3, done ? 0x4EC9B0 : 0x3E3E42);
    c->draw_text(c->ctx, x + 28, y + 6, label, done ? 0x888888 : 0xEEEEEE, 12);
}

void dd_ui_clock_pill(const DDCanvas *c, int32_t x, int32_t y, const char *time_text) {
    c->fill_rect(c->ctx, x, y, 68, 22, 11, 0x252526);
    c->stroke_rect(c->ctx, x, y, 68, 22, 11, 0x3E3E42);
    c->draw_text(c->ctx, x + 12, y + 4, time_text, 0xCCCCCC, 11);
}

void dd_ui_comment_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *author, const char *body) {
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, h, 8, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 8, author, 0x4FC1FF, 11);
    c->draw_text(c->ctx, x + 12, y + 26, body, 0xDDDDDD, 12);
}

void dd_ui_commit_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *hash, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x222225);
    c->draw_text(c->ctx, x + 8, y + 6, hash, 0xDCDCAA, 11);
    c->draw_text(c->ctx, x + 76, y + 6, msg, 0xEEEEEE, 12);
}

void dd_ui_copy_button(const DDCanvas *c, int32_t x, int32_t y, int32_t copied) {
    c->fill_rect(c->ctx, x, y, 64, 24, 5, copied ? 0x1E3D3A : 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, 64, 24, 5, copied ? 0x4EC9B0 : 0x45454A);
    c->draw_text(c->ctx, x + 12, y + 5, copied ? "Copied" : "Copy", copied ? 0x4EC9B0 : 0xEEEEEE, 11);
}

void dd_ui_cpu_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_e(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 8, 4, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 8, 4, p > 80 ? 0xF14C4C : 0x4FC1FF);
}

void dd_ui_currency_pill(const DDCanvas *c, int32_t x, int32_t y, const char *amount) {
    c->fill_rect(c->ctx, x, y, 76, 22, 11, 0x1E3A24);
    c->draw_text(c->ctx, x + 12, y + 4, amount, 0x89D185, 11);
}

void dd_ui_diff_stat(const DDCanvas *c, int32_t x, int32_t y, int32_t added, int32_t removed) {
    if (!c || !c->fill_rect) return;
    int64_t a = added > 0 ? added : 0;
    int64_t r = removed > 0 ? removed : 0;
    int64_t tot = a + r;
    if (tot == 0) {
        c->fill_rect(c->ctx, x, y, 42, 6, 2, 0x3E3E42);
        return;
    }
    int32_t aw = (int32_t)((40 * a) / tot);
    c->fill_rect(c->ctx, x, y, aw, 6, 2, 0x89D185);
    c->fill_rect(c->ctx, x + aw + 2, y, 40 - aw, 6, 2, 0xF48771);
}

void dd_ui_download_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t pct) {
    if (!c || !c->fill_rect || !c->draw_text || w <= 0) return;
    int32_t p = clamp_e(pct, 0, 100);
    int32_t bw = w > 20 ? w - 20 : 0;
    c->fill_rect(c->ctx, x, y, w, 34, 6, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, name ? name : "", 0xEEEEEE, 11);
    if (bw > 0) {
        c->fill_rect(c->ctx, x + 10, y + 24, bw, 4, 2, 0x333338);
        c->fill_rect(c->ctx, x + 10, y + 24, (int32_t)(((int64_t)bw * p) / 100), 4, 2, 0x007ACC);
    }
}

void dd_ui_env_badge(const DDCanvas *c, int32_t x, int32_t y, const char *env, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 56, 20, 4, color);
    c->draw_text(c->ctx, x + 8, y + 3, env, 0xFFFFFF, 10);
}

void dd_ui_error_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 32, 6, 0x422022);
    c->stroke_rect(c->ctx, x, y, w, 32, 6, 0xF14C4C);
    c->draw_text(c->ctx, x + 12, y + 8, msg, 0xF48771, 12);
}

void dd_ui_expand_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t open) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 6, open ? "v" : ">", 0xAAAAAA, 11);
    c->draw_text(c->ctx, x + 22, y + 6, label, 0xEEEEEE, 12);
}

void dd_ui_feature_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title, const char *desc) {
    c->fill_rect(c->ctx, x, y, w, h, 10, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, h, 10, 0x3A3A3E);
    c->fill_rect(c->ctx, x + 12, y + 12, 24, 4, 2, 0x007ACC);
    c->draw_text(c->ctx, x + 12, y + 24, title, 0xFFFFFF, 13);
    c->draw_text(c->ctx, x + 12, y + 44, desc, 0xAAAAAA, 11);
}

void dd_ui_footer_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *left, const char *right) {
    c->fill_rect(c->ctx, x, y, w, 26, 0, 0x007ACC);
    c->draw_text(c->ctx, x + 12, y + 6, left, 0xFFFFFF, 11);
    c->draw_text(c->ctx, x + w - 120, y + 6, right, 0xFFFFFF, 11);
}

void dd_ui_git_status_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *code, const char *file) {
    c->fill_rect(c->ctx, x, y, w, 24, 4, 0x222225);
    c->draw_text(c->ctx, x + 8, y + 5, code, 0xDCDCAA, 11);
    c->draw_text(c->ctx, x + 32, y + 5, file, 0xEEEEEE, 12);
}

void dd_ui_hotkey_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *action, const char *keys) {
    c->draw_text(c->ctx, x, y + 4, action, 0xDDDDDD, 12);
    c->fill_rect(c->ctx, x + w - 82, y, 78, 22, 4, 0x2D2D32);
    c->stroke_rect(c->ctx, x + w - 82, y, 78, 22, 4, 0x45454A);
    c->draw_text(c->ctx, x + w - 74, y + 4, keys, 0xEEEEEE, 11);
}

void dd_ui_icon_pill(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t color) {
    c->fill_rect(c->ctx, x, y, 80, 24, 12, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 12, 4, color);
    c->draw_text(c->ctx, x + 22, y + 5, label, 0xEEEEEE, 11);
}

void dd_ui_info_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 32, 6, 0x1E2F42);
    c->stroke_rect(c->ctx, x, y, w, 32, 6, 0x007ACC);
    c->draw_text(c->ctx, x + 12, y + 8, msg, 0x9CDCFE, 12);
}

void dd_ui_issue_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *id, const char *title, int32_t open) {
    c->fill_rect(c->ctx, x, y, w, 28, 5, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 14, 4, open ? 0x4EC9B0 : 0xC586C0);
    c->draw_text(c->ctx, x + 24, y + 7, id, 0x888888, 11);
    c->draw_text(c->ctx, x + 64, y + 7, title, 0xEEEEEE, 12);
}

void dd_ui_kanban_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title, uint32_t tag_rgb) {
    c->fill_rect(c->ctx, x, y, w, h, 8, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, h, 8, 0x3A3A3E);
    c->fill_rect(c->ctx, x + 12, y + 10, 32, 4, 2, tag_rgb);
    c->draw_text(c->ctx, x + 12, y + 22, title, 0xEEEEEE, 12);
}

void dd_ui_label_value_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *val) {
    c->fill_rect(c->ctx, x, y, w, 48, 8, 0x252526);
    c->draw_text(c->ctx, x + 12, y + 8, label, 0x888888, 11);
    c->draw_text(c->ctx, x + 12, y + 24, val, 0xFFFFFF, 14);
}

void dd_ui_log_line(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *level, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 20, 0, 0x18181A);
    c->draw_text(c->ctx, x + 6, y + 3, level, 0x4FC1FF, 11);
    c->draw_text(c->ctx, x + 56, y + 3, msg, 0xCCCCCC, 11);
}

void dd_ui_mem_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_e(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 8, 4, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 8, 4, 0xC586C0);
}

void dd_ui_menu_separator(const DDCanvas *c, int32_t x, int32_t y, int32_t w) {
    c->fill_rect(c->ctx, x, y, w, 1, 0, 0x3E3E42);
}

void dd_ui_mini_progress(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_e(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 4, 2, 0x333338);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 4, 2, 0x4EC9B0);
}

void dd_ui_network_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t online) {
    uint32_t col = online ? 0x4EC9B0 : 0xF14C4C;
    c->fill_rect(c->ctx, x, y, 76, 22, 11, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 11, 4, col);
    c->draw_text(c->ctx, x + 22, y + 4, online ? "Online" : "Offline", col, 11);
}

void dd_ui_outline_symbol(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sym, const char *line_txt) {
    c->draw_text(c->ctx, x, y, sym, 0xDCDCAA, 11);
    c->draw_text(c->ctx, x + w - 34, y, line_txt, 0x888888, 11);
}

void dd_ui_panel_tab(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active) {
    c->draw_text(c->ctx, x, y, label, active ? 0xFFFFFF : 0x888888, 11);
    if (active) c->fill_rect(c->ctx, x, y + 16, 62, 2, 1, 0x007ACC);
}

void dd_ui_pill_counter(const DDCanvas *c, int32_t x, int32_t y, const char *label, const char *count) {
    c->fill_rect(c->ctx, x, y, 96, 22, 11, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 4, label, 0xDDDDDD, 11);
    c->fill_rect(c->ctx, x + 68, y + 3, 24, 16, 8, 0x007ACC);
    c->draw_text(c->ctx, x + 76, y + 4, count, 0xFFFFFF, 10);
}

void dd_ui_plan_badge(const DDCanvas *c, int32_t x, int32_t y, const char *plan) {
    c->fill_rect(c->ctx, x, y, 52, 20, 4, 0x4EC9B0);
    c->draw_text(c->ctx, x + 10, y + 3, plan, 0x111111, 10);
}

void dd_ui_profile_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *initials, const char *name) {
    c->fill_rect(c->ctx, x, y, w, 34, 6, 0x252526);
    c->fill_circle(c->ctx, x + 18, y + 17, 11, 0x007ACC);
    c->draw_text(c->ctx, x + 12, y + 11, initials, 0xFFFFFF, 10);
    c->draw_text(c->ctx, x + 36, y + 10, name, 0xEEEEEE, 12);
}

void dd_ui_progress_step(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct) {
    int32_t p = clamp_e(pct, 0, 100);
    c->draw_text(c->ctx, x, y, label, 0xDDDDDD, 11);
    c->fill_rect(c->ctx, x, y + 16, w, 6, 3, 0x2F2F34);
    c->fill_rect(c->ctx, x, y + 16, (w * p) / 100, 6, 3, 0x4EC9B0);
}

void dd_ui_quick_action(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label) {
    c->fill_rect(c->ctx, x, y, w, 30, 6, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, w, 30, 6, 0x45454A);
    c->draw_text(c->ctx, x + 12, y + 8, label, 0xFFFFFF, 12);
}

void dd_ui_quote_block(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text) {
    c->fill_rect(c->ctx, x, y, w, h, 4, 0x222225);
    c->fill_rect(c->ctx, x, y, 3, h, 1, 0x007ACC);
    c->draw_text(c->ctx, x + 12, y + 6, text, 0xBBBBBB, 12);
}

void dd_ui_section_label(const DDCanvas *c, int32_t x, int32_t y, const char *text) {
    c->draw_text(c->ctx, x, y, text, 0x888888, 10);
}

void dd_ui_setting_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *val) {
    c->fill_rect(c->ctx, x, y, w, 28, 4, 0x222225);
    c->draw_text(c->ctx, x + 10, y + 7, name, 0xEEEEEE, 12);
    c->draw_text(c->ctx, x + w - 96, y + 7, val, 0x4FC1FF, 11);
}

void dd_ui_shortcut_chip(const DDCanvas *c, int32_t x, int32_t y, const char *keys) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x2D2D32);
    c->stroke_rect(c->ctx, x, y, 64, 20, 4, 0x55555A);
    c->draw_text(c->ctx, x + 8, y + 3, keys, 0xEEEEEE, 10);
}

void dd_ui_sidebar_footer(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text) {
    c->fill_rect(c->ctx, x, y, w, 28, 0, 0x222225);
    c->fill_rect(c->ctx, x, y, w, 1, 0, 0x353538);
    c->draw_text(c->ctx, x + 12, y + 7, text, 0x999999, 11);
}

void dd_ui_snippet_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *trigger, const char *desc) {
    c->fill_rect(c->ctx, x, y, w, 40, 6, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, trigger, 0x4FC1FF, 11);
    c->draw_text(c->ctx, x + 10, y + 22, desc, 0xAAAAAA, 11);
}

void dd_ui_status_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text, uint32_t color) {
    c->fill_rect(c->ctx, x, y, w, 28, 6, color);
    c->draw_text(c->ctx, x + 12, y + 7, text, 0xFFFFFF, 11);
}

void dd_ui_success_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 32, 6, 0x1E3A24);
    c->stroke_rect(c->ctx, x, y, w, 32, 6, 0x4EC9B0);
    c->draw_text(c->ctx, x + 12, y + 8, msg, 0x89D185, 12);
}

void dd_ui_sync_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t synced) {
    c->fill_rect(c->ctx, x, y, 72, 20, 10, synced ? 0x1E3A24 : 0x42351A);
    c->draw_text(c->ctx, x + 10, y + 3, synced ? "Synced" : "Pending", synced ? 0x89D185 : 0xDCDCAA, 10);
}

void dd_ui_task_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *status) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, name, 0xEEEEEE, 12);
    c->draw_text(c->ctx, x + w - 70, y + 6, status, 0x4EC9B0, 11);
}

void dd_ui_version_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ver) {
    c->fill_rect(c->ctx, x, y, 58, 20, 10, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 3, ver, 0x4FC1FF, 10);
}

void dd_ui_warning_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg) {
    c->fill_rect(c->ctx, x, y, w, 32, 6, 0x42351A);
    c->stroke_rect(c->ctx, x, y, w, 32, 6, 0xDCDCAA);
    c->draw_text(c->ctx, x + 12, y + 8, msg, 0xDCDCAA, 12);
}

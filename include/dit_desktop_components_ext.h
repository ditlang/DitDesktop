/* DitDesktop / include/dit_desktop_components_ext.h
 * 50 additional cross-platform UI components (#51..#100) in pure standard C99.
 * Works identically on macOS (CoreGraphics), Linux (Cairo), Windows (GDI/Direct2D), and Wasm.
 */
#ifndef DIT_DESKTOP_COMPONENTS_EXT_H
#define DIT_DESKTOP_COMPONENTS_EXT_H

#include "dit_desktop_components.h"

#ifdef __cplusplus
extern "C" {
#endif

void dd_ui_activity_icon(const DDCanvas *c, int32_t x, int32_t y, int32_t active);
void dd_ui_avatar_stack(const DDCanvas *c, int32_t x, int32_t y, int32_t count);
void dd_ui_bookmark_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t saved);
void dd_ui_branch_pill(const DDCanvas *c, int32_t x, int32_t y, const char *branch);
void dd_ui_chat_bubble(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text, int32_t mine);
void dd_ui_checklist_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t done);
void dd_ui_clock_pill(const DDCanvas *c, int32_t x, int32_t y, const char *time_text);
void dd_ui_comment_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *author, const char *body);
void dd_ui_commit_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *hash, const char *msg);
void dd_ui_copy_button(const DDCanvas *c, int32_t x, int32_t y, int32_t copied);
void dd_ui_cpu_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_currency_pill(const DDCanvas *c, int32_t x, int32_t y, const char *amount);
void dd_ui_diff_stat(const DDCanvas *c, int32_t x, int32_t y, int32_t added, int32_t removed);
void dd_ui_download_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t pct);
void dd_ui_env_badge(const DDCanvas *c, int32_t x, int32_t y, const char *env, uint32_t color);
void dd_ui_error_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg);
void dd_ui_expand_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t open);
void dd_ui_feature_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title, const char *desc);
void dd_ui_footer_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *left, const char *right);
void dd_ui_git_status_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *code, const char *file);
void dd_ui_hotkey_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *action, const char *keys);
void dd_ui_icon_pill(const DDCanvas *c, int32_t x, int32_t y, const char *label, uint32_t color);
void dd_ui_info_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg);
void dd_ui_issue_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *id, const char *title, int32_t open);
void dd_ui_kanban_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *title, uint32_t tag_rgb);
void dd_ui_label_value_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *val);
void dd_ui_log_line(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *level, const char *msg);
void dd_ui_mem_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_menu_separator(const DDCanvas *c, int32_t x, int32_t y, int32_t w);
void dd_ui_mini_progress(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_network_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t online);
void dd_ui_outline_symbol(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sym, const char *line_txt);
void dd_ui_panel_tab(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active);
void dd_ui_pill_counter(const DDCanvas *c, int32_t x, int32_t y, const char *label, const char *count);
void dd_ui_plan_badge(const DDCanvas *c, int32_t x, int32_t y, const char *plan);
void dd_ui_profile_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *initials, const char *name);
void dd_ui_progress_step(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct);
void dd_ui_quick_action(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label);
void dd_ui_quote_block(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *text);
void dd_ui_section_label(const DDCanvas *c, int32_t x, int32_t y, const char *text);
void dd_ui_setting_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *val);
void dd_ui_shortcut_chip(const DDCanvas *c, int32_t x, int32_t y, const char *keys);
void dd_ui_sidebar_footer(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text);
void dd_ui_snippet_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *trigger, const char *desc);
void dd_ui_status_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text, uint32_t color);
void dd_ui_success_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg);
void dd_ui_sync_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t synced);
void dd_ui_task_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *status);
void dd_ui_version_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ver);
void dd_ui_warning_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *msg);

#ifdef __cplusplus
}
#endif

#endif

/* DitDesktop / include/dit_desktop_components_v5.h
 * 50 additional cross-platform UI components (#201..#250) in pure standard C99.
 * Works identically on macOS (CoreGraphics), Linux (Cairo), Windows (GDI/Direct2D), and Wasm.
 */
#ifndef DIT_DESKTOP_COMPONENTS_V5_H
#define DIT_DESKTOP_COMPONENTS_V5_H

#include "dit_desktop_components.h"

#ifdef __cplusplus
extern "C" {
#endif

void dd_ui_audio_level_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_bar_chart_pair(const DDCanvas *c, int32_t x, int32_t y, int32_t h, int32_t a_pct, int32_t b_pct);
void dd_ui_battery_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t pct, int32_t charging);
void dd_ui_bell_counter(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt);
void dd_ui_saved_link_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, const char *hint);
void dd_ui_branch_tag(const DDCanvas *c, int32_t x, int32_t y, const char *branch);
void dd_ui_calendar_day_cell(const DDCanvas *c, int32_t x, int32_t y, const char *day_num, int32_t selected);
void dd_ui_captcha_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *prompt);
void dd_ui_cell_boolean(const DDCanvas *c, int32_t x, int32_t y, int32_t val);
void dd_ui_changelog_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *ver, const char *note);
void dd_ui_chat_typing(const DDCanvas *c, int32_t x, int32_t y);
void dd_ui_clip_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label);
void dd_ui_wall_clock_pill(const DDCanvas *c, int32_t x, int32_t y, const char *hhmm);
void dd_ui_color_dot_pair(const DDCanvas *c, int32_t x, int32_t y, uint32_t c1, uint32_t c2);
void dd_ui_git_sha_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *sha, const char *msg);
void dd_ui_compass_badge(const DDCanvas *c, int32_t x, int32_t y, const char *dir);
void dd_ui_context_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, const char *accel);
void dd_ui_cookie_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *text);
void dd_ui_countdown_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rem_txt);
void dd_ui_crop_frame(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h);
void dd_ui_money_pill(const DDCanvas *c, int32_t x, int32_t y, const char *amount);
void dd_ui_transfer_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *file, int32_t pct);
void dd_ui_emoji_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label);
void dd_ui_stage_badge(const DDCanvas *c, int32_t x, int32_t y, const char *env, uint32_t color);
void dd_ui_file_tree_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t depth, const char *name, int32_t is_dir);
void dd_ui_gauge_meter_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct);
void dd_ui_heat_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t size, int32_t level);
void dd_ui_keymap_entry(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *action, const char *keys);
void dd_ui_image_caption(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *caption);
void dd_ui_ticket_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *id, const char *title, int32_t open);
void dd_ui_json_kv_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key, const char *val);
void dd_ui_locale_pill(const DDCanvas *c, int32_t x, int32_t y, const char *code);
void dd_ui_lock_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t locked);
void dd_ui_media_controls(const DDCanvas *c, int32_t x, int32_t y, int32_t playing);
void dd_ui_member_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *role);
void dd_ui_milestone_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, int32_t pct);
void dd_ui_mute_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t muted);
void dd_ui_network_bars(const DDCanvas *c, int32_t x, int32_t y, int32_t strength);
void dd_ui_note_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *title, const char *body);
void dd_ui_ocr_box(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t h, const char *label);
void dd_ui_offline_banner(const DDCanvas *c, int32_t x, int32_t y, int32_t w);
void dd_ui_page_indicator(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t active);
void dd_ui_pin_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t pinned);
void dd_ui_playback_pill(const DDCanvas *c, int32_t x, int32_t y, const char *speed_txt);
void dd_ui_price_tag(const DDCanvas *c, int32_t x, int32_t y, const char *price);
void dd_ui_reaction_chip(const DDCanvas *c, int32_t x, int32_t y, const char *txt, int32_t active);
void dd_ui_review_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *user, const char *state);
void dd_ui_shortcut_pill(const DDCanvas *c, int32_t x, int32_t y, const char *keys);
void dd_ui_cloud_sync_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t synced);
void dd_ui_weather_pill(const DDCanvas *c, int32_t x, int32_t y, const char *temp_txt);

#ifdef __cplusplus
}
#endif

#endif

/* DitDesktop / src/dit_desktop_components_v4.c
 * 50 additional cross-platform UI components (#151..#200) in pure standard C99.
 * Zero platform headers — works identically on macOS, Linux, Windows, and Wasm.
 */
#include "../include/dit_desktop_components_v4.h"

static int32_t clamp_v4(int32_t v, int32_t lo, int32_t hi) {
    return v < lo ? lo : (v > hi ? hi : v);
}

void dd_ui_agent_badge(const DDCanvas *c, int32_t x, int32_t y, const char *name) {
    c->fill_rect(c->ctx, x, y, 84, 22, 11, 0x2B2440);
    c->stroke_rect(c->ctx, x, y, 84, 22, 11, 0xC586C0);
    c->draw_text(c->ctx, x + 10, y + 4, name, 0xC586C0, 10);
}

void dd_ui_arch_pill(const DDCanvas *c, int32_t x, int32_t y, const char *arch) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, arch, 0x4FC1FF, 10);
}

void dd_ui_artifact_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *size_txt) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, name, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 66, y + 6, size_txt, 0x89D185, 10);
}

void dd_ui_bench_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct, uint32_t color) {
    int32_t p = clamp_v4(pct, 0, 100);
    c->draw_text(c->ctx, x, y, label, 0xDDDDDD, 11);
    c->fill_rect(c->ctx, x, y + 16, w, 8, 4, 0x2A2A2E);
    c->fill_rect(c->ctx, x, y + 16, (w * p) / 100, 8, 4, color);
}

void dd_ui_binary_size_pill(const DDCanvas *c, int32_t x, int32_t y, const char *kb_text) {
    c->fill_rect(c->ctx, x, y, 70, 20, 4, 0x1E3A24);
    c->draw_text(c->ctx, x + 8, y + 3, kb_text, 0x89D185, 10);
}

void dd_ui_breadcrumb_sep(const DDCanvas *c, int32_t x, int32_t y) {
    c->draw_text(c->ctx, x, y, ">", 0x66666A, 11);
}

void dd_ui_cache_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t hit) {
    c->fill_rect(c->ctx, x, y, 62, 20, 4, hit ? 0x1E3A24 : 0x42351A);
    c->draw_text(c->ctx, x + 8, y + 3, hit ? "HIT" : "MISS", hit ? 0x89D185 : 0xDCDCAA, 10);
}

void dd_ui_canary_pill(const DDCanvas *c, int32_t x, int32_t y) {
    c->fill_rect(c->ctx, x, y, 62, 20, 10, 0x42351A);
    c->stroke_rect(c->ctx, x, y, 62, 20, 10, 0xDCDCAA);
    c->draw_text(c->ctx, x + 10, y + 3, "Canary", 0xDCDCAA, 10);
}

void dd_ui_checksum_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *algo, const char *hash) {
    c->fill_rect(c->ctx, x, y, w, 24, 4, 0x1B1B1D);
    c->draw_text(c->ctx, x + 8, y + 5, algo, 0x4FC1FF, 10);
    c->draw_text(c->ctx, x + 64, y + 5, hash, 0xAAAAAA, 10);
}

void dd_ui_ci_badge(const DDCanvas *c, int32_t x, int32_t y, const char *job, int32_t ok) {
    uint32_t col = ok ? 0x4EC9B0 : 0xF14C4C;
    c->fill_rect(c->ctx, x, y, 92, 22, 4, 0x252526);
    c->fill_circle(c->ctx, x + 10, y + 11, 3, col);
    c->draw_text(c->ctx, x + 20, y + 4, job, 0xEEEEEE, 10);
}

void dd_ui_cluster_node(const DDCanvas *c, int32_t x, int32_t y, const char *node, int32_t healthy) {
    c->fill_rect(c->ctx, x, y, 88, 30, 6, 0x252526);
    c->stroke_rect(c->ctx, x, y, 88, 30, 6, healthy ? 0x4EC9B0 : 0xF14C4C);
    c->draw_text(c->ctx, x + 10, y + 8, node, 0xEEEEEE, 11);
}

void dd_ui_compile_badge(const DDCanvas *c, int32_t x, int32_t y, const char *time_txt) {
    c->fill_rect(c->ctx, x, y, 76, 20, 4, 0x1E2F42);
    c->draw_text(c->ctx, x + 8, y + 3, time_txt, 0x9CDCFE, 10);
}

void dd_ui_container_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t up) {
    c->fill_rect(c->ctx, x, y, w, 28, 5, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 14, 4, up ? 0x4EC9B0 : 0xF14C4C);
    c->draw_text(c->ctx, x + 24, y + 7, name, 0xEEEEEE, 11);
}

void dd_ui_cpu_core_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_v4(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 6, 3, 0x2A2A2E);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 6, 3, 0x4FC1FF);
}

void dd_ui_db_pill(const DDCanvas *c, int32_t x, int32_t y, const char *db_name) {
    c->fill_rect(c->ctx, x, y, 78, 20, 10, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 3, db_name, 0xDCDCAA, 10);
}

void dd_ui_deploy_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *env, const char *status) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, env, 0xFFFFFF, 11);
    c->draw_text(c->ctx, x + w - 70, y + 6, status, 0x4EC9B0, 10);
}

void dd_ui_disk_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_v4(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 8, 4, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 8, 4, p > 90 ? 0xF14C4C : 0xDCDCAA);
}

void dd_ui_duration_pill(const DDCanvas *c, int32_t x, int32_t y, const char *dur_txt) {
    c->fill_rect(c->ctx, x, y, 64, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, dur_txt, 0xCCCCCC, 10);
}

void dd_ui_error_count_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt) {
    c->fill_rect(c->ctx, x, y, 48, 20, 10, 0x422022);
    c->draw_text(c->ctx, x + 10, y + 3, count_txt, 0xF48771, 10);
}

void dd_ui_event_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *ts, const char *ev) {
    c->fill_rect(c->ctx, x, y, w, 22, 3, 0x202024);
    c->draw_text(c->ctx, x + 8, y + 4, ts, 0x777777, 10);
    c->draw_text(c->ctx, x + 70, y + 4, ev, 0xDDDDDD, 11);
}

void dd_ui_feature_flag_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *flag, int32_t on) {
    c->fill_rect(c->ctx, x, y, w, 28, 5, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 7, flag, 0xEEEEEE, 11);
    c->fill_rect(c->ctx, x + w - 42, y + 6, 30, 16, 8, on ? 0x007ACC : 0x3E3E42);
    c->fill_circle(c->ctx, x + w - (on ? 20 : 34), y + 14, 6, 0xFFFFFF);
}

void dd_ui_filter_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active) {
    c->fill_rect(c->ctx, x, y, 76, 22, 11, active ? 0x007ACC : 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 4, label, active ? 0xFFFFFF : 0xCCCCCC, 10);
}

void dd_ui_git_ahead_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ahead_txt) {
    c->fill_rect(c->ctx, x, y, 56, 20, 4, 0x1E3A5F);
    c->draw_text(c->ctx, x + 8, y + 3, ahead_txt, 0x4FC1FF, 10);
}

void dd_ui_gpu_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct) {
    int32_t p = clamp_v4(pct, 0, 100);
    c->fill_rect(c->ctx, x, y, w, 8, 4, 0x2F2F34);
    c->fill_rect(c->ctx, x, y, (w * p) / 100, 8, 4, 0x4EC9B0);
}

void dd_ui_health_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t ok) {
    uint32_t col = ok ? 0x4EC9B0 : 0xF14C4C;
    c->fill_rect(c->ctx, x, y, 78, 22, 11, ok ? 0x1E3A24 : 0x422022);
    c->fill_circle(c->ctx, x + 10, y + 11, 3, col);
    c->draw_text(c->ctx, x + 20, y + 4, ok ? "Healthy" : "Down", col, 10);
}

void dd_ui_host_pill(const DDCanvas *c, int32_t x, int32_t y, const char *host) {
    c->fill_rect(c->ctx, x, y, 92, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, host, 0x9CDCFE, 10);
}

void dd_ui_index_badge(const DDCanvas *c, int32_t x, int32_t y, const char *idx_txt) {
    c->fill_rect(c->ctx, x, y, 36, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, idx_txt, 0xAAAAAA, 10);
}

void dd_ui_job_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t pct) {
    if (!c || !c->fill_rect || !c->stroke_rect || !c->draw_text || w <= 0) return;
    int32_t p = clamp_v4(pct, 0, 100);
    int32_t bw = w > 24 ? w - 24 : 0;
    c->fill_rect(c->ctx, x, y, w, 46, 7, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 46, 7, 0x3A3A3E);
    c->draw_text(c->ctx, x + 12, y + 8, name ? name : "", 0xFFFFFF, 11);
    if (bw > 0) {
        c->fill_rect(c->ctx, x + 12, y + 28, bw, 6, 3, 0x333338);
        c->fill_rect(c->ctx, x + 12, y + 28, (int32_t)(((int64_t)bw * p) / 100), 6, 3, 0x007ACC);
    }
}

void dd_ui_kernel_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ver) {
    c->fill_rect(c->ctx, x, y, 76, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, ver, 0xCCCCCC, 10);
}

void dd_ui_license_pill(const DDCanvas *c, int32_t x, int32_t y, const char *lic) {
    c->fill_rect(c->ctx, x, y, 52, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 3, lic, 0x89D185, 10);
}

void dd_ui_metric_delta(const DDCanvas *c, int32_t x, int32_t y, const char *delta, int32_t positive) {
    c->draw_text(c->ctx, x, y, delta, positive ? 0x89D185 : 0xF48771, 11);
}

void dd_ui_net_rate_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rate_txt) {
    c->fill_rect(c->ctx, x, y, 74, 20, 4, 0x1E2F42);
    c->draw_text(c->ctx, x + 8, y + 3, rate_txt, 0x4FC1FF, 10);
}

void dd_ui_os_badge(const DDCanvas *c, int32_t x, int32_t y, const char *os_name) {
    c->fill_rect(c->ctx, x, y, 68, 20, 10, 0x2D2D32);
    c->draw_text(c->ctx, x + 10, y + 3, os_name, 0xFFFFFF, 10);
}

void dd_ui_package_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *pkg, const char *ver) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x222225);
    c->draw_text(c->ctx, x + 10, y + 6, pkg, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 64, y + 6, ver, 0x4FC1FF, 10);
}

void dd_ui_pid_pill(const DDCanvas *c, int32_t x, int32_t y, const char *pid_txt) {
    c->fill_rect(c->ctx, x, y, 62, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, pid_txt, 0x888888, 10);
}

void dd_ui_plugin_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t loaded) {
    c->fill_rect(c->ctx, x, y, w, 28, 5, 0x252526);
    c->fill_circle(c->ctx, x + 12, y + 14, 4, loaded ? 0x4EC9B0 : 0x66666A);
    c->draw_text(c->ctx, x + 24, y + 7, name, 0xEEEEEE, 11);
}

void dd_ui_pr_badge(const DDCanvas *c, int32_t x, int32_t y, const char *num, int32_t merged) {
    uint32_t col = merged ? 0xC586C0 : 0x4EC9B0;
    c->fill_rect(c->ctx, x, y, 64, 20, 10, 0x252526);
    c->stroke_rect(c->ctx, x, y, 64, 20, 10, col);
    c->draw_text(c->ctx, x + 10, y + 3, num, col, 10);
}

void dd_ui_queue_pill(const DDCanvas *c, int32_t x, int32_t y, const char *depth_txt) {
    c->fill_rect(c->ctx, x, y, 62, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, depth_txt, 0xDCDCAA, 10);
}

void dd_ui_region_pill(const DDCanvas *c, int32_t x, int32_t y, const char *region) {
    c->fill_rect(c->ctx, x, y, 78, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, region, 0x9CDCFE, 10);
}

void dd_ui_release_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *tag, const char *date) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x252526);
    c->draw_text(c->ctx, x + 10, y + 6, tag, 0x4FC1FF, 11);
    c->draw_text(c->ctx, x + w - 84, y + 6, date, 0x888888, 10);
}

void dd_ui_replica_dots(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t ready) {
    if (!c || !c->fill_circle || total <= 0) return;
    int32_t n = clamp_v4(total, 0, 32);
    int32_t r = clamp_v4(ready, 0, n);
    for (int32_t i = 0; i < n; i++) {
        c->fill_circle(c->ctx, x + i * 12 + 5, y + 5, 4, i < r ? 0x4EC9B0 : 0x3E3E42);
    }
}

void dd_ui_runtime_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rt) {
    c->fill_rect(c->ctx, x, y, 76, 20, 4, 0x1E3A5F);
    c->draw_text(c->ctx, x + 8, y + 3, rt, 0x4FC1FF, 10);
}

void dd_ui_secret_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key) {
    c->fill_rect(c->ctx, x, y, w, 26, 4, 0x222225);
    c->draw_text(c->ctx, x + 10, y + 6, key, 0xEEEEEE, 11);
    c->draw_text(c->ctx, x + w - 62, y + 6, "******", 0x66666A, 11);
}

void dd_ui_service_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t up) {
    c->fill_rect(c->ctx, x, y, w, 44, 7, 0x252526);
    c->stroke_rect(c->ctx, x, y, w, 44, 7, up ? 0x4EC9B0 : 0xF14C4C);
    c->draw_text(c->ctx, x + 12, y + 14, name, 0xFFFFFF, 12);
}

void dd_ui_sla_pill(const DDCanvas *c, int32_t x, int32_t y, const char *sla_txt) {
    c->fill_rect(c->ctx, x, y, 74, 20, 10, 0x1E3A24);
    c->draw_text(c->ctx, x + 8, y + 3, sla_txt, 0x89D185, 10);
}

void dd_ui_target_pill(const DDCanvas *c, int32_t x, int32_t y, const char *target) {
    c->fill_rect(c->ctx, x, y, 88, 20, 4, 0x2D2D32);
    c->draw_text(c->ctx, x + 8, y + 3, target, 0xC586C0, 10);
}

void dd_ui_thread_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *tid, const char *state) {
    c->fill_rect(c->ctx, x, y, w, 24, 4, 0x222225);
    c->draw_text(c->ctx, x + 8, y + 5, tid, 0x4FC1FF, 10);
    c->draw_text(c->ctx, x + w - 70, y + 5, state, 0x4EC9B0, 10);
}

void dd_ui_tls_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t valid) {
    c->fill_rect(c->ctx, x, y, 66, 20, 4, valid ? 0x1E3A24 : 0x422022);
    c->draw_text(c->ctx, x + 8, y + 3, valid ? "TLS OK" : "NO TLS", valid ? 0x89D185 : 0xF48771, 10);
}

void dd_ui_uptime_pill(const DDCanvas *c, int32_t x, int32_t y, const char *up_txt) {
    c->fill_rect(c->ctx, x, y, 76, 20, 4, 0x252526);
    c->draw_text(c->ctx, x + 8, y + 3, up_txt, 0x89D185, 10);
}

void dd_ui_warn_count_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt) {
    c->fill_rect(c->ctx, x, y, 48, 20, 10, 0x42351A);
    c->draw_text(c->ctx, x + 10, y + 3, count_txt, 0xDCDCAA, 10);
}

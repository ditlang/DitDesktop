/* DitDesktop / include/dit_desktop_components_v4.h
 * 50 additional cross-platform UI components (#151..#200) in pure standard C99.
 * Works identically on macOS (CoreGraphics), Linux (Cairo), Windows (GDI/Direct2D), and Wasm.
 */
#ifndef DIT_DESKTOP_COMPONENTS_V4_H
#define DIT_DESKTOP_COMPONENTS_V4_H

#include "dit_desktop_components.h"

#ifdef __cplusplus
extern "C" {
#endif

void dd_ui_agent_badge(const DDCanvas *c, int32_t x, int32_t y, const char *name);
void dd_ui_arch_pill(const DDCanvas *c, int32_t x, int32_t y, const char *arch);
void dd_ui_artifact_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, const char *size_txt);
void dd_ui_bench_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *label, int32_t pct, uint32_t color);
void dd_ui_binary_size_pill(const DDCanvas *c, int32_t x, int32_t y, const char *kb_text);
void dd_ui_breadcrumb_sep(const DDCanvas *c, int32_t x, int32_t y);
void dd_ui_cache_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t hit);
void dd_ui_canary_pill(const DDCanvas *c, int32_t x, int32_t y);
void dd_ui_checksum_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *algo, const char *hash);
void dd_ui_ci_badge(const DDCanvas *c, int32_t x, int32_t y, const char *job, int32_t ok);
void dd_ui_cluster_node(const DDCanvas *c, int32_t x, int32_t y, const char *node, int32_t healthy);
void dd_ui_compile_badge(const DDCanvas *c, int32_t x, int32_t y, const char *time_txt);
void dd_ui_container_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t up);
void dd_ui_cpu_core_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_db_pill(const DDCanvas *c, int32_t x, int32_t y, const char *db_name);
void dd_ui_deploy_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *env, const char *status);
void dd_ui_disk_bar(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_duration_pill(const DDCanvas *c, int32_t x, int32_t y, const char *dur_txt);
void dd_ui_error_count_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt);
void dd_ui_event_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *ts, const char *ev);
void dd_ui_feature_flag_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *flag, int32_t on);
void dd_ui_filter_chip(const DDCanvas *c, int32_t x, int32_t y, const char *label, int32_t active);
void dd_ui_git_ahead_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ahead_txt);
void dd_ui_gpu_meter(const DDCanvas *c, int32_t x, int32_t y, int32_t w, int32_t pct);
void dd_ui_health_pill(const DDCanvas *c, int32_t x, int32_t y, int32_t ok);
void dd_ui_host_pill(const DDCanvas *c, int32_t x, int32_t y, const char *host);
void dd_ui_index_badge(const DDCanvas *c, int32_t x, int32_t y, const char *idx_txt);
void dd_ui_job_card(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t pct);
void dd_ui_kernel_pill(const DDCanvas *c, int32_t x, int32_t y, const char *ver);
void dd_ui_license_pill(const DDCanvas *c, int32_t x, int32_t y, const char *lic);
void dd_ui_metric_delta(const DDCanvas *c, int32_t x, int32_t y, const char *delta, int32_t positive);
void dd_ui_net_rate_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rate_txt);
void dd_ui_os_badge(const DDCanvas *c, int32_t x, int32_t y, const char *os_name);
void dd_ui_package_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *pkg, const char *ver);
void dd_ui_pid_pill(const DDCanvas *c, int32_t x, int32_t y, const char *pid_txt);
void dd_ui_plugin_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t loaded);
void dd_ui_pr_badge(const DDCanvas *c, int32_t x, int32_t y, const char *num, int32_t merged);
void dd_ui_queue_pill(const DDCanvas *c, int32_t x, int32_t y, const char *depth_txt);
void dd_ui_region_pill(const DDCanvas *c, int32_t x, int32_t y, const char *region);
void dd_ui_release_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *tag, const char *date);
void dd_ui_replica_dots(const DDCanvas *c, int32_t x, int32_t y, int32_t total, int32_t ready);
void dd_ui_runtime_pill(const DDCanvas *c, int32_t x, int32_t y, const char *rt);
void dd_ui_secret_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *key);
void dd_ui_service_tile(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *name, int32_t up);
void dd_ui_sla_pill(const DDCanvas *c, int32_t x, int32_t y, const char *sla_txt);
void dd_ui_target_pill(const DDCanvas *c, int32_t x, int32_t y, const char *target);
void dd_ui_thread_row(const DDCanvas *c, int32_t x, int32_t y, int32_t w, const char *tid, const char *state);
void dd_ui_tls_badge(const DDCanvas *c, int32_t x, int32_t y, int32_t valid);
void dd_ui_uptime_pill(const DDCanvas *c, int32_t x, int32_t y, const char *up_txt);
void dd_ui_warn_count_pill(const DDCanvas *c, int32_t x, int32_t y, const char *count_txt);

#ifdef __cplusplus
}
#endif

#endif

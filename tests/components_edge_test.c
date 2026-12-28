/* DitDesktop / tests/components_edge_test.c
 * Strict C99 edge-case verification for cross-platform DDCanvas components.
 */
#include <assert.h>
#include <stdio.h>
#include "../include/dit_desktop_components.h"
#include "../include/dit_desktop_components_ext.h"
#include "../include/dit_desktop_components_v3.h"
#include "../include/dit_desktop_components_v4.h"
#include "../include/dit_desktop_components_v5.h"

typedef struct {
    int32_t calls;
    int32_t neg_dims;
    int32_t null_texts;
} TestStats;

static void t_fill_rect(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, int32_t r, uint32_t rgb) {
    (void)x; (void)y; (void)rgb;
    TestStats *s = (TestStats *)ctx;
    s->calls++;
    if (w < 0 || h < 0 || r < 0) s->neg_dims++;
}

static void t_stroke_rect(void *ctx, int32_t x, int32_t y, int32_t w, int32_t h, int32_t r, uint32_t rgb) {
    (void)x; (void)y; (void)rgb;
    TestStats *s = (TestStats *)ctx;
    s->calls++;
    if (w < 0 || h < 0 || r < 0) s->neg_dims++;
}

static void t_fill_circle(void *ctx, int32_t cx, int32_t cy, int32_t r, uint32_t rgb) {
    (void)cx; (void)cy; (void)rgb;
    TestStats *s = (TestStats *)ctx;
    s->calls++;
    if (r < 0) s->neg_dims++;
}

static void t_draw_text(void *ctx, int32_t x, int32_t y, const char *text, uint32_t rgb, int32_t size) {
    (void)x; (void)y; (void)rgb; (void)size;
    TestStats *s = (TestStats *)ctx;
    s->calls++;
    if (!text) s->null_texts++;
}

int main(void) {
    TestStats stats = {0, 0, 0};
    DDCanvas c = {&stats, t_fill_rect, t_stroke_rect, t_fill_circle, t_draw_text};
    DDCanvas empty = {0, 0, 0, 0, 0};
    int32_t vals[3] = {-20, 50, 150};

    /* NULL canvas & NULL callback safety */
    dd_ui_alert_box(0, 0, 0, 100, 40, "x", 0xFFFFFF);
    dd_ui_alert_box(&empty, 0, 0, 100, 40, "x", 0xFFFFFF);
    dd_ui_audio_bar(0, 0, 0, 100, 10, 50, 0x00FF00);
    dd_ui_diff_stat(0, 0, 0, 10, 5);
    dd_ui_job_card(&empty, 0, 0, 100, NULL, 50);
    dd_ui_replica_dots(0, 0, 0, 10, 5);
    dd_ui_transfer_row(&empty, 0, 0, 100, NULL, 50);
    dd_ui_milestone_bar(0, 0, 0, 100, NULL, 50);
    dd_ui_page_indicator(&empty, 0, 0, 5, 2);

    /* Negative, zero, tiny, and huge bounds */
    dd_ui_alert_box(&c, 0, 0, 100, 6, NULL, 0xFFFFFF);
    dd_ui_alert_box(&c, 0, 0, -10, -5, "bad", 0xFFFFFF);
    dd_ui_audio_bar(&c, 0, 0, -30, 10, 50, 0x00FF00);
    dd_ui_audio_bar(&c, 0, 0, 1000000, 10, 200, 0x00FF00);
    dd_ui_chart_sparkline(&c, 0, 0, 2, 100000, vals, 3, 0x00FF00);
    dd_ui_chart_sparkline(&c, 0, 0, -10, 20, vals, 3, 0x00FF00);
    dd_ui_gauge_bar(&c, 0, 0, 100, -4, 50);
    dd_ui_pagination(&c, 0, 0, 999999, -5);
    dd_ui_pagination(&c, 0, 0, -3, 1);
    dd_ui_password_field(&c, 0, 0, -20, 9999);
    dd_ui_pin_box(&c, 0, 0, 9999, 5000);
    dd_ui_rating_stars(&c, 0, 0, 9999, -1);
    dd_ui_segmented_control(&c, 0, 0, 6, 3, 99);
    dd_ui_segmented_control(&c, 0, 0, 100, 0, 0);
    dd_ui_tree_node(&c, 0, 0, -5, NULL, 1);

    /* diff_stat negative, zero, and overflow */
    dd_ui_diff_stat(&c, 0, 0, -5, 10);
    dd_ui_diff_stat(&c, 0, 0, 0, 0);
    dd_ui_diff_stat(&c, 0, 0, 2000000000, 2000000000);

    /* Tiny widths where inner progress bar would have gone negative */
    dd_ui_download_row(&c, 0, 0, 10, NULL, 50);
    dd_ui_job_card(&c, 0, 0, 12, NULL, 50);
    dd_ui_replica_dots(&c, 0, 0, 999999, 999999);
    dd_ui_transfer_row(&c, 0, 0, 8, NULL, 50);
    dd_ui_milestone_bar(&c, 0, 0, 8, NULL, 50);
    dd_ui_page_indicator(&c, 0, 0, 0, 0);
    dd_ui_page_indicator(&c, 0, 0, 5, -9);

    assert(stats.calls > 0);
    assert(stats.neg_dims == 0);
    assert(stats.null_texts == 0);
    printf("ok: edge-case test passed (%d draw calls, 0 negative dims, 0 null texts)\n", stats.calls);
    return 0;
}

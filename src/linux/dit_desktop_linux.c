// DitDesktop / src/linux/dit_desktop_linux.c
// Native Linux GTK4 + Cairo backend for DitDesktop (Wayland & X11).
// Build: clang -O2 src/linux/dit_desktop_linux.c $(pkg-config --cflags --libs gtk4) -Iinclude

#include "../../include/dit_desktop_common.h"
#include <stdio.h>
#include <string.h>

#if defined(__linux__)
#include <gtk/gtk.h>
#include <cairo.h>

typedef struct {
    const char *title;
    int32_t width;
    int32_t height;
    DDCallbacks cbs;
    GtkWidget *area;
} DDLinuxState;

static DDLinuxState g_state;

static void on_draw(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area; (void)user_data;
    // Default VS Code Dark+ surface background (#1E1E1E)
    cairo_set_source_rgb(cr, 0x1E / 255.0, 0x1E / 255.0, 0x1E / 255.0);
    cairo_paint(cr);
    if (g_state.cbs.on_draw) {
        g_state.cbs.on_draw(cr, width, height);
    } else {
        // Fallback crisp card when no custom draw callback is registered
        cairo_set_source_rgb(cr, 0x25 / 255.0, 0x25 / 255.0, 0x26 / 255.0);
        cairo_rectangle(cr, 36, 36, width - 72, height - 72);
        cairo_fill(cr);
        cairo_set_source_rgb(cr, 1.0, 1.0, 1.0);
        cairo_select_font_face(cr, "monospace", CAIRO_FONT_SLANT_NORMAL, CAIRO_FONT_WEIGHT_BOLD);
        cairo_set_font_size(cr, 18.0);
        cairo_move_to(cr, 64, 96);
        cairo_show_text(cr, g_state.title ? g_state.title : "DitDesktop (Linux GTK4)");
    }
}

static gboolean on_key_pressed(GtkEventControllerKey *ctrl, guint keyval, guint keycode, GdkModifierType state, gpointer user_data) {
    (void)ctrl; (void)keycode; (void)user_data;
    if (g_state.cbs.on_key) {
        g_state.cbs.on_key((int32_t)keyval, (int32_t)state);
        return TRUE;
    }
    return FALSE;
}

static void on_click_pressed(GtkGestureClick *gesture, int n_press, double x, double y, gpointer user_data) {
    (void)n_press; (void)user_data;
    if (g_state.cbs.on_mouse_down) {
        int btn = (int)gtk_gesture_single_get_current_button(GTK_GESTURE_SINGLE(gesture));
        g_state.cbs.on_mouse_down((int32_t)x, (int32_t)y, btn);
    }
}

static void on_motion(GtkEventControllerMotion *ctrl, double x, double y, gpointer user_data) {
    (void)ctrl; (void)user_data;
    if (g_state.cbs.on_mouse_move) {
        g_state.cbs.on_mouse_move((int32_t)x, (int32_t)y, 0);
    }
}

static gboolean on_scroll(GtkEventControllerScroll *ctrl, double dx, double dy, gpointer user_data) {
    (void)ctrl; (void)user_data;
    if (g_state.cbs.on_scroll) {
        g_state.cbs.on_scroll((int32_t)(dx * 32.0), (int32_t)(dy * 32.0));
        return TRUE;
    }
    return FALSE;
}

static void on_resize(GtkDrawingArea *area, int width, int height, gpointer user_data) {
    (void)area; (void)user_data;
    if (g_state.cbs.on_resize) {
        g_state.cbs.on_resize(width, height);
    }
}

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), g_state.title ? g_state.title : "DitDesktop");
    gtk_window_set_default_size(GTK_WINDOW(win), g_state.width, g_state.height);
    GtkWidget *area = gtk_drawing_area_new();
    g_state.area = area;
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(area), on_draw, NULL, NULL);
    g_signal_connect(area, "resize", G_CALLBACK(on_resize), NULL);

    GtkEventController *key_ctrl = gtk_event_controller_key_new();
    g_signal_connect(key_ctrl, "key-pressed", G_CALLBACK(on_key_pressed), NULL);
    gtk_widget_add_controller(win, key_ctrl);

    GtkGesture *click = gtk_gesture_click_new();
    gtk_gesture_single_set_button(GTK_GESTURE_SINGLE(click), 0);
    g_signal_connect(click, "pressed", G_CALLBACK(on_click_pressed), NULL);
    gtk_widget_add_controller(area, GTK_EVENT_CONTROLLER(click));

    GtkEventController *motion = gtk_event_controller_motion_new();
    g_signal_connect(motion, "motion", G_CALLBACK(on_motion), NULL);
    gtk_widget_add_controller(area, motion);

    GtkEventController *scroll = gtk_event_controller_scroll_new(GTK_EVENT_CONTROLLER_SCROLL_BOTH_AXES);
    g_signal_connect(scroll, "scroll", G_CALLBACK(on_scroll), NULL);
    gtk_widget_add_controller(area, scroll);

    gtk_window_set_child(GTK_WINDOW(win), area);
    gtk_window_present(GTK_WINDOW(win));
}

int dd_platform_run_app(const char *title, int32_t width, int32_t height, const DDCallbacks *cbs) {
    memset(&g_state, 0, sizeof(g_state));
    g_state.title = title;
    g_state.width = width > 0 ? width : 1080;
    g_state.height = height > 0 ? height : 680;
    if (cbs) g_state.cbs = *cbs;
    GtkApplication *app = gtk_application_new("org.ditlang.DitDesktop", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);
    g_state.area = NULL;
    return status;
}

int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    DDCallbacks cbs;
    memset(&cbs, 0, sizeof(cbs));
    cbs.on_draw = draw_cb;
    return dd_platform_run_app(title, width, height, &cbs);
}

void dd_platform_request_redraw(void) {
    if (g_state.area) {
        gtk_widget_queue_draw(g_state.area);
    }
}

int dd_blit_rgb24(void *ctx, const uint8_t *rgb24, int32_t width, int32_t height) {
    if (!ctx || !rgb24 || width <= 0 || height <= 0) return -1;
    cairo_t *cr = (cairo_t *)ctx;
    int stride = cairo_format_stride_for_width(CAIRO_FORMAT_RGB24, width);
    cairo_surface_t *surf = cairo_image_surface_create(CAIRO_FORMAT_RGB24, width, height);
    if (!surf) return -1;
    uint8_t *dst = cairo_image_surface_get_data(surf);
    for (int32_t y = 0; y < height; y++) {
        uint32_t *row = (uint32_t *)(dst + y * stride);
        const uint8_t *src = rgb24 + y * width * 3;
        for (int32_t x = 0; x < width; x++) {
            row[x] = ((uint32_t)src[x * 3] << 16) | ((uint32_t)src[x * 3 + 1] << 8) | (uint32_t)src[x * 3 + 2];
        }
    }
    cairo_surface_mark_dirty(surf);
    cairo_set_source_surface(cr, surf, 0, 0);
    cairo_paint(cr);
    cairo_surface_destroy(surf);
    return 0;
}

int dd_platform_clipboard_set(const char *text) {
    if (!text) return -1;
    GdkDisplay *disp = gdk_display_get_default();
    if (!disp) return -1;
    GdkClipboard *cb = gdk_display_get_clipboard(disp);
    gdk_clipboard_set_text(cb, text);
    return 0;
}

int dd_platform_clipboard_get(char *out, int out_cap) {
    (void)out; (void)out_cap;
    return -1; // Async in GTK4; hook gdk_clipboard_read_text_async per app loop
}

int dd_platform_run_shell(const char *cmd, char *out, int out_cap) {
    if (!cmd || !out || out_cap <= 0) return -1;
    FILE *fp = popen(cmd, "r");
    if (!fp) return -1;
    size_t n = fread(out, 1, (size_t)(out_cap - 1), fp);
    out[n] = '\0';
    return pclose(fp);
}

#else
int dd_platform_run_app(const char *title, int32_t width, int32_t height, const DDCallbacks *cbs) {
    (void)title; (void)width; (void)height; (void)cbs;
    fprintf(stderr, "DitDesktop Linux backend requires Linux + GTK4.\n");
    return -1;
}
int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    (void)title; (void)width; (void)height; (void)draw_cb;
    fprintf(stderr, "DitDesktop Linux backend requires Linux + GTK4.\n");
    return -1;
}
void dd_platform_request_redraw(void) {}
int dd_blit_rgb24(void *ctx, const uint8_t *rgb24, int32_t width, int32_t height) {
    (void)ctx; (void)rgb24; (void)width; (void)height; return -1;
}
int dd_platform_clipboard_set(const char *text) { (void)text; return -1; }
int dd_platform_clipboard_get(char *out, int out_cap) { (void)out; (void)out_cap; return -1; }
int dd_platform_run_shell(const char *cmd, char *out, int out_cap) { (void)cmd; (void)out; (void)out_cap; return -1; }
#endif

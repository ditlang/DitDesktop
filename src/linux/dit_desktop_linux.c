// DitDesktop / src/linux/dit_desktop_linux.c
// Native Linux GTK4 + Cairo backend for DitDesktop (Wayland & X11).
// Build: clang -O2 src/linux/dit_desktop_linux.c $(pkg-config --cflags --libs gtk4) -Iinclude

#include "../include/dit_desktop_common.h"
#include <stdio.h>
#include <string.h>

#if defined(__linux__)
#include <gtk/gtk.h>
#include <cairo.h>

typedef struct {
    const char *title;
    int32_t width;
    int32_t height;
    DDDrawCallback draw_cb;
} DDLinuxState;

static DDLinuxState g_state;

static void on_draw(GtkDrawingArea *area, cairo_t *cr, int width, int height, gpointer user_data) {
    (void)area; (void)user_data;
    // Default VS Code Dark+ surface background (#1E1E1E)
    cairo_set_source_rgb(cr, 0x1E / 255.0, 0x1E / 255.0, 0x1E / 255.0);
    cairo_paint(cr);
    if (g_state.draw_cb) {
        g_state.draw_cb(cr, width, height);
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

static void on_activate(GtkApplication *app, gpointer user_data) {
    (void)user_data;
    GtkWidget *win = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(win), g_state.title ? g_state.title : "DitDesktop");
    gtk_window_set_default_size(GTK_WINDOW(win), g_state.width, g_state.height);
    GtkWidget *area = gtk_drawing_area_new();
    gtk_drawing_area_set_draw_func(GTK_DRAWING_AREA(area), on_draw, NULL, NULL);
    gtk_window_set_child(GTK_WINDOW(win), area);
    gtk_window_present(GTK_WINDOW(win));
}

int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    g_state.title = title;
    g_state.width = width > 0 ? width : 1080;
    g_state.height = height > 0 ? height : 680;
    g_state.draw_cb = draw_cb;
    GtkApplication *app = gtk_application_new("org.ditlang.DitDesktop", G_APPLICATION_DEFAULT_FLAGS);
    g_signal_connect(app, "activate", G_CALLBACK(on_activate), NULL);
    int status = g_application_run(G_APPLICATION(app), 0, NULL);
    g_object_unref(app);
    return status;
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
int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    (void)title; (void)width; (void)height; (void)draw_cb;
    fprintf(stderr, "DitDesktop Linux backend requires Linux + GTK4.\n");
    return -1;
}
int dd_platform_clipboard_set(const char *text) { (void)text; return -1; }
int dd_platform_clipboard_get(char *out, int out_cap) { (void)out; (void)out_cap; return -1; }
int dd_platform_run_shell(const char *cmd, char *out, int out_cap) { (void)cmd; (void)out; (void)out_cap; return -1; }
#endif

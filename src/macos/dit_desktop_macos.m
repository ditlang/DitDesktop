// DitDesktop / src/macos/dit_desktop_macos.m
// Reusable native macOS AppKit/Cocoa implementation for DitDesktop.

#import "../../include/dit_desktop.h"
#include "../../include/dit_desktop_common.h"
#include <string.h>

NSColor *dd_color_rgb(int32_t rgb) {
    return [NSColor colorWithCalibratedRed:((rgb >> 16) & 0xFF) / 255.0
                                     green:((rgb >> 8) & 0xFF) / 255.0
                                      blue:(rgb & 0xFF) / 255.0
                                     alpha:1.0];
}

void dd_draw_rounded_box(NSRect r, CGFloat radius, NSColor *fill, NSColor *stroke) {
    NSBezierPath *p = [NSBezierPath bezierPathWithRoundedRect:r xRadius:radius yRadius:radius];
    if (fill) { [fill setFill]; [p fill]; }
    if (stroke) { [stroke setStroke]; p.lineWidth = 1.0; [p stroke]; }
}

NSColor *dd_file_badge_color(NSString *name) {
    if ([name hasSuffix:@".dt"])   return dd_color_rgb(0x4FC1FF);
    if ([name hasSuffix:@".m"])    return dd_color_rgb(0xC586C0);
    if ([name hasSuffix:@".md"])   return dd_color_rgb(0xDCDCAA);
    if ([name hasSuffix:@".json"]) return dd_color_rgb(0xB5CEA8);
    return dd_color_rgb(0x888888);
}

void dd_icon_files(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *back = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 5, o.y + 1, 11, 14) xRadius:1.5 yRadius:1.5];
    back.lineWidth = 1.4; [back stroke];
    [dd_color_rgb(0x2B2B2D) setFill];
    NSRectFill(NSMakeRect(o.x + 2, o.y + 4, 11, 14));
    NSBezierPath *front = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 2, o.y + 4, 11, 14) xRadius:1.5 yRadius:1.5];
    front.lineWidth = 1.4; [front stroke];
}

void dd_icon_search(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 2, o.y + 2, 11, 11)];
    ring.lineWidth = 1.6; [ring stroke];
    NSBezierPath *h = [NSBezierPath bezierPath];
    [h moveToPoint:NSMakePoint(o.x + 11.5, o.y + 11.5)];
    [h lineToPoint:NSMakePoint(o.x + 16.5, o.y + 16.5)];
    h.lineWidth = 1.8; h.lineCapStyle = NSLineCapStyleRound; [h stroke];
}

void dd_icon_git(NSPoint o, NSColor *c) {
    [c setStroke]; [c setFill];
    NSBezierPath *l1 = [NSBezierPath bezierPath];
    [l1 moveToPoint:NSMakePoint(o.x + 5, o.y + 5)]; [l1 lineToPoint:NSMakePoint(o.x + 5, o.y + 14)];
    [l1 moveToPoint:NSMakePoint(o.x + 5, o.y + 10)];
    [l1 curveToPoint:NSMakePoint(o.x + 13, o.y + 6) controlPoint1:NSMakePoint(o.x + 9, o.y + 10) controlPoint2:NSMakePoint(o.x + 13, o.y + 9)];
    l1.lineWidth = 1.5; [l1 stroke];
    [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 2.5, o.y + 2.5, 5, 5)] fill];
    [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 2.5, o.y + 12.5, 5, 5)] fill];
    [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 10.5, o.y + 3.5, 5, 5)] fill];
}

void dd_icon_extensions(NSPoint o, NSColor *c) {
    [c setStroke];
    NSRect rects[4] = {
        NSMakeRect(o.x + 2, o.y + 9, 6, 6),
        NSMakeRect(o.x + 10, o.y + 9, 6, 6),
        NSMakeRect(o.x + 2, o.y + 1.5, 6, 6),
        NSMakeRect(o.x + 11, o.y + 1, 6, 6)
    };
    for (int i = 0; i < 4; i++) {
        NSBezierPath *bp = [NSBezierPath bezierPathWithRoundedRect:rects[i] xRadius:1 yRadius:1];
        bp.lineWidth = 1.4; [bp stroke];
    }
}

void dd_icon_bolt(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 10.5, o.y + 1.5)];
    [p lineToPoint:NSMakePoint(o.x + 3.5, o.y + 10)];
    [p lineToPoint:NSMakePoint(o.x + 9, o.y + 10)];
    [p lineToPoint:NSMakePoint(o.x + 7.5, o.y + 17)];
    [p lineToPoint:NSMakePoint(o.x + 14.5, o.y + 8)];
    [p lineToPoint:NSMakePoint(o.x + 9, o.y + 8)];
    [p closePath];
    p.lineWidth = 1.3; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_palette(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 4.5)];
    [p lineToPoint:NSMakePoint(o.x + 8, o.y + 9)];
    [p lineToPoint:NSMakePoint(o.x + 3, o.y + 13.5)];
    [p moveToPoint:NSMakePoint(o.x + 9.5, o.y + 13.5)];
    [p lineToPoint:NSMakePoint(o.x + 15.5, o.y + 13.5)];
    p.lineWidth = 1.6; p.lineCapStyle = NSLineCapStyleRound; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_theme(NSPoint o, NSColor *c) {
    [c setStroke]; [c setFill];
    NSBezierPath *circ = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 2, o.y + 2, 14, 14)];
    circ.lineWidth = 1.5; [circ stroke];
    NSBezierPath *half = [NSBezierPath bezierPath];
    [half moveToPoint:NSMakePoint(o.x + 9, o.y + 2)];
    [half appendBezierPathWithArcWithCenter:NSMakePoint(o.x + 9, o.y + 9) radius:7 startAngle:90 endAngle:270 clockwise:NO];
    [half closePath]; [half fill];
}

void dd_icon_play(NSPoint o, NSColor *c) {
    [c setFill];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 4, o.y + 2.5)];
    [p lineToPoint:NSMakePoint(o.x + 15, o.y + 9)];
    [p lineToPoint:NSMakePoint(o.x + 4, o.y + 15.5)];
    [p closePath]; [p fill];
}

void dd_icon_plus(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 6, o.y + 1)]; [p lineToPoint:NSMakePoint(o.x + 6, o.y + 11)];
    [p moveToPoint:NSMakePoint(o.x + 1, o.y + 6)]; [p lineToPoint:NSMakePoint(o.x + 11, o.y + 6)];
    p.lineWidth = 1.5; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_folder(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 1, o.y + 3)]; [p lineToPoint:NSMakePoint(o.x + 5, o.y + 3)];
    [p lineToPoint:NSMakePoint(o.x + 6.5, o.y + 5)]; [p lineToPoint:NSMakePoint(o.x + 12, o.y + 5)];
    [p lineToPoint:NSMakePoint(o.x + 12, o.y + 11)]; [p lineToPoint:NSMakePoint(o.x + 1, o.y + 11)];
    [p closePath]; p.lineWidth = 1.3; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_trash(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 1.5, o.y + 3)]; [p lineToPoint:NSMakePoint(o.x + 10.5, o.y + 3)];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 3)]; [p lineToPoint:NSMakePoint(o.x + 3.5, o.y + 11)];
    [p lineToPoint:NSMakePoint(o.x + 8.5, o.y + 11)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 3)];
    [p moveToPoint:NSMakePoint(o.x + 4.5, o.y + 1.5)]; [p lineToPoint:NSMakePoint(o.x + 7.5, o.y + 1.5)];
    p.lineWidth = 1.3; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_pencil(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 2, o.y + 10.5)];
    [p lineToPoint:NSMakePoint(o.x + 9.5, o.y + 2.5)];
    [p lineToPoint:NSMakePoint(o.x + 11.5, o.y + 4.5)];
    [p lineToPoint:NSMakePoint(o.x + 4, o.y + 12)];
    [p closePath]; p.lineWidth = 1.2; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_settings(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *outer = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 2, o.y + 2, 14, 14)];
    outer.lineWidth = 1.6; [outer stroke];
    NSBezierPath *inner = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 6, o.y + 6, 6, 6)];
    inner.lineWidth = 1.5; [inner stroke];
}

void dd_icon_terminal(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *box = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 1.5, o.y + 2.5, 15, 13) xRadius:2 yRadius:2];
    box.lineWidth = 1.4; [box stroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 4.5, o.y + 6.5)]; [p lineToPoint:NSMakePoint(o.x + 7.5, o.y + 9)]; [p lineToPoint:NSMakePoint(o.x + 4.5, o.y + 11.5)];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 11.5)]; [p lineToPoint:NSMakePoint(o.x + 13, o.y + 11.5)];
    p.lineWidth = 1.4; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_warning(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 2)];
    [p lineToPoint:NSMakePoint(o.x + 16, o.y + 15)];
    [p lineToPoint:NSMakePoint(o.x + 2, o.y + 15)];
    [p closePath]; p.lineWidth = 1.5; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
    NSBezierPath *l = [NSBezierPath bezierPath];
    [l moveToPoint:NSMakePoint(o.x + 9, o.y + 7)]; [l lineToPoint:NSMakePoint(o.x + 9, o.y + 11)];
    [l moveToPoint:NSMakePoint(o.x + 9, o.y + 13)]; [l lineToPoint:NSMakePoint(o.x + 9, o.y + 13.5)];
    l.lineWidth = 1.5; l.lineCapStyle = NSLineCapStyleRound; [l stroke];
}

void dd_icon_check(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 9.5)];
    [p lineToPoint:NSMakePoint(o.x + 7, o.y + 13.5)];
    [p lineToPoint:NSMakePoint(o.x + 15, o.y + 5)];
    p.lineWidth = 1.9; p.lineCapStyle = NSLineCapStyleRound; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_close(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 4, o.y + 4)]; [p lineToPoint:NSMakePoint(o.x + 14, o.y + 14)];
    [p moveToPoint:NSMakePoint(o.x + 14, o.y + 4)]; [p lineToPoint:NSMakePoint(o.x + 4, o.y + 14)];
    p.lineWidth = 1.7; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_refresh(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *arc = [NSBezierPath bezierPath];
    [arc appendBezierPathWithArcWithCenter:NSMakePoint(o.x + 9, o.y + 9) radius:6 startAngle:20 endAngle:310 clockwise:NO];
    arc.lineWidth = 1.5; arc.lineCapStyle = NSLineCapStyleRound; [arc stroke];
}

void dd_icon_home(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 2, o.y + 9)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 2.5)]; [p lineToPoint:NSMakePoint(o.x + 16, o.y + 9)];
    [p moveToPoint:NSMakePoint(o.x + 4, o.y + 9)]; [p lineToPoint:NSMakePoint(o.x + 4, o.y + 15.5)]; [p lineToPoint:NSMakePoint(o.x + 14, o.y + 15.5)]; [p lineToPoint:NSMakePoint(o.x + 14, o.y + 9)];
    p.lineWidth = 1.4; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_star(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 2)];
    [p lineToPoint:NSMakePoint(o.x + 11.2, o.y + 6.8)]; [p lineToPoint:NSMakePoint(o.x + 16.5, o.y + 7.4)];
    [p lineToPoint:NSMakePoint(o.x + 12.6, o.y + 11)]; [p lineToPoint:NSMakePoint(o.x + 13.7, o.y + 16)];
    [p lineToPoint:NSMakePoint(o.x + 9, o.y + 13.4)]; [p lineToPoint:NSMakePoint(o.x + 4.3, o.y + 16)];
    [p lineToPoint:NSMakePoint(o.x + 5.4, o.y + 11)]; [p lineToPoint:NSMakePoint(o.x + 1.5, o.y + 7.4)];
    [p lineToPoint:NSMakePoint(o.x + 6.8, o.y + 6.8)]; [p closePath];
    p.lineWidth = 1.3; p.lineJoinStyle = NSLineJoinStyleRound; [p stroke];
}

void dd_icon_heart(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 15)];
    [p curveToPoint:NSMakePoint(o.x + 2, o.y + 7) controlPoint1:NSMakePoint(o.x + 4, o.y + 12) controlPoint2:NSMakePoint(o.x + 2, o.y + 9.5)];
    [p curveToPoint:NSMakePoint(o.x + 9, o.y + 5.5) controlPoint1:NSMakePoint(o.x + 2, o.y + 2.5) controlPoint2:NSMakePoint(o.x + 7.5, o.y + 2.5)];
    [p curveToPoint:NSMakePoint(o.x + 16, o.y + 7) controlPoint1:NSMakePoint(o.x + 10.5, o.y + 2.5) controlPoint2:NSMakePoint(o.x + 16, o.y + 2.5)];
    [p curveToPoint:NSMakePoint(o.x + 9, o.y + 15) controlPoint1:NSMakePoint(o.x + 16, o.y + 9.5) controlPoint2:NSMakePoint(o.x + 14, o.y + 12)];
    p.lineWidth = 1.4; [p stroke];
}

void dd_icon_lock(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *b = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 3, o.y + 8, 12, 8) xRadius:2 yRadius:2];
    b.lineWidth = 1.4; [b stroke];
    NSBezierPath *sh = [NSBezierPath bezierPath];
    [sh appendBezierPathWithArcWithCenter:NSMakePoint(o.x + 9, o.y + 8) radius:3.5 startAngle:0 endAngle:180 clockwise:NO];
    sh.lineWidth = 1.4; [sh stroke];
}

void dd_icon_unlock(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *b = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 3, o.y + 8, 12, 8) xRadius:2 yRadius:2];
    b.lineWidth = 1.4; [b stroke];
    NSBezierPath *sh = [NSBezierPath bezierPath];
    [sh appendBezierPathWithArcWithCenter:NSMakePoint(o.x + 10.5, o.y + 6.5) radius:3.5 startAngle:20 endAngle:180 clockwise:NO];
    sh.lineWidth = 1.4; [sh stroke];
}

void dd_icon_bell(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 4, o.y + 13)]; [p lineToPoint:NSMakePoint(o.x + 14, o.y + 13)];
    [p moveToPoint:NSMakePoint(o.x + 5, o.y + 13)]; [p curveToPoint:NSMakePoint(o.x + 9, o.y + 3) controlPoint1:NSMakePoint(o.x + 5, o.y + 6) controlPoint2:NSMakePoint(o.x + 6.5, o.y + 3)];
    [p curveToPoint:NSMakePoint(o.x + 13, o.y + 13) controlPoint1:NSMakePoint(o.x + 11.5, o.y + 3) controlPoint2:NSMakePoint(o.x + 13, o.y + 6)];
    p.lineWidth = 1.4; [p stroke];
}

void dd_icon_download(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 2.5)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 12)];
    [p moveToPoint:NSMakePoint(o.x + 5.5, o.y + 8.5)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 12)]; [p lineToPoint:NSMakePoint(o.x + 12.5, o.y + 8.5)];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 15)]; [p lineToPoint:NSMakePoint(o.x + 15, o.y + 15)];
    p.lineWidth = 1.5; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_upload(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 9, o.y + 12.5)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 3)];
    [p moveToPoint:NSMakePoint(o.x + 5.5, o.y + 6.5)]; [p lineToPoint:NSMakePoint(o.x + 9, o.y + 3)]; [p lineToPoint:NSMakePoint(o.x + 12.5, o.y + 6.5)];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 15)]; [p lineToPoint:NSMakePoint(o.x + 15, o.y + 15)];
    p.lineWidth = 1.5; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_icon_copy(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *b1 = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 6, o.y + 2, 9, 11) xRadius:1.5 yRadius:1.5]; b1.lineWidth = 1.3; [b1 stroke];
    NSBezierPath *b2 = [NSBezierPath bezierPathWithRoundedRect:NSMakeRect(o.x + 3, o.y + 5, 9, 11) xRadius:1.5 yRadius:1.5]; b2.lineWidth = 1.3; [b2 stroke];
}

void dd_icon_menu(NSPoint o, NSColor *c) {
    [c setStroke];
    NSBezierPath *p = [NSBezierPath bezierPath];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 5)]; [p lineToPoint:NSMakePoint(o.x + 15, o.y + 5)];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 9)]; [p lineToPoint:NSMakePoint(o.x + 15, o.y + 9)];
    [p moveToPoint:NSMakePoint(o.x + 3, o.y + 13)]; [p lineToPoint:NSMakePoint(o.x + 15, o.y + 13)];
    p.lineWidth = 1.6; p.lineCapStyle = NSLineCapStyleRound; [p stroke];
}

void dd_draw_checkbox(NSPoint o, BOOL checked, NSString *label) {
    NSRect box = NSMakeRect(o.x, o.y, 16, 16);
    dd_draw_rounded_box(box, 4, checked ? dd_color_rgb(0x007ACC) : dd_color_rgb(0x1B1B1D), checked ? nil : dd_color_rgb(0x55555A));
    if (checked) {
        [[NSColor whiteColor] setStroke];
        NSBezierPath *ck = [NSBezierPath bezierPath];
        [ck moveToPoint:NSMakePoint(o.x + 4, o.y + 8)]; [ck lineToPoint:NSMakePoint(o.x + 7, o.y + 11.5)]; [ck lineToPoint:NSMakePoint(o.x + 12.5, o.y + 5)];
        ck.lineWidth = 1.8; ck.lineCapStyle = NSLineCapStyleRound; [ck stroke];
    }
    if (label) [label drawAtPoint:NSMakePoint(o.x + 24, o.y + 1) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: [NSColor whiteColor]}];
}

void dd_draw_radio(NSPoint o, BOOL selected, NSString *label) {
    NSBezierPath *ring = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x, o.y, 16, 16)];
    [dd_color_rgb(0x1B1B1D) setFill]; [ring fill];
    [(selected ? dd_color_rgb(0x007ACC) : dd_color_rgb(0x55555A)) setStroke]; ring.lineWidth = 1.5; [ring stroke];
    if (selected) {
        [dd_color_rgb(0x007ACC) setFill];
        [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x + 4, o.y + 4, 8, 8)] fill];
    }
    if (label) [label drawAtPoint:NSMakePoint(o.x + 24, o.y + 1) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: [NSColor whiteColor]}];
}

void dd_draw_slider(NSRect r, int32_t pct, NSColor *accent) {
    int32_t c = pct < 0 ? 0 : (pct > 100 ? 100 : pct);
    CGFloat ty = r.origin.y + (r.size.height - 4) / 2;
    dd_draw_rounded_box(NSMakeRect(r.origin.x, ty, r.size.width, 4), 2, dd_color_rgb(0x3E3E42), nil);
    CGFloat fx = r.size.width * (c / 100.0);
    if (fx > 0) dd_draw_rounded_box(NSMakeRect(r.origin.x, ty, fx, 4), 2, accent ?: dd_color_rgb(0x007ACC), nil);
    [[NSColor whiteColor] setFill];
    [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(r.origin.x + fx - 7, r.origin.y + (r.size.height - 14) / 2, 14, 14)] fill];
}

void dd_draw_dropdown(NSRect r, NSString *value, BOOL open) {
    dd_draw_rounded_box(r, 6, dd_color_rgb(0x252526), open ? dd_color_rgb(0x007ACC) : dd_color_rgb(0x45454A));
    if (value) [value drawAtPoint:NSMakePoint(r.origin.x + 10, r.origin.y + (r.size.height - 15) / 2) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: [NSColor whiteColor]}];
    [dd_color_rgb(0xAAAAAA) setStroke];
    NSBezierPath *ch = [NSBezierPath bezierPath];
    CGFloat cx = r.origin.x + r.size.width - 16, cy = r.origin.y + r.size.height / 2;
    [ch moveToPoint:NSMakePoint(cx - 4, cy - 2)]; [ch lineToPoint:NSMakePoint(cx, cy + 2)]; [ch lineToPoint:NSMakePoint(cx + 4, cy - 2)];
    ch.lineWidth = 1.4; ch.lineCapStyle = NSLineCapStyleRound; [ch stroke];
}

void dd_draw_avatar(NSPoint o, CGFloat size, NSString *initials, NSColor *bg) {
    NSBezierPath *circ = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(o.x, o.y, size, size)];
    [(bg ?: dd_color_rgb(0x007ACC)) setFill]; [circ fill];
    if (initials) {
        NSDictionary *a = @{NSFontAttributeName: [NSFont systemFontOfSize:size * 0.38 weight:NSFontWeightBold], NSForegroundColorAttributeName: [NSColor whiteColor]};
        NSSize sz = [initials sizeWithAttributes:a];
        [initials drawAtPoint:NSMakePoint(o.x + (size - sz.width) / 2, o.y + (size - sz.height) / 2) withAttributes:a];
    }
}

void dd_draw_chip(NSPoint o, NSString *text, BOOL active, NSColor *accent) {
    NSDictionary *a = @{NSFontAttributeName: [NSFont systemFontOfSize:11.5 weight:NSFontWeightMedium], NSForegroundColorAttributeName: active ? [NSColor whiteColor] : dd_color_rgb(0xCCCCCC)};
    NSSize sz = [text sizeWithAttributes:a];
    NSRect r = NSMakeRect(o.x, o.y, sz.width + 20, sz.height + 8);
    dd_draw_rounded_box(r, r.size.height / 2, active ? (accent ?: dd_color_rgb(0x007ACC)) : dd_color_rgb(0x2D2D30), active ? nil : dd_color_rgb(0x45454A));
    [text drawAtPoint:NSMakePoint(o.x + 10, o.y + 4) withAttributes:a];
}

void dd_draw_spinner(NSPoint center, CGFloat radius, CGFloat phase, NSColor *color) {
    NSBezierPath *track = [NSBezierPath bezierPathWithOvalInRect:NSMakeRect(center.x - radius, center.y - radius, radius * 2, radius * 2)];
    [dd_color_rgb(0x333337) setStroke]; track.lineWidth = 2.5; [track stroke];
    NSBezierPath *arc = [NSBezierPath bezierPath];
    [arc appendBezierPathWithArcWithCenter:center radius:radius startAngle:phase endAngle:phase + 95 clockwise:NO];
    [(color ?: dd_color_rgb(0x007ACC)) setStroke]; arc.lineWidth = 2.5; arc.lineCapStyle = NSLineCapStyleRound; [arc stroke];
}

void dd_draw_skeleton(NSRect r) {
    dd_draw_rounded_box(r, 6, dd_color_rgb(0x2D2D32), nil);
}

void dd_draw_banner(NSRect r, NSString *text, NSColor *color) {
    NSColor *c = color ?: dd_color_rgb(0x007ACC);
    dd_draw_rounded_box(r, 6, [c colorWithAlphaComponent:0.18], c);
    if (text) [text drawAtPoint:NSMakePoint(r.origin.x + 12, r.origin.y + (r.size.height - 15) / 2) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12 weight:NSFontWeightMedium], NSForegroundColorAttributeName: [NSColor whiteColor]}];
}

void dd_draw_breadcrumb(NSPoint o, NSArray<NSString *> *items) {
    CGFloat x = o.x;
    NSDictionary *a = @{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: dd_color_rgb(0xBBBBBB)};
    NSDictionary *sep = @{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: dd_color_rgb(0x666666)};
    for (NSUInteger i = 0; i < items.count; i++) {
        [items[i] drawAtPoint:NSMakePoint(x, o.y) withAttributes:a];
        x += [items[i] sizeWithAttributes:a].width + 6;
        if (i + 1 < items.count) {
            [@"›" drawAtPoint:NSMakePoint(x, o.y) withAttributes:sep];
            x += 12;
        }
    }
}

void dd_draw_tab_bar(NSRect r, NSArray<NSString *> *titles, NSInteger activeIdx) {
    [dd_color_rgb(0x252526) setFill]; NSRectFill(r);
    CGFloat x = r.origin.x;
    for (NSInteger i = 0; i < (NSInteger)titles.count; i++) {
        BOOL act = (i == activeIdx);
        CGFloat tw = 120;
        [(act ? dd_color_rgb(0x1E1E1E) : dd_color_rgb(0x252526)) setFill];
        NSRectFill(NSMakeRect(x, r.origin.y, tw, r.size.height));
        if (act) { [dd_color_rgb(0x007ACC) setFill]; NSRectFill(NSMakeRect(x, r.origin.y, tw, 2.5)); }
        [titles[(NSUInteger)i] drawAtPoint:NSMakePoint(x + 14, r.origin.y + (r.size.height - 15) / 2) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: act ? [NSColor whiteColor] : dd_color_rgb(0x999999)}];
        x += tw;
    }
}

void dd_draw_stat_card(NSRect r, NSString *label, NSString *value, NSString *delta, NSColor *accent) {
    dd_draw_rounded_box(r, 10, dd_color_rgb(0x252526), dd_color_rgb(0x3A3A3E));
    if (label) [label drawAtPoint:NSMakePoint(r.origin.x + 14, r.origin.y + 12) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:11 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: dd_color_rgb(0x888888)}];
    if (value) [value drawAtPoint:NSMakePoint(r.origin.x + 14, r.origin.y + 30) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:22 weight:NSFontWeightBold], NSForegroundColorAttributeName: [NSColor whiteColor]}];
    if (delta) [delta drawAtPoint:NSMakePoint(r.origin.x + 14, r.origin.y + 62) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:11.5 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: accent ?: dd_color_rgb(0x4EC9B0)}];
}

void dd_draw_stepper(NSPoint o, NSInteger total, NSInteger current, NSColor *accent) {
    for (NSInteger i = 0; i < total; i++) {
        CGFloat x = o.x + i * 32;
        if (i + 1 < total) {
            [(i < current ? (accent ?: dd_color_rgb(0x007ACC)) : dd_color_rgb(0x3E3E42)) setFill];
            NSRectFill(NSMakeRect(x + 14, o.y + 7, 18, 2));
        }
        NSColor *fc = (i <= current) ? (accent ?: dd_color_rgb(0x007ACC)) : dd_color_rgb(0x3E3E42);
        [fc setFill];
        [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x, o.y, 16, 16)] fill];
    }
}

void dd_draw_kbd(NSPoint o, NSString *shortcut) {
    NSDictionary *a = @{NSFontAttributeName: [NSFont fontWithName:@"Menlo" size:10.5] ?: [NSFont systemFontOfSize:10.5], NSForegroundColorAttributeName: dd_color_rgb(0xDDDDDD)};
    NSSize sz = [shortcut sizeWithAttributes:a];
    dd_draw_rounded_box(NSMakeRect(o.x, o.y, sz.width + 12, sz.height + 6), 4, dd_color_rgb(0x2D2D30), dd_color_rgb(0x55555A));
    [shortcut drawAtPoint:NSMakePoint(o.x + 6, o.y + 3) withAttributes:a];
}

void dd_draw_empty_state(NSRect r, NSString *title, NSString *subtitle) {
    dd_draw_rounded_box(r, 10, dd_color_rgb(0x202022), dd_color_rgb(0x353538));
    if (title) {
        NSDictionary *ta = @{NSFontAttributeName: [NSFont systemFontOfSize:14 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: [NSColor whiteColor]};
        NSSize ts = [title sizeWithAttributes:ta];
        [title drawAtPoint:NSMakePoint(r.origin.x + (r.size.width - ts.width) / 2, r.origin.y + r.size.height / 2 - 16) withAttributes:ta];
    }
    if (subtitle) {
        NSDictionary *sa = @{NSFontAttributeName: [NSFont systemFontOfSize:12], NSForegroundColorAttributeName: dd_color_rgb(0x888888)};
        NSSize ss = [subtitle sizeWithAttributes:sa];
        [subtitle drawAtPoint:NSMakePoint(r.origin.x + (r.size.width - ss.width) / 2, r.origin.y + r.size.height / 2 + 6) withAttributes:sa];
    }
}

// Ready-to-use desktop UI components
void dd_draw_button(NSRect r, NSString *label, BOOL primary, BOOL hovered) {
    NSColor *bg = primary
        ? (hovered ? dd_color_rgb(0x1185D8) : dd_color_rgb(0x007ACC))
        : (hovered ? dd_color_rgb(0x3A3D41) : dd_color_rgb(0x2D2D30));
    NSColor *border = primary ? nil : dd_color_rgb(0x45454A);
    dd_draw_rounded_box(r, 6.0, bg, border);
    NSDictionary *attrs = @{NSFontAttributeName: [NSFont systemFontOfSize:12 weight:NSFontWeightSemibold],
                            NSForegroundColorAttributeName: [NSColor whiteColor]};
    NSSize sz = [label sizeWithAttributes:attrs];
    [label drawAtPoint:NSMakePoint(r.origin.x + (r.size.width - sz.width) / 2, r.origin.y + (r.size.height - sz.height) / 2) withAttributes:attrs];
}

void dd_draw_badge(NSPoint origin, NSString *text, NSColor *bg, NSColor *fg) {
    NSDictionary *attrs = @{NSFontAttributeName: [NSFont systemFontOfSize:10.5 weight:NSFontWeightSemibold],
                            NSForegroundColorAttributeName: fg ?: [NSColor whiteColor]};
    NSSize sz = [text sizeWithAttributes:attrs];
    NSRect r = NSMakeRect(origin.x, origin.y, sz.width + 14, sz.height + 6);
    dd_draw_rounded_box(r, r.size.height / 2, bg ?: dd_color_rgb(0x007ACC), nil);
    [text drawAtPoint:NSMakePoint(origin.x + 7, origin.y + 3) withAttributes:attrs];
}

void dd_draw_card(NSRect r, NSString *title, NSString *body) {
    dd_draw_rounded_box(r, 10.0, dd_color_rgb(0x252526), dd_color_rgb(0x3A3A3E));
    if (title) {
        [title drawAtPoint:NSMakePoint(r.origin.x + 14, r.origin.y + 12)
            withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:13 weight:NSFontWeightSemibold],
                             NSForegroundColorAttributeName: [NSColor whiteColor]}];
    }
    if (body) {
        [body drawInRect:NSMakeRect(r.origin.x + 14, r.origin.y + 34, r.size.width - 28, r.size.height - 44)
          withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12 weight:NSFontWeightRegular],
                           NSForegroundColorAttributeName: dd_color_rgb(0xAAAAAA)}];
    }
}

void dd_draw_progress_bar(NSRect r, int32_t pct, NSColor *accent) {
    int32_t c = pct < 0 ? 0 : (pct > 100 ? 100 : pct);
    dd_draw_rounded_box(r, r.size.height / 2, dd_color_rgb(0x333337), nil);
    if (c > 0) {
        CGFloat fw = MAX(r.size.height, r.size.width * (c / 100.0));
        dd_draw_rounded_box(NSMakeRect(r.origin.x, r.origin.y, fw, r.size.height), r.size.height / 2, accent ?: dd_color_rgb(0x007ACC), nil);
    }
}

void dd_draw_toggle_switch(NSPoint o, BOOL isOn, NSColor *accent) {
    NSRect track = NSMakeRect(o.x, o.y, 40, 22);
    dd_draw_rounded_box(track, 11, isOn ? (accent ?: dd_color_rgb(0x007ACC)) : dd_color_rgb(0x3E3E42), nil);
    CGFloat kx = isOn ? (o.x + 20) : (o.x + 2);
    [[NSColor whiteColor] setFill];
    [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(kx, o.y + 2, 18, 18)] fill];
}

void dd_draw_input_box(NSRect r, NSString *text, NSString *placeholder, BOOL focused) {
    dd_draw_rounded_box(r, 6.0, dd_color_rgb(0x1B1B1D), focused ? dd_color_rgb(0x007ACC) : dd_color_rgb(0x3E3E42));
    BOOL hasText = text.length > 0;
    NSString *shown = hasText ? text : (placeholder ?: @"");
    [shown drawAtPoint:NSMakePoint(r.origin.x + 10, r.origin.y + (r.size.height - 15) / 2)
        withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:12],
                         NSForegroundColorAttributeName: hasText ? [NSColor whiteColor] : dd_color_rgb(0x7A7A80)}];
}

void dd_draw_toast(NSRect bounds, NSString *text, NSColor *accent) {
    NSDictionary *attrs = @{NSFontAttributeName: [NSFont systemFontOfSize:12 weight:NSFontWeightMedium],
                            NSForegroundColorAttributeName: [NSColor whiteColor]};
    NSSize sz = [text sizeWithAttributes:attrs];
    CGFloat tw = sz.width + 32, th = 34;
    NSRect r = NSMakeRect(bounds.size.width - tw - 18, bounds.size.height - th - 18, tw, th);
    dd_draw_rounded_box(r, 8.0, dd_color_rgb(0x252526), accent ?: dd_color_rgb(0x007ACC));
    [text drawAtPoint:NSMakePoint(r.origin.x + 16, r.origin.y + 9) withAttributes:attrs];
}

void dd_draw_divider_h(CGFloat x, CGFloat y, CGFloat width, NSColor *color) {
    [(color ?: dd_color_rgb(0x2D2D30)) setFill];
    NSRectFill(NSMakeRect(x, y, width, 1.0));
}

void dd_draw_divider_v(CGFloat x, CGFloat y, CGFloat height, NSColor *color) {
    [(color ?: dd_color_rgb(0x2D2D30)) setFill];
    NSRectFill(NSMakeRect(x, y, 1.0, height));
}

void dd_draw_tooltip(NSPoint o, NSString *text) {
    NSDictionary *attrs = @{NSFontAttributeName: [NSFont systemFontOfSize:11],
                            NSForegroundColorAttributeName: dd_color_rgb(0xEEEEEE)};
    NSSize sz = [text sizeWithAttributes:attrs];
    dd_draw_rounded_box(NSMakeRect(o.x, o.y, sz.width + 18, sz.height + 10), 5.0, dd_color_rgb(0x2D2D30), dd_color_rgb(0x45454A));
    [text drawAtPoint:NSMakePoint(o.x + 9, o.y + 5) withAttributes:attrs];
}

void dd_draw_modal(NSRect bounds, CGFloat w, CGFloat h, NSString *title) {
    [[NSColor colorWithWhite:0 alpha:0.45] setFill];
    NSRectFill(bounds);
    NSRect r = NSMakeRect((bounds.size.width - w) / 2, (bounds.size.height - h) / 2, w, h);
    dd_draw_rounded_box(r, 12.0, dd_color_rgb(0x252526), dd_color_rgb(0x45454A));
    if (title) {
        [title drawAtPoint:NSMakePoint(r.origin.x + 18, r.origin.y + 14)
            withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:14 weight:NSFontWeightSemibold],
                             NSForegroundColorAttributeName: [NSColor whiteColor]}];
    }
}

void dd_alert(NSString *title, NSString *message) {
    NSAlert *a = [NSAlert new];
    a.messageText = title ?: @"Notice";
    a.informativeText = message ?: @"";
    [a runModal];
}

BOOL dd_confirm(NSString *title, NSString *message) {
    NSAlert *a = [NSAlert new];
    a.messageText = title ?: @"Confirm";
    a.informativeText = message ?: @"";
    [a addButtonWithTitle:@"OK"];
    [a addButtonWithTitle:@"Cancel"];
    return ([a runModal] == NSAlertFirstButtonReturn);
}

NSString *dd_prompt(NSString *title, NSString *defaultValue) {
    NSAlert *a = [NSAlert new];
    a.messageText = title ?: @"Input";
    NSTextField *tf = [[NSTextField alloc] initWithFrame:NSMakeRect(0, 0, 260, 24)];
    tf.stringValue = defaultValue ?: @"";
    a.accessoryView = tf;
    [a addButtonWithTitle:@"OK"];
    [a addButtonWithTitle:@"Cancel"];
    return ([a runModal] == NSAlertFirstButtonReturn) ? tf.stringValue : nil;
}

NSString *dd_open_file_dialog(void) {
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    panel.canChooseFiles = YES;
    panel.canChooseDirectories = NO;
    return ([panel runModal] == NSModalResponseOK) ? panel.URL.path : nil;
}

NSString *dd_open_folder_dialog(void) {
    NSOpenPanel *panel = [NSOpenPanel openPanel];
    panel.canChooseFiles = NO;
    panel.canChooseDirectories = YES;
    return ([panel runModal] == NSModalResponseOK) ? panel.URL.path : nil;
}

NSString *dd_save_file_dialog(NSString *defaultName) {
    NSSavePanel *panel = [NSSavePanel savePanel];
    if (defaultName) panel.nameFieldStringValue = defaultName;
    return ([panel runModal] == NSModalResponseOK) ? panel.URL.path : nil;
}

NSString *dd_clipboard_get(void) {
    return [[NSPasteboard generalPasteboard] stringForType:NSPasteboardTypeString];
}

void dd_clipboard_set(NSString *text) {
    if (!text) return;
    [[NSPasteboard generalPasteboard] clearContents];
    [[NSPasteboard generalPasteboard] setString:text forType:NSPasteboardTypeString];
}

NSString *dd_run_shell(NSString *cmd, NSString *cwd) {
    NSTask *task = [NSTask new];
    task.launchPath = @"/bin/sh";
    task.currentDirectoryPath = cwd ?: @"/";
    task.arguments = @[@"-c", cmd];
    NSPipe *pipe = [NSPipe pipe];
    task.standardOutput = pipe;
    task.standardError = pipe;
    @try {
        [task launch];
        NSData *data = [[pipe fileHandleForReading] readDataToEndOfFile];
        [task waitUntilExit];
        return [[NSString alloc] initWithData:data encoding:NSUTF8StringEncoding] ?: @"";
    } @catch (NSException *ex) {
        return [NSString stringWithFormat:@"error: %@\n", ex.reason];
    }
}

@interface DDAppDelegate : NSObject <NSApplicationDelegate>
@property (nonatomic, copy) NSString *title;
@property (nonatomic, assign) CGFloat width;
@property (nonatomic, assign) CGFloat height;
@property (nonatomic, strong) NSView *content;
@property (nonatomic, strong) NSWindow *window;
@end

@implementation DDAppDelegate
- (void)applicationDidFinishLaunching:(NSNotification *)n {
    NSRect frame = NSMakeRect(0, 0, self.width, self.height);
    self.window = [[NSWindow alloc] initWithContentRect:frame
                                              styleMask:(NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable | NSWindowStyleMaskResizable)
                                                backing:NSBackingStoreBuffered
                                                  defer:NO];
    self.window.title = self.title ?: @"DitDesktop App";
    self.window.appearance = [NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    [self.window center];
    if (self.content) {
        self.content.frame = frame;
        self.window.contentView = self.content;
        [self.window makeFirstResponder:self.content];
    }
    [self.window makeKeyAndOrderFront:nil];
    [NSApp activateIgnoringOtherApps:YES];
}
- (BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication *)sender { return YES; }
@end

void dd_run_window_app(NSString *title, CGFloat width, CGFloat height, NSView *contentView) {
    @autoreleasepool {
        NSApplication *app = [NSApplication sharedApplication];
        [app setActivationPolicy:NSApplicationActivationPolicyRegular];
        DDAppDelegate *del = [DDAppDelegate new];
        del.title = title;
        del.width = width;
        del.height = height;
        del.content = contentView;
        app.delegate = del;
        [app run];
    }
}

// --- Cross-platform C-ABI implementation (dit_desktop_common.h) ---

static DDCallbacks g_dd_mac_cbs;
static NSView *g_dd_mac_view = nil;

@interface DDMacCanvasView : NSView
@end

@implementation DDMacCanvasView
- (BOOL)isFlipped { return YES; }
- (BOOL)acceptsFirstResponder { return YES; }
- (void)drawRect:(NSRect)dirtyRect {
    (void)dirtyRect;
    CGContextRef cg = [[NSGraphicsContext currentContext] CGContext];
    NSRect b = self.bounds;
    if (g_dd_mac_cbs.on_draw && cg) {
        g_dd_mac_cbs.on_draw(cg, (int32_t)b.size.width, (int32_t)b.size.height);
    }
}
- (void)keyDown:(NSEvent *)event {
    if (g_dd_mac_cbs.on_key) {
        NSString *chars = event.charactersIgnoringModifiers;
        int32_t kv = (chars.length > 0) ? (int32_t)[chars characterAtIndex:0] : (int32_t)event.keyCode;
        NSEventModifierFlags f = event.modifierFlags;
        int32_t mods = 0;
        if (f & NSEventModifierFlagShift) mods |= 0x01;
        if ((f & NSEventModifierFlagControl) || (f & NSEventModifierFlagCommand)) mods |= 0x04;
        g_dd_mac_cbs.on_key(kv, mods);
    }
}
- (void)mouseDown:(NSEvent *)event {
    if (g_dd_mac_cbs.on_mouse_down) {
        NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
        g_dd_mac_cbs.on_mouse_down((int32_t)p.x, (int32_t)p.y, 1);
    }
}
- (void)otherMouseDown:(NSEvent *)event {
    if (g_dd_mac_cbs.on_mouse_down) {
        NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
        g_dd_mac_cbs.on_mouse_down((int32_t)p.x, (int32_t)p.y, 2);
    }
}
- (void)rightMouseDown:(NSEvent *)event {
    if (g_dd_mac_cbs.on_mouse_down) {
        NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
        g_dd_mac_cbs.on_mouse_down((int32_t)p.x, (int32_t)p.y, 3);
    }
}
- (void)mouseMoved:(NSEvent *)event {
    if (g_dd_mac_cbs.on_mouse_move) {
        NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
        g_dd_mac_cbs.on_mouse_move((int32_t)p.x, (int32_t)p.y, 0);
    }
}
- (void)scrollWheel:(NSEvent *)event {
    if (g_dd_mac_cbs.on_scroll) {
        g_dd_mac_cbs.on_scroll((int32_t)event.scrollingDeltaX, (int32_t)event.scrollingDeltaY);
    }
}
- (void)setFrameSize:(NSSize)newSize {
    [super setFrameSize:newSize];
    if (g_dd_mac_cbs.on_resize) {
        g_dd_mac_cbs.on_resize((int32_t)newSize.width, (int32_t)newSize.height);
    }
}
@end

int dd_platform_run_app(const char *title, int32_t width, int32_t height, const DDCallbacks *cbs) {
    memset(&g_dd_mac_cbs, 0, sizeof(g_dd_mac_cbs));
    if (cbs) g_dd_mac_cbs = *cbs;
    NSString *nsTitle = title ? [NSString stringWithUTF8String:title] : @"DitDesktop";
    CGFloat w = width > 0 ? (CGFloat)width : 1080.0;
    CGFloat h = height > 0 ? (CGFloat)height : 680.0;
    DDMacCanvasView *view = [[DDMacCanvasView alloc] initWithFrame:NSMakeRect(0, 0, w, h)];
    g_dd_mac_view = view;
    dd_run_window_app(nsTitle, w, h, view);
    g_dd_mac_view = nil;
    return 0;
}

int dd_platform_run_window(const char *title, int32_t width, int32_t height, DDDrawCallback draw_cb) {
    DDCallbacks cbs;
    memset(&cbs, 0, sizeof(cbs));
    cbs.on_draw = draw_cb;
    return dd_platform_run_app(title, width, height, &cbs);
}

void dd_platform_request_redraw(void) {
    if (g_dd_mac_view) {
        [g_dd_mac_view setNeedsDisplay:YES];
    }
}

int dd_blit_rgb24(void *ctx, const uint8_t *rgb24, int32_t width, int32_t height) {
    if (!ctx || !rgb24 || width <= 0 || height <= 0) return -1;
    CGContextRef cg = (CGContextRef)ctx;
    CGColorSpaceRef cs = CGColorSpaceCreateDeviceRGB();
    size_t size = (size_t)width * (size_t)height * 3;
    CGDataProviderRef prov = CGDataProviderCreateWithData(NULL, rgb24, size, NULL);
    CGImageRef img = CGImageCreate((size_t)width, (size_t)height, 8, 24, (size_t)width * 3, cs,
                                   kCGBitmapByteOrderDefault | kCGImageAlphaNone, prov, NULL, false, kCGRenderingIntentDefault);
    if (img) {
        CGContextSaveGState(cg);
        CGContextTranslateCTM(cg, 0, (CGFloat)height);
        CGContextScaleCTM(cg, 1.0, -1.0);
        CGContextDrawImage(cg, CGRectMake(0, 0, (CGFloat)width, (CGFloat)height), img);
        CGContextRestoreGState(cg);
        CGImageRelease(img);
    }
    CGDataProviderRelease(prov);
    CGColorSpaceRelease(cs);
    return img ? 0 : -1;
}

int dd_platform_clipboard_set(const char *text) {
    if (!text) return -1;
    NSPasteboard *pb = [NSPasteboard generalPasteboard];
    [pb clearContents];
    return [pb setString:[NSString stringWithUTF8String:text] forType:NSPasteboardTypeString] ? 0 : -1;
}

int dd_platform_clipboard_get(char *out, int out_cap) {
    if (!out || out_cap <= 0) return -1;
    NSString *s = [[NSPasteboard generalPasteboard] stringForType:NSPasteboardTypeString];
    if (!s) return -1;
    const char *utf8 = [s UTF8String];
    if (!utf8) return -1;
    strncpy(out, utf8, (size_t)(out_cap - 1));
    out[out_cap - 1] = '\0';
    return 0;
}

int dd_platform_run_shell(const char *cmd, char *out, int out_cap) {
    if (!cmd || !out || out_cap <= 0) return -1;
    NSString *res = dd_run_shell([NSString stringWithUTF8String:cmd], nil);
    const char *utf8 = [res UTF8String];
    if (!utf8) { out[0] = '\0'; return 0; }
    strncpy(out, utf8, (size_t)(out_cap - 1));
    out[out_cap - 1] = '\0';
    return 0;
}

// DitDesktop / examples/gallery.m
// Interactive component gallery showcasing ready-to-use DitDesktop widgets & 18 vector icons.

#import "../include/dit_desktop.h"

extern int32_t dit_f10(int32_t w, int32_t h, int32_t tbh);
extern int32_t dit_f32(int32_t initial);
extern int32_t dit_f33(int32_t t);
extern int32_t dit_f34(int32_t t);
extern int32_t dit_f37(int32_t val, int32_t maxV);
extern int32_t dit_f40(int32_t mode);
extern int32_t dit_f46(int32_t mode);
extern int32_t dit_f50(int32_t cap);
extern int32_t dit_f53(int32_t q, int32_t code);
extern int32_t dit_f51(int32_t q);

@interface GalleryView : NSView
@property (nonatomic, assign) int32_t toggleA;
@property (nonatomic, assign) int32_t toggleB;
@property (nonatomic, assign) int32_t evQ;
@property (nonatomic, assign) int32_t progress;
@property (nonatomic, assign) BOOL showToast;
@end

@implementation GalleryView
- (BOOL)isFlipped { return YES; }

- (instancetype)initWithFrame:(NSRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        _toggleA = dit_f32(1);
        _toggleB = dit_f32(0);
        _evQ = dit_f50(16);
        _progress = 68;
        _showToast = YES;
    }
    return self;
}

- (void)mouseDown:(NSEvent *)event {
    NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
    if (NSPointInRect(p, NSMakeRect(42, 160, 44, 24))) { dit_f34(self.toggleA); dit_f53(self.evQ, 1); }
    else if (NSPointInRect(p, NSMakeRect(102, 160, 44, 24))) { dit_f34(self.toggleB); dit_f53(self.evQ, 2); }
    else if (NSPointInRect(p, NSMakeRect(42, 108, 120, 32))) {
        self.progress = (self.progress + 10) % 110;
        dit_f53(self.evQ, 3);
    } else if (NSPointInRect(p, NSMakeRect(174, 108, 120, 32))) {
        self.showToast = !self.showToast;
    }
    [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirtyRect {
    [dd_color_rgb(dit_f40(0)) setFill];
    NSRectFill(self.bounds);
    NSColor *accent = dd_color_rgb(dit_f46(0));

    [@"DitDesktop Component Gallery" drawAtPoint:NSMakePoint(42, 26)
                                  withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:20 weight:NSFontWeightBold],
                                                   NSForegroundColorAttributeName: [NSColor whiteColor]}];
    dd_draw_badge(NSMakePoint(334, 28), @"Pure Dit Engine", dd_color_rgb(0x1E3D3A), dd_color_rgb(0x4EC9B0));
    dd_draw_divider_h(42, 66, self.bounds.size.width - 84, dd_color_rgb(0x333338));

    // Buttons & Badges
    [@"BUTTONS & TOGGLES" drawAtPoint:NSMakePoint(42, 82) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:11 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: dd_color_rgb(0x888888)}];
    dd_draw_button(NSMakeRect(42, 108, 120, 32), @"+10% Progress", YES, NO);
    dd_draw_button(NSMakeRect(174, 108, 120, 32), @"Toggle Toast", NO, NO);
    dd_draw_toggle_switch(NSMakePoint(42, 160), dit_f33(self.toggleA) != 0, accent);
    dd_draw_toggle_switch(NSMakePoint(102, 160), dit_f33(self.toggleB) != 0, dd_color_rgb(0x4EC9B0));
    dd_draw_badge(NSMakePoint(164, 160), @"Beta", accent, [NSColor whiteColor]);
    dd_draw_badge(NSMakePoint(216, 160), @"Warning", dd_color_rgb(0x5A4518), dd_color_rgb(0xDCDCAA));
    dd_draw_badge(NSMakePoint(286, 160), @"Error", dd_color_rgb(0x4F2022), dd_color_rgb(0xF48771));

    // Cards, Input, Progress
    dd_draw_card(NSMakeRect(42, 206, 320, 118), @"Progress & Input", @"Click '+10% Progress' or toggle switches above to push events into the pure-Dit ring buffer.");
    dd_draw_progress_bar(NSMakeRect(56, 268, 290, 8), dit_f37(self.progress, 100), accent);
    dd_draw_input_box(NSMakeRect(56, 286, 290, 26), @"", @"Search components...", YES);

    dd_draw_card(NSMakeRect(382, 206, 336, 118), @"Pure-Dit Event Queue", [NSString stringWithFormat:@"Events pushed: %d\nProgress value: %d%%\nState powered by dit_f10..dit_f55.", dit_f51(self.evQ), self.progress]);

    // All 18 crisp NSBezierPath vector icons
    [@"18 VECTOR ICONS (NSBezierPath)" drawAtPoint:NSMakePoint(42, 348) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:11 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: dd_color_rgb(0x888888)}];
    NSColor *ic = dd_color_rgb(0xDCDCDC);
    CGFloat ix = 42, iy = 376, step = 36;
    dd_icon_files(NSMakePoint(ix + step*0, iy), ic);
    dd_icon_search(NSMakePoint(ix + step*1, iy), ic);
    dd_icon_git(NSMakePoint(ix + step*2, iy), ic);
    dd_icon_extensions(NSMakePoint(ix + step*3, iy), ic);
    dd_icon_bolt(NSMakePoint(ix + step*4, iy), ic);
    dd_icon_palette(NSMakePoint(ix + step*5, iy), ic);
    dd_icon_theme(NSMakePoint(ix + step*6, iy), ic);
    dd_icon_play(NSMakePoint(ix + step*7, iy), dd_color_rgb(0x4EC9B0));
    dd_icon_plus(NSMakePoint(ix + step*8, iy), ic);
    dd_icon_folder(NSMakePoint(ix + step*9, iy), ic);
    dd_icon_trash(NSMakePoint(ix + step*10, iy), dd_color_rgb(0xF48771));
    dd_icon_pencil(NSMakePoint(ix + step*11, iy), ic);
    dd_icon_settings(NSMakePoint(ix + step*12, iy), ic);
    dd_icon_terminal(NSMakePoint(ix + step*13, iy), ic);
    dd_icon_warning(NSMakePoint(ix + step*14, iy), dd_color_rgb(0xDCDCAA));
    dd_icon_check(NSMakePoint(ix + step*15, iy), dd_color_rgb(0x89D185));
    dd_icon_close(NSMakePoint(ix + step*16, iy), ic);
    dd_icon_refresh(NSMakePoint(ix + step*17, iy), ic);

    dd_draw_tooltip(NSMakePoint(42, 418), @"Tooltip: zero Electron, zero JS, 100% native ARM64!");
    if (self.showToast) {
        dd_draw_toast(self.bounds, @"DitDesktop v0.2.0 ready!", dd_color_rgb(0x4EC9B0));
    }
}
@end

int main(void) {
    GalleryView *v = [[GalleryView alloc] initWithFrame:NSMakeRect(0, 0, 760, 480)];
    dd_run_window_app(@"DitDesktop — Component Gallery", 760, 480, v);
    return 0;
}

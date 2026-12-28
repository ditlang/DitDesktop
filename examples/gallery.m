// DitDesktop / examples/gallery.m
// Interactive component gallery showcasing ALL DitDesktop widgets & all 28 vector icons.

#import "../include/dit_desktop.h"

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
@property (nonatomic, assign) BOOL checkedA;
@property (nonatomic, assign) NSInteger radioSel;
@property (nonatomic, assign) NSInteger activeTab;
@property (nonatomic, assign) NSInteger chipSel;
@property (nonatomic, assign) BOOL dropdownOpen;
@property (nonatomic, assign) NSInteger stepIdx;
@property (nonatomic, assign) CGFloat spinPhase;
@property (nonatomic, strong) NSTimer *animTimer;
@end

@implementation GalleryView
- (BOOL)isFlipped { return YES; }

- (instancetype)initWithFrame:(NSRect)frame {
    self = [super initWithFrame:frame];
    if (self) {
        _toggleA = dit_f32(1);
        _toggleB = dit_f32(0);
        _evQ = dit_f50(32);
        _progress = 68;
        _showToast = YES;
        _checkedA = YES;
        _radioSel = 0;
        _activeTab = 0;
        _chipSel = 0;
        _dropdownOpen = NO;
        _stepIdx = 2;
        _spinPhase = 0;
        _animTimer = [NSTimer scheduledTimerWithTimeInterval:0.04 repeats:YES block:^(NSTimer * _Nonnull t) {
            self.spinPhase += 12;
            [self setNeedsDisplay:YES];
        }];
    }
    return self;
}

- (void)mouseDown:(NSEvent *)event {
    NSPoint p = [self convertPoint:event.locationInWindow fromView:nil];
    if (NSPointInRect(p, NSMakeRect(32, 8, 360, 32))) {
        self.activeTab = MAX(0, MIN(2, (NSInteger)((p.x - 32) / 120)));
    } else if (NSPointInRect(p, NSMakeRect(32, 134, 120, 32))) {
        self.progress = (self.progress + 10) % 110;
        dit_f53(self.evQ, 1);
    } else if (NSPointInRect(p, NSMakeRect(162, 134, 120, 32))) {
        self.showToast = !self.showToast;
        dit_f53(self.evQ, 2);
    } else if (NSPointInRect(p, NSMakeRect(32, 180, 44, 24))) {
        dit_f34(self.toggleA); dit_f53(self.evQ, 3);
    } else if (NSPointInRect(p, NSMakeRect(86, 180, 44, 24))) {
        dit_f34(self.toggleB); dit_f53(self.evQ, 4);
    } else if (NSPointInRect(p, NSMakeRect(32, 224, 140, 20))) {
        self.checkedA = !self.checkedA;
    } else if (NSPointInRect(p, NSMakeRect(190, 224, 90, 20))) {
        self.radioSel = 0;
    } else if (NSPointInRect(p, NSMakeRect(280, 224, 90, 20))) {
        self.radioSel = 1;
    } else if (NSPointInRect(p, NSMakeRect(32, 260, 220, 26))) {
        self.dropdownOpen = !self.dropdownOpen;
    } else if (NSPointInRect(p, NSMakeRect(272, 260, 220, 22))) {
        self.progress = MAX(0, MIN(100, (int32_t)(((p.x - 272) / 220.0) * 100.0)));
    } else if (NSPointInRect(p, NSMakeRect(516, 260, 160, 24))) {
        self.stepIdx = (self.stepIdx + 1) % 4;
    } else if (NSPointInRect(p, NSMakeRect(32, 304, 260, 28))) {
        self.chipSel = MAX(0, MIN(2, (NSInteger)((p.x - 32) / 86)));
    }
    [self setNeedsDisplay:YES];
}

- (void)drawRect:(NSRect)dirtyRect {
    [dd_color_rgb(dit_f40(0)) setFill];
    NSRectFill(self.bounds);
    NSColor *accent = dd_color_rgb(dit_f46(0));

    // Top Tab Bar + Breadcrumb
    dd_draw_tab_bar(NSMakeRect(0, 0, self.bounds.size.width, 36), @[@"Components", @"Forms", @"Icons"], self.activeTab);
    dd_draw_divider_h(0, 36, self.bounds.size.width, dd_color_rgb(0x333338));
    dd_draw_breadcrumb(NSMakePoint(32, 48), @[@"DitDesktop", @"v0.3.0", @"Component Gallery"]);
    dd_draw_avatar(NSMakePoint(self.bounds.size.width - 70, 42), 30, @"DD", accent);
    dd_draw_badge(NSMakePoint(self.bounds.size.width - 196, 46), @"119 Dit Fns", dd_color_rgb(0x1E3D3A), dd_color_rgb(0x4EC9B0));

    // Banner
    dd_draw_banner(NSMakeRect(32, 82, self.bounds.size.width - 64, 34), @"All 26 ready-to-use native components + 28 crisp NSBezierPath vector icons + 119 pure-Dit functions.", accent);

    // Row 1: Buttons, Toggles, Badges, Kbd shortcuts
    dd_draw_button(NSMakeRect(32, 134, 120, 32), @"+10% Progress", YES, NO);
    dd_draw_button(NSMakeRect(162, 134, 120, 32), @"Toggle Toast", NO, NO);
    dd_draw_toggle_switch(NSMakePoint(32, 180), dit_f33(self.toggleA) != 0, accent);
    dd_draw_toggle_switch(NSMakePoint(86, 180), dit_f33(self.toggleB) != 0, dd_color_rgb(0x4EC9B0));
    dd_draw_badge(NSMakePoint(148, 180), @"Beta", accent, [NSColor whiteColor]);
    dd_draw_badge(NSMakePoint(200, 180), @"Warning", dd_color_rgb(0x5A4518), dd_color_rgb(0xDCDCAA));
    dd_draw_badge(NSMakePoint(270, 180), @"Error", dd_color_rgb(0x4F2022), dd_color_rgb(0xF48771));
    dd_draw_kbd(NSMakePoint(334, 180), @"Cmd+Shift+P");
    dd_draw_kbd(NSMakePoint(426, 180), @"F12");
    dd_draw_kbd(NSMakePoint(468, 180), @"Opt+D");

    // Row 2: Checkbox, Radio, Dropdown, Slider, Stepper, Chips, Spinner
    dd_draw_checkbox(NSMakePoint(32, 224), self.checkedA, @"Auto-Save");
    dd_draw_radio(NSMakePoint(190, 224), self.radioSel == 0, @"Dark+");
    dd_draw_radio(NSMakePoint(280, 224), self.radioSel == 1, @"Light+");
    dd_draw_spinner(NSMakePoint(400, 232), 10, self.spinPhase, dd_color_rgb(0x4EC9B0));
    dd_draw_tooltip(NSMakePoint(424, 219), @"Live animated spinner (pure CoreGraphics)");

    dd_draw_dropdown(NSMakeRect(32, 258, 220, 28), self.dropdownOpen ? @"Open — macOS AppKit" : @"macOS AppKit", self.dropdownOpen);
    dd_draw_slider(NSMakeRect(272, 260, 220, 22), self.progress, accent);
    dd_draw_stepper(NSMakePoint(516, 263), 4, self.stepIdx, dd_color_rgb(0x4EC9B0));

    dd_draw_chip(NSMakePoint(32, 304), @"All", self.chipSel == 0, accent);
    dd_draw_chip(NSMakePoint(84, 304), @"Pure Dit", self.chipSel == 1, accent);
    dd_draw_chip(NSMakePoint(170, 304), @"macOS", self.chipSel == 2, accent);

    // Row 3: Stat Cards + Progress Card + Empty State + Skeleton
    dd_draw_stat_card(NSMakeRect(32, 348, 200, 92), @"PURE-DIT FUNCTIONS", @"119", @"+80 in v0.3", dd_color_rgb(0x4EC9B0));
    dd_draw_stat_card(NSMakeRect(248, 348, 200, 92), @"VECTOR ICONS", @"28", @"NSBezierPath crisp", dd_color_rgb(0x4FC1FF));
    dd_draw_stat_card(NSMakeRect(464, 348, 200, 92), @"EVENT QUEUE", [NSString stringWithFormat:@"%d", dit_f51(self.evQ)], @"ring-buffer live", dd_color_rgb(0xDCDCAA));
    dd_draw_card(NSMakeRect(680, 348, 268, 92), @"Progress & Input", @"");
    dd_draw_progress_bar(NSMakeRect(694, 384, 240, 8), dit_f37(self.progress, 100), accent);
    dd_draw_input_box(NSMakeRect(694, 402, 240, 26), @"", @"Type here...", YES);

    // Row 4: Skeleton & Empty State
    dd_draw_card(NSMakeRect(32, 456, 420, 86), @"Skeleton Loaders", @"");
    dd_draw_skeleton(NSMakeRect(46, 492, 160, 12));
    dd_draw_skeleton(NSMakeRect(46, 512, 280, 12));
    dd_draw_skeleton(NSMakeRect(340, 492, 92, 32));
    dd_draw_empty_state(NSMakeRect(468, 456, 480, 86), @"Empty State Component", @"Drop a file here or click + to create a new Dit project.");

    // Row 5: All 28 crisp NSBezierPath vector icons
    [@"ALL 28 VECTOR ICONS (NSBezierPath)" drawAtPoint:NSMakePoint(32, 562) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:11 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: dd_color_rgb(0x888888)}];
    NSColor *ic = dd_color_rgb(0xDCDCDC);
    CGFloat ix = 32, iy = 588, step = 32.5;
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
    dd_icon_home(NSMakePoint(ix + step*18, iy), ic);
    dd_icon_star(NSMakePoint(ix + step*19, iy), dd_color_rgb(0xFFD700));
    dd_icon_heart(NSMakePoint(ix + step*20, iy), dd_color_rgb(0xF48771));
    dd_icon_lock(NSMakePoint(ix + step*21, iy), ic);
    dd_icon_unlock(NSMakePoint(ix + step*22, iy), dd_color_rgb(0x4EC9B0));
    dd_icon_bell(NSMakePoint(ix + step*23, iy), ic);
    dd_icon_download(NSMakePoint(ix + step*24, iy), ic);
    dd_icon_upload(NSMakePoint(ix + step*25, iy), ic);
    dd_icon_copy(NSMakePoint(ix + step*26, iy), ic);
    dd_icon_menu(NSMakePoint(ix + step*27, iy), ic);

    if (self.showToast) {
        dd_draw_toast(self.bounds, @"All 26 components & 28 icons live!", dd_color_rgb(0x4EC9B0));
    }
}
@end

int main(void) {
    GalleryView *v = [[GalleryView alloc] initWithFrame:NSMakeRect(0, 0, 980, 660)];
    dd_run_window_app(@"DitDesktop — Full Component Gallery (26 Components · 28 Icons · 119 Dit Fns)", 980, 660, v);
    return 0;
}

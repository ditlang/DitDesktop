// DitDesktop / examples/hello_window.m
// Minimal native macOS desktop window powered by pure-Dit window state + DitDesktop shell.

#import "../include/dit_desktop.h"

extern int32_t dit_f10(int32_t w, int32_t h, int32_t tbh);
extern int32_t dit_f11(int32_t win);
extern int32_t dit_f12(int32_t win);

@interface HelloView : NSView
@property (nonatomic, assign) int32_t win;
@end

@implementation HelloView
- (BOOL)isFlipped { return YES; }
- (void)drawRect:(NSRect)dirtyRect {
    [dd_color_rgb(0x1E1E1E) setFill];
    NSRectFill(self.bounds);
    dd_draw_rounded_box(NSMakeRect(40, 40, self.bounds.size.width - 80, self.bounds.size.height - 80), 12, dd_color_rgb(0x252526), dd_color_rgb(0x3F3F44));
    dd_icon_files(NSMakePoint(72, 76), dd_color_rgb(0x4FC1FF));
    dd_icon_search(NSMakePoint(104, 76), dd_color_rgb(0xDCDCAA));
    dd_icon_git(NSMakePoint(136, 76), dd_color_rgb(0x4EC9B0));
    dd_icon_extensions(NSMakePoint(168, 76), dd_color_rgb(0xC586C0));
    NSString *msg = [NSString stringWithFormat:@"DitDesktop Ready — %dx%d (pure Dit window state)", dit_f11(self.win), dit_f12(self.win)];
    [msg drawAtPoint:NSMakePoint(72, 120) withAttributes:@{NSFontAttributeName: [NSFont systemFontOfSize:16 weight:NSFontWeightSemibold], NSForegroundColorAttributeName: [NSColor whiteColor]}];
}
@end

int main(void) {
    HelloView *v = [[HelloView alloc] initWithFrame:NSMakeRect(0, 0, 640, 360)];
    v.win = dit_f10(640, 360, 28);
    dd_run_window_app(@"DitDesktop — Hello Window", 640, 360, v);
    return 0;
}

// DitDesktop / src/macos/dit_desktop_macos.m
// Reusable native macOS AppKit/Cocoa implementation for DitDesktop.

#import "../include/dit_desktop.h"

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

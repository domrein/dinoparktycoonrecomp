/* video.c - see video.h. */
#include "video.h"
#include "vga_size.h"
#include "settings.h"
#include "wide_wings.h"
#include <stdio.h>
#include <string.h>
#ifndef _WIN32
#include <unistd.h>
#endif

/* VGA DAC channels are 6-bit; replicate the high bits so 63 reaches 255. */
static unsigned char chan8(unsigned char v6) { return (unsigned char)((v6 << 2) | (v6 >> 4)); }

int vga_write_bmp(const char *path, const unsigned char *pixels,
                  int w, int h, const unsigned char *pal6)
{
    int pad = (4 - (w * 3) % 4) % 4;                 /* BMP rows are DWORD-aligned */
    unsigned size = 54 + (unsigned)(w * 3 + pad) * h;
    FILE *f = fopen(path, "wb");
    if (!f) return -1;

    unsigned char hdr[54];
    memset(hdr, 0, sizeof hdr);
    hdr[0] = 'B'; hdr[1] = 'M';
    memcpy(&hdr[2], &size, 4);
    hdr[10] = 54; hdr[14] = 40;
    memcpy(&hdr[18], &w, 4);
    memcpy(&hdr[22], &h, 4);                         /* positive: bottom-up */
    hdr[26] = 1; hdr[28] = 24;
    fwrite(hdr, 1, sizeof hdr, f);

    unsigned char zero[3] = {0, 0, 0};
    for (int y = h - 1; y >= 0; y--) {               /* BMP stores the last row first */
        for (int x = 0; x < w; x++) {
            const unsigned char *c = &pal6[pixels[y * w + x] * 3];
            unsigned char bgr[3] = { chan8(c[2]), chan8(c[1]), chan8(c[0]) };
            fwrite(bgr, 1, 3, f);
        }
        if (pad) fwrite(zero, 1, pad, f);
    }
    fclose(f);
    return 0;
}

#ifdef _WIN32
#include <windows.h>

static HWND g_wnd;
static int  g_w, g_h, g_scale = 3, g_closed;
static int  g_ox, g_oy, g_picw, g_pich;
static struct { BITMAPINFOHEADER h; RGBQUAD pal[256]; } g_dib;

/* Mouse state, in VGA pixels. The window scales the 320x200 screen up, so
 * client coordinates are divided back down before anyone sees them. Updated on
 * the message thread and read by the guest's INT 33h; both are plain int and a
 * torn read would cost one frame of cursor lag, which is not worth a lock. */
static int g_mx, g_my, g_mbtn;

static void note_mouse(LPARAM lp, int btn)
{
    int rx = (short)LOWORD(lp) - g_ox;
    int ry = (short)HIWORD(lp) - g_oy;
    if (g_picw > 0 && g_pich > 0) {
        g_mx = rx * g_w / g_picw;
        g_my = ry * g_h / g_pich;
    }
    if (g_mx < 0) g_mx = 0; else if (g_mx >= g_w) g_mx = g_w - 1;
    if (g_my < 0) g_my = 0; else if (g_my >= g_h) g_my = g_h - 1;
    if (btn >= 0) g_mbtn = btn;
}

void vga_window_mouse(int *x, int *y, int *buttons)
{
    if (x) *x = g_mx;
    if (y) *y = g_my;
    if (buttons) *buttons = g_mbtn;
}

/* Keys, as PC scancodes with 0x80 set on release -- which is exactly what the
 * game's own INT 9 handler expects, and Windows hands us in bits 16..23 of
 * lParam, so no translation table is needed. Extended keys (the arrows) carry
 * their unprefixed scancode there, which is the byte the game wants anyway. */
static uint8_t g_keyq[64];
static int g_keyq_head, g_keyq_tail;

static void push_key(uint8_t sc)
{
    int n = (g_keyq_tail + 1) % (int)(sizeof g_keyq);
    if (n == g_keyq_head) return;                /* full: drop it */
    g_keyq[g_keyq_tail] = sc;
    g_keyq_tail = n;
}

int vga_window_key(void)
{
    if (g_keyq_head == g_keyq_tail) return -1;
    int v = g_keyq[g_keyq_head];
    g_keyq_head = (g_keyq_head + 1) % (int)(sizeof g_keyq);
    return v;
}

static LRESULT CALLBACK wndproc(HWND w, UINT m, WPARAM wp, LPARAM lp)
{
    switch (m) {
        case WM_KEYDOWN: case WM_SYSKEYDOWN:
            push_key((uint8_t)((lp >> 16) & 0x7F));
            return 0;
        case WM_KEYUP: case WM_SYSKEYUP:
            push_key((uint8_t)(((lp >> 16) & 0x7F) | 0x80));
            return 0;
        case WM_MOUSEMOVE:   note_mouse(lp, -1); return 0;
        case WM_LBUTTONDOWN: note_mouse(lp, g_mbtn | 1); SetCapture(w); return 0;
        case WM_LBUTTONUP:   note_mouse(lp, g_mbtn & ~1); ReleaseCapture(); return 0;
        case WM_RBUTTONDOWN: note_mouse(lp, g_mbtn | 2); SetCapture(w); return 0;
        case WM_RBUTTONUP:   note_mouse(lp, g_mbtn & ~2); ReleaseCapture(); return 0;
    }
    if (m == WM_CLOSE || m == WM_DESTROY) {
        g_closed = 1;
        return 0;
    }
    return DefWindowProcA(w, m, wp, lp);
}

int vga_window_open(const char *title, int w, int h)
{
    if (g_wnd) return 1;
    if (g_closed) return 0;                          /* closed once, stay closed */

    WNDCLASSA wc;
    memset(&wc, 0, sizeof wc);
    wc.lpfnWndProc = wndproc;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.hCursor = LoadCursorA(NULL, IDC_ARROW);
    wc.lpszClassName = "DinoParkVGA";
    RegisterClassA(&wc);

    RECT r = { 0, 0, w * g_scale, h * g_scale };
    AdjustWindowRect(&r, WS_OVERLAPPEDWINDOW, FALSE);
    g_wnd = CreateWindowA("DinoParkVGA", title ? title : "DinoPark",
                          WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
                          r.right - r.left, r.bottom - r.top,
                          NULL, NULL, wc.hInstance, NULL);
    if (!g_wnd) return 0;

    g_w = w; g_h = h;
    g_dib.h.biSize = sizeof g_dib.h;
    g_dib.h.biWidth = w;
    g_dib.h.biHeight = -h;                           /* negative: top-down, like VGA */
    g_dib.h.biPlanes = 1;
    g_dib.h.biBitCount = 8;
    g_dib.h.biCompression = BI_RGB;
    g_dib.h.biClrUsed = 256;

    ShowWindow(g_wnd, SW_SHOW);
    UpdateWindow(g_wnd);
    vga_apply_layout();
    return 1;
}

void vga_apply_layout(void)
{
    if (!g_wnd || !g_w || !g_h) return;
    int wide = settings_wide();
    RECT work;
    SystemParametersInfoA(SPI_GETWORKAREA, 0, &work, 0);
    int win_w = g_w * g_scale;
    int win_h = g_h * g_scale;
    int pos_x = (work.left + work.right - win_w) / 2;
    int pos_y = (work.top + work.bottom - win_h) / 2;
    if (wide && work.right > work.left && work.bottom > work.top) {
        win_w = work.right - work.left;
        win_h = work.bottom - work.top;
        pos_x = work.left;
        pos_y = work.top;
    }
    int pw = win_w;
    int ph = pw * g_h / g_w;
    if (ph > win_h) {
        ph = win_h;
        pw = ph * g_w / g_h;
    }
    g_picw = pw;
    g_pich = ph;
    g_ox = (win_w - pw) / 2;
    g_oy = (win_h - ph) / 2;
    RECT frame = {0, 0, win_w, win_h};
    AdjustWindowRect(&frame, (DWORD)GetWindowLongA(g_wnd, GWL_STYLE), FALSE);
    SetWindowPos(g_wnd, NULL, pos_x, pos_y,
                 frame.right - frame.left, frame.bottom - frame.top, SWP_NOZORDER);
    fprintf(stderr, "[wide] %s window %dx%d picture %dx%d at %d,%d\n",
            wide ? "on" : "off", win_w, win_h, pw, ph, g_ox, g_oy);
}

void vga_window_present(const unsigned char *pixels, const unsigned char *pal6)
{
    if (!g_wnd || !vga_window_pump()) return;

    for (int i = 0; i < 256; i++) {
        g_dib.pal[i].rgbRed   = chan8(pal6[i * 3 + 0]);
        g_dib.pal[i].rgbGreen = chan8(pal6[i * 3 + 1]);
        g_dib.pal[i].rgbBlue  = chan8(pal6[i * 3 + 2]);
    }
    /* An 8-bit DIB needs DWORD-aligned rows. 320 divides by 4, and so does every
     * VGA width we present, so the framebuffer can be handed over untouched. */
    HDC dc = GetDC(g_wnd);
    RECT rc;
    GetClientRect(g_wnd, &rc);
    FillRect(dc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    int dw = g_picw > 0 ? g_picw : g_w * g_scale;
    int dh = g_pich > 0 ? g_pich : g_h * g_scale;
    StretchDIBits(dc, g_ox, g_oy, dw, dh, 0, 0, g_w, g_h,
                  pixels, (BITMAPINFO *)&g_dib, DIB_RGB_COLORS, SRCCOPY);
    ReleaseDC(g_wnd, dc);
}

int vga_window_pump(void)
{
    MSG msg;
    while (PeekMessageA(&msg, NULL, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageA(&msg);
    }
    if (g_closed && g_wnd) { DestroyWindow(g_wnd); g_wnd = NULL; }
    return g_wnd != NULL;
}

int  vga_present_width(void) { return g_w > 0 ? g_w : VGA_W; }
void vga_refresh_viewport(void) {}

void vga_window_wait(void)
{
    while (vga_window_pump()) Sleep(16);
}

#else   /* SDL2: macOS and everything else */

#define SDL_MAIN_HANDLED
#include <SDL.h>
#if defined(__APPLE__)
#include <objc/runtime.h>
#include <objc/message.h>
/* SDL_RaiseWindow orders the window inside this process. macOS still leaves
 * the previously active app in front until this process is activated. */
static void mac_activate(void)
{
    Class appcls = objc_getClass("NSApplication");
    SEL shared = sel_registerName("sharedApplication");
    SEL activate = sel_registerName("activateIgnoringOtherApps:");
    id (*msg_cls)(Class, SEL) = (id (*)(Class, SEL))objc_msgSend;
    void (*msg_b)(id, SEL, BOOL) = (void (*)(id, SEL, BOOL))objc_msgSend;
    id app = msg_cls(appcls, shared);
    if (app) msg_b(app, activate, YES);
}
#endif

/* 320x200 VGA pixels are 5:6 on a 4:3 screen, so the window is exactly 5 by 6
 * of those pixels. Nearest-neighbor keeps each one a hard rectangle. */
enum { kScaleX = 5, kScaleY = 6 };

static SDL_Window   *g_win;
static SDL_Renderer *g_ren;
static SDL_Texture  *g_tex;
static int g_w, g_h;
static int g_win_w, g_win_h;
static int g_screen_wide;
static SDL_Rect g_view;
static int g_mx, g_my, g_mbtn;
static uint8_t g_keyq[64];
static int g_keyq_head, g_keyq_tail;
static uint8_t g_rgb[VGA_MAX_W * VGA_H * 3];

/* Target logical VGA width for a window of size (win_w, win_h).
 * Original 320x200 on 4:3 has 5:6 pixel aspect (height = 1.2 * width), so
 * matching the window aspect gives logical_w = 240 * win_w / win_h.
 * Round to a multiple of 8 so CRTC Offset (width >> 3) and Mode X paragraph
 * page alignment are exact. */
static int target_vga_w(int win_w, int win_h)
{
    if (!settings_wide() || (!g_screen_wide && !wide_wings_active()) || win_w <= 0 || win_h <= 0)
        return VGA_MIN_W;
    int w = (240 * win_w + win_h / 2) / win_h;
    w = (w + 4) & ~7;
    if (w < VGA_MIN_W) w = VGA_MIN_W;
    if (w > VGA_MAX_W) w = VGA_MAX_W;
    return w;
}

static int env_win_size(int *out_w, int *out_h)
{
    const char *e = getenv("DINO_WIN_SIZE");
    int w = 0, h = 0;
    if (!e || sscanf(e, "%dx%d", &w, &h) != 2 || w < 320 || h < 200) return 0;
    *out_w = w; *out_h = h;
    return 1;
}

static void update_viewport(int win_w, int win_h, int live_resize)
{
    if (!g_ren || win_w <= 0 || win_h <= 0) return;
    g_win_w = win_w; g_win_h = win_h;
    int new_w = target_vga_w(win_w, win_h);
    if (new_w != g_w || !g_tex) {
        if (g_tex) SDL_DestroyTexture(g_tex);
        g_tex = SDL_CreateTexture(g_ren, SDL_PIXELFORMAT_RGB24,
                                  SDL_TEXTUREACCESS_STREAMING, new_w, g_h);
        g_w = new_w;
    }
    int guest_w = g_screen_wide ? g_w : VGA_MIN_W;
    vga_notify_resize(guest_w, live_resize);
    SDL_RenderSetLogicalSize(g_ren, win_w, win_h);
    int aspect_w = g_w * kScaleX;
    int aspect_h = g_h * kScaleY;
    int pw = win_w;
    int ph = pw * aspect_h / aspect_w;
    if (ph > win_h) {
        ph = win_h;
        pw = ph * aspect_w / aspect_h;
    }
    g_view.x = (win_w - pw) / 2;
    g_view.y = (win_h - ph) / 2;
    g_view.w = pw;
    g_view.h = ph;
}

int vga_is_wide_screen(void) { return g_screen_wide; }

int vga_present_width(void) { return g_w > 0 ? g_w : VGA_W; }

void vga_refresh_viewport(void)
{
    if (g_win && g_ren && g_win_w > 0 && g_win_h > 0) {
        update_viewport(g_win_w, g_win_h, 0);
    }
}

void vga_set_wide_screen(struct CPU *cpu, int allow_wide)
{
    int next = allow_wide ? 1 : 0;
    if (next) wide_wings_clear();
    if (next == g_screen_wide) return;
    g_screen_wide = next;
    if (g_win && g_ren && g_win_w > 0 && g_win_h > 0) {
        update_viewport(g_win_w, g_win_h, 1);
        if (cpu) vga_apply_resize_to_guest(cpu);
        fprintf(stderr, "[wide] screen=%s window %dx%d vga %dx%d picture %dx%d at %d,%d\n",
                g_screen_wide ? "wide" : "art320", g_win_w, g_win_h, g_w, g_h,
                g_view.w, g_view.h, g_view.x, g_view.y);
    }
}

static void push_key(uint8_t sc)
{
    int n = (g_keyq_tail + 1) % (int)(sizeof g_keyq);
    if (n == g_keyq_head) return;
    g_keyq[g_keyq_tail] = sc;
    g_keyq_tail = n;
}

int vga_window_key(void)
{
    if (g_keyq_head == g_keyq_tail) return -1;
    int v = g_keyq[g_keyq_head];
    g_keyq_head = (g_keyq_head + 1) % (int)(sizeof g_keyq);
    return v;
}

/* SDL scancodes are USB. The game's INT 9 handler wants PC set-1 make codes,
 * with bit 0x80 set on release. Arrows use the unprefixed codes. */
static uint8_t pc_set1(SDL_Scancode s)
{
    if (s >= SDL_SCANCODE_A && s <= SDL_SCANCODE_Z) {
        static const uint8_t letter[26] = {
            0x1E,0x30,0x2E,0x20,0x12,0x21,0x22,0x23,0x17,0x24,
            0x25,0x26,0x32,0x31,0x18,0x19,0x10,0x13,0x1F,0x14,
            0x16,0x2F,0x11,0x2D,0x15,0x2C
        };
        return letter[s - SDL_SCANCODE_A];
    }
    if (s >= SDL_SCANCODE_1 && s <= SDL_SCANCODE_9)
        return (uint8_t)(0x02 + (s - SDL_SCANCODE_1));
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F10)
        return (uint8_t)(0x3B + (s - SDL_SCANCODE_F1));
    switch (s) {
        case SDL_SCANCODE_0:            return 0x0B;
        case SDL_SCANCODE_ESCAPE:       return 0x01;
        case SDL_SCANCODE_MINUS:        return 0x0C;
        case SDL_SCANCODE_EQUALS:       return 0x0D;
        case SDL_SCANCODE_BACKSPACE:    return 0x0E;
        case SDL_SCANCODE_TAB:          return 0x0F;
        case SDL_SCANCODE_LEFTBRACKET:  return 0x1A;
        case SDL_SCANCODE_RIGHTBRACKET: return 0x1B;
        case SDL_SCANCODE_RETURN:
        case SDL_SCANCODE_KP_ENTER:     return 0x1C;
        case SDL_SCANCODE_LCTRL:
        case SDL_SCANCODE_RCTRL:        return 0x1D;
        case SDL_SCANCODE_SEMICOLON:    return 0x27;
        case SDL_SCANCODE_APOSTROPHE:   return 0x28;
        case SDL_SCANCODE_GRAVE:        return 0x29;
        case SDL_SCANCODE_LSHIFT:       return 0x2A;
        case SDL_SCANCODE_BACKSLASH:    return 0x2B;
        case SDL_SCANCODE_COMMA:        return 0x33;
        case SDL_SCANCODE_PERIOD:       return 0x34;
        case SDL_SCANCODE_SLASH:        return 0x35;
        case SDL_SCANCODE_RSHIFT:       return 0x36;
        case SDL_SCANCODE_LALT:
        case SDL_SCANCODE_RALT:         return 0x38;
        case SDL_SCANCODE_SPACE:        return 0x39;
        case SDL_SCANCODE_CAPSLOCK:     return 0x3A;
        case SDL_SCANCODE_F11:          return 0x57;
        case SDL_SCANCODE_F12:          return 0x58;
        case SDL_SCANCODE_UP:           return 0x48;
        case SDL_SCANCODE_LEFT:         return 0x4B;
        case SDL_SCANCODE_RIGHT:        return 0x4D;
        case SDL_SCANCODE_DOWN:         return 0x50;
        default:                        return 0;
    }
}

static void note_mouse(int wx, int wy, int btn)
{
    float lx = 0, ly = 0;
    if (!g_ren || g_view.w <= 0 || g_view.h <= 0) return;
    SDL_RenderWindowToLogical(g_ren, wx, wy, &lx, &ly);
    int rx = (int)lx - g_view.x;
    int ry = (int)ly - g_view.y;
    int px = rx * g_w / g_view.w;
    g_my = ry * g_h / g_view.h;
    if (!g_screen_wide && g_w > VGA_MIN_W) {
        int x_off = (g_w - VGA_MIN_W) / 2;
        int xmin = -x_off;
        int xmax = g_w - x_off - 1;
        g_mx = px - x_off;
        if (g_mx < xmin) g_mx = xmin; else if (g_mx > xmax) g_mx = xmax;
    } else {
        g_mx = px;
        if (g_mx < 0) g_mx = 0; else if (g_w && g_mx >= g_w) g_mx = g_w - 1;
    }
    if (g_my < 0) g_my = 0; else if (g_h && g_my >= g_h) g_my = g_h - 1;
    if (btn >= 0) g_mbtn = btn;
}

void vga_window_mouse(int *x, int *y, int *buttons)
{
    if (x) *x = g_mx;
    if (y) *y = g_my;
    if (buttons) *buttons = g_mbtn;
}

int vga_window_open(const char *title, int w, int h)
{
    if (g_win) return 1;
    SDL_SetMainReady();
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "SDL_Init: %s\n", SDL_GetError());
        return 0;
    }
    SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "0");
    int init_w = w * kScaleX, init_h = h * kScaleY;
    if (!env_win_size(&init_w, &init_h) && settings_wide()) {
        init_w = 1280; init_h = 720;
    }
    g_win = SDL_CreateWindow(title ? title : "DinoPark",
                             SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                             init_w, init_h,
                             SDL_WINDOW_RESIZABLE | SDL_WINDOW_ALLOW_HIGHDPI);
    if (!g_win) { fprintf(stderr, "SDL_CreateWindow: %s\n", SDL_GetError()); return 0; }
    g_ren = SDL_CreateRenderer(g_win, -1, SDL_RENDERER_ACCELERATED);
    if (!g_ren) g_ren = SDL_CreateRenderer(g_win, -1, 0);
    if (!g_ren) { fprintf(stderr, "SDL_CreateRenderer: %s\n", SDL_GetError()); return 0; }
    g_w = 0; g_h = h;
    SDL_ShowCursor(SDL_DISABLE);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    vga_apply_layout();
    if (!g_tex) { fprintf(stderr, "SDL_CreateTexture: %s\n", SDL_GetError()); return 0; }
    return 1;
}

void vga_apply_layout(void)
{
    if (!g_win || !g_ren || !g_h) return;
    int wide = settings_wide();
    int win_w = VGA_MIN_W * kScaleX;
    int win_h = g_h * kScaleY;
    if (env_win_size(&win_w, &win_h)) {
        /* Explicit window size from DINO_WIN_SIZE. */
    } else if (wide) {
        win_w = 1280; win_h = 720;
        int idx = SDL_GetWindowDisplayIndex(g_win);
        if (idx < 0) idx = 0;
        SDL_Rect b;
        if (SDL_GetDisplayUsableBounds(idx, &b) == 0 && b.w > 0 && b.h > 0) {
            if (b.w >= 1600 && b.h >= 960) { win_w = 1600; win_h = 900; }
            else if (b.w < win_w || b.h < win_h) {
                win_w = b.w;
                win_h = win_w * 9 / 16;
                if (win_h > b.h) { win_h = b.h; win_w = win_h * 16 / 9; }
            }
        }
    }
    SDL_SetWindowBordered(g_win, SDL_TRUE);
    SDL_SetWindowSize(g_win, win_w, win_h);
    SDL_SetWindowPosition(g_win, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED);
#if defined(__APPLE__)
    mac_activate();
#endif
    SDL_RaiseWindow(g_win);
    update_viewport(win_w, win_h, g_screen_wide);
    fprintf(stderr, "[wide] %s window %dx%d vga %dx%d picture %dx%d at %d,%d\n",
            wide ? "on" : "off", win_w, win_h, g_w, g_h, g_view.w, g_view.h, g_view.x, g_view.y);
}

int vga_window_pump(void)
{
    if (!g_win) return 0;
    SDL_Event ev;
    int quit = 0;
    while (SDL_PollEvent(&ev)) {
        /* The red button and Cmd+Q both ask the process to leave. Tearing the
         * window down from inside this poll runs while Cocoa is still in
         * windowShouldClose, and that call never returns. */
        if (ev.type == SDL_QUIT
            || (ev.type == SDL_WINDOWEVENT && ev.window.event == SDL_WINDOWEVENT_CLOSE)) {
            quit = 1;
            continue;
        }
        if (ev.type == SDL_WINDOWEVENT
            && (ev.window.event == SDL_WINDOWEVENT_RESIZED
                || ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED)) {
            update_viewport(ev.window.data1, ev.window.data2, 1);
            continue;
        }
        if (ev.type == SDL_KEYDOWN && !ev.key.repeat) {
            uint8_t sc = pc_set1(ev.key.keysym.scancode);
            if (sc) push_key(sc);
        } else if (ev.type == SDL_KEYUP) {
            uint8_t sc = pc_set1(ev.key.keysym.scancode);
            if (sc) push_key((uint8_t)(sc | 0x80));
        } else if (ev.type == SDL_MOUSEMOTION) {
            note_mouse(ev.motion.x, ev.motion.y, -1);
        } else if (ev.type == SDL_MOUSEBUTTONDOWN || ev.type == SDL_MOUSEBUTTONUP) {
            int bit = ev.button.button == SDL_BUTTON_RIGHT ? 2 : 1;
            int btn = ev.type == SDL_MOUSEBUTTONDOWN ? (g_mbtn | bit) : (g_mbtn & ~bit);
            note_mouse(ev.button.x, ev.button.y, btn);
        }
    }
    if (quit) _exit(0);
    return g_win != NULL;
}

void vga_window_present(const unsigned char *pixels, const unsigned char *pal6)
{
    if (!g_win || !g_tex || !vga_window_pump()) return;
    int n = g_w * g_h;
    if (n > (int)(sizeof g_rgb / 3)) n = (int)(sizeof g_rgb / 3);
    for (int i = 0; i < n; i++) {
        const unsigned char *c = &pal6[pixels[i] * 3];
        g_rgb[i * 3 + 0] = chan8(c[0]);
        g_rgb[i * 3 + 1] = chan8(c[1]);
        g_rgb[i * 3 + 2] = chan8(c[2]);
    }
    SDL_UpdateTexture(g_tex, NULL, g_rgb, g_w * 3);
    SDL_SetRenderDrawColor(g_ren, 0, 0, 0, 255);
    SDL_RenderClear(g_ren);
    SDL_Rect dst = g_view.w > 0 ? g_view : (SDL_Rect){0, 0, g_w * kScaleX, g_h * kScaleY};
    SDL_RenderCopy(g_ren, g_tex, NULL, &dst);
    SDL_RenderPresent(g_ren);
}

void vga_window_wait(void)
{
    while (vga_window_pump()) SDL_Delay(16);
}

#endif

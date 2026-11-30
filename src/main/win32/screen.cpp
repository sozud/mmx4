#include <windows.h>
#include <ddraw.h>
#include "screen.h"

struct ScreenMode {
    int width;
    int height;
    int bpp;
    int available;
};

struct DisplayMode {
    int width;
    int height;
    int bpp;
    int valid;
};

class App {
public:
    void ShowMessage(int id, UINT type);
};

extern "C" {
extern App* win32_app;
extern int win32_ddraw_record_count;
extern DisplayMode win32_ddraw_modes[100];
extern int win32_ddraw_width;
extern int win32_ddraw_height;
extern int win32_ddraw_bpp;
extern int win32_screen_mode_count;
extern ScreenMode win32_screen_modes[];

int dd_init(HWND hwnd, int width, int height, int bpp);
void dd_release(int full);
}


int Screen::Init(HWND hwnd, int fullscreen, int* mode)
{
    int err;
    int i;

    SetFullscreen(fullscreen);
    if (IsFullscreen()) {
        for (i = 0; i < win32_screen_mode_count; i++) {
            win32_screen_modes[i].available = 0;
        }
    }
    err = dd_init(hwnd, mode[0], mode[1], mode[2]);
    if (err != 0) {
        switch (err) {
        case -1:
        case -11:
        case -12:
        case -13:
        case -14:
        case -15:
        case -16:
        case -17:
        case -18:
        case -19:
        case -20:
            win32_app->ShowMessage(0x2102, 0);
            return 0;
        case -21:
            win32_app->ShowMessage(0x2103, 0);
            return 0;
        case -23:
            win32_app->ShowMessage(0x2104, 0);
            return 0;
        case -24:
            win32_app->ShowMessage(0x2105, 0);
            return 0;
        case -22:
            win32_app->ShowMessage(0x2101, 0);
            return 0;
        }
    }
    if (IsFullscreen()) {
        MarkModes();
    }
    return 1;
}

void Screen::Release(int full)
{
    dd_release(full);
}

void Screen::MarkModes()
{
    int i;
    int j;

    for (i = 0; i < win32_ddraw_record_count; i++) {
        for (j = 0; j < win32_screen_mode_count; j++) {
            if (win32_screen_modes[j].width == win32_ddraw_modes[i].width
                && win32_screen_modes[j].height == win32_ddraw_modes[i].height
                && win32_screen_modes[j].bpp == win32_ddraw_modes[i].bpp) {
                win32_screen_modes[j].available = 1;
            }
        }
    }
}

int Screen::FindMode(int dir, int* out)
{
    int i;
    int j;

    for (j = 0; j < win32_screen_mode_count; j++) {
        if (win32_screen_modes[j].width == win32_ddraw_width && win32_screen_modes[j].height == win32_ddraw_height
            && win32_screen_modes[j].bpp == win32_ddraw_bpp) {
            goto search;
        }
    }
    j = 0;
    dir = 2;
search:
    switch (dir) {
    case 0:
        for (i = 0; i < win32_screen_mode_count - 1; i++) {
            j++;
            if (j >= win32_screen_mode_count) {
                j = 0;
            }
            if (win32_screen_modes[j].available != 0 && win32_screen_modes[j].bpp == win32_ddraw_bpp) {
                goto found;
            }
        }
        break;
    case 1:
        for (i = 0; i < win32_screen_mode_count - 1; i++) {
            j++;
            if (j >= win32_screen_mode_count) {
                j = 0;
            }
            if (win32_screen_modes[j].available != 0 && win32_screen_modes[j].width == win32_ddraw_width
                && win32_screen_modes[j].height == win32_ddraw_height) {
                goto found;
            }
        }
        break;
    case 2:
        for (i = 0; i < win32_screen_mode_count - 1; i++) {
            j++;
            if (j >= win32_screen_mode_count) {
                j = 0;
            }
            if (win32_screen_modes[j].available != 0) {
                goto found;
            }
        }
        break;
    }
    return -1;

found:
    if (out != 0) {
        out[0] = win32_screen_modes[j].width;
        out[1] = win32_screen_modes[j].height;
        out[2] = win32_screen_modes[j].bpp;
    }
    return j;
}

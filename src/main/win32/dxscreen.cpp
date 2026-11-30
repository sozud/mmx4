#include <windows.h>
#include <ddraw.h>

struct DisplayMode {
    int width;
    int height;
    int bpp;
    int valid;
};

extern "C" {
extern HWND win32_ddraw_mode;
extern int win32_ddraw_state_a;
extern int win32_ddraw_state_b;
extern int win32_ddraw_record_count;
extern int win32_ddraw_state_c;
extern LPDIRECTDRAWSURFACE win32_ddraw_primary;
extern LPDIRECTDRAWSURFACE win32_ddraw_surface;
extern LPDIRECTDRAW win32_ddraw;
extern LPDIRECTDRAWPALETTE win32_ddraw_palette;
extern LPDIRECTDRAWCLIPPER win32_ddraw_back;
extern DWORD win32_ddraw_state_d;
extern int win32_ddraw_palette_ready;
extern RECT win32_ddraw_rect;
extern PALETTEENTRY win32_ddraw_palette_entries[256];
extern DisplayMode win32_ddraw_modes[100];
extern int win32_ddraw_fullscreen;
extern int win32_ddraw_width;
extern int win32_ddraw_height;
extern int win32_ddraw_bpp;

int dd_init(HWND hwnd, int width, int height, int bpp);
void dd_release(int full);
void dd_bltfast(DWORD x, DWORD y, LPDIRECTDRAWSURFACE src, LPRECT rect, DWORD flags);
void dd_clear(void);
void dd_fill(DWORD color);
void dd_fill_rect(LPRECT rect, DWORD color);
void dd_flip(void);
int dd_restore(void);
int dd_restore_palette(void);
void dd_set_palette(PALETTEENTRY* entries, int start, int count);
void dd_get_palette(PALETTEENTRY* entries, int start, int count);
void dd_flip_to_gdi(void);
HRESULT WINAPI dd_enum_mode(LPDDSURFACEDESC desc, LPVOID context);
int dd_has_mode(int width, int height, int bpp);
void dd_reset_system_palette(void);
int dd_build_palette(PALETTEENTRY* dst);
void palette_convert(PALETTEENTRY* dst, PALETTEENTRY* src);
}

int dd_init(HWND hwnd, int width, int height, int bpp)
{
    DDCAPS caps;
    HRESULT hr;
    DDSCAPS ddscaps;
    DDSURFACEDESC ddsd_;
    HDC hdc;

    hr = DD_OK;
    if (hwnd == 0) {
        return -1;
    }
    win32_ddraw_mode = hwnd;
    UpdateWindow(win32_ddraw_mode);
    SetFocus(win32_ddraw_mode);
    win32_ddraw_width = width;
    win32_ddraw_height = height;
    win32_ddraw_bpp = bpp;
    if (win32_ddraw == 0) {
        if (win32_ddraw_state_a != 0) {
            hr = DirectDrawCreate((GUID*)2, &win32_ddraw, 0);
        } else {
            hr = DirectDrawCreate(0, &win32_ddraw, 0);
        }
        if (hr != DD_OK) {
            switch (hr) {
            case (HRESULT)0x88760233:
                return -21;
            case DDERR_OUTOFMEMORY:
                return -22;
            default:
                return -11;
            }
        }
        win32_ddraw->AddRef();
        win32_ddraw_state_c = win32_ddraw->Release();
        if (win32_ddraw_fullscreen != 0) {
            hr = win32_ddraw->SetCooperativeLevel(win32_ddraw_mode, DDSCL_EXCLUSIVE | DDSCL_FULLSCREEN | DDSCL_ALLOWMODEX);
            if (hr == DD_OK) {
                win32_ddraw_record_count = 0;
                hr = win32_ddraw->EnumDisplayModes(0, 0, 0, dd_enum_mode);
            }
        } else {
            hr = win32_ddraw->SetCooperativeLevel(win32_ddraw_mode, DDSCL_NORMAL);
        }
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            default:
                return -12;
            }
        }
    }
    if (win32_ddraw_fullscreen != 0) {
        if (dd_has_mode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)
            && (hr = win32_ddraw->SetDisplayMode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)) == DD_OK) {
            goto done;
        }
        if (win32_ddraw_width != 640 || win32_ddraw_height != 480) {
            win32_ddraw_width = 640;
            win32_ddraw_height = 480;
            if (dd_has_mode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)
                && (hr = win32_ddraw->SetDisplayMode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)) == DD_OK) {
                goto done;
            }
        }
        if (win32_ddraw_bpp != 16 || win32_ddraw_bpp != 8) {
            win32_ddraw_bpp = 16;
            if (dd_has_mode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)
                && (hr = win32_ddraw->SetDisplayMode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)) == DD_OK) {
                goto done;
            }
        }
        if (win32_ddraw_bpp != 8) {
            win32_ddraw_bpp = 8;
            if (dd_has_mode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)
                && (hr = win32_ddraw->SetDisplayMode(win32_ddraw_width, win32_ddraw_height, win32_ddraw_bpp)) == DD_OK) {
                goto done;
            }
        }
    done:
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            case (HRESULT)0x8876024E:
                return -23;
            default:
                return -13;
            }
        }
    } else {
        hdc = GetDC(0);
        win32_ddraw_bpp = GetDeviceCaps(hdc, PLANES) * GetDeviceCaps(hdc, BITSPIXEL);
        ReleaseDC(0, hdc);
        SetWindowPos(win32_ddraw_mode, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE);
    }
    caps.dwSize = sizeof(caps);
    memset(&ddsd_, 0, sizeof(ddsd_));
    ddsd_.dwSize = sizeof(ddsd_);
    if (win32_ddraw_fullscreen != 0) {
        ddsd_.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;
        ddsd_.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX;
        ddsd_.dwBackBufferCount = 1;
        hr = win32_ddraw->CreateSurface(&ddsd_, &win32_ddraw_primary, 0);
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            case DDERR_OUTOFVIDEOMEMORY:
                return -24;
            default:
                return -14;
            }
        }
        ddscaps.dwCaps = DDSCAPS_BACKBUFFER;
        hr = win32_ddraw_primary->GetAttachedSurface(&ddscaps, &win32_ddraw_surface);
        if (hr != DD_OK) {
            return -15;
        }
    } else {
        ddsd_.dwFlags = DDSD_CAPS;
        ddsd_.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE;
        hr = win32_ddraw->CreateSurface(&ddsd_, &win32_ddraw_primary, 0);
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            case DDERR_OUTOFVIDEOMEMORY:
                return -24;
            case (HRESULT)0x8876024E:
                return -23;
            default:
                return -14;
            }
        }
        ddsd_.dwFlags = DDSD_CAPS | DDSD_HEIGHT | DDSD_WIDTH;
        ddsd_.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_VIDEOMEMORY;
        win32_ddraw_state_b = 1;
        ddsd_.dwWidth = win32_ddraw_width;
        ddsd_.dwHeight = win32_ddraw_height;
        hr = win32_ddraw->CreateSurface(&ddsd_, &win32_ddraw_surface, 0);
        if (hr != DD_OK) {
            ddsd_.ddsCaps.dwCaps = DDSCAPS_OFFSCREENPLAIN | DDSCAPS_SYSTEMMEMORY;
            win32_ddraw_state_b = 0;
            hr = win32_ddraw->CreateSurface(&ddsd_, &win32_ddraw_surface, 0);
            if (hr != DD_OK) {
                switch (hr) {
                case DDERR_OUTOFMEMORY:
                    return -22;
                default:
                    return -16;
                }
            }
        }
        hr = win32_ddraw->CreateClipper(0, &win32_ddraw_back, 0);
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            default:
                return -17;
            }
        }
        hr = win32_ddraw_back->SetHWnd(0, win32_ddraw_mode);
        if (hr != DD_OK) {
            switch (hr) {
            case DDERR_OUTOFMEMORY:
                return -22;
            default:
                return -18;
            }
        }
        hr = win32_ddraw_primary->SetClipper(win32_ddraw_back);
        if (hr != DD_OK) {
            return -19;
        }
    }
    if (!dd_restore()) {
        return -20;
    }
    return 0;
}

void dd_release(int full)
{
    int count;

    if (win32_ddraw_mode != 0) {
        SendMessageA(win32_ddraw_mode, 0x465, 0, 0);
    }
    if (win32_ddraw_back != 0) {
        win32_ddraw_back->Release();
        win32_ddraw_back = 0;
    }
    if (win32_ddraw_surface != 0) {
        win32_ddraw_surface->Release();
        win32_ddraw_surface = 0;
    }
    if (win32_ddraw_primary != 0) {
        win32_ddraw_primary->Release();
        win32_ddraw_primary = 0;
    }
    if (win32_ddraw_palette != 0) {
        win32_ddraw_palette->Release();
        win32_ddraw_palette = 0;
    }
    if (full != 0 && win32_ddraw != 0) {
        count = win32_ddraw->Release();
        while (count >= win32_ddraw_state_c) {
            count = win32_ddraw->Release();
        }
        win32_ddraw = 0;
    }
}

void dd_bltfast(DWORD x, DWORD y, LPDIRECTDRAWSURFACE src, LPRECT rect, DWORD flags)
{
    HRESULT hr;

    while (1) {
        hr = win32_ddraw_surface->BltFast(x, y, src, rect, flags);
        if (hr == DD_OK) {
            break;
        }
        if (hr == DDERR_SURFACELOST && !dd_restore()) {
            break;
        }
        if (hr != DDERR_WASSTILLDRAWING) {
            break;
        }
    }
}

void dd_clear(void)
{
    DDBLTFX fx;
    HRESULT hr;

    if (win32_ddraw == 0) {
        return;
    }
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = win32_ddraw_state_d;
    while (1) {
        hr = win32_ddraw_surface->Blt(0, 0, 0, DDBLT_COLORFILL, &fx);
        if (hr == DD_OK) {
            break;
        }
        if (hr == DDERR_SURFACELOST && !dd_restore()) {
            break;
        }
        if (hr != DDERR_WASSTILLDRAWING) {
            break;
        }
    }
}

void dd_fill(DWORD color)
{
    DDBLTFX fx;
    HRESULT hr;

    if (win32_ddraw == 0) {
        return;
    }
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = color;
    while (1) {
        hr = win32_ddraw_surface->Blt(0, 0, 0, DDBLT_COLORFILL, &fx);
        if (hr == DD_OK) {
            break;
        }
        if (hr == DDERR_SURFACELOST && !dd_restore()) {
            break;
        }
        if (hr != DDERR_WASSTILLDRAWING) {
            break;
        }
    }
}

void dd_fill_rect(LPRECT rect, DWORD color)
{
    DDBLTFX fx;
    HRESULT hr;

    if (win32_ddraw == 0) {
        return;
    }
    fx.dwSize = sizeof(fx);
    fx.dwFillColor = color;
    while (1) {
        hr = win32_ddraw_surface->Blt(rect, 0, 0, DDBLT_COLORFILL, &fx);
        if (hr == DD_OK) {
            break;
        }
        if (hr == DDERR_SURFACELOST && !dd_restore()) {
            break;
        }
        if (hr != DDERR_WASSTILLDRAWING) {
            break;
        }
    }
}

void dd_flip(void)
{
    HRESULT hr;

    if (win32_ddraw == 0) {
        return;
    }
    if (win32_ddraw_fullscreen != 0) {
        while (1) {
            hr = win32_ddraw_primary->Flip(0, 0);
            if (hr == DD_OK) {
                break;
            }
            if (hr == DDERR_SURFACELOST && !dd_restore()) {
                break;
            }
            if (hr != DDERR_WASSTILLDRAWING) {
                break;
            }
        }
    } else {
        hr = win32_ddraw_primary->Blt(&win32_ddraw_rect, win32_ddraw_surface, 0, DDBLT_WAIT, 0);
    }
}

int dd_restore(void)
{
    if (win32_ddraw_primary == 0 || win32_ddraw_primary->Restore() != DD_OK) {
        return 0;
    }
    if (win32_ddraw_fullscreen == 0) {
        if (win32_ddraw_surface == 0 || win32_ddraw_surface->Restore() != DD_OK) {
            return 0;
        }
    }
    if (win32_ddraw_bpp == 8) {
        if (win32_ddraw_palette == 0) {
            dd_reset_system_palette();
            if (win32_ddraw_palette_ready == 0) {
                dd_build_palette(win32_ddraw_palette_entries);
                win32_ddraw_palette_ready = 1;
            }
            win32_ddraw->CreatePalette(DDPCAPS_8BIT, win32_ddraw_palette_entries, &win32_ddraw_palette, 0);
            if (win32_ddraw_palette == 0) {
                return 0;
            }
        }
        win32_ddraw_primary->SetPalette(win32_ddraw_palette);
    }
    SendMessageA(win32_ddraw_mode, 0x464, 0, 0);
    return 1;
}

int dd_restore_palette(void)
{
    if (win32_ddraw_bpp == 8 && win32_ddraw_palette != 0 && win32_ddraw_primary != 0) {
        if (win32_ddraw_primary->SetPalette(win32_ddraw_palette) == DDERR_SURFACELOST) {
            win32_ddraw_primary->Restore();
            if (win32_ddraw_primary->SetPalette(win32_ddraw_palette) == DDERR_SURFACELOST) {
                return 0;
            }
        }
    }
    return 1;
}

void dd_set_palette(PALETTEENTRY* entries, int start, int count)
{
    HRESULT hr8;
    int i;

    for (i = 0; i < count; i++) {
        win32_ddraw_palette_entries[start + i] = entries[i];
    }
    if (win32_ddraw_palette != 0) {
        hr8 = win32_ddraw_palette->SetEntries(0, start, count, entries);
    }
}

void dd_get_palette(PALETTEENTRY* entries, int start, int count)
{
    int i;
    HRESULT hr;

    if (win32_ddraw_palette != 0) {
        hr = win32_ddraw_palette->GetEntries(0, start, count, entries);
    } else {
        for (i = 0; i < count; i++) {
            entries[i] = win32_ddraw_palette_entries[start + i];
        }
    }
}

void dd_flip_to_gdi(void)
{
    if (win32_ddraw != 0 && win32_ddraw_fullscreen != 0) {
        win32_ddraw->FlipToGDISurface();
    }
}

HRESULT WINAPI dd_enum_mode(LPDDSURFACEDESC desc, LPVOID context)
{
    if (win32_ddraw_record_count > 0
        && win32_ddraw_modes[win32_ddraw_record_count - 1].width == desc->dwWidth
        && win32_ddraw_modes[win32_ddraw_record_count - 1].height == desc->dwHeight
        && win32_ddraw_modes[win32_ddraw_record_count - 1].bpp == desc->ddpfPixelFormat.dwRGBBitCount) {
        return DDENUMRET_OK;
    }
    win32_ddraw_modes[win32_ddraw_record_count].width = desc->dwWidth;
    win32_ddraw_modes[win32_ddraw_record_count].height = desc->dwHeight;
    win32_ddraw_modes[win32_ddraw_record_count].bpp = desc->ddpfPixelFormat.dwRGBBitCount;
    win32_ddraw_modes[win32_ddraw_record_count].valid = 1;
    win32_ddraw_record_count++;
    return DDENUMRET_OK;
}

int dd_has_mode(int width, int height, int bpp)
{
    int i;

    for (i = 0; i < win32_ddraw_record_count; i++) {
        if (win32_ddraw_modes[i].width == width && win32_ddraw_modes[i].height == height
            && win32_ddraw_modes[i].bpp == bpp) {
            return 1;
        }
    }
    return 0;
}

void dd_reset_system_palette(void)
{
    HPALETTE hpal = 0;
    struct {
        WORD palVersion;
        WORD palNumEntries;
        PALETTEENTRY entries[256];
    } pal = { 0x300, 256 };
    int i;
    HDC hdc;

    for (i = 0; i < 256; i++) {
        pal.entries[i].peRed = 0;
        pal.entries[i].peGreen = 0;
        pal.entries[i].peBlue = 0;
        pal.entries[i].peFlags = PC_NOCOLLAPSE;
    }
    hdc = GetDC(0);
    hpal = CreatePalette((LOGPALETTE*)&pal);
    if (hpal != 0) {
        hpal = SelectPalette(hdc, hpal, FALSE);
        RealizePalette(hdc);
        hpal = SelectPalette(hdc, hpal, FALSE);
        DeleteObject(hpal);
    }
    ReleaseDC(0, hdc);
}

int dd_build_palette(PALETTEENTRY* dst)
{
    int k2;
    int g7[8];
    int i;
    int j;
    int n;
    int b0[5];
    HDC hdc8;
    int gray;
    PALETTEENTRY sys7[256];
    int r0[7];

    hdc8 = GetDC(0);
    GetSystemPaletteEntries(hdc8, 0, 256, sys7);
    ReleaseDC(0, hdc8);
    n = 10;
    r0[0] = 0;
    r0[1] = 1;
    r0[2] = 2;
    r0[3] = 3;
    r0[4] = 5;
    r0[5] = 7;
    r0[6] = 9;
    g7[0] = 0;
    g7[1] = 1;
    g7[2] = 2;
    g7[3] = 3;
    g7[4] = 5;
    g7[5] = 7;
    g7[6] = 9;
    g7[7] = 11;
    b0[0] = 0;
    b0[1] = 1;
    b0[2] = 2;
    b0[3] = 4;
    b0[4] = 6;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 8; j++) {
            for (k2 = 0; k2 < 5 && n < 246; k2++) {
                if ((i == 0 && j == 0 && k2 == 0) || (i == 0 && j == 0 && k2 == 4)
                    || (i == 0 && j == 7 && k2 == 0) || (i == 0 && j == 7 && k2 == 4)
                    || (i == 5 && j == 0 && k2 == 0) || (i == 5 && j == 0 && k2 == 4)
                    || (i == 5 && j == 7 && k2 == 0) || (i == 5 && j == 7 && k2 == 4)) {
                    continue;
                }
                sys7[n].peRed = r0[i] * 255 / 9;
                sys7[n].peGreen = g7[j] * 255 / 11;
                sys7[n].peBlue = b0[k2] * 255 / 6;
                sys7[n++].peFlags = PC_NOCOLLAPSE;
            }
        }
    }
    for (gray = 1; gray < 11 && n < 246; gray++) {
        sys7[n].peRed = gray * 255 / 11;
        sys7[n].peGreen = gray * 255 / 11;
        sys7[n].peBlue = gray * 255 / 11;
        sys7[n++].peFlags = PC_NOCOLLAPSE;
    }
    palette_convert(dst, sys7);
    return 1;
}

#ifndef SCREEN_H
#define SCREEN_H
#include <windows.h>
#include <ddraw.h>

extern "C" {
extern int win32_ddraw_fullscreen;
extern RECT win32_ddraw_rect;
extern int win32_ddraw_width;
extern LPDIRECTDRAWSURFACE win32_ddraw_surface;

int dd_restore(void);
void dd_clear(void);
void dd_fill(DWORD color);
void dd_flip(void);
int dd_restore_palette(void);
void dd_set_palette(PALETTEENTRY* entries, int start, int count);
void dd_get_palette(PALETTEENTRY* entries, int start, int count);
void dd_flip_to_gdi(void);
}

class Screen {
public:
    Screen() { }
    virtual int Init(HWND hwnd, int fullscreen, int* mode);
    virtual void Release(int full);
    virtual void SetFullscreen(int fullscreen) { win32_ddraw_fullscreen = fullscreen; }
    virtual int IsFullscreen() { return win32_ddraw_fullscreen; }
    virtual void SetRect(RECT* rect) { win32_ddraw_rect = *rect; }
    virtual int* GetMode() { return &win32_ddraw_width; }
    virtual LPDIRECTDRAWSURFACE GetSurface() { return win32_ddraw_surface; }
    virtual void SetPalette(PALETTEENTRY* entries, int start, int count);
    virtual void GetPalette(PALETTEENTRY* entries, int start, int count);
    virtual int Restore() { return dd_restore(); }
    virtual void Clear() { dd_clear(); }
    virtual void Fill(DWORD color) { dd_fill(color); }
    virtual void Flip() { dd_flip(); }
    virtual void MarkModes();
    virtual int FindMode(int dir, int* out);
    virtual void RestorePalette() { dd_restore_palette(); }
    virtual void FlipToGdi();
};

inline void Screen::SetPalette(PALETTEENTRY* entries, int start, int count)
{
    dd_set_palette(entries, start, count);
}

inline void Screen::GetPalette(PALETTEENTRY* entries, int start, int count)
{
    dd_get_palette(entries, start, count);
}

inline void Screen::FlipToGdi()
{
    dd_flip_to_gdi();
}

#endif

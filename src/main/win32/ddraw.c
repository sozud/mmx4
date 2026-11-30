#include "common.h"

#ifdef MMX4_WIN32
struct IDirectDraw;
struct IDirectDrawSurface;
struct IDirectDrawPalette;

s32 win32_ddraw_rect[4];
u8 win32_ddraw_palette_entries[256][4];
s32 win32_ddraw_mode;
s32 win32_ddraw_state_a;
s32 win32_ddraw_state_b;
s32 win32_ddraw_record_count;
s32 win32_ddraw_state_c;
struct IDirectDrawSurface* win32_ddraw_primary;
struct IDirectDrawSurface* win32_ddraw_surface;
struct IDirectDraw* win32_ddraw;
struct IDirectDrawPalette* win32_ddraw_palette;
struct IDirectDrawSurface* win32_ddraw_back;
s32 win32_ddraw_state_d;
s32 win32_ddraw_palette_ready;
#endif

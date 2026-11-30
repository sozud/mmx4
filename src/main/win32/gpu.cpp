
typedef unsigned long DWORD;
typedef void* HANDLE;
typedef void* HDC;
typedef long HRESULT;

struct SurfaceDesc {
    DWORD dwSize;
    DWORD dwFlags;
    DWORD dwHeight;
    DWORD dwWidth;
    long lPitch;
    DWORD dwBackBufferCount;
    DWORD dwRefreshRate;
    DWORD dwAlphaBitDepth;
    DWORD dwReserved;
    void* lpSurface;
    DWORD dwColorKey[8];
    DWORD dwPfSize;
    DWORD dwPfFlags;
    DWORD dwFourCC;
    DWORD dwRGBBitCount;
    DWORD dwRBitMask;
    DWORD dwGBitMask;
    DWORD dwBBitMask;
    DWORD dwRGBAlphaBitMask;
    DWORD dwCaps;
};

struct DisplayFormat {
    int r;
    int g;
    int b;
    int low;
    unsigned short inv;
    unsigned short mask;
    unsigned short half;
};

struct Surface {
    virtual HRESULT __stdcall QueryInterface(void*, void**) = 0;
    virtual DWORD __stdcall AddRef() = 0;
    virtual DWORD __stdcall Release() = 0;
    virtual HRESULT __stdcall V3() = 0;
    virtual HRESULT __stdcall V4() = 0;
    virtual HRESULT __stdcall V5() = 0;
    virtual HRESULT __stdcall V6() = 0;
    virtual HRESULT __stdcall V7() = 0;
    virtual HRESULT __stdcall V8() = 0;
    virtual HRESULT __stdcall V9() = 0;
    virtual HRESULT __stdcall V10() = 0;
    virtual HRESULT __stdcall V11() = 0;
    virtual HRESULT __stdcall V12() = 0;
    virtual HRESULT __stdcall V13() = 0;
    virtual HRESULT __stdcall V14() = 0;
    virtual HRESULT __stdcall V15() = 0;
    virtual HRESULT __stdcall V16() = 0;
    virtual HRESULT __stdcall V17() = 0;
    virtual HRESULT __stdcall V18() = 0;
    virtual HRESULT __stdcall V19() = 0;
    virtual HRESULT __stdcall V20() = 0;
    virtual HRESULT __stdcall V21() = 0;
    virtual HRESULT __stdcall GetSurfaceDesc(SurfaceDesc* desc) = 0;
    virtual HRESULT __stdcall V23() = 0;
    virtual HRESULT __stdcall V24() = 0;
    virtual HRESULT __stdcall Lock(void* rect, SurfaceDesc* desc, DWORD flags, HANDLE event) = 0;
    virtual HRESULT __stdcall V26() = 0;
    virtual HRESULT __stdcall V27() = 0;
    virtual HRESULT __stdcall V28() = 0;
    virtual HRESULT __stdcall V29() = 0;
    virtual HRESULT __stdcall V30() = 0;
    virtual HRESULT __stdcall V31() = 0;
    virtual HRESULT __stdcall Unlock(void* data) = 0;
};

#define DDERR_WASSTILLDRAWING ((HRESULT)0x8876021C)

extern "C" {
__declspec(dllimport) HDC __stdcall CreateICA(const char* driver, const char* device, const char* port, void* mode);
__declspec(dllimport) int __stdcall GetDeviceCaps(HDC dc, int index);
__declspec(dllimport) int __stdcall DeleteDC(HDC dc);
void* __cdecl memset(void* p, int c, unsigned n);
void* __cdecl malloc(unsigned n);
void __cdecl free(void* p);

extern unsigned short* win32_vram_pixels;
extern DWORD* win32_display_buffer;
extern int win32_palette_mode;
extern int win32_palette_stage;
extern int win32_palette_substage;
extern int win32_palette_variant;
extern int win32_palette_dirty;
extern int win32_display_depth;
extern int win32_display_mask;
extern int win32_display_area[4];
extern DisplayFormat win32_display;
extern int win32_frame_flag;
extern int win32_frame_flag_last;
extern int win32_frame_flag_prev;
extern void* win32_palette_tables[][2][2];

typedef struct _iobuf FILE;
int __cdecl sprintf(char* buf, const char* fmt, ...);
FILE* __cdecl fopen(const char* name, const char* mode);
unsigned __cdecl fread(void* buf, unsigned size, unsigned n, FILE* f);
int __cdecl fclose(FILE* f);
void dd_set_palette(unsigned char (*entries)[4], int start, int count);
void dd_get_palette(unsigned char (*entries)[4], int start, int count);
char* sub_403D40(char* name);
extern unsigned char win32_system_palette[256][4];
extern unsigned char win32_palette[256][4];
void sub_4889F0(void* palette);
void sub_489250(void);
void sub_48A130(DWORD* dst, unsigned short* src, int scale, int pitch, int flag);
void sub_48A390(DWORD* dst, unsigned short* src, int scale, int pitch, int flag);
}

extern "C" void sub_487D90(int mode, int stage, int substage, int variant)
{
    win32_palette_mode = mode;
    win32_palette_stage = stage;
    win32_palette_substage = substage;
    win32_palette_variant = variant;
    win32_palette_dirty = 1;
    if (win32_display_depth == 8) {
        sub_4889F0(win32_palette_tables[stage][substage][mode]);
    }
    sub_489250();
}

extern "C" int sub_487DF0(void)
{
    win32_vram_pixels = (unsigned short*)malloc(0x120000);
    win32_display_buffer = (DWORD*)malloc(0x40000);
    if (win32_vram_pixels == 0) {
        return 0;
    }
    return win32_display_buffer != 0;
}

extern "C" void sub_487E30(void)
{
    free(win32_vram_pixels);
    free(win32_display_buffer);
}

extern "C" void sub_488620(Surface* surface);
extern "C" int sub_488760(int r, int g, int b);
extern "C" int sub_4887F0(int r, int g, int b);

extern "C" int sub_487E50(Surface* surface)
{
    HDC dc;

    dc = CreateICA("Display", 0, 0, 0);
    win32_display_depth = GetDeviceCaps(dc, 12);
    DeleteDC(dc);
    switch (win32_display_depth) {
    case 8:
        if (win32_palette_dirty) {
            sub_4889F0(win32_palette_tables[win32_palette_stage][win32_palette_substage][win32_palette_mode]);
            return 1;
        }
        sub_4889F0(win32_palette_tables[0][0][0]);
        return 1;
    case 16:
        sub_488620(surface);
        sub_488760(win32_display.r, win32_display.g, win32_display.b);
        return 1;
    case 24:
    case 32:
        sub_488620(surface);
        sub_4887F0(win32_display.r, win32_display.g, win32_display.b);
        return 1;
    }
    return 1;
}

extern "C" void sub_4880E0(DWORD* dst, int width, int height, int scale, int pitch);
extern "C" void sub_4881F0(DWORD* dst, int width, int height, int scale, int pitch);
extern "C" void sub_488300(DWORD* dst, int width, int height, int scale, int pitch);
extern "C" void sub_488500(DWORD* dst, int width, int height, int scale, int pitch);

extern "C" void sub_487F80(Surface* surface, int width, int height, int scale)
{
    SurfaceDesc desc;
    HRESULT hr;
    char* dst;

    memset(&desc, 0, sizeof(desc));
    desc.dwSize = sizeof(desc);
    hr = surface->Lock(0, &desc, 0, 0);
    while (hr == DDERR_WASSTILLDRAWING) {
        hr = surface->Lock(0, &desc, 0, 0);
    }
    if (hr == 0) {
        dst = (char*)desc.lpSurface + (width - (scale * 5 + 5) * 64) * win32_display_depth / 8 / 2 +
              (height - (scale * 3 + 3) * 80) * desc.lPitch / 2;
        switch (win32_display_depth) {
        case 8:
            sub_4880E0((DWORD*)dst, width, height, scale, desc.lPitch);
            break;
        case 16:
            sub_4881F0((DWORD*)dst, width, height, scale, desc.lPitch);
            break;
        case 24:
            sub_488300((DWORD*)dst, width, height, scale, desc.lPitch);
            break;
        case 32:
            sub_488500((DWORD*)dst, width, height, scale, desc.lPitch);
            break;
        }
    }
    surface->Unlock(0);
}

extern "C" void sub_4880E0(DWORD* dst, int width, int height, int scale, int pitch)
{
    int stride;
    DWORD color;
    int rows;
    int cols;
    int y;
    int x;
    DWORD* p;

    stride = pitch / 4;
    if (win32_display_mask == 0) {
        color = win32_display_buffer[0];
        if (scale == 0) {
            rows = 240;
            cols = 80;
        } else {
            rows = 480;
            cols = 160;
        }
        for (y = 0; y < rows; y++) {
            p = dst;
            for (x = 0; x < cols; x++) {
                *p++ = color;
            }
            dst += stride;
        }
    } else {
        if (win32_frame_flag && (!win32_frame_flag_last || !win32_frame_flag_prev) && scale == 1) {
            p = dst;
            color = win32_display_buffer[0];
            for (y = 480; y != 0; y--) {
                DWORD* q = p;
                for (x = 160; x != 0; x--) {
                    *q++ = color;
                }
                p += stride;
            }
        }
        win32_frame_flag_prev = win32_frame_flag_last;
        win32_frame_flag_last = win32_frame_flag;
        sub_48A130(dst, win32_vram_pixels + win32_display_area[1] * 1024 + win32_display_area[0], scale, stride * 4,
                   win32_frame_flag);
    }
}

extern "C" void sub_4881F0(DWORD* dst, int width, int height, int scale, int pitch)
{
    int stride;
    DWORD color;
    int rows;
    int cols;
    int y;
    int x;
    DWORD* p;

    stride = pitch / 4;
    if (win32_display_mask == 0) {
        if (scale == 0) {
            rows = 240;
            cols = 160;
        } else {
            rows = 480;
            cols = 320;
        }
        color = win32_display_buffer[0];
        for (y = 0; y < rows; y++) {
            p = dst;
            for (x = 0; x < cols; x++) {
                *p++ = color;
            }
            dst += stride;
        }
    } else {
        if (win32_frame_flag && (!win32_frame_flag_last || !win32_frame_flag_prev) && scale == 1) {
            color = win32_display_buffer[0];
            p = dst;
            for (y = 480; y != 0; y--) {
                DWORD* q = p;
                for (x = 320; x != 0; x--) {
                    *q++ = color;
                }
                p += stride;
            }
        }
        win32_frame_flag_prev = win32_frame_flag_last;
        win32_frame_flag_last = win32_frame_flag;
        sub_48A390(dst, win32_vram_pixels + win32_display_area[1] * 1024 + win32_display_area[0], scale, stride * 4,
                   win32_frame_flag);
    }
}

extern "C" void sub_488300(DWORD* dst, int width, int height, int scale, int pitch)
{
    int stride;
    DWORD color;
    DWORD a;
    DWORD b;
    DWORD c;
    DWORD c0;
    DWORD c1;
    int rows;
    int cols;
    int y;
    int x;
    DWORD* p;
    unsigned short* src;

    stride = pitch / 4;
    if (win32_display_mask == 0) {
        if (scale == 0) {
            rows = 240;
            cols = 240;
        } else {
            rows = 480;
            cols = 480;
        }
        color = win32_display_buffer[0];
        a = color | (color << 24);
        b = (color << 16) | (color >> 8);
        c = (color >> 16) | (color << 8);
        for (y = 0; y < rows; y++) {
            p = dst;
            for (x = 0; x < cols; x += 3) {
                p[0] = a;
                p[1] = b;
                p[2] = c;
                p += 3;
            }
            dst += stride;
        }
        return;
    }
    src = win32_vram_pixels + win32_display_area[1] * 1024 + win32_display_area[0];
    if (scale == 0) {
        for (y = 240; y != 0; y--) {
            for (x = 80; x != 0; x--) {
                c0 = win32_display_buffer[src[2]];
                c1 = win32_display_buffer[src[1]];
                dst[1] = (c1 >> 8) | (c0 << 16);
                dst[2] = (win32_display_buffer[src[3]] << 8) | (c0 >> 16);
                dst[0] = win32_display_buffer[src[0]] | (c1 << 24);
                src += 4;
                dst += 3;
            }
            src += 1024 - 320;
            dst += stride - 240;
        }
    } else {
        for (y = 240; y != 0; y--) {
            for (x = 160; x != 0; x--) {
                c0 = win32_display_buffer[src[0]];
                c1 = win32_display_buffer[src[1]];
                b = (c0 >> 8) | (c1 << 16);
                a = c0 | (c0 << 24);
                c = (c1 << 8) | (c1 >> 16);
                dst[0] = a;
                dst[stride] = a;
                dst[1] = b;
                dst[stride + 1] = b;
                dst[2] = c;
                dst[stride + 2] = c;
                src += 2;
                dst += 3;
            }
            dst += stride * 2 - 480;
            src += 1024 - 320;
        }
    }
}

extern "C" void sub_488500(DWORD* dst, int width, int height, int scale, int pitch)
{
    int stride;
    DWORD color;
    int rows;
    int cols;
    int y;
    int x;
    DWORD* p;
    unsigned short* src;

    stride = pitch / 4;
    if (win32_display_mask == 0) {
        if (scale == 0) {
            rows = 240;
            cols = 320;
        } else {
            rows = 480;
            cols = 640;
        }
        color = win32_display_buffer[0];
        for (y = 0; y < rows; y++) {
            p = dst;
            for (x = 0; x < cols; x++) {
                *p++ = color;
            }
            dst += stride;
        }
        return;
    }
    src = win32_vram_pixels + win32_display_area[1] * 1024 + win32_display_area[0];
    if (scale == 0) {
        for (y = 240; y != 0; y--) {
            for (x = 320; x != 0; x--) {
                *dst++ = win32_display_buffer[*src++];
            }
            src += 1024 - 320;
            dst += stride - 320;
        }
    } else {
        for (y = 240; y != 0; y--) {
            for (x = 320; x != 0; x--) {
                color = win32_display_buffer[*src];
                dst[0] = color;
                dst[1] = color;
                dst[stride] = color;
                dst[stride + 1] = color;
                dst += 2;
                src++;
            }
            src += 1024 - 320;
            dst += stride * 2 - 640;
        }
    }
}

extern "C" void sub_488620(Surface* surface)
{
    SurfaceDesc desc;
    DWORD m;

    desc.dwSize = sizeof(desc);
    desc.dwFlags = 0x1000;
    surface->GetSurfaceDesc(&desc);
    win32_display.r = 0;
    win32_display.g = 0;
    win32_display.b = 0;
    win32_display.low = 0;
    m = desc.dwRBitMask;
    while (!(m & 1)) {
        m >>= 1;
        win32_display.r++;
    }
    if (m == 0x3F) {
        win32_display.r++;
    }
    m = desc.dwGBitMask;
    while (!(m & 1)) {
        m >>= 1;
        win32_display.g++;
    }
    if (m == 0x3F) {
        win32_display.g++;
    }
    m = desc.dwBBitMask;
    while (!(m & 1)) {
        m >>= 1;
        win32_display.b++;
    }
    if (m == 0x3F) {
        win32_display.b++;
    }
    win32_display.mask = (0x1F << win32_display.b) | (0x1F << win32_display.g) | (0x1F << win32_display.r);
    win32_display.inv = ~win32_display.mask;
    while (!(win32_display.inv & 1)) {
        win32_display.inv >>= 1;
        win32_display.low++;
    }
    win32_display.inv = ~win32_display.mask;
    win32_display.half = (0x1E << win32_display.b) | (0x1E << win32_display.g) | (0x1E << win32_display.r);
}

extern "C" int sub_488760(int r, int g, int b)
{
    int i;
    int x;
    int y;
    int z;
    DWORD v;

    i = 0;
    for (x = 0; x < 32; x++) {
        for (y = 0; y < 32; y++) {
            for (z = 0; z < 32; z++, i++) {
                v = (z << r) | (x << b) | (y << g);
                win32_display_buffer[i] = v | (v << 16);
                win32_display_buffer[i + 0x8000] = win32_display_buffer[i];
            }
        }
    }
    return 1;
}

extern "C" int sub_4887F0(int r, int g, int b)
{
    int i;
    int x;
    int y;
    int z;
    DWORD v;

    r += 3;
    b += 3;
    g += 3;
    i = 0;
    for (x = 0; x < 32; x++) {
        for (y = 0; y < 32; y++) {
            for (z = 0; z < 32; z++, i++) {
                v = (z << r) | (x << b) | (y << g);
                win32_display_buffer[i] = v;
                win32_display_buffer[i + 0x8000] = v;
            }
        }
    }
    return 1;
}

extern "C" void sub_488960(unsigned short* colors);

extern "C" void sub_488890(void)
{
    int i;
    int j;
    int changed;

    for (i = 10; i < 246; i++) {
        do {
            changed = 0;
            for (j = 0; j < 10; j++) {
                if (win32_palette[i][2] == win32_palette[j][2] && win32_palette[i][1] == win32_palette[j][1] &&
                    win32_palette[i][0] == win32_palette[j][0]) {
                    win32_palette[i][0]++;
                    changed = 1;
                }
            }
            for (j = 246; j < 256; j++) {
                if (win32_palette[i][2] == win32_palette[j][2] && win32_palette[i][1] == win32_palette[j][1] &&
                    win32_palette[i][0] == win32_palette[j][0]) {
                    win32_palette[i][0]++;
                    changed = 1;
                }
            }
        } while (changed);
    }
    for (i = 0; i < 256; i++) {
        win32_system_palette[i][0] = win32_palette[i][2];
        win32_system_palette[i][1] = win32_palette[i][1];
        win32_system_palette[i][2] = win32_palette[i][0];
        win32_system_palette[i][3] = 4;
    }
    dd_set_palette(&win32_system_palette[10], 10, 236);
}

extern "C" void sub_488960(unsigned short* colors)
{
    int i;

    dd_get_palette(win32_system_palette, 0, 256);
    for (i = 0; i < 256; i++) {
        win32_palette[i][2] = win32_system_palette[i][0];
        win32_palette[i][1] = win32_system_palette[i][1];
        win32_palette[i][0] = win32_system_palette[i][2];
    }
    for (i = 10; i < 246; i++) {
        win32_palette[i][2] = colors[i - 10] << 3;
        win32_palette[i][1] = (unsigned char)(colors[i - 10] >> 5) << 3;
        win32_palette[i][0] = (unsigned char)(colors[i - 10] >> 10) << 3;
    }
}

extern "C" void sub_488A10(void);

extern "C" void sub_4889F0(void* palette)
{
    sub_488960((unsigned short*)palette);
    sub_488A10();
    sub_488890();
}

extern "C" void sub_488A10(void)
{
    char name[0x100];
    FILE* f;
    char* path;
    DWORD* buf;
    unsigned short* src;
    DWORD c;
    int i;

    sprintf(name, "PAL%01X%01d%01d.DAT", win32_palette_stage, win32_palette_substage, 0);
    path = sub_403D40(name);
    f = fopen(path, "rb");
    if (f) {
        buf = win32_display_buffer;
        fread(buf, 2, 0x8000, f);
        i = 0x8000;
        src = (unsigned short*)buf;
        for (; i < 0x10000; i++) {
            c = *src++;
            win32_display_buffer[i] = c | (c << 16);
        }
        for (i = 0; i < 0x8000; i++) {
            win32_display_buffer[i] = win32_display_buffer[i + 0x8000];
        }
        fclose(f);
    }
}

extern "C" int VSync(int mode)
{
    return 1;
}

extern "C" void func_80012E18(unsigned char* start, unsigned char* end)
{
    DWORD value;

    value = 0;
    *(int*)&end = ((end - start) >> 2) + 1;
    __asm {
        mov edi, start
        mov eax, value
        mov ecx, end
        cld
        rep stosd
    }
}

extern "C" int sub_488B10(void)
{
    return 0;
}

extern "C" int sub_488B20(void)
{
    return 0;
}

extern "C" int sub_488B30(void)
{
    return 0;
}

extern "C" int sub_488B40(void)
{
    return 0;
}

struct PsxRect {
    short x;
    short y;
    short w;
    short h;
};

struct PsxDispEnv {
    PsxRect disp;
    PsxRect screen;
    unsigned char isinter;
    unsigned char isrgb24;
    unsigned char pad0;
    unsigned char pad1;
};

extern "C" void sub_488B50(PsxRect* rect)
{
    win32_display_area[0] = rect->x;
    win32_display_area[1] = rect->y;
    win32_display_area[2] = rect->w;
    win32_display_area[3] = rect->h;
}

extern "C" PsxDispEnv* SetDefDispEnv(PsxDispEnv* env, int x, int y, int w, int h)
{
    env->disp.x = x;
    env->disp.y = y;
    env->disp.w = w;
    env->disp.h = h;
    env->screen.x = 0;
    env->screen.y = 0;
    env->screen.w = 256;
    env->screen.h = 240;
    env->isinter = 0;
    env->isrgb24 = 0;
    return env;
}

struct PsxDrawEnv {
    PsxRect clip;
    short ofs[2];
    PsxRect tw;
    unsigned short tpage;
    unsigned char dtd;
    unsigned char dfe;
    unsigned char isbg;
    unsigned char r0;
    unsigned char g0;
    unsigned char b0;
};

extern "C" PsxDrawEnv* SetDefDrawEnv(PsxDrawEnv* env, int x, int y, int w, int h)
{
    env->clip.x = x;
    env->clip.y = y;
    env->clip.w = w;
    env->clip.h = h;
    env->ofs[0] = x;
    env->ofs[1] = y;
    env->tw.x = 0;
    env->tw.y = 0;
    env->tw.w = 0;
    env->tw.h = 0;
    env->tpage = 10;
    env->dtd = 1;
    env->dfe = 1;
    env->isbg = 0;
    env->r0 = 0;
    env->g0 = 0;
    env->b0 = 0;
    return env;
}

extern "C" int ClearImage(PsxRect* rect, unsigned char r, unsigned char g, unsigned char b)
{
    unsigned short* p;
    DWORD color;
    int n;
    int i;

    p = win32_vram_pixels + rect->y * 1024 + rect->x;
    color = ((b >> 3) << 10) | ((g >> 3) << 5) | (r >> 3);
    color |= color << 16;
    for (i = 0; i < rect->h; i++) {
        n = rect->w / 2;
        __asm {
            mov edi, p
            mov eax, color
            mov ecx, n
            cld
            rep stosd
        }
        p += 1024;
    }
    return 0;
}

extern "C" int DrawSync(int mode)
{
    return 0;
}

extern "C" int sub_488ED0(void)
{
    return 0;
}

extern "C" int sub_488EE0(void)
{
    return 0;
}

extern "C" void sub_488EF0(void)
{
}

struct TextureDesc {
    int field_0;
    unsigned short key;
    unsigned short field_6;
    int field_8;
};

extern "C" {
extern TextureDesc win32_texture_descriptors[];
extern unsigned short win32_clut_generations[];
}

extern "C" int LoadImage(PsxRect* rect, DWORD* p)
{
    unsigned short* dst;
    int i;
    int j;
    int x;
    int y;

    dst = win32_vram_pixels + rect->y * 1024 + rect->x;
    for (i = 0; i < rect->h; i++) {
        for (j = 0; j < rect->w / 2; j++) {
            ((DWORD*)dst)[j] = p[j];
        }
        p += rect->w / 2;
        dst += 1024;
    }
    for (y = rect->y; y < rect->y + rect->h; y += 16) {
        for (x = rect->x; x < rect->x + rect->w; x += 4) {
            win32_texture_descriptors[(y & ~15) * 16 + (x >> 2)].key = 0xFFFF;
        }
    }
    for (y = rect->y; y < rect->y + rect->h; y++) {
        for (x = rect->x; x < rect->x + rect->w; x += 16) {
            win32_clut_generations[(y << 6) | ((x >> 4) & 0x3F)]++;
        }
    }
    return 0;
}

extern "C" int StoreImage(PsxRect* rect, DWORD* p)
{
    unsigned short* src;
    int i;
    int j;

    src = win32_vram_pixels + rect->y * 1024 + rect->x;
    for (i = 0; i < rect->h; i++) {
        for (j = 0; j < rect->w / 2; j++) {
            p[j] = ((DWORD*)src)[j];
        }
        src += 1024;
        p += rect->w / 2;
    }
    return 0;
}

extern "C" int MoveImage(PsxRect* rect, int x0, int y0)
{
    unsigned short* src;
    unsigned short* dst;
    int i;
    int j;
    int x;
    int y;

    src = win32_vram_pixels + rect->y * 1024 + rect->x;
    dst = win32_vram_pixels + y0 * 1024 + x0;
    for (i = 0; i < rect->h; i++) {
        for (j = 0; j < rect->w / 2; j++) {
            ((DWORD*)dst)[j] = ((DWORD*)src)[j];
        }
        dst += 1024;
        src += 1024;
    }
    for (y = y0; y < y0 + rect->h; y += 16) {
        for (x = x0; x < x0 + rect->w; x += 4) {
            win32_texture_descriptors[(y & ~15) * 16 + (x >> 2)].key = 0xFFFF;
        }
    }
    for (y = y0; y < y0 + rect->h; y++) {
        for (x = x0; x < x0 + rect->w; x += 16) {
            win32_clut_generations[(y << 6) | ((x >> 4) & 0x3F)]++;
        }
    }
    return 0;
}

struct TextureCacheEntry {
    int key;
    int used;
    unsigned char data[0x200];
};

extern "C" {
extern TextureCacheEntry win32_texture_cache[0x400];
extern int win32_texture_cache_cursor;
extern DisplayFormat win32_display_saved;
}

extern "C" void sub_489250(void)
{
    int i;

    for (i = 0; i < 0x400; i++) {
        win32_texture_cache[i].used = 0;
        win32_texture_cache[i].key = -1;
    }
    for (i = 0; i < 0x2400; i++) {
        win32_texture_descriptors[i].field_8 = -1;
    }
    win32_texture_cache_cursor = 0;
}

extern "C" int ResetGraph(int mode)
{
    win32_display_saved.r = win32_display.r;
    win32_display_saved.g = win32_display.g;
    win32_display_saved.b = win32_display.b;
    win32_display_saved.low = win32_display.low;
    win32_display_saved.inv = win32_display.inv;
    win32_display_saved.mask = win32_display.mask;
    win32_display_saved.half = win32_display.half;
    sub_489250();
    return 0;
}

extern "C" int sub_4892F0(void)
{
    return 0;
}

extern "C" DWORD* ClearOTag(DWORD* ot, int n)
{
    int i;

    for (i = 0; i < n - 1; i++) {
        ot[i] = (DWORD)&ot[i + 1];
    }
    ot[i] = 0;
    return ot;
}

extern "C" DWORD* ClearOTagR(DWORD* ot, int n)
{
    int i;

    for (i = n - 1; i > 0; i--) {
        ot[i] = (DWORD)&ot[i - 1];
    }
    ot[0] = 0;
    return ot;
}

extern "C" int sub_489360(void)
{
    return 0;
}

extern "C" int sub_489370(void)
{
    return 0;
}

extern "C" int sub_489380(void)
{
    return 0;
}

extern "C" unsigned short GetClut(int x, int y)
{
    return ((x >> 4) & 0x3F) | (y << 6);
}

extern "C" unsigned short GetTPage(int tp, int abr, int x, int y)
{
    return ((((abr & 3) | (tp & 3) << 2) << 3 | (y & 0x200)) << 2) | ((((x >> 2) & 0xF0) | (y & 0x100)) >> 4);
}

extern "C" unsigned short LoadClut(DWORD* clut, int x, int y)
{
    DWORD* dst;
    int i;

    dst = (DWORD*)(win32_vram_pixels + y * 1024 + x);
    for (i = 0; i < 0x80; i++) {
        dst[i] = clut[i];
    }
    return (y << 6) | ((x >> 4) & 0x3F);
}

extern "C" unsigned short LoadTPage(DWORD* pix, int tp, int abr, int x, int y, int w, int h)
{
    PsxRect rect;

    rect.h = h;
    rect.w = w >> (2 - tp);
    rect.x = x;
    rect.y = y;
    LoadImage(&rect, pix);
    return ((((tp & 3) << 2 | (abr & 3)) << 3 | (y & 0x200)) << 2) | ((x >> 6) & 0xF) | ((y >> 4) & 0x10);
}

typedef void (*PrimHandler)(DWORD* prim);

extern "C" {
extern PrimHandler win32_prim_handlers[];
extern int win32_gpu_state;
}

extern "C" void AddPrim(DWORD* ot, DWORD* prim)
{
    *prim = (*prim & 0x80000000) | (*ot & 0x7FFFFFFF);
    *ot = (DWORD)prim;
}

extern "C" void DrawOTag(DWORD* p)
{
    if (p != 0) {
        do {
            if (*p & 0x80000000) {
                win32_prim_handlers[((unsigned char*)p)[7]](p);
            }
            p = (DWORD*)(*p & 0x7FFFFFFF);
        } while (p != 0);
    }
}

extern "C" void sub_489520(void)
{
}

extern "C" void SetDispMask(int mask)
{
    win32_gpu_state = mask;
    win32_display_mask = mask;
}

extern "C" void SetDrawMode(DWORD* p, int dfe, int dtd, int tpage, PsxRect* tw)
{
    p[1] = 0;
    p[2] = 0;
    p[0] |= 0x80000000;
    ((unsigned char*)p)[7] = 0xE0;
    if (dfe) {
        p[1] |= 0x400;
    }
    if (dtd) {
        p[1] |= 0x200;
    }
    if (tpage) {
        p[1] |= tpage & 0x9FF;
    }
    if (tw) {
        p[2] = ((tw->x >> 3) & 0x1F) << 10;
        p[2] |= ((tw->y >> 3) & 0x1F) << 15;
        p[2] |= (-tw->w >> 3) & 0x1F;
        p[2] |= ((-tw->h >> 3) & 0x1F) << 5;
    }
}

extern "C" void SetDrawTPage(DWORD* p, int dfe, int dtd, int tpage)
{
    p[1] = 0;
    p[0] |= 0x80000000;
    ((unsigned char*)p)[7] = 0xE1;
    if (dfe) {
        p[1] |= 0x400;
    }
    if (dtd) {
        p[1] |= 0x200;
    }
    if (tpage) {
        p[1] |= tpage & 0x9FF;
    }
}

extern "C" void sub_489650(void)
{
}

extern "C" void sub_489660(void)
{
}

extern "C" void sub_489670(void)
{
}

extern "C" void sub_489680(void)
{
}

extern "C" void sub_489690(void)
{
}

extern "C" void sub_4896A0(void)
{
}

extern "C" void sub_4896B0(void)
{
}

extern "C" void SetPolyF3(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x20;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyF4(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x28;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyFT3(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x24;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyFT4(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x2C;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyG3(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x30;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyG4(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x38;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyGT3(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x34;
    p[0] |= 0x80000000;
}

extern "C" void SetPolyGT4(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x3C;
    p[0] |= 0x80000000;
}

extern "C" void SetSemiTrans(DWORD* p, int abe)
{
    if (abe) {
        ((unsigned char*)p)[7] |= 2;
    } else {
        ((unsigned char*)p)[7] &= ~2;
    }
}

extern "C" void SetShadeTex(DWORD* p, int tge)
{
    if (tge) {
        ((unsigned char*)p)[7] |= 1;
    } else {
        ((unsigned char*)p)[7] &= ~1;
    }
}

extern "C" void SetSprt(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x64;
    p[0] |= 0x80000000;
}

extern "C" void SetSprt16(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x7C;
    p[0] |= 0x80000000;
}

extern "C" void SetSprt8(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x74;
    p[0] |= 0x80000000;
}

extern "C" void SetTile(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x60;
    p[0] |= 0x80000000;
}

extern "C" void SetTile1(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x68;
    p[0] |= 0x80000000;
}

extern "C" void SetTile16(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x78;
    p[0] |= 0x80000000;
}

extern "C" void SetTile8(DWORD* p)
{
    ((unsigned char*)p)[7] = 0x70;
    p[0] |= 0x80000000;
}

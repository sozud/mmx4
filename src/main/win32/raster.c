
typedef unsigned long DWORD;

struct GpuState {
    int display_mask;
    short clip_x;
    short clip_y;
    short clip_w;
    short clip_h;
    short offset_x;
    short offset_y;
    short tw_x;
    short tw_y;
    short tw_w;
    short tw_h;
    unsigned short tpage;
    int tex_depth;
    int blend;
    int page_x;
    int page_y;
    short clip_left;
    short clip_top;
    short clip_right;
    short clip_bottom;
};

typedef struct PrimTile {
    DWORD tag;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;
    short x;
    short y;
    short w;
    short h;
} PrimTile;

typedef struct PrimSprt {
    DWORD tag;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;
    short x;
    short y;
    unsigned char u;
    unsigned char v;
    unsigned short clut;
    short w;
    short h;
} PrimSprt;

extern struct GpuState win32_gpu_state;
extern unsigned short* win32_vram_pixels;
extern int win32_edge_points[][2];
extern int win32_span_right[];
extern int win32_span_left[];
extern unsigned short win32_scanline[];
struct Color {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;
};

extern struct Color win32_span_color_left[];
extern struct Color win32_span_color_right[];
extern unsigned short win32_texel_span[];
extern int win32_span_uv_left[][2];
extern int win32_span_uv_right[][2];

void sub_48C330(PrimSprt* p, int w, int h);
void sub_48C560(PrimSprt* p, int flag);
void sub_48D140(PrimTile* p, int w, int h);
void sub_48D250(unsigned short* dst, int w, int h, unsigned short color);
void sub_48D2B0(unsigned short* dst, int w, int h, unsigned short color);

void sub_48A770(DWORD* p)
{
    unsigned int t;

    win32_gpu_state.tpage = (unsigned short)p[1] & 0x9FF;
    win32_gpu_state.tw_x = ((p[2] >> 10) & 0x1F) << 3;
    win32_gpu_state.tw_y = ((p[2] >> 15) & 0x1F) << 3;
    win32_gpu_state.tw_w = 0x100 - ((p[2] & 0x1F) << 3);
    win32_gpu_state.tw_h = 0x100 - (((p[2] >> 5) & 0x1F) << 3);
    t = win32_gpu_state.tpage;
    win32_gpu_state.tex_depth = (t >> 7) & 3;
    win32_gpu_state.blend = (t >> 5) & 3;
    win32_gpu_state.page_x = (t & 0xF) << 6;
    win32_gpu_state.page_y = ((t >> 2) & 0x200) + ((t & 0x10) << 4);
}

void sub_48A830(DWORD* p)
{
    unsigned int t;

    win32_gpu_state.tpage = (unsigned short)p[1] & 0x9FF;
    t = win32_gpu_state.tpage;
    win32_gpu_state.tex_depth = (t >> 7) & 3;
    win32_gpu_state.blend = (t >> 5) & 3;
    win32_gpu_state.page_x = (t & 0xF) << 6;
    win32_gpu_state.page_y = ((t >> 2) & 0x200) + ((t & 0x10) << 4);
}

void sub_48A8A0(int y, int xmin, int xmax, unsigned short* line, int blend)
{
    struct Color c0;
    struct Color c1;
    int r0;
    int g0;
    int b0;
    int r1;
    int g1;
    int b1;
    int left;
    int right;
    int len;
    int dr;
    int dg;
    int db;
    int r;
    int g;
    int b;
    unsigned short* p;
    unsigned short c;
    unsigned short d;

    c0 = win32_span_color_left[y];
    right = win32_span_right[y];
    c1 = win32_span_color_right[y];
    r0 = c0.r;
    g0 = c0.g;
    b0 = c0.b;
    r1 = c1.r;
    g1 = c1.g;
    b1 = c1.b;
    left = win32_span_left[y];
    len = right - left;
    if (len == 0) {
        return;
    }
    if (right > xmax) {
        right = xmax;
    }
    if (right <= xmin) {
        return;
    }
    if (blend) {
        dr = ((r0 - r1) << 16) / len;
        dg = ((g0 - g1) << 16) / len;
        db = ((b0 - b1) << 16) / len;
        r = dr / 2 + (r1 << 16);
        g = dg / 2 + (g1 << 16);
        b = db / 2 + (b1 << 16);
        switch (win32_gpu_state.blend) {
        case 0:
            p = &line[left];
            for (; left < right; left++) {
                if (left >= xmin) {
                    c = ((b >> 19) << 10) | ((g >> 19) << 5) | (r >> 19);
                    *p = ((*p ^ c) >> 1 & 0x3DEF) + (*p & c);
                }
                p++;
                r += dr;
                g += dg;
                b += db;
            }
            break;
        case 1:
            p = &line[left];
            for (; left < right; left++) {
                if (left >= xmin) {
                    c = ((b >> 19) << 10) | ((g >> 19) << 5) | (r >> 19);
                    c = (c & 0x7BDF) + (*p & 0x7BDF);
                    d = c & 0x8420;
                    *p = (d - (d >> 5)) | (c & 0x7BDF);
                }
                p++;
                r += dr;
                g += dg;
                b += db;
            }
            break;
        }
    } else {
        dr = ((r0 - r1) << 16) / len;
        dg = ((g0 - g1) << 16) / len;
        db = ((b0 - b1) << 16) / len;
        r = dr / 2 + (r1 << 16);
        g = dg / 2 + (g1 << 16);
        b = db / 2 + (b1 << 16);
        p = &line[left];
        for (; left < right; left++) {
            if (left >= xmin) {
                *p = ((b >> 19) << 10) | ((g >> 19) << 5) | (r >> 19);
            }
            r += dr;
            b += db;
            g += dg;
            p++;
        }
    }
}

void sub_48B210(int y0, int y1, struct Color c0, struct Color c1, DWORD* out)
{
    int bottom;
    int len;
    int r0;
    int g0;
    int b0;
    int r1;
    int g1;
    int b1;
    int dr;
    int dg;
    int db;
    int r;
    int g;
    int b;
    int y;

    if (y1 > win32_gpu_state.clip_y && y0 < (bottom = win32_gpu_state.clip_y + win32_gpu_state.clip_h)) {
        r0 = c0.r;
        g0 = c0.g;
        b0 = c0.b;
        r1 = c1.r;
        g1 = c1.g;
        b1 = c1.b;
        len = (y1 - y0) * 2;
        if (y1 > bottom) {
            y1 = bottom;
        }
        dr = ((r1 - r0) << 17) / len;
        dg = ((g1 - g0) << 17) / len;
        db = ((b1 - b0) << 17) / len;
        r = dr / 2 + (r0 << 16);
        g = dg / 2 + (g0 << 16);
        b = db / 2 + (b0 << 16);
        out = &out[y0];
        for (y = y0; y < y1; y++) {
            if (y >= 0) {
                *out = ((b >> 16) << 16) | ((g >> 16) << 8) | (r >> 16);
            }
            out++;
            r += dr;
            g += dg;
            b += db;
        }
    }
}

void sub_48B340(int x0, int x1, int y0, int y1, int* edge)
{
    int bottom;
    int dy;
    int dx;
    int sx;
    int err;
    int n;
    int* p;
    int x;

    if (y0 > y1) {
        y0 ^= y1;
        x0 ^= x1;
        y1 ^= y0;
        x1 ^= x0;
        y0 ^= y1;
        x0 ^= x1;
    }
    if (y1 > win32_gpu_state.clip_y && y0 < (bottom = win32_gpu_state.clip_y + win32_gpu_state.clip_h)) {
        dy = y1 - y0;
        dx = x1 - x0;
        if (dx < 0) {
            dx = -dx;
            sx = -1;
        } else {
            sx = 1;
        }
        if (y1 > bottom) {
            y1 = bottom;
        }
        if (dx > dy) {
            err = dx / 2;
            x = x0;
            n = dx;
            p = &edge[y0];
            while (n--) {
                if (y0 >= 0) {
                    *p = x;
                }
                x += sx;
                err -= dy;
                if (err <= 0) {
                    y0++;
                    p++;
                    err += dx;
                    if (y0 > y1) {
                        return;
                    }
                }
            }
        } else {
            err = dy / 2;
            x = x0;
            n = y1 - y0;
            p = &edge[y0];
            while (n--) {
                if (y0 >= 0) {
                    *p = x;
                }
                err -= dx;
                y0++;
                p++;
                if (err <= 0) {
                    x += sx;
                    err += dy;
                }
            }
        }
    }
}

void sub_48B9F0(DWORD* p);
void sub_48BCD0(DWORD* p);

void sub_48BF70(DWORD* p)
{
    DWORD t[5];

    t[1] = p[1];
    t[2] = p[2];
    t[3] = p[3];
    t[4] = p[4];
    sub_48BCD0(t);
    t[2] = p[5];
    sub_48BCD0(t);
}

void sub_48BFC0(DWORD* p)
{
    DWORD t[7];

    t[1] = p[1];
    t[3] = p[3];
    t[5] = p[5];
    t[2] = p[2];
    t[4] = p[4];
    t[6] = p[6];
    sub_48B9F0(t);
    t[2] = p[8];
    t[1] = p[7];
    ((unsigned char*)t)[7] = ((unsigned char*)p)[7];
    sub_48B9F0(t);
}

typedef struct PrimFT4 {
    DWORD tag;
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char code;
    short x0;
    short y0;
    unsigned char u0;
    unsigned char v0;
    unsigned short clut;
    short x1;
    short y1;
    unsigned char u1;
    unsigned char v1;
    unsigned short tpage;
    short x2;
    short y2;
    unsigned char u2;
    unsigned char v2;
    unsigned short pad1;
    short x3;
    short y3;
    unsigned char u3;
    unsigned char v3;
    unsigned short pad2;
} PrimFT4;

void sub_48B460(DWORD* p);

void sub_48C030(PrimFT4* p)
{
    DWORD s[4];
    DWORD t[8];
    unsigned int tp;

    if (p->x1 - p->x0 == 16 && p->x3 - p->x2 == 16 && p->y2 - p->y0 == 16 && p->y3 - p->y1 == 16 && p->u0 - p->u1 == 16 && p->u2 - p->u3 == 16 && p->v2 - p->v0 == 16 && p->v3 - p->v1 == 16 && p->x0 == p->x2 && p->x1 == p->x3 && p->y0 == p->y1 && p->y2 == p->y3 && p->u0 == p->u2 && p->u1 == p->u3 && p->v0 == p->v1 && p->v2 == p->v3) {
        ((PrimSprt*)s)->tag = *(DWORD*)&p->r;
        ((PrimSprt*)s)->x = p->x0;
        ((PrimSprt*)s)->y = p->y0;
        ((PrimSprt*)s)->u = p->u1 + 1;
        ((PrimSprt*)s)->v = p->v0;
        ((PrimSprt*)s)->clut = p->clut;
        win32_gpu_state.tex_depth = (p->tpage >> 7) & 3;
        win32_gpu_state.blend = (p->tpage >> 5) & 3;
        win32_gpu_state.page_x = (p->tpage & 0xF) << 6;
        win32_gpu_state.page_y = ((p->tpage & 0x10) << 4) + ((p->tpage >> 2) & 0x200);
        sub_48C560((PrimSprt*)s, 1);
        tp = win32_gpu_state.tpage;
        win32_gpu_state.tex_depth = (tp >> 7) & 3;
        win32_gpu_state.blend = (tp >> 5) & 3;
        win32_gpu_state.page_x = (tp & 0xF) << 6;
        win32_gpu_state.page_y = ((tp >> 2) & 0x200) + ((tp & 0x10) << 4);
        return;
    }
    t[1] = ((DWORD*)p)[1];
    t[2] = ((DWORD*)p)[2];
    t[3] = ((DWORD*)p)[3];
    t[4] = ((DWORD*)p)[4];
    t[5] = ((DWORD*)p)[5];
    t[6] = ((DWORD*)p)[6];
    t[7] = ((DWORD*)p)[7];
    sub_48B460(t);
    t[2] = ((DWORD*)p)[8];
    *(unsigned short*)&t[3] = *(unsigned short*)&p->u3;
    sub_48B460(t);
}

void sub_48C2C0(PrimSprt* p)
{
    sub_48C330(p, 8, 8);
}

void sub_48C2E0(PrimSprt* p)
{
    if (win32_gpu_state.tex_depth == 0) {
        sub_48C560(p, 0);
        return;
    }
    sub_48C330(p, 16, 16);
}

void sub_48C310(PrimSprt* p)
{
    sub_48C330(p, p->w, p->h);
}

void sub_48CBD0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h);
void sub_48CDA0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h);
void sub_48CE80(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h);
void sub_48CF30(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h);
void sub_48D000(unsigned short* dst, unsigned short* src, int w, int h);
void sub_48D050(unsigned short* dst, unsigned short* src, int w, int h);

void sub_48C330(PrimSprt* p, int w, int h)
{
    int x0;
    int y0;
    int x1;
    int y1;
    int t;
    unsigned short* dst;
    unsigned short* src;
    unsigned short* clut;

    x0 = 0;
    y0 = 0;
    x1 = w;
    y1 = h;
    t = win32_gpu_state.clip_left - p->x;
    if (t > 0) {
        x0 = t;
    }
    t = win32_gpu_state.clip_top - p->y;
    if (t > 0) {
        y0 = t;
    }
    t = win32_gpu_state.clip_right - p->x;
    if (t < w) {
        x1 = t;
    }
    t = win32_gpu_state.clip_bottom - p->y;
    if (t < h) {
        y1 = t;
    }
    if (x0 < x1 && y0 < y1) {
        dst = &win32_vram_pixels[((p->y + y0 + win32_gpu_state.offset_y) << 10) + x0 + p->x + win32_gpu_state.offset_x];
        switch (win32_gpu_state.tex_depth) {
        case 0:
            src = &win32_vram_pixels[((p->v + y0 + win32_gpu_state.page_y) << 10) + win32_gpu_state.page_x + (p->u >> 2)];
            clut = &win32_vram_pixels[p->clut << 4];
            if (p->code & 2) {
                sub_48CDA0(dst, src, clut, x0, x1, y1 - y0);
                return;
            }
            sub_48CBD0(dst, src, clut, x0, x1, y1 - y0);
            break;
        case 1:
            src = &win32_vram_pixels[((p->v + y0 + win32_gpu_state.page_y) << 10) + win32_gpu_state.page_x + (p->u >> 1)];
            clut = &win32_vram_pixels[p->clut << 4];
            if (p->code & 2) {
                sub_48CF30(dst, src, clut, x0, x1, y1 - y0);
                return;
            }
            sub_48CE80(dst, src, clut, x0, x1, y1 - y0);
            break;
        case 2:
            src = &win32_vram_pixels[((p->v + y0 + win32_gpu_state.page_y) << 10) + win32_gpu_state.page_x + p->u];
            if (p->code & 2) {
                sub_48D050(dst, src, x1 - x0, y1 - y0);
                return;
            }
            sub_48D000(dst, src, x1 - x0, y1 - y0);
            break;
        }
    }
}

void sub_48C8E0(unsigned short* src, unsigned short* dst, unsigned short* clut)
{
    int i;
    int j;
    unsigned short* s;
    unsigned short v;

    for (i = 16; i != 0; i--) {
        s = src;
        for (j = 4; j != 0; j--) {
            v = *s;
            *dst++ = clut[v & 0xF];
            *dst++ = clut[(v >> 4) & 0xF];
            *dst++ = clut[(v >> 8) & 0xF];
            *dst++ = clut[v >> 12];
            s++;
        }
        src += 0x400;
    }
}

void sub_48C970(unsigned short* dst, unsigned short* src, int w, int h)
{
    int i;

    for (; h > 0; h--) {
        for (i = w; i > 0; i--) {
            src--;
            if (*src != 0) {
                *dst = *src;
            }
            dst++;
        }
        src += 0x10 + w;
        dst += 0x400 - w;
    }
}

void sub_48C9C0(unsigned short* dst, unsigned short* src, int w, int h)
{
    int i;
    unsigned short v;

    for (; h > 0; h--) {
        for (i = w; i > 0; i--) {
            v = *src++;
            if (v != 0) {
                *dst = v;
            }
            dst++;
        }
        dst += 0x400 - w;
        src += 0x10 - w;
    }
}

void sub_48CA10(unsigned short* dst, unsigned short* src, int w, int h, int blend)
{
    int i;
    unsigned short v;
    unsigned int c;
    unsigned short d;

    switch (blend) {
    case 0:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                v = *--src;
                if (v != 0) {
                    if (v & 0x8000) {
                        v = (v & *dst) + (((v ^ *dst) >> 1) & 0x3DEF);
                    }
                    *dst = v;
                }
                dst++;
            }
            src += 0x10 + w;
            dst += 0x400 - w;
        }
        break;
    case 1:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                v = *--src;
                if (v != 0) {
                    if (v & 0x8000) {
                        c = (*dst & 0x7BDF) + (v & 0x7BDF);
                        d = c & 0x8420;
                        v = (d - (d >> 5)) | (c & 0x7BDF);
                    }
                    *dst = v;
                }
                dst++;
            }
            src += 0x10 + w;
            dst += 0x400 - w;
        }
        break;
    }
}

void sub_48A700(unsigned short* dst, unsigned short* src, int w, int h);

void sub_48CB20(unsigned short* dst, unsigned short* src, int w, int h, int blend)
{
    int i;
    unsigned short v;

    switch (blend) {
    case 0:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                v = *src++;
                if (v != 0) {
                    if (v & 0x8000) {
                        v = (v & *dst) + (((v ^ *dst) >> 1) & 0x3DEF);
                    }
                    *dst = v;
                }
                dst++;
            }
            dst += 0x400 - w;
            src += 0x10 - w;
        }
        break;
    case 1:
        sub_48A700(dst, src, w, h);
        break;
    }
}

void sub_48CCC0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h);

void sub_48CBD0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h)
{
    int u;
    unsigned short* d;
    unsigned short v;
    unsigned short c;

    if ((u0 & 3) == 0 && ((u1 - u0) & 3) == 0) {
        sub_48CCC0(dst, src, clut, u0, u1, h);
        return;
    }
    for (; h > 0; h--) {
        d = dst;
        if (u0 & 3) {
            v = src[u0 >> 2] >> ((u0 & 3) << 2);
        }
        for (u = u0; u < u1; u++, d++) {
            if ((u & 3) == 0) {
                v = src[u >> 2];
            }
            c = clut[v & 0xF];
            v >>= 4;
            if (c != 0) {
                *d = c;
            }
        }
        src += 0x400;
        dst += 0x400;
    }
}

void sub_48CCC0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h)
{
    int i;
    unsigned short* d;
    unsigned short v;
    unsigned short c;

    u0 >>= 2;
    u1 >>= 2;
    for (; h > 0; h--) {
        d = dst;
        for (i = u0; i < u1; i++, d += 4) {
            v = src[i];
            c = clut[v & 0xF];
            if (c != 0) {
                d[0] = c;
            }
            c = clut[(v >> 4) & 0xF];
            if (c != 0) {
                d[1] = c;
            }
            c = clut[(v >> 8) & 0xF];
            if (c != 0) {
                d[2] = c;
            }
            c = clut[v >> 12];
            if (c != 0) {
                d[3] = c;
            }
        }
        src += 0x400;
        dst += 0x400;
    }
}

void sub_48CDA0(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h)
{
    int u;
    unsigned short* d;
    unsigned short v;
    unsigned short c;

    for (; h > 0; h--) {
        d = dst;
        if (u0 & 3) {
            v = src[u0 >> 2] >> ((u0 & 3) << 2);
        }
        for (u = u0; u < u1; u++, d++) {
            if ((u & 3) == 0) {
                v = src[u >> 2];
            }
            c = clut[v & 0xF];
            v >>= 4;
            if (c != 0) {
                if (c & 0x8000) {
                    c = (c & *d) + (((c ^ *d) >> 1) & 0x3DEF);
                }
                *d = c;
            }
        }
        src += 0x400;
        dst += 0x400;
    }
}

void sub_48CE80(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h)
{
    int u;
    unsigned short* d;
    unsigned short v;
    unsigned short c;

    for (; h > 0; h--) {
        d = dst;
        if (u0 & 1) {
            v = src[u0 >> 1];
        }
        for (u = u0; u < u1; u++, d++) {
            if (u & 1) {
                v = (v >> 8) & 0xFF;
            } else {
                v = src[u >> 1];
            }
            c = clut[v & 0xFF];
            if (c != 0) {
                *d = c;
            }
        }
        src += 0x400;
        dst += 0x400;
    }
}

void sub_48CF30(unsigned short* dst, unsigned short* src, unsigned short* clut, int u0, int u1, int h)
{
    int u;
    unsigned short* d;
    unsigned short v;
    unsigned short c;

    for (; h > 0; h--) {
        d = dst;
        if (u0 & 1) {
            v = src[u0 >> 1];
        }
        for (u = u0; u < u1; u++, d++) {
            if (u & 1) {
                v = (v >> 8) & 0xFF;
            } else {
                v = src[u >> 1];
            }
            c = clut[v & 0xFF];
            if (c != 0) {
                if (c & 0x8000) {
                    c = (c & *d) + (((c ^ *d) >> 1) & 0x3DEF);
                }
                *d = c;
            }
        }
        src += 0x400;
        dst += 0x400;
    }
}

void sub_48D000(unsigned short* dst, unsigned short* src, int w, int h)
{
    int i;
    unsigned short v;

    for (; h > 0; h--) {
        for (i = w; i > 0; i--) {
            v = *src++;
            if (v != 0) {
                *dst = v;
            }
            dst++;
        }
        dst += 0x400 - w;
        src += 0x400 - w;
    }
}

void sub_48D050(unsigned short* dst, unsigned short* src, int w, int h)
{
    int i;
    unsigned short v;

    for (; h > 0; h--) {
        for (i = w; i > 0; i--) {
            v = *src++;
            if (v != 0) {
                if (v & 0x8000) {
                    v = (v & *dst) + (((v ^ *dst) >> 1) & 0x3DEF);
                }
                *dst = v;
            }
            dst++;
        }
        dst += 0x400 - w;
        src += 0x400 - w;
    }
}

void sub_48D0C0(PrimTile* p)
{
    sub_48D140(p, 1, 1);
}

void sub_48D0E0(PrimTile* p)
{
    sub_48D140(p, 8, 8);
}

void sub_48D100(PrimTile* p)
{
    sub_48D140(p, 16, 16);
}

void sub_48D120(PrimTile* p)
{
    sub_48D140(p, p->w, p->h);
}

void sub_48D140(PrimTile* p, int w, int h)
{
    int x0;
    int y0;
    int x1;
    int y1;
    int t;
    unsigned short* dst;
    unsigned short color;

    x0 = 0;
    y0 = 0;
    x1 = w;
    y1 = h;
    t = win32_gpu_state.clip_left - p->x;
    if (t > 0) {
        x0 = t;
    }
    t = win32_gpu_state.clip_top - p->y;
    if (t > 0) {
        y0 = t;
    }
    t = win32_gpu_state.clip_right - p->x;
    if (t < w) {
        x1 = t;
    }
    t = win32_gpu_state.clip_bottom - p->y;
    if (t < h) {
        y1 = t;
    }
    if (x0 < x1 && y0 < y1) {
        dst = &win32_vram_pixels[((y0 + p->y + win32_gpu_state.offset_y) << 10) + x0 + p->x + win32_gpu_state.offset_x];
        color = ((p->b >> 3) << 10) | ((p->g >> 3) << 5) | (p->r >> 3);
        if (color != 0) {
            if (p->code & 2) {
                sub_48D2B0(dst, x1 - x0, y1 - y0, color);
                return;
            }
            sub_48D250(dst, x1 - x0, y1 - y0, color);
        }
    }
}

void sub_48D250(unsigned short* dst, int w, int h, unsigned short color)
{
    int i;

    for (; h > 0; h--) {
        for (i = 0; i < w; i++) {
            *dst++ = color;
        }
        dst += 0x400 - w;
    }
}

void sub_48D2B0(unsigned short* dst, int w, int h, unsigned short color)
{
    int i;
    unsigned short c;
    unsigned short d;

    switch (win32_gpu_state.blend) {
    case 0:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                *dst = (((color ^ *dst) >> 1) & 0x3DEF) + (color & *dst);
                dst++;
            }
            dst += 0x400 - w;
        }
        break;
    case 1:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                c = (*dst & 0x7BDF) + (color & 0x7BDF);
                d = c & 0x8420;
                *dst = (d - (d >> 5)) | (c & 0x7BDF);
                dst++;
            }
            dst += 0x400 - w;
        }
        break;
    case 2:
        for (; h > 0; h--) {
            for (i = w; i > 0; i--) {
                c = (*dst | 0x8420) - (color & 0x7BDF);
                d = c & 0x8420;
                *dst = (d - (d >> 5)) & c & 0x7BDF;
                dst++;
            }
            dst += 0x400 - w;
        }
        break;
    }
}

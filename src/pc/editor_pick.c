#include "editor_pick.h"

#include <string.h>

struct Vertex {
    int x, y, u, v;
};

struct Shape {
    int kind;
    int textured, semi, vertices;
    int clut;
    unsigned tpage;
    struct Vertex vertex[4];
    int w, h;
};

static int sign11(uint32_t value)
{
    value &= 0x7ff;
    return value & 0x400 ? (int)value - 0x800 : (int)value;
}

static void vertex_xy(struct Vertex* vertex, uint32_t word)
{
    vertex->x = (int16_t)(word & 0xffff);
    vertex->y = (int16_t)(word >> 16);
}

static int decode(const struct EditorPickPacket* packet, unsigned tpage, struct Shape* shape)
{
    uint8_t code = packet->code;
    int index = 1;
    memset(shape, 0, sizeof(*shape));
    shape->clut = -1;
    shape->textured = (code & 0x04) != 0;
    shape->semi = (code & 0x02) != 0;
    if (code >= 0x20 && code < 0x40) {
        int gouraud = (code & 0x10) != 0;
        shape->kind = 1;
        shape->vertices = code & 0x08 ? 4 : 3;
        for (int i = 0; i < shape->vertices; i++) {
            if (gouraud && i > 0)
                index++;
            if (index >= packet->count)
                return 0;
            vertex_xy(&shape->vertex[i], packet->words[index++]);
            if (shape->textured) {
                if (index >= packet->count)
                    return 0;
                uint32_t uv = packet->words[index++];
                shape->vertex[i].u = (int)(uv & 0xff);
                shape->vertex[i].v = (int)((uv >> 8) & 0xff);
                if (i == 0)
                    shape->clut = (int)(uv >> 16);
                else if (i == 1)
                    shape->tpage = uv >> 16;
            }
        }
        return 1;
    }
    if (code >= 0x60 && code < 0x80) {
        static const int sizes[4] = { 0, 1, 8, 16 };
        int size = sizes[(code >> 3) & 3];
        shape->kind = 2;
        shape->tpage = tpage;
        if (index >= packet->count)
            return 0;
        vertex_xy(&shape->vertex[0], packet->words[index++]);
        if (shape->textured) {
            if (index >= packet->count)
                return 0;
            uint32_t uv = packet->words[index++];
            shape->vertex[0].u = (int)(uv & 0xff);
            shape->vertex[0].v = (int)((uv >> 8) & 0xff);
            shape->clut = (int)(uv >> 16);
        }
        if (size == 0) {
            if (index >= packet->count)
                return 0;
            shape->w = (int)(packet->words[index] & 0xffff);
            shape->h = (int)(packet->words[index] >> 16);
        } else {
            shape->w = shape->h = size;
        }
        return 1;
    }
    return 0;
}

static int texel(const uint16_t* vram, unsigned tpage, int clut, int u, int v,
    uint16_t* color)
{
    int base_x = (int)(tpage & 15) * 64, base_y = (int)((tpage >> 4) & 1) * 256;
    int mode = (int)((tpage >> 7) & 3);
    int row = base_y + (v & 255);
    int clut_x = (clut & 63) * 16, clut_y = (clut >> 6) & 511;
    int x, index;
    u &= 255;
    if (row >= EDITOR_PICK_VRAM_HEIGHT)
        return 0;
    if (mode == 0) {
        x = base_x + u / 4;
        if (x >= EDITOR_PICK_VRAM_WIDTH)
            return 0;
        index = (vram[row * EDITOR_PICK_VRAM_WIDTH + x] >> ((u & 3) * 4)) & 15;
    } else if (mode == 1) {
        x = base_x + u / 2;
        if (x >= EDITOR_PICK_VRAM_WIDTH)
            return 0;
        index = (vram[row * EDITOR_PICK_VRAM_WIDTH + x] >> ((u & 1) * 8)) & 255;
    } else {
        x = base_x + u;
        if (x >= EDITOR_PICK_VRAM_WIDTH)
            return 0;
        *color = vram[row * EDITOR_PICK_VRAM_WIDTH + x];
        return 1;
    }
    if (clut < 0 || clut_x + index >= EDITOR_PICK_VRAM_WIDTH)
        return 0;
    *color = vram[clut_y * EDITOR_PICK_VRAM_WIDTH + clut_x + index];
    return 1;
}

static int locate(const struct Shape* shape, int offset_x, int offset_y, int x, int y,
    struct EditorPickHit* bounds, int* u, int* v, int* has_uv)
{
    *has_uv = 0;
    if (shape->kind == 2) {
        int x0 = shape->vertex[0].x + offset_x, y0 = shape->vertex[0].y + offset_y;
        bounds->x0 = x0;
        bounds->y0 = y0;
        bounds->x1 = x0 + shape->w;
        bounds->y1 = y0 + shape->h;
        if (x < bounds->x0 || x >= bounds->x1 || y < bounds->y0 || y >= bounds->y1)
            return 0;
        *u = shape->vertex[0].u + (x - x0);
        *v = shape->vertex[0].v + (y - y0);
        *has_uv = shape->textured;
        return 1;
    }
    int min_x = 1 << 20, min_y = 1 << 20, max_x = -(1 << 20), max_y = -(1 << 20);
    for (int i = 0; i < shape->vertices; i++) {
        int vx = shape->vertex[i].x + offset_x, vy = shape->vertex[i].y + offset_y;
        if (vx < min_x)
            min_x = vx;
        if (vy < min_y)
            min_y = vy;
        if (vx > max_x)
            max_x = vx;
        if (vy > max_y)
            max_y = vy;
    }
    bounds->x0 = min_x;
    bounds->y0 = min_y;
    bounds->x1 = max_x;
    bounds->y1 = max_y;
    if (x < min_x || x >= max_x || y < min_y || y >= max_y)
        return 0;
    const struct Vertex* q = shape->vertex;
    if (shape->textured && shape->vertices == 4 && q[0].y == q[1].y && q[2].y == q[3].y && q[0].x == q[2].x && q[1].x == q[3].x && q[1].x != q[0].x && q[2].y != q[0].y) {
        int width = q[1].x - q[0].x, height = q[2].y - q[0].y;
        int dx = x - (q[0].x + offset_x), dy = y - (q[0].y + offset_y);
        *u = q[0].u + (q[1].u - q[0].u) * dx / width;
        *v = q[0].v + (q[2].v - q[0].v) * dy / height;
        *has_uv = 1;
    }
    return 1;
}

static void drawing_state(const struct EditorPickPacket* packet, int* offset_x,
    int* offset_y, unsigned* tpage)
{
    if (packet->code < 0xe0)
        return;
    for (int i = 0; i < packet->count; i++) {
        uint32_t word = packet->words[i];
        if ((word >> 24) == 0xe1) {
            *tpage = word & 0xfff;
        } else if ((word >> 24) == 0xe5) {
            *offset_x = sign11(word);
            *offset_y = sign11(word >> 11);
        }
    }
}

int editor_pick(const struct EditorPickPacket* packets, int count, int x, int y,
    int offset_x, int offset_y, unsigned tpage, const uint16_t* vram,
    struct EditorPickHit* hit)
{
    struct Shape shape;
    if (!hit)
        return 0;
    memset(hit, 0, sizeof(*hit));
    hit->clut = -1;
    hit->packet = -1;
    for (int i = 0; packets && i < count; i++) {
        struct EditorPickHit bounds = { 0 };
        int u, v, has_uv;
        drawing_state(&packets[i], &offset_x, &offset_y, &tpage);
        if (!decode(&packets[i], tpage, &shape))
            continue;
        if (!shape.textured && shape.semi)
            continue;
        if (!locate(&shape, offset_x, offset_y, x, y, &bounds, &u, &v, &has_uv))
            continue;
        if (has_uv && vram) {
            uint16_t color;
            if (!texel(vram, shape.tpage, shape.clut, u, v, &color) || color == 0)
                continue;
        }
        *hit = bounds;
        hit->found = 1;
        hit->packet = i;
        hit->textured = shape.textured;
        hit->clut = shape.textured && ((shape.tpage >> 7) & 3) != 2 ? shape.clut : -1;
    }
    return hit->found;
}

int editor_pick_clut_users(const struct EditorPickPacket* packets, int count,
    unsigned clut)
{
    struct Shape shape;
    int users = 0;
    for (int i = 0; packets && i < count; i++)
        if (decode(&packets[i], 0, &shape) && shape.textured && shape.clut == (int)clut)
            users++;
    return users;
}

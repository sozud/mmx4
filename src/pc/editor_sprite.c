#include "editor_sprite.h"

#include <string.h>

static uint16_t read16(const uint8_t* p)
{
    return (uint16_t)p[0] | (uint16_t)((uint16_t)p[1] << 8);
}

void editor_sprite_stage_source(struct EditorSpriteSource* source,
    const uint8_t* frames, uint16_t texture, uint16_t clut)
{
    if (source)
        *source = (struct EditorSpriteSource) { frames, texture, clut, 0, 0, 0x41 };
}

static void put_pixel(uint8_t* rgba, int x, int y, uint16_t color)
{
    if (x < 0 || x >= EDITOR_SPRITE_SIZE || y < 0 || y >= EDITOR_SPRITE_SIZE || color == 0)
        return;
    uint8_t* pixel = rgba + ((size_t)y * EDITOR_SPRITE_SIZE + x) * 4;
    pixel[0] = (uint8_t)(((color & 31) * 255 + 15) / 31);
    pixel[1] = (uint8_t)((((color >> 5) & 31) * 255 + 15) / 31);
    pixel[2] = (uint8_t)((((color >> 10) & 31) * 255 + 15) / 31);
    pixel[3] = 255;
}

int editor_sprite_render(const struct EditorSpriteSource* source,
    const uint16_t* vram, uint8_t* rgba, size_t rgba_bytes)
{
    if (!source || !source->frames || !vram || !rgba || rgba_bytes < (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4)
        return 0;
    memset(rgba, 0, (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4);
    const uint8_t* header = source->frames + (size_t)source->frame_index * 4;
    unsigned count = read16(header);
    const uint8_t* tiles = source->frames + (size_t)read16(header + 2) * 4;
    if (count == 0 || count > 128)
        return 0;
    for (unsigned i = 0; i < count; i++, tiles += 4) {
        unsigned flags = tiles[0];
        unsigned index = source->texture + (tiles[1] | ((flags & 3) << 8));
        if (source->active & 0x40)
            index = ((index / 176) << 8) + index % 176 + 0x600;
        if (source->active & 0x20)
            index = ((index / 80) << 8) + index % 80 + 0x5B0;
        unsigned tpage = (index >> 8) | 0x20;
        int page_x = (int)(tpage & 15) * 64;
        int page_y = (int)((tpage >> 4) & 1) * 256;
        int u0 = (int)((index * 16) & 255);
        int v0 = (int)(index & 0xF0);
        int clut = (source->clut & 0x8000) ? 0x7840 : (int)source->clut + (int)((flags & 12) >> 2);
        if (!(source->clut & 0x8000) && (clut & 0x30))
            clut += 0x30;
        int clut_x = (clut & 63) * 16, clut_y = clut / 64;
        int flip_x = !!((flags & 0x40) ^ source->flipped);
        int flip_y = !!(flags & 0x80);
        int x0 = (int)(int8_t)tiles[2];
        if (source->flipped)
            x0 = -x0 - 16;
        int y0 = (int)(int8_t)tiles[3];
        for (int y = 0; y < 16; y++) {
            int sy = page_y + ((v0 + (flip_y ? 15 - y : y)) & 255);
            for (int x = 0; x < 16; x++) {
                int u = (u0 + (flip_x ? 15 - x : x)) & 255;
                int sx = page_x + (u >> 2);
                if (sx >= EDITOR_VRAM_WIDTH || sy >= EDITOR_VRAM_HEIGHT || clut_x + 15 >= EDITOR_VRAM_WIDTH || clut_y >= EDITOR_VRAM_HEIGHT)
                    continue;
                uint16_t word = vram[(size_t)sy * EDITOR_VRAM_WIDTH + sx];
                unsigned palette = (word >> ((u & 3) * 4)) & 15;
                uint16_t color = vram[(size_t)clut_y * EDITOR_VRAM_WIDTH + clut_x + palette];
                put_pixel(rgba, 128 + x0 + x, 128 + y0 + y, color);
            }
        }
    }
    return 1;
}

int editor_sprite_bounds(const uint8_t* rgba, size_t rgba_bytes,
    struct EditorSpriteBounds* bounds)
{
    if (!rgba || !bounds || rgba_bytes < (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4)
        return 0;
    int x0 = EDITOR_SPRITE_SIZE, y0 = EDITOR_SPRITE_SIZE, x1 = 0, y1 = 0;
    for (int y = 0; y < EDITOR_SPRITE_SIZE; y++) {
        for (int x = 0; x < EDITOR_SPRITE_SIZE; x++) {
            if (!rgba[((size_t)y * EDITOR_SPRITE_SIZE + x) * 4 + 3])
                continue;
            if (x < x0)
                x0 = x;
            if (y < y0)
                y0 = y;
            if (x + 1 > x1)
                x1 = x + 1;
            if (y + 1 > y1)
                y1 = y + 1;
        }
    }
    if (x1 <= x0 || y1 <= y0)
        return 0;
    int side = x1 - x0 > y1 - y0 ? x1 - x0 : y1 - y0;
    side += 12;
    if (side > EDITOR_SPRITE_SIZE)
        side = EDITOR_SPRITE_SIZE;
    int center_x = (x0 + x1) / 2, center_y = (y0 + y1) / 2;
    x0 = center_x - side / 2;
    y0 = center_y - side / 2;
    if (x0 < 0)
        x0 = 0;
    if (y0 < 0)
        y0 = 0;
    if (x0 + side > EDITOR_SPRITE_SIZE)
        x0 = EDITOR_SPRITE_SIZE - side;
    if (y0 + side > EDITOR_SPRITE_SIZE)
        y0 = EDITOR_SPRITE_SIZE - side;
    *bounds = (struct EditorSpriteBounds) { x0, y0, x0 + side, y0 + side };
    return 1;
}

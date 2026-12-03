#include "editor_screen.h"

#include <string.h>

#define VRAM_WIDTH 1024
#define VRAM_HEIGHT 512

int editor_screen_wrap(int selected, int offset, int screen_count)
{
    if (screen_count <= 0)
        return -1;
    int result = (selected % screen_count + offset % screen_count) % screen_count;
    return result < 0 ? result + screen_count : result;
}

int editor_screen_render(const uint16_t* tiles, const uint32_t* attributes,
    size_t attribute_count, const uint16_t* vram, uint8_t* rgba,
    size_t rgba_bytes)
{
    const size_t output_bytes = (size_t)EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4;
    if (!tiles || !attributes || !vram || !rgba || rgba_bytes < output_bytes)
        return 0;
    memset(rgba, 0, output_bytes);
    for (int tile_y = 0; tile_y < 16; tile_y++) {
        for (int tile_x = 0; tile_x < 16; tile_x++) {
            unsigned reference = tiles[tile_y * 16 + tile_x];
            unsigned index = reference & 0x3fff;
            if (index == 0)
                continue;
            if (index >= attribute_count)
                return 0;
            uint32_t attr = attributes[index];
            unsigned page = attr >> 24;
            if (page >= 8)
                return 0;
            unsigned u0 = (attr >> 12) & 0xf0;
            unsigned v0 = (attr >> 16) & 0xf0;
            unsigned clut = 0x7900 | ((attr & 0xf000) >> 6) |
                ((attr & 0xf00) >> 8);
            unsigned clut_x = (clut & 63) * 16;
            unsigned clut_y = clut / 64;
            if (clut_y >= VRAM_HEIGHT || clut_x + 15 >= VRAM_WIDTH)
                return 0;
            for (unsigned y = 0; y < 16; y++) {
                size_t texture_row = (size_t)(256 + v0 + y) * VRAM_WIDTH;
                size_t output_row = (size_t)(tile_y * 16 + (int)y) * EDITOR_SCREEN_SIZE;
                for (unsigned x = 0; x < 16; x++) {
                    unsigned u = u0 + x;
                    unsigned texture_x = 320 + page * 64 + (u >> 2);
                    unsigned word = vram[texture_row + texture_x];
                    unsigned palette = (word >> ((u & 3) * 4)) & 15;
                    if (palette == 0)
                        continue;
                    unsigned color = vram[(size_t)clut_y * VRAM_WIDTH + clut_x + palette];
                    if (color == 0)
                        continue;
                    uint8_t* pixel = rgba + (output_row + tile_x * 16 + x) * 4;
                    pixel[0] = (uint8_t)(((color & 31) * 255 + 15) / 31);
                    pixel[1] = (uint8_t)((((color >> 5) & 31) * 255 + 15) / 31);
                    pixel[2] = (uint8_t)((((color >> 10) & 31) * 255 + 15) / 31);
                    pixel[3] = 255;
                }
            }
        }
    }
    return 1;
}

#include "editor_screen.h"

#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define VRAM_WIDTH 1024
#define VRAM_HEIGHT 512

static void test_pages_palettes_and_transparency(void)
{
    uint16_t* vram = calloc(VRAM_WIDTH * VRAM_HEIGHT, sizeof(*vram));
    uint8_t* rgba = malloc(EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4);
    uint16_t tiles[256] = {0};
    uint32_t attributes[3] = {0};
    assert(vram && rgba);

    tiles[0] = 1;
    attributes[1] = 0;
    vram[256 * VRAM_WIDTH + 320] = 0x0001;
    vram[(0x7900 / 64) * VRAM_WIDTH + (0x7900 % 64) * 16 + 1] = 0x001f;

    tiles[1] = 0x4002;
    attributes[2] = (7u << 24) | (32u << 16) | (16u << 12) | 0x100u;
    vram[(256 + 32) * VRAM_WIDTH + 768 + 4] = 0x0002;
    vram[(0x7901 / 64) * VRAM_WIDTH + (0x7901 % 64) * 16 + 2] = 0x03e0;

    assert(editor_screen_render(tiles, attributes, 3, vram, rgba,
        EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4));
    assert(rgba[0] == 255 && rgba[1] == 0 && rgba[2] == 0 && rgba[3] == 255);
    assert(rgba[4 * 16] == 0 && rgba[4 * 16 + 1] == 255 &&
        rgba[4 * 16 + 2] == 0 && rgba[4 * 16 + 3] == 255);
    assert(rgba[4] == 0 && rgba[7] == 0);
    assert(rgba[(16 * EDITOR_SCREEN_SIZE) * 4 + 3] == 0);

    tiles[0] = 3;
    assert(!editor_screen_render(tiles, attributes, 3, vram, rgba,
        EDITOR_SCREEN_SIZE * EDITOR_SCREEN_SIZE * 4));
    assert(!editor_screen_render(tiles, attributes, 3, vram, rgba, 1));
    free(rgba);
    free(vram);
}

int main(void)
{
    assert(editor_screen_wrap(0, -2, 86) == 84);
    assert(editor_screen_wrap(85, 2, 86) == 1);
    assert(editor_screen_wrap(7, -100, 1) == 0);
    assert(editor_screen_wrap(0, 1, 0) == -1);
    test_pages_palettes_and_transparency();
    return 0;
}

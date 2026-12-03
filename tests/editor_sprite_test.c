#include "editor_sprite.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    uint16_t* vram = calloc((size_t)EDITOR_VRAM_WIDTH * EDITOR_VRAM_HEIGHT,
        sizeof(*vram));
    uint8_t* rgba = malloc((size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4);
    assert(vram && rgba);
    uint8_t frames[8] = { 1, 0, 1, 0, 0, 0, (uint8_t)-8, (uint8_t)-4 };
    struct EditorSpriteSource sprite = { frames, 0, 64, 0, 0, 0 };
    vram[0] = 0x0010;
    vram[EDITOR_VRAM_WIDTH + 1] = 0x001f;
    assert(editor_sprite_render(&sprite, vram, rgba,
        (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4));
    size_t first = ((size_t)124 * EDITOR_SPRITE_SIZE + 120) * 4;
    size_t second = first + 4;
    assert(rgba[first + 3] == 0);
    assert(rgba[second] == 255 && rgba[second] == 255 && rgba[second + 1] == 0);
    struct EditorSpriteBounds bounds;
    assert(editor_sprite_bounds(rgba,
        (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4, &bounds));
    assert(bounds.x0 <= 121 && bounds.x1 > 121);
    assert(bounds.y0 <= 124 && bounds.y1 > 124);
    assert(bounds.x1 - bounds.x0 == bounds.y1 - bounds.y0);
    sprite.flipped = 1;
    assert(editor_sprite_render(&sprite, vram, rgba,
        (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4));
    assert(rgba[((size_t)124 * EDITOR_SPRITE_SIZE + 134) * 4 + 3] == 255);
    editor_sprite_stage_source(&sprite, frames, 0, 64);
    assert(sprite.active & 0x40);
    vram[0] = 0;
    vram[384] = 0x0010;
    assert(editor_sprite_render(&sprite, vram, rgba,
        (size_t)EDITOR_SPRITE_SIZE * EDITOR_SPRITE_SIZE * 4));
    assert(rgba[second + 3] == 255 && rgba[second] == 255);
    free(rgba);
    free(vram);
    puts("editor sprite tests passed");
    return 0;
}

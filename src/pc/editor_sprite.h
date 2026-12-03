#ifndef MMX4_EDITOR_SPRITE_H
#define MMX4_EDITOR_SPRITE_H

#include <stddef.h>
#include <stdint.h>

#define EDITOR_SPRITE_SIZE 320
#define EDITOR_VRAM_WIDTH 1024
#define EDITOR_VRAM_HEIGHT 512

struct EditorSpriteSource {
    const uint8_t* frames;
    uint16_t texture, clut;
    uint8_t frame_index, flipped, active;
};

struct EditorSpriteBounds {
    int x0, y0, x1, y1;
};

void editor_sprite_stage_source(struct EditorSpriteSource* source,
    const uint8_t* frames, uint16_t texture, uint16_t clut);

int editor_sprite_render(const struct EditorSpriteSource* source,
    const uint16_t* vram, uint8_t* rgba, size_t rgba_bytes);
int editor_sprite_bounds(const uint8_t* rgba, size_t rgba_bytes,
    struct EditorSpriteBounds* bounds);

int mmx4_pc_editor_sprite_source(const void* object, struct EditorSpriteSource* source);

#endif

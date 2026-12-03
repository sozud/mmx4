#ifndef MMX4_EDITOR_PICK_H
#define MMX4_EDITOR_PICK_H

#include <stddef.h>
#include <stdint.h>

#define EDITOR_PICK_WORDS 16
#define EDITOR_PICK_VRAM_WIDTH 1024
#define EDITOR_PICK_VRAM_HEIGHT 512

struct EditorPickPacket {
    uint8_t code;
    uint8_t count;
    uint32_t words[EDITOR_PICK_WORDS];
};

struct EditorPickHit {
    int found;
    int textured;
    int clut;
    int packet;
    int x0, y0, x1, y1;
};

#ifdef __cplusplus
extern "C" {
#endif

int editor_pick(const struct EditorPickPacket* packets, int count, int x, int y,
    int offset_x, int offset_y, unsigned tpage, const uint16_t* vram,
    struct EditorPickHit* hit);

int editor_pick_clut_users(const struct EditorPickPacket* packets, int count,
    unsigned clut);

#ifdef __cplusplus
}
#endif

#endif

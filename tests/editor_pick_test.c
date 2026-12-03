#include "editor_pick.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define W EDITOR_PICK_VRAM_WIDTH
static uint16_t vram[W * EDITOR_PICK_VRAM_HEIGHT];

#define CLUT(x, y) ((unsigned)(((y) << 6) | ((x) / 16)))
#define TPAGE_4BIT(page) ((unsigned)(page))

static struct EditorPickPacket packet(uint8_t code, int count, const uint32_t* words)
{
    struct EditorPickPacket p = { code, (uint8_t)count, { 0 } };
    memcpy(p.words, words, (size_t)count * 4);
    return p;
}

int main(void)
{
    struct EditorPickPacket frame[16];
    struct EditorPickHit hit;
    int n = 0;
    vram[480 * W + 1] = 0x001f;
    vram[481 * W + 16 + 2] = 0x03e0;
    for (int v = 0; v < 32; v++) {
        for (int u = 0; u < 32; u++) {
            int index = u < 16 ? 1 : (u == 20 ? 0 : 2);
            uint16_t* word = &vram[v * W + 320 + u / 4];
            *word = (uint16_t)(*word | (index << ((u & 3) * 4)));
        }
    }
    uint32_t mode[2] = { 0xe1000000u | TPAGE_4BIT(5), 0xe2000000u };
    frame[n++] = packet(0xe1, 2, mode);
    uint32_t background[3] = { 0x7c808080u, (10u << 16) | 10u, (CLUT(0, 480) << 16) };
    frame[n++] = packet(0x7c, 3, background);
    uint32_t sprite[4] = { 0x64808080u, (12u << 16) | 12u, (CLUT(16, 481) << 16) | 16u,
        (8u << 16) | 16u };
    frame[n++] = packet(0x64, 4, sprite);
    uint32_t veil[3] = { 0x62000000u, 0, (240u << 16) | 320u };
    frame[n++] = packet(0x62, 3, veil);

    assert(editor_pick(frame, n, 13, 13, 0, 0, 0, vram, &hit));
    assert(hit.clut == (int)CLUT(16, 481) && hit.packet == 2 && hit.textured);
    assert(hit.x0 == 12 && hit.y0 == 12 && hit.x1 == 28 && hit.y1 == 20);
    assert(editor_pick(frame, n, 16, 13, 0, 0, 0, vram, &hit));
    assert(hit.clut == (int)CLUT(0, 480) && hit.packet == 1);
    assert(editor_pick(frame, n, 16, 13, 0, 0, 0, NULL, &hit) && hit.packet == 2);
    assert(editor_pick(frame, n, 11, 24, 0, 0, 0, vram, &hit) && hit.packet == 1);
    assert(!editor_pick(frame, n, 100, 100, 0, 0, 0, vram, &hit) && hit.clut == -1);

    uint32_t offset[2] = { 0xe5000000u | (240u << 11) | 0u, 0 };
    frame[n++] = packet(0xe5, 2, offset);
    uint32_t block[3] = { 0x60000000u, (5u << 16) | 200u, (4u << 16) | 4u };
    frame[n++] = packet(0x60, 3, block);
    assert(editor_pick(frame, n, 201, 246, 0, 0, 0, vram, &hit));
    assert(!hit.textured && hit.clut == -1 && hit.y0 == 245);
    assert(!editor_pick(frame, n, 201, 6, 0, 0, 0, vram, &hit) || hit.packet != n - 1);

    struct EditorPickPacket poly[1];
    uint32_t quad[9] = {
        0x2c808080u,
        (50u << 16) | 80u,
        (CLUT(0, 480) << 16) | 0u,
        (50u << 16) | 64u,
        (TPAGE_4BIT(5) << 16) | 16u,
        (66u << 16) | 80u,
        (16u << 8) | 0u,
        (66u << 16) | 64u,
        (16u << 8) | 16u,
    };
    poly[0] = packet(0x2c, 9, quad);
    assert(editor_pick(poly, 1, 70, 55, 0, 0, 0, vram, &hit));
    assert(hit.clut == (int)CLUT(0, 480) && hit.x0 == 64 && hit.x1 == 80);
    quad[4] = ((TPAGE_4BIT(5) | (2u << 7)) << 16) | 16u;
    vram[50 * W + 320 + 0] |= 0x8000;
    poly[0] = packet(0x2c, 9, quad);
    for (int i = 0; i < 32; i++)
        vram[(5 + 0) * W + 320 + i] = 0x7fff;
    assert(editor_pick(poly, 1, 70, 55, 0, 0, 0, vram, &hit) && hit.clut == -1);

    struct EditorPickPacket broken = packet(0x2c, 3, quad);
    assert(!editor_pick(&broken, 1, 70, 55, 0, 0, 0, vram, &hit));

    assert(editor_pick_clut_users(frame, n, CLUT(0, 480)) == 1);
    assert(editor_pick_clut_users(frame, n, CLUT(16, 481)) == 1);
    assert(editor_pick_clut_users(frame, n, CLUT(32, 481)) == 0);
    puts("editor pick tests passed");
    return 0;
}

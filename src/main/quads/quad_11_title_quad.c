// QuadObj, quad_object_update_funcs[11]
// 800D6F94..800D7734
#include "common.h"
#include "main/quads/quad_11_title_quad.h"
#include "main/object_motion.h"
#include "main/objects.h"

extern void (*g_TitleUpdate2Funcs[])(struct QuadObj*);

void title_quad_init(struct QuadObj* arg0);

void title_quad_despawn(struct QuadObj* arg0);
void title_quad_delay(struct QuadObj* arg0);
#include "weapon_resources.h"

// white quad that turns into "MEGAMAN" on title screen

#if defined(VERSION_JP) || defined(VERSION_SATURN_PROTO)
#define TITLE_QUAD_JP
#endif
#ifdef VERSION_SATURN_PROTO
#define TITLE_QUAD_COLOR_LIT 0x150
#define TITLE_QUAD_COLOR_DIM 0x151
#define TITLE_QUAD_COLOR_WHITE 0x141
#else
#define TITLE_QUAD_COLOR_LIT title_quad_palette[1][0]
#define TITLE_QUAD_COLOR_DIM title_quad_palette[0][0]
#define TITLE_QUAD_COLOR_WHITE title_quad_palette[1][0]
#endif

// TitleUpdate2 state 0
extern s16 title_quad_shapes[][8];
#ifdef TITLE_QUAD_JP
extern s16 title_quad_delays[];
extern u16 title_quad_palette[][15];
#else
extern u16 title_quad_palette[];
extern s16 title_quad_morph_targets[][2];
#endif

void title_quad_init(struct QuadObj* arg0)
{
    struct QuadObj* entity = arg0;
    u16* ptr;
#ifndef TITLE_QUAD_JP
#endif

    entity->bg_offset = -1;
    entity->ext.title_quad.unk42 = 1; // 0x42
    entity->active |= 0x80;
    entity->x_pos.i.hi = 0;
    entity->y_pos.i.hi = 0;

    ptr = title_quad_shapes[entity->unk2];
    entity->vertices[0].x.i.hi = *ptr++;
    entity->vertices[0].y.i.hi = *ptr++;
    entity->vertices[1].x.i.hi = *ptr++;
    entity->vertices[1].y.i.hi = *ptr++;
    entity->vertices[2].x.i.hi = *ptr++;
    entity->vertices[2].y.i.hi = *ptr++;
    entity->vertices[3].x.i.hi = *ptr++;
    entity->vertices[3].y.i.hi = *ptr;

#ifdef TITLE_QUAD_JP
    switch (entity->unk2) {
    case 0:
    case 1:
    case 9: {
        u16 color = TITLE_QUAD_COLOR_LIT;

        entity->unk36 = 0x11;
        entity->ext.title_quad.unk38 = 0x3C;
        entity->state = 1;
        entity->unk34 = color;
        quad_is_on_screen(entity);
        break;
    }

    case 2:
    case 3:
    case 4: {
        u16 color = TITLE_QUAD_COLOR_DIM;

        entity->unk36 = 0x10;
        entity->state = 3;
        entity->unk34 = color;
        entity->vertices[1].x = entity->vertices[0].x;
        entity->vertices[1].y = entity->vertices[0].y;
        entity->vertices[2].x = entity->vertices[3].x;
        entity->vertices[2].y = entity->vertices[3].y;
        entity->ext.title_quad.unk38 = title_quad_delays[entity->unk2 - 2];
        entity->ext.title_quad.unk43 = 0;
        break;
    }

    case 5: {
        u16 color = TITLE_QUAD_COLOR_LIT;

        entity->unk36 = 0x12;
        entity->state = 4;
        entity->unk2 = 4;
        entity->ext.title_quad.unk43 = 0;
        entity->unk34 = color;
        break;
    }
    }
#else
    entity->unk34 = SATURN_ALT(title_quad_palette[0], 0x170);
    entity->unk36 = 0x10;
    entity->state = 3;
    entity->ext.title_quad.unk38 = 0x14;
    entity->ext.title_quad.unk43 = 0; // 0x43
#endif
}

// TitleUpdate2 state 1
void title_quad_split(struct QuadObj* self)
{
    s32 velocity;

    if (game_info.unkA != 1) {
        quad_is_on_screen(self);
        return;
    }

    if (self->unk2 == 0) {
        self->vertices[2].y.val += FIXED(-8);
        self->vertices[3].y.val += FIXED(-8);
        if (self->vertices[2].y.i.hi < self->vertices[1].y.i.hi) {
            self->state = 2;
            return;
        }
    } else {
        velocity = FIXED(8);
        self->vertices[0].y.val += velocity;
        self->vertices[1].y.val += velocity;
        if (self->vertices[1].y.i.hi > self->vertices[2].y.i.hi) {
            self->state = 2;
            return;
        }
    }
    quad_is_on_screen(self);
}

// TitleUpdate2 state 3
void title_quad_delay(struct QuadObj* arg0)
{
    // seems to be a timer before the white Quad appears
    if (arg0->ext.title_quad.unk38 != 0) {
        arg0->ext.title_quad.unk38--;
        return;
    }
    arg0->ext.title_quad.unk38 = 3;
    quad_is_on_screen(arg0);
#ifdef TITLE_QUAD_JP
    arg0->state = 6;
#else
    arg0->state = 4;
#endif
}

// TitleUpdate2 state 4
void TitleSetWhiteQuadSpeed(struct QuadObj* arg0)
{
#ifdef TITLE_QUAD_JP
    s16* ptr;

    if (game_info.unkA == 2) {
        if (arg0->unk2 == 4) {
            arg0->state = 2;
        } else {
            ptr = title_quad_shapes[arg0->unk2 + 3];
            arg0->vertices[0].x.i.hi = *ptr++;
            arg0->vertices[0].y.i.hi = *ptr++;
            arg0->vertices[1].x.i.hi = *ptr++;
            arg0->vertices[1].y.i.hi = *ptr++;
            arg0->vertices[2].x.i.hi = *ptr++;
            arg0->vertices[2].y.i.hi = *ptr++;
            arg0->vertices[3].x.i.hi = *ptr++;
            arg0->vertices[3].y.i.hi = *ptr;
            if (arg0->unk2 == 2) {
                arg0->unk34 = TITLE_QUAD_COLOR_DIM;
                arg0->unk36 = 0x11;
            } else {
                arg0->unk34 = TITLE_QUAD_COLOR_WHITE;
                arg0->unk36 = 0x10;
            }
            arg0->ext.title_quad.unk38 = 0x2C;
            arg0->state = 5;
        }
    }
    quad_is_on_screen(arg0);
#else
    if (game_info.unkA != 2) {
        quad_is_on_screen(arg0);
        return;
    }
    arg0->ext.title_quad.unk38 = 0x2C; // sets animation speed of white quad that transforms into "MEGAMAN"
    arg0->state = 5;
    quad_is_on_screen(arg0);
#endif
}

// TitleUpdate2 state 5
#ifdef TITLE_QUAD_JP
void title_quad_morph(struct QuadObj* quad)
{
    s32 x_diff;
    s32 y_diff;
    s32 i;
    s16* ptr;
    u8 temp_v0;
    f32* xy_ptr;

    xy_ptr = &quad->vertices[0].x;
    for (i = 0; i < 4; ++i) {
        ptr = &title_quad_shapes[quad->unk2 + 5][i * 2];
        x_diff = xy_ptr[0].val - FIXED(ptr[0]);
        y_diff = xy_ptr[1].val - FIXED(ptr[1]);
        temp_v0 = angle_from_delta(x_diff, y_diff);
        if ((((quad->ext.title_quad.unk3E[i] ^ temp_v0) & 0x10) || (quad->ext.title_quad.unk3A[i] != 0)) && (quad->ext.title_quad.unk42 == 0)) {
            xy_ptr[0].val = FIXED(ptr[0]);
            xy_ptr[1].val = FIXED(ptr[1]);
            quad->ext.title_quad.unk3A[i] = 1;
        } else {
            xy_ptr[0].val -= x_diff / quad->ext.title_quad.unk38;
            xy_ptr[1].val -= y_diff / quad->ext.title_quad.unk38;
            quad->ext.title_quad.unk3A[i] = 0;
            if (i == 3) {
                quad->ext.title_quad.unk42 = 0;
            }
        }
        xy_ptr += 2;
        quad->ext.title_quad.unk3E[i] = temp_v0;
    }

    if (quad->ext.title_quad.unk38 % 3 == 0) {
#ifdef VERSION_SATURN_PROTO
        quad->unk34++;
#else
        // BUG: likely a MIN(++unk43, 14) macro that increments twice, so the
        // fade skips every other color. Could be fixed in the PC build.
        quad->unk34 = title_quad_palette[quad->unk2 - 2]
                                        [++quad->ext.title_quad.unk43 < 14 ? ++quad->ext.title_quad.unk43 : 14];
#endif
    }

    if (--quad->ext.title_quad.unk38 == 0) {
        ptr = title_quad_shapes[quad->unk2 + 5];
        quad->vertices[0].x.i.hi = *(u16*)ptr++;
        quad->vertices[0].y.i.hi = *(u16*)ptr++;
        quad->vertices[1].x.i.hi = *(u16*)ptr++;
        quad->vertices[1].y.i.hi = *(u16*)ptr++;
        quad->vertices[2].x.i.hi = *(u16*)ptr++;
        quad->vertices[2].y.i.hi = *(u16*)ptr++;
        quad->vertices[3].x.i.hi = *(u16*)ptr++;
        quad->vertices[3].y.i.hi = *(u16*)ptr;
        quad->unk2 = 4;
        quad->state = 4;
        quad->ext.title_quad.unk38 = 3;
    }
    quad_is_on_screen(quad);
}
#else
#if defined(VERSION_EU) && !defined(MMX4_PC)
INCLUDE_ASM("main/nonmatchings/quads/quad_11_title_quad", title_quad_morph);
#else
void title_quad_morph(struct QuadObj* arg0)
{
    s32 x_diff;
    s32 y_diff;
    s32 pos;
    s16* ptr;
    u16* palette;
    u16* var_v0;
    u8 temp_v0;
    u8 temp_v0_2;
    u8 temp_v1;
    f32* xy_ptr;

    xy_ptr = &arg0->vertices[0].x;
    pos = 0;
    do {
        ptr = &title_quad_morph_targets[pos][0];
        x_diff = xy_ptr[0].val - FIXED(ptr[0]);
        y_diff = xy_ptr[1].val - FIXED(ptr[1]);
        temp_v0 = angle_from_delta(x_diff, y_diff);
        if ((((arg0->ext.title_quad.unk3E[pos] ^ temp_v0) & 0x10) || (arg0->ext.title_quad.unk3A[pos] != 0)) && (arg0->ext.title_quad.unk42 == 0)) {
            xy_ptr[0].val = FIXED(ptr[0]);
            xy_ptr[1].val = FIXED(ptr[1]);
            arg0->ext.title_quad.unk3A[pos] = 1;
        } else {
            xy_ptr[0].val -= x_diff / arg0->ext.title_quad.unk38;
            xy_ptr[1].val -= y_diff / arg0->ext.title_quad.unk38;
            arg0->ext.title_quad.unk3A[pos] = 0;
            if (pos == 3) {
                arg0->ext.title_quad.unk42 = 0;
            }
        }
        xy_ptr += 2;
        arg0->ext.title_quad.unk3E[pos] = temp_v0;
        pos++;
    } while (pos < 4);

#ifdef MMX4_SATURN
    if ((arg0->ext.title_quad.unk38 % 3) == 0) {
        arg0->unk34++;
    }
#else
    if ((arg0->ext.title_quad.unk38 % 3) == 0) {
        palette = title_quad_palette;
        temp_v1 = arg0->ext.title_quad.unk43;
        temp_v0_2 = temp_v1 + 1;
        arg0->ext.title_quad.unk43 = temp_v0_2;
        if (temp_v0_2 < 0xE) {
            temp_v0_2 = temp_v1 + 2;
            arg0->ext.title_quad.unk43 = temp_v0_2;
            var_v0 = &palette[temp_v0_2];
        } else {
            var_v0 = &palette[14];
        }
        arg0->unk34 = *var_v0;
    }
#endif

    if (--arg0->ext.title_quad.unk38 == 0) {
        arg0->state = 2;
        ptr = title_quad_morph_targets[0];
        arg0->vertices[0].x.i.hi = *(u16*)ptr++;
        arg0->vertices[0].y.i.hi = *(u16*)ptr++;
        arg0->vertices[1].x.i.hi = *(u16*)ptr++;
        arg0->vertices[1].y.i.hi = *(u16*)ptr++;
        arg0->vertices[2].x.i.hi = *(u16*)ptr++;
        arg0->vertices[2].y.i.hi = *(u16*)ptr++;
        arg0->vertices[3].x.i.hi = *(u16*)ptr++;
        arg0->vertices[3].y.i.hi = *(u16*)ptr;
        arg0->unk2 = 4;
        arg0->ext.title_quad.unk38 = 3;
    }
    quad_is_on_screen(arg0);
}
#endif
#endif

// TitleUpdate2 state 6
// title_quad_flash
void func_800D7468(struct QuadObj* quad)
{
    struct QuadVertex* vertex;
    s16* point;
    s32 dx;
    s32 dy;
    s32 i;
    u8 hit;

    vertex = quad->vertices;
    for (i = 0; i < 4; i++) {
        point = &title_quad_shapes[quad->unk2][i * 2];
        dy = vertex->y.val - FIXED(point[1]);
        dx = vertex->x.val - FIXED(point[0]);
        hit = angle_from_delta(dx, dy);
        if ((((((struct TitleQuadExt*)&quad->ext)->unk3E[i] ^ hit) & 0x10) || ((struct TitleQuadExt*)&quad->ext)->unk3A[i] != 0) && quad->ext.title_quad.unk42 == 0) {
            vertex->x.val = FIXED(point[0]);
            vertex->y.val = FIXED(point[1]);
            ((struct TitleQuadExt*)&quad->ext)->unk3A[i] = 1;
        } else {
            vertex->x.val -= dx / quad->ext.title_quad.unk38;
            vertex->y.val -= dy / quad->ext.title_quad.unk38;
            ((struct TitleQuadExt*)&quad->ext)->unk3A[i] = 0;
            if (i == 3) {
                quad->ext.title_quad.unk42 = 0;
            }
        }
        vertex++;
        ((struct TitleQuadExt*)&quad->ext)->unk3E[i] = hit;
    }
    if (--quad->ext.title_quad.unk38 == 0) {
        point = title_quad_shapes[quad->unk2];
        quad->vertices[0].x.i.hi = *point++;
        quad->vertices[0].y.i.hi = *point++;
        quad->vertices[1].x.i.hi = *point++;
        quad->vertices[1].y.i.hi = *point++;
        quad->vertices[2].x.i.hi = *point++;
        quad->vertices[2].y.i.hi = *point++;
        quad->vertices[3].x.i.hi = *point++;
        quad->vertices[3].y.i.hi = *point;
        quad->state = 4;
        quad->ext.title_quad.unk42 = 1;
    }
    quad_is_on_screen(quad);
}

// TitleUpdate2 state 2
void title_quad_despawn(struct QuadObj* arg0)
{
    ZeroObjectState(arg0);
}

// title screen doesn't appear if nopped out
void TitleUpdate2(struct QuadObj* arg0)
{
    g_TitleUpdate2Funcs[arg0->state](arg0);
}

#ifdef TITLE_QUAD_JP
s16 title_quad_shapes[10][8] = {
    { 0, 0, 319, 0, 319, 120, 0, 120 },
    { 80, 192, 319, 121, 319, DEMO_ALT(240, 239), 80, DEMO_ALT(240, 239) },
    { 330, 120, 80, 191, 81, 192, 331, 121 },
#ifdef VERSION_SATURN_PROTO
    { 80, 191, 0, 120, 1, 121, 81, 192 },
#else
    { 80, 191, 0, 120, 4, 121, 84, 192 },
#endif
    { 0, 120, 330, 120, 331, 121, 1, 121 },
    { 0, 120, 330, 120, 80, DEMO_ALT(192, 191), 80, DEMO_ALT(192, 191) },
    { 6, 122, 316, 122, 81, 188, 81, 188 },
    { 80, 104, 19, 59, 230, 59, 230, 59 },
    { 80, 102, 24, 61, 217, 61, 217, 61 },
    { 80, 191, 0, DEMO_ALT(119, 121), 0, DEMO_ALT(240, 239), 80, DEMO_ALT(240, 239) },
};

#ifdef VERSION_SATURN_PROTO
s16 title_quad_delays[4] = { 0, 20, 40, -1 };
#else
s16 title_quad_delays[4] = { 0, 20, 40, 0 };

u16 title_quad_palette[2][15] = {
    {
        0x83E0,
        0x8BC2,
        0x93C4,
        0x9BC6,
        0xA3C8,
        0xAFCB,
        0xB7CD,
        0xBFCF,
        0xC7D1,
        0xCFD3,
        0xDBD6,
        0xE3D8,
        0xEBDA,
        0xF3DC,
        0xFFFF,
    },
    {
#ifdef VERSION_DEMO
        0x8000,
        0x8002,
        0x8004,
        0x8006,
        0x8008,
        0x800A,
        0x800C,
        0x800E,
        0x8030,
        0x8032,
        0x8033,
        0x8035,
        0x8037,
        0x8039,
        0x805F,
#else
        0x8421,
        0x8422,
        0x8424,
        0x8426,
        0x8428,
        0x842A,
        0x842C,
        0x842E,
        0x8430,
        0x8432,
        0x8433,
        0x8435,
        0x8437,
        0x8439,
        0x845F,
#endif
    },
};
#endif
#else
s16 title_quad_shapes[11][8] = {
#ifdef MMX4_SATURN
    { 0, 0, 319, 0, 319, 120, 0, 120 },
    { 80, 192, 319, 121, 319, 239, 80, 239 },
    { 330, 120, 80, 191, 81, 192, 331, 121 },
    { 80, 191, 0, 120, 1, 121, 81, 192 },
    { 0, 120, 330, 120, 331, 121, 1, 121 },
    { 0, 120, 330, 120, 80, 191, 80, 191 },
    { 6, 122, 316, 122, 81, 188, 81, 188 },
    { 80, 104, 19, 59, 230, 59, 230, 59 },
    { 80, 102, 24, 61, 217, 61, 217, 61 },
    { 80, 191, 0, 121, 0, 239, 80, 239 },
    { 319, 0, 319, 239, 0, 239, 0, 0 },
#else
    { 0, 0, 319, 0, 319, 120, 0, 120 },
    { 80, 192, 319, 121, 319, 240, 80, 240 },
    { 330, 120, 80, 191, 81, 192, 331, 121 },
    { 80, 191, 0, 120, 4, 121, 84, 192 },
    { 0, 120, 330, 120, 331, 121, 1, 121 },
    { 0, 120, 330, 120, 80, 192, 80, 192 },
    { 6, 122, 316, 122, 81, 188, 81, 188 },
    { 80, 104, 19, 59, 230, 59, 230, 59 },
    { 80, 102, 24, 61, 217, 61, 217, 61 },
    { 80, 191, 0, 119, 0, 240, 80, 240 },
    { 319, 0, 319, 239, 0, 239, 0, 0 },
#endif
};

s16 title_quad_morph_targets[6][2] = {
    { 23, 72 },
    { 216, 65 },
    { 216, 67 },
    { 23, 74 },
    { 0, 20 },
    { 40, 0 },
};

u16 title_quad_palette[30] = {
    0x8421,
    0x8C63,
    0x94A5,
    0xA108,
    0xAD6B,
    0xB5AD,
    0xC210,
    0xC631,
    0xCE73,
    0xDAD6,
    0xDEF7,
    0xE739,
    0xEF7B,
    0xF7BD,
    0x7FFF,
    0x8421,
    0x8422,
    0x8424,
    0x8426,
    0x8428,
    0x842A,
    0x842C,
    0x842E,
    0x8430,
    0x8432,
    0x8433,
    0x8435,
    0x8437,
    0x8439,
    0x845F,
};
#endif

void TitleSetWhiteQuadSpeed(struct QuadObj*);

void (*g_TitleUpdate2Funcs[])(struct QuadObj*) = {
    title_quad_init,
    title_quad_split,
    title_quad_despawn,
    title_quad_delay,
    TitleSetWhiteQuadSpeed,
    title_quad_morph,
    func_800D7468,
};

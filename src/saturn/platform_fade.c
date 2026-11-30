#include "common.h"
#include "saturn/platform.h"

#define FADE_IDLE 0
#define FADE_IN 1
#define FADE_OUT 2
#ifdef VERSION_SATURN_PROTO
#define FADE_THREAD_SLOT 3
#else
#define FADE_THREAD_SLOT 4
#endif
#define FADE_STEP 15
#define FADE_DARKEST -0x100
#define FADE_OUT_BIAS 0x100
#define FADE_ALL_SCREENS 127
#define COLOR_OFFSET_SELECT 0x112
#define COLOR_OFFSET_A_RED 0x114
#define COLOR_OFFSET_A_GREEN 0x116
#define COLOR_OFFSET_A_BLUE 0x118
#define COLOR_OFFSET_B_RED 0x11A
#define COLOR_OFFSET_B_GREEN 0x11C
#define COLOR_OFFSET_B_BLUE 0x11E
#define COLOR_OFFSET(offset) (*(s16*)((u8*)saturn_vdp2_shadow + (offset)))
#define VRAM_CLEAR_SOURCE 0
#define VRAM_CLEAR_DESTINATION 1
#define VRAM_CLEAR_ATTRIBUTE 2
#define VRAM_BANK_A0 0x25E70000
#define VRAM_BANK_A1 0x25E74000
#define VRAM_BANK_B0 0x25E78000
#define VRAM_BANK_B1 0x25E7C000
#define VRAM_SMALL_BYTES 0x2000
#define VRAM_LARGE_BYTES 0x4000
#define TEXT_CLEAR_BYTES 0x1FFC
#define DMA_BUSY 2

extern u8 saturn_fade_state;
extern s16 saturn_fade_level_b;
extern s16 saturn_fade_out_step;
void saturn_thread_create(u32 slot, u32 entry);
void saturn_thread_sleep(u32 frames);
void saturn_fade_in_thread(void);
void saturn_fade_out_thread(void);
void saturn_transfer_enqueue(u32 source, u32 destination, u32 byte_length);
void saturn_transfer_profile(u32 add_a, u32 add_b, u32 attribute_index);
void DMA_CpuMemCopy1(void* destination, void* source, u32 count);
u32 DMA_CpuResult(void);

u8 saturn_vram_clear_source[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x08,
    0x00,
};

void saturn_fade_start_in(void)
{
    if (saturn_fade_state != FADE_IDLE) {
        return;
    }
    COLOR_OFFSET(COLOR_OFFSET_SELECT) = 0;
    saturn_fade_state = FADE_IN;
    saturn_thread_create(FADE_THREAD_SLOT, (u32)saturn_fade_in_thread);
}

void saturn_fade_start_out(void)
{
    if (saturn_fade_state != FADE_IDLE) {
        return;
    }
    COLOR_OFFSET(COLOR_OFFSET_SELECT) = 0;
    saturn_fade_state = FADE_OUT;
    saturn_thread_create(FADE_THREAD_SLOT, (u32)saturn_fade_out_thread);
}

void saturn_fade_in(void)
{
    s16 level;
    while (saturn_fade_level_b < 0) {
        saturn_fade_level_b += FADE_STEP;
        if (saturn_fade_level_b > 0) {
            saturn_fade_level_b = 0;
        }
        saturn_vdp2_set_display(1);
        level = COLOR_OFFSET(COLOR_OFFSET_A_RED);
        if (level != 0) {
            if (level > 0) {
                level -= FADE_STEP;
                if (level < 0) {
                    level = 0;
                }
            } else {
                level += FADE_STEP;
                if (level > 0) {
                    level = 0;
                }
            }
        }
        COLOR_OFFSET(COLOR_OFFSET_A_RED) = level;
        COLOR_OFFSET(COLOR_OFFSET_A_GREEN) = level;
        COLOR_OFFSET(COLOR_OFFSET_A_BLUE) = level;
        COLOR_OFFSET(COLOR_OFFSET_B_RED) = saturn_fade_level_b;
        COLOR_OFFSET(COLOR_OFFSET_B_GREEN) = saturn_fade_level_b;
        COLOR_OFFSET(COLOR_OFFSET_B_BLUE) = saturn_fade_level_b;
        saturn_thread_sleep(1);
    }
    saturn_fade_set(FADE_ALL_SCREENS, 0);
    saturn_thread_sleep(1);
    saturn_fade_state = FADE_IDLE;
}

void saturn_fade_out(void)
{
    s16 level;
    saturn_fade_out_step = -FADE_STEP;
    if ((u16)COLOR_OFFSET(COLOR_OFFSET_A_RED) != 0) {
        saturn_fade_out_step = (s16)(((u16)COLOR_OFFSET(COLOR_OFFSET_A_RED) + FADE_OUT_BIAS) >> 4);
    }
    while (saturn_fade_level_b > FADE_DARKEST) {
        saturn_fade_level_b -= FADE_STEP;
        if (saturn_fade_level_b < FADE_DARKEST) {
            saturn_fade_level_b = FADE_DARKEST;
        }
        saturn_vdp2_set_display(0);
        level = (s16)(COLOR_OFFSET(COLOR_OFFSET_A_RED) - FADE_STEP);
        if (level < FADE_DARKEST) {
            level = FADE_DARKEST;
        }
        COLOR_OFFSET(COLOR_OFFSET_A_RED) = level;
        COLOR_OFFSET(COLOR_OFFSET_A_GREEN) = level;
        COLOR_OFFSET(COLOR_OFFSET_A_BLUE) = level;
        COLOR_OFFSET(COLOR_OFFSET_B_RED) = saturn_fade_level_b;
        COLOR_OFFSET(COLOR_OFFSET_B_GREEN) = saturn_fade_level_b;
        COLOR_OFFSET(COLOR_OFFSET_B_BLUE) = saturn_fade_level_b;
        saturn_thread_sleep(1);
    }
    saturn_fade_set(FADE_ALL_SCREENS, FADE_DARKEST);
    saturn_thread_sleep(1);
    saturn_fade_state = FADE_IDLE;
}

void saturn_fade_in_thread(void)
{
    saturn_fade_in();
    saturn_thread_exit();
}

void saturn_fade_out_thread(void)
{
    saturn_fade_out();
    saturn_thread_exit();
}

void saturn_vram_clear_banks(u32 banks)
{
    if (banks & 1) {
        saturn_transfer_profile(VRAM_CLEAR_SOURCE, VRAM_CLEAR_DESTINATION, VRAM_CLEAR_ATTRIBUTE);
        saturn_transfer_enqueue((u32)saturn_vram_clear_source, VRAM_BANK_A0, VRAM_SMALL_BYTES);
    }
    if (banks & 2) {
        saturn_transfer_profile(VRAM_CLEAR_SOURCE, VRAM_CLEAR_DESTINATION, VRAM_CLEAR_ATTRIBUTE);
        saturn_transfer_enqueue((u32)saturn_vram_clear_source, VRAM_BANK_A1, VRAM_SMALL_BYTES);
    }
    if (banks & 4) {
        saturn_transfer_profile(VRAM_CLEAR_SOURCE, VRAM_CLEAR_DESTINATION, VRAM_CLEAR_ATTRIBUTE);
        saturn_transfer_enqueue((u32)saturn_vram_clear_source, VRAM_BANK_B0, VRAM_LARGE_BYTES);
    }
    if (banks & 8) {
        saturn_transfer_profile(VRAM_CLEAR_SOURCE, VRAM_CLEAR_DESTINATION, VRAM_CLEAR_ATTRIBUTE);
        saturn_transfer_enqueue((u32)saturn_vram_clear_source, VRAM_BANK_B1, VRAM_LARGE_BYTES);
    }
}

void saturn_text_layers_clear(u32 layers)
{
    if (layers & 4) {
        *(u32*)saturn_text_cells = 0;
        DMA_CpuMemCopy1(saturn_text_cells + 4, saturn_text_cells, TEXT_CLEAR_BYTES);
        while (DMA_CpuResult() == DMA_BUSY) {
        }
        saturn_text_dirty_a = 1;
    }
    if (layers & 8) {
        *(u32*)saturn_debug_text = 0;
        DMA_CpuMemCopy1(saturn_debug_text + 4, saturn_debug_text, TEXT_CLEAR_BYTES);
        while (DMA_CpuResult() == DMA_BUSY) {
        }
        saturn_text_dirty_b = 1;
    }
}

void saturn_fade_set(s16 select, s16 level)
{
    saturn_vdp2_set_display(1);
    if (select != 0) {
        COLOR_OFFSET(COLOR_OFFSET_SELECT) = (s16)(~select & FADE_ALL_SCREENS);
    }
    COLOR_OFFSET(COLOR_OFFSET_A_RED) = level;
    COLOR_OFFSET(COLOR_OFFSET_A_GREEN) = level;
    COLOR_OFFSET(COLOR_OFFSET_A_BLUE) = level;
    COLOR_OFFSET(COLOR_OFFSET_B_RED) = saturn_fade_level_b;
    COLOR_OFFSET(COLOR_OFFSET_B_GREEN) = saturn_fade_level_b;
    COLOR_OFFSET(COLOR_OFFSET_B_BLUE) = saturn_fade_level_b;
}

#ifdef VERSION_SATURN_PROTO
#define WIPE_GROUP 14
#define WIPE_SCREEN_WIDTH 0x140
#define WIPE_SCREEN_HEIGHT 0xF0
#define WIPE_POLYGON 4
#define WIPE_POLYGON_MODE 0xE8
#define WIPE_COORDINATE_MASK 0x3FF
#define WIPE_NEGATIVE_BITS 0xFC00
#define WIPE_NO_GOURAUD 0xFFFF
#define WIPE_COLOR 0x8000
#define WIPE_FONT ((volatile u16*)0x25C7E000)
#define WIPE_FONT_ADDRESS 0x25C7E000
#define WIPE_FONT_WORDS 0x380
#define WIPE_FONT_FILL 0x1111
#define WIPE_COLUMNS 64
#define WIPE_COLUMN_STEP 56
#define WIPE_TILE_MODE 0x80
#define WIPE_TILE_COLOR 0x3F0
#define WIPE_TILE_SIZE 0x410
#define WIPE_TILE_WIDTH 32
#define WIPE_TILE_HEIGHT 16
#define WIPE_TILE_BYTES 0x100
#define WIPE_TILE_COLUMNS 10
#define WIPE_TILE_ROWS 7

struct SaturnWipe {
    u8 active;
    u8 padding[3];
#ifdef VERSION_SATURN_PROTO
    s8 state;
#else
    u8 state;
#endif
    u8 phase;
    u8 unk6;
    s8 timer;
};

struct SaturnWipeQuad {
    s16 unk0;
    s16 x;
    s16 y;
    s16 b_x;
    s16 b_y;
    s16 c_x;
    s16 c_y;
    s16 d_x;
    s16 d_y;
    s16 color;
    s16 unk14;
};

typedef u8 (*SaturnWipeState)(struct SaturnWipe*);

extern u32 saturn_frame_counter;
void saturn_vdp1_begin_group(u32 group);
void saturn_vdp1_end_group(void);
u8 saturn_wipe_open(struct SaturnWipe* wipe);
u8 saturn_wipe_run(struct SaturnWipe* wipe);
u8 saturn_wipe_done(struct SaturnWipe* wipe);
void saturn_wipe_quad_place(struct SaturnWipeQuad* quad, const struct SaturnWipeQuad* shape);
void saturn_wipe_quad_draw(const struct SaturnWipeQuad* quad);

struct SaturnWipe saturn_wipe;
u16 saturn_wipe_font_columns[WIPE_COLUMNS];
s16 saturn_wipe_tile_x;
s16 saturn_wipe_tile_y;
struct SaturnWipeQuad saturn_wipe_quads[3];
s32 saturn_wipe_motion[4];
s16 saturn_wipe_argument;
s16 saturn_wipe_darken;

const struct SaturnWipeQuad saturn_wipe_shapes[4] = {
    { 0, 0, 0, 0x40, -0x48, 0x40, 0x48, 0, 0, WIPE_COLOR, 0 },
    { 0, 0, 0, -0x40, -0x48, -0x40, 0x48, 0, 0, WIPE_COLOR, 0 },
    { 0, 0xA0, 0x68, 0xD0, 0x30, 0x70, 0x30, 0xA0, 0x68, WIPE_COLOR, 0 },
    { 0, 0xA0, 0x88, 0xD0, 0xC0, 0x70, 0xC0, 0xA0, 0x88, WIPE_COLOR, 0 },
};

const u16 saturn_wipe_pixel_set[4] = { 0x1000, 0x0100, 0x0010, 0x0001 };
const u16 saturn_wipe_pixel_clear[4] = { 0xEFFF, 0xFEFF, 0xFFEF, 0xFFFE };

const SaturnWipeState saturn_wipe_states[3] = { saturn_wipe_open, saturn_wipe_run, saturn_wipe_done };

void saturn_wipe_thread(void);

void saturn_wipe_start(s16 argument, s16 darken)
{
    saturn_wipe_argument = argument;
    saturn_wipe_darken = darken;
    saturn_thread_create(FADE_THREAD_SLOT, (u32)saturn_wipe_thread);
}

void saturn_wipe_thread(void)
{
    u8 done;
    if (saturn_wipe.active) {
        saturn_thread_exit();
    }
    saturn_wipe.active = 1;
    saturn_wipe.state = 0;
    saturn_wipe.phase = 0;
    saturn_wipe.unk6 = 0;
    saturn_wipe.timer = 0;
    saturn_fade_state = FADE_IN;
    for (;;) {
        saturn_vdp1_begin_group(WIPE_GROUP);
        done = saturn_wipe_states[saturn_wipe.state](&saturn_wipe);
        saturn_vdp1_end_group();
        if (done) {
            break;
        }
        saturn_thread_sleep(1);
    }
    saturn_wipe.active = 0;
    saturn_fade_set(FADE_ALL_SCREENS, saturn_wipe_darken ? FADE_DARKEST : 0);
    saturn_fade_state = FADE_IDLE;
    saturn_thread_exit();
}

void saturn_wipe_font_tile(s16 x, s16 y, u16 offset)
{
    u16* command = (u16*)(saturn_sprite_commands + saturn_sprite_command_count * 32);
    command[0] = 0;
    command[2] = WIPE_TILE_MODE;
    command[3] = WIPE_TILE_COLOR;
    command[4] = (u16)((WIPE_FONT_ADDRESS + offset) >> 3);
    command[5] = WIPE_TILE_SIZE;
    command[6] = (u16)x;
    command[7] = (u16)y;
    saturn_sprite_command_count++;
}

void saturn_wipe_font_draw(void)
{
    s32 pass;
    s32 row;
    s32 column;
    u16 offset;
    saturn_wipe_tile_y = 0;
    for (pass = 2; pass != 0; pass--) {
        offset = 0;
        for (row = WIPE_TILE_ROWS; row != 0; row--) {
            saturn_wipe_tile_x = 0;
            for (column = WIPE_TILE_COLUMNS; column != 0; column--) {
                saturn_wipe_font_tile(saturn_wipe_tile_x, saturn_wipe_tile_y, offset);
                saturn_wipe_tile_x += WIPE_TILE_WIDTH;
            }
            offset += WIPE_TILE_BYTES;
            saturn_wipe_tile_y += WIPE_TILE_HEIGHT;
        }
    }
    saturn_wipe_tile_x = 0;
    for (column = WIPE_TILE_COLUMNS; column != 0; column--) {
        saturn_wipe_font_tile(saturn_wipe_tile_x, saturn_wipe_tile_y, 0);
        saturn_wipe_tile_x += WIPE_TILE_WIDTH;
    }
    saturn_sprite_pending = 1;
}

void saturn_wipe_font_pixels(u8 set)
{
    u16* column;
    u16 pixel;
    if (set == 0) {
        for (column = saturn_wipe_font_columns; column < saturn_wipe_font_columns + WIPE_COLUMNS; column++) {
            pixel = *column;
            WIPE_FONT[pixel >> 2] &= saturn_wipe_pixel_clear[pixel & 3];
            (*column)--;
        }
    } else {
        for (column = saturn_wipe_font_columns; column < saturn_wipe_font_columns + WIPE_COLUMNS; column++) {
            pixel = *column;
            WIPE_FONT[pixel >> 2] |= saturn_wipe_pixel_set[pixel & 3];
            (*column)++;
        }
    }
}

u8 saturn_wipe_font_step(struct SaturnWipe* wipe)
{
    volatile u16* font;
    u16* entry;
    u16 fill;
    u16 column;
    s32 count;
    switch (wipe->state) {
    case 0:
        fill = saturn_wipe_darken == 0 ? WIPE_FONT_FILL : 0;
        column = saturn_wipe_darken == 0 ? 0 : WIPE_COLUMN_STEP;
        font = WIPE_FONT;
        for (count = WIPE_FONT_WORDS; count != 0; count--) {
            *font++ = fill;
        }
        for (entry = saturn_wipe_font_columns; entry < saturn_wipe_font_columns + WIPE_COLUMNS; entry++) {
            *entry = column;
            column += WIPE_COLUMN_STEP;
        }
        saturn_wipe_font_draw();
        wipe->state++;
        break;
    case 1:
        saturn_wipe_font_pixels((u8)saturn_wipe_darken);
        saturn_wipe_font_draw();
        if (saturn_wipe_darken != 0) {
            if (saturn_wipe_font_columns[0] == WIPE_COLUMN_STEP) {
                wipe->state = 2;
            }
        } else if (saturn_wipe_font_columns[0] == 0) {
            wipe->state = 2;
        }
        break;
    case 2:
        return 1;
    }
    return 0;
}

u8 saturn_wipe_update(struct SaturnWipe* wipe)
{
    return saturn_wipe_states[wipe->state](wipe);
}

u8 saturn_wipe_open(struct SaturnWipe* wipe)
{
    struct SaturnWipeQuad* wedge = &saturn_wipe_quads[0];
    struct SaturnWipeQuad* band = &saturn_wipe_quads[2];
    wedge->x = WIPE_SCREEN_WIDTH;
    wedge->y = 120;
    saturn_wipe_quad_place(wedge, &saturn_wipe_shapes[0]);
    wedge->color = (s16)WIPE_COLOR;
    saturn_wipe_motion[0] = 0x80000;
    saturn_wipe_motion[1] = 0x2A000;
    saturn_wipe_motion[2] = 0;
    saturn_wipe_motion[3] = 0;
    saturn_wipe_quad_draw(wedge);
    band->x = 0;
    band->y = 0;
    band->b_x = WIPE_SCREEN_WIDTH;
    band->b_y = 0;
    band->c_x = WIPE_SCREEN_WIDTH;
    band->c_y = 0;
    band->d_x = 0;
    band->d_y = 0;
    band->color = (s16)WIPE_COLOR;
    wipe->state = 1;
    return 0;
}

u8 saturn_wipe_run(struct SaturnWipe* wipe)
{
    struct SaturnWipeQuad* wedge = &saturn_wipe_quads[0];
    struct SaturnWipeQuad* quad = &saturn_wipe_quads[1];
    struct SaturnWipeQuad* band = &saturn_wipe_quads[2];
    s32* motion = saturn_wipe_motion;

    wedge->x -= (s16)(motion[0] >> 16);
    saturn_wipe_quad_place(wedge, &saturn_wipe_shapes[0]);
    saturn_wipe_quad_draw(wedge);
    quad->x = wedge->b_x;
    quad->y = wedge->b_y;
    quad->b_x = WIPE_SCREEN_WIDTH;
    quad->b_y = wedge->b_y;
    quad->c_x = WIPE_SCREEN_WIDTH;
    quad->c_y = wedge->c_y;
    quad->d_x = wedge->c_x;
    quad->d_y = wedge->c_y;
    saturn_wipe_quad_draw(quad);
    quad->x = WIPE_SCREEN_WIDTH - wedge->x;
    quad->y = wedge->y;
    saturn_wipe_quad_place(quad, &saturn_wipe_shapes[1]);
    saturn_wipe_quad_draw(quad);
    quad->x = quad->b_x;
    quad->y = quad->b_y;
    quad->d_x = quad->c_x;
    quad->d_y = quad->c_y;
    quad->b_x = 0;
    quad->c_x = 0;
    saturn_wipe_quad_draw(quad);
    band->c_y += (s16)(motion[1] >> 16);
    band->d_y = band->c_y;
    saturn_wipe_quad_draw(band);
    quad->x = 0;
    quad->y = WIPE_SCREEN_HEIGHT;
    quad->b_x = WIPE_SCREEN_WIDTH;
    quad->b_y = WIPE_SCREEN_HEIGHT;
    quad->c_x = WIPE_SCREEN_WIDTH;
    quad->c_y = WIPE_SCREEN_HEIGHT - band->c_y;
    quad->d_x = 0;
    quad->d_y = quad->c_y;
    saturn_wipe_quad_draw(quad);

    switch (wipe->phase) {
    case 0:
        if (wedge->x >= 0xB0) {
            if (wedge->x - 0xB0 <= 40) {
                motion[2] = 0xD000;
            }
            motion[0] -= motion[2];
            if (motion[0] < 0x10000) {
                motion[0] = 0x10000;
                motion[2] = 0;
            }
            if (band->c_y >= 48) {
                motion[1] = 0;
                motion[3] = 0;
                band->c_y = 48;
            } else {
                motion[1] -= motion[3];
                if (band->c_y >= 24) {
                    motion[3] = 0x1800;
                }
            }
        } else {
            wipe->phase = 1;
            wipe->timer = 30;
            motion[0] = 0;
            motion[2] = 0;
            motion[1] = 0;
            motion[3] = 0;
        }
        break;
    case 1:
        if (--wipe->timer == 0) {
            wipe->phase = 2;
            saturn_fade_set(15, 0);
        } else {
            saturn_fade_set(15, (saturn_frame_counter & 1) ? 0xFF : 0);
        }
        saturn_wipe_quad_draw(&saturn_wipe_shapes[2]);
        saturn_wipe_quad_draw(&saturn_wipe_shapes[3]);
        break;
    case 2:
        wipe->state = 2;
        break;
    }
    return 0;
}

u8 saturn_wipe_done(struct SaturnWipe* wipe)
{
    (void)wipe;
    return 1;
}

void saturn_wipe_quad_place(struct SaturnWipeQuad* quad, const struct SaturnWipeQuad* shape)
{
    quad->b_x = shape->b_x + quad->x;
    quad->b_y = shape->b_y + quad->y;
    quad->c_x = shape->c_x + quad->x;
    quad->c_y = shape->c_y + quad->y;
    quad->d_x = shape->d_x + quad->x;
    quad->d_y = shape->d_y + quad->y;
    quad->color = shape->color;
    quad->unk0 = shape->unk0;
    quad->unk14 = shape->unk14;
}

static u16 wipe_coordinate(s16 value)
{
    return (u16)(value >= 0 ? value & WIPE_COORDINATE_MASK : value | WIPE_NEGATIVE_BITS);
}

void saturn_wipe_quad_draw(const struct SaturnWipeQuad* quad)
{
    u16* command = (u16*)(saturn_sprite_commands + saturn_sprite_command_count * 32);
    command[0] = WIPE_POLYGON;
    command[2] = WIPE_POLYGON_MODE;
    command[3] = (u16)quad->color;
    command[6] = wipe_coordinate(quad->x);
    command[7] = wipe_coordinate(quad->y);
    command[8] = wipe_coordinate(quad->b_x);
    command[9] = wipe_coordinate(quad->b_y);
    command[10] = wipe_coordinate(quad->c_x);
    command[11] = wipe_coordinate(quad->c_y);
    command[12] = wipe_coordinate(quad->d_x);
    command[13] = wipe_coordinate(quad->d_y);
    command[14] = WIPE_NO_GOURAUD;
    saturn_sprite_command_count++;
    saturn_sprite_pending = 1;
}
#endif

#include "test_runtime.h"
#ifdef VERSION_SATURN_PROTO
#include "saturn/platform.h"
#include <string.h>

extern s32 saturn_error_code;
extern u32 saturn_debug_dump_address;
extern u8* saturn_error_context;
extern u32 saturn_debug_reset_request;
void saturn_check_soft_reset(void);

static u32 platform_hash(u32 h, const volatile void* data, u32 bytes)
{
    const volatile u8* b = data;
    u32 i;
    for (i = 0; i < bytes; i++)
        h = (h ^ b[i]) * 16777619u;
    return h;
}

#define DEBUG_MAGIC 0x48415255
#define DEBUG_DATA ((u8*)&main_objects[0x2F])
#define DEBUG_CONTEXT ((u32*)&main_objects[0x2E])
enum {
    D_VIEW,
    D_DUMP,
    D_LINE,
    D_ERROR,
    D_RESET,
};
struct DebugRow {
    u8 kind;
    u8 width;
    u16 count;
    u16 held, pressed;
    s32 offset;
    u32 end;
};
#define DV(held, pressed)                    \
    {                                        \
        D_VIEW, 0, 0, held, pressed, 0x40, 0 \
    }
static const struct DebugRow debug_rows[] = {
    DV(0x0200, 0x1000),
    DV(0x0100, 0x1000),
    DV(0, 0x1000),
    DV(0x0200, 0x2000),
    DV(0x0100, 0x2000),
    DV(0, 0x2000),
    DV(0, 0x4000),
    DV(0, 0x8000),
    DV(0x0400, 0x4000),
    DV(0x0400, 0x8000),
    DV(0x1080, 0),
    DV(0, 0),
    { D_DUMP, 0, 13, 0, 0, 0, DEBUG_MAGIC },
    { D_DUMP, 1, 0, 0, 0, 0, 9 },
    { D_DUMP, 2, 6, 0, 0, 0, DEBUG_MAGIC },
    { D_DUMP, 0, 0, 0, 0, 0, DEBUG_MAGIC },
    { D_LINE, 1, 8, 0, 0, 1 },
    { D_LINE, 2, 8, 0, 0, 2 },
    { D_LINE, 0, 7, 0, 0, 0 },
    { D_LINE, 1, 3, 0, 0, 0 },
    { D_LINE, 2, 5, 0, 0, 4 },
    { D_LINE, 0, 8, 0, 0, 8 },
    { D_ERROR, 0, 0, 0, 0, 0, 0 },
    { D_ERROR, 0, 0, 0, 0, 0, 1 },
    { D_ERROR, 0, 0, 0, 0, 0, 2 },
    { D_ERROR, 0, 0, 0, 0, 0, 3 },
    { D_ERROR, 0, 0, 0, 0, 0, 4 },
    { D_RESET, 0, 0, 0x0700, 0x0300, 0, 0 },
};
static const u32 debug_expected[][4] = {
#include "saturn_platform_debug_proto_expected.inc"
};
static u32 proto_debug(u32 row)
{
    const struct DebugRow* r = &debug_rows[row];
    u32 seen[4], i, result = 0xFFFF, sum = 0, used = 0;
    for (i = 0; i < 64; i++)
        DEBUG_DATA[i] = (u8)(i * 7 + 0x1C);
    memset(saturn_debug_text, 0, 0x2000);
    saturn_debug_column = saturn_debug_row = 0;
    switch (r->kind) {
    case D_VIEW:
        saturn_debug_dump_address = (u32)DEBUG_DATA + r->offset;
        saturn_pads[0].held = r->held;
        saturn_pads[0].pressed = r->pressed;
        saturn_pads[1].held = 0;
        saturn_pads[1].pressed = r->pressed;
        saturn_debug_viewer_input();
        result = saturn_debug_dump_address - (u32)DEBUG_DATA;
        break;
    case D_DUMP:
        saturn_debug_dump_address = 0;
        result = saturn_debug_dump((u32)DEBUG_DATA, r->end == DEBUG_MAGIC ? DEBUG_MAGIC : (u32)DEBUG_DATA + r->end,
                     r->count, r->width)
            - (u32)DEBUG_DATA;
        result |= (u32)saturn_text_dirty_b << 24;
        break;
    case D_LINE:
        saturn_debug_dump_address = 0;
        saturn_debug_set_cursor(1, 2);
        result = saturn_debug_dump_line(DEBUG_DATA + r->offset, r->count, r->width);
        break;
    case D_ERROR:
        for (i = 0; i < 23; i++)
            DEBUG_CONTEXT[i] = 0x11111111u * (i & 15) + i;
        saturn_error_context = (u8*)DEBUG_CONTEXT;
        saturn_debug_dump_address = (u32)DEBUG_DATA;
        saturn_error_code = r->end;
        saturn_vdp2_shadow[0x20 / 2] = 0x1F;
        saturn_vdp2_shadow[0x110 / 2] = 0x7F;
        saturn_debug_error_message();
        result = saturn_vdp2_shadow[0x20 / 2] | (u32)saturn_vdp2_shadow[0x110 / 2] << 16;
        break;
    case D_RESET:
        saturn_debug_dump_address = 0x1234;
        saturn_debug_reset_request = 0xFF;
        saturn_pads[0].held = r->held;
        saturn_pads[0].pressed = 0;
        saturn_pads[1].held = r->pressed;
        saturn_pads[1].pressed = 0x0800;
        saturn_check_soft_reset();
        result = saturn_debug_reset_request;
        break;
    }
    for (i = 0; i < 0x2000; i += 4) {
        u32 word = *(u32*)(saturn_debug_text + i);
        sum = sum * 33 + word;
        used += word != 0;
    }
    seen[0] = result;
    seen[1] = sum;
    seen[2] = used | (u32)saturn_debug_row << 16 | (u32)saturn_debug_column << 24;
    seen[3] = saturn_debug_dump_address;
    return c_test_observe(0, row, seen, debug_expected[row], 4);
}
#define PROTO_DEBUG_CASES COUNT(debug_rows)

struct SaturnWipe {
    u8 active;
    u8 padding[3];
    u8 state;
    u8 phase;
    u8 unk6;
    s8 timer;
};
struct SaturnWipeQuad {
    s16 unk0, x, y, b_x, b_y, c_x, c_y, d_x, d_y, color, unk14;
};
extern struct SaturnWipe saturn_wipe;
extern u16 saturn_wipe_font_columns[64];
extern struct SaturnWipeQuad saturn_wipe_quads[3];
extern s32 saturn_wipe_motion[4];
extern s16 saturn_wipe_argument;
extern s16 saturn_wipe_darken;
extern u8 saturn_fade_state;
extern u32 saturn_frame_counter;
void saturn_wipe_start(s16 argument, s16 darken);
void saturn_wipe_thread(void);
u8 saturn_wipe_font_step(struct SaturnWipe* wipe);
u8 saturn_wipe_update(struct SaturnWipe* wipe);
u8 saturn_wipe_run(struct SaturnWipe* wipe);
#define WIPE_FONT ((volatile u16*)0x25C7E000)
#define WIPE_FONT_WORDS 0x380
#define WIPE_THREADS ((volatile u32*)0x0600B804)
#define WIPE_COMMANDS 4
enum {
    W_START,
    W_FONT,
    W_UPDATE,
    W_RUN,
};
struct WipeRow {
    u8 kind;
    u8 state, phase;
    s8 timer;
    s16 darken;
    u16 column;
    s16 x;
    s16 band;
    s32 speed;
};
static const struct WipeRow wipe_rows[] = {
    { W_START, 0, 0, 0, 1 },
    { W_FONT, 0, 0, 0, 0 },
    { W_FONT, 0, 0, 0, 1 },
    { W_FONT, 1, 0, 0, 0, 1 },
    { W_FONT, 1, 0, 0, 0, 9 },
    { W_FONT, 1, 0, 0, 1, 55 },
    { W_FONT, 1, 0, 0, 1, 3 },
    { W_FONT, 2, 0, 0, 0 },
    { W_UPDATE, 0 },
    { W_UPDATE, 2 },
    { W_RUN, 1, 0, 0, 0, 0, 0x138, 10, 0x80000 },
    { W_RUN, 1, 0, 0, 0, 0, 0xD9, 30, 0x18000 },
    { W_RUN, 1, 0, 0, 0, 0, 0x110, 50, 0x40000 },
    { W_RUN, 1, 0, 0, 0, 0, 0xB0, 48, 0x20000 },
    { W_RUN, 1, 1, 1, 0, 0, 0xA0, 48, 0 },
    { W_RUN, 1, 1, 5, 1, 0, 0xA0, 48, 0 },
    { W_RUN, 1, 1, 5, 2, 0, 0xA0, 48, 0 },
    { W_RUN, 1, 2, 0, 0, 0, 0xA0, 48, 0 },
};
static const u32 wipe_expected[][8] = {
#include "saturn_platform_wipe_proto_expected.inc"
};
static u16 wipe_font_saved[WIPE_FONT_WORDS];
static u32 proto_wipe(u32 row)
{
    const struct WipeRow* r = &wipe_rows[row];
    u32 seen[8], i, h;
    for (i = 0; i < WIPE_FONT_WORDS; i++) {
        wipe_font_saved[i] = WIPE_FONT[i];
        WIPE_FONT[i] = (u16)(0x2222 + i * 0x0101);
    }
    memset(&saturn_wipe, 0, sizeof(saturn_wipe));
    saturn_wipe.state = r->state;
    saturn_wipe.phase = r->phase;
    saturn_wipe.timer = r->timer;
    saturn_wipe_darken = r->darken;
    saturn_wipe_argument = 0;
    for (i = 0; i < 64; i++)
        saturn_wipe_font_columns[i] = (u16)(r->column + i * 56);
    memset(saturn_wipe_quads, 0, sizeof(saturn_wipe_quads));
    saturn_wipe_quads[0].x = r->x;
    saturn_wipe_quads[0].y = 120;
    saturn_wipe_quads[2].c_y = r->band;
    saturn_wipe_motion[0] = r->speed;
    saturn_wipe_motion[1] = 0x2A000;
    saturn_wipe_motion[2] = 0x4000;
    saturn_wipe_motion[3] = 0x800;
    saturn_frame_counter = (u32)r->darken;
    saturn_sprite_command_count = WIPE_COMMANDS;
    saturn_sprite_pending = 0;
    for (i = 0x110 / 2; i < 0x120 / 2; i++)
        saturn_vdp2_shadow[i] = 0x55;
    seen[0] = 0xEE;
    switch (r->kind) {
    case W_START:
        WIPE_THREADS[3 * 6] = 0;
        WIPE_THREADS[3 * 6 + 3] = 0;
        saturn_wipe_start(0x1234, r->darken);
        seen[0] = WIPE_THREADS[3 * 6] | (u32)(WIPE_THREADS[3 * 6 + 3] == (u32)saturn_wipe_thread) << 8;
        break;
    case W_FONT:
        seen[0] = saturn_wipe_font_step(&saturn_wipe);
        break;
    case W_UPDATE:
        seen[0] = saturn_wipe_update(&saturn_wipe);
        break;
    case W_RUN:
        seen[0] = saturn_wipe_run(&saturn_wipe);
        break;
    }
    seen[0] |= (u32)saturn_sprite_command_count << 16 | (u32)saturn_sprite_pending << 12;
    seen[1] = *(u32*)&saturn_wipe.state | (u32)(u16)saturn_wipe_argument << 0;
    seen[1] ^= (u32)(u16)saturn_wipe_darken << 16;
    seen[2] = platform_hash(2166136261u, saturn_wipe_quads, sizeof(saturn_wipe_quads));
    seen[3] = platform_hash(2166136261u, saturn_wipe_motion, sizeof(saturn_wipe_motion));
    seen[4] = platform_hash(2166136261u, saturn_sprite_commands + WIPE_COMMANDS * 32,
        (saturn_sprite_command_count - WIPE_COMMANDS) * 32);
    seen[5] = platform_hash(2166136261u, saturn_wipe_font_columns, sizeof(saturn_wipe_font_columns));
    h = 2166136261u;
    for (i = 0; i < WIPE_FONT_WORDS; i++)
        h = (h ^ WIPE_FONT[i]) * 16777619u;
    seen[6] = h;
    seen[7] = platform_hash(2166136261u, (u8*)saturn_vdp2_shadow + 0x110, 0x10) ^ saturn_vdp2_shadow[0x20 / 2];
    for (i = 0; i < WIPE_FONT_WORDS; i++)
        WIPE_FONT[i] = wipe_font_saved[i];
    return c_test_observe(1, row, seen, wipe_expected[row], 8);
}
#define PROTO_WIPE_CASES COUNT(wipe_rows)

struct TextRow {
    u8 kind;
    u8 flags;
    u16 low;
    u8 a, b;
    u8 text[10];
};
static const struct TextRow text_rows[] = {
    { 0, 0, 0, 3, 2 },
    { 1, 0, 0x0005, 0, 0, { 'A', 'B', 0x7F, 0 } },
    { 1, 0x81, 0, 0, 0, { 'A', 0x90, '1', 0 } },
    { 1, 2, 0, 0, 0, { '*', '?', '(', 'A', '#', 0 } },
    { 1, 3, 0, 0, 0, { 'A', 'Q', '0', '5', ' ', '-', '\'', 'z', 0 } },
    { 1, 4, 0, 0, 0, { 1, 0, 2, 0xFF } },
    { 1, 0x84, 0, 0, 0, { 1, 0, 2, 0xFF } },
};
static const u32 text_expected[][4] = {
#include "saturn_platform_text_proto_expected.inc"
};
static u32 text_cells_buffer[0x40 * 4];
static u8 text_string[10];
static u32 proto_text(u32 row)
{
    const struct TextRow* r = &text_rows[row];
    struct SaturnTextItem item;
    u32 seen[4], i;
    for (i = 0; i < COUNT(text_cells_buffer); i++)
        text_cells_buffer[i] = 0xA5000000u + i;
    for (i = 0; i < 10; i++)
        text_string[i] = r->text[i];
    saturn_text_dirty_a = saturn_text_dirty_b = 0;
    item.column = 1;
    item.row = 0;
    item.attribute_high = 0x1200;
    item.attribute_low = r->low;
    item.padding = 0;
    item.text = text_string;
    if (r->kind == 0)
        saturn_text_clear(text_cells_buffer + 1, r->a, r->b);
    else
        saturn_text_render(&item, text_cells_buffer + 1, r->flags);
    seen[0] = platform_hash(2166136261u, text_cells_buffer, 0x40 * 4);
    seen[1] = platform_hash(2166136261u, text_cells_buffer + 0x40, 0x40 * 4);
    seen[2] = platform_hash(2166136261u, text_cells_buffer + 0x80, 0x80 * 4);
    seen[3] = saturn_text_dirty_a | (u32)saturn_text_dirty_b << 8 | text_cells_buffer[1] << 16;
    return c_test_observe(2, row, seen, text_expected[row], 4);
}
#define PROTO_TEXT_CASES COUNT(text_rows)

void boot_vdp2_setup(void);
void saturn_decompress_gfx_job(void);
void saturn_pause_enter(void);
void saturn_pause_leave(void);
void saturn_system_exit(s32 code);
extern u8 saturn_vdp2_ram_control_config[6];
extern u32 saturn_gfx_source;
extern u32 saturn_gfx_destination;
extern u16 saturn_color_ram_shadow[];
extern u16 saturn_pause_palette_save[];
extern u16 saturn_pause_shadow_save[];
extern void (*saturn_cd_error_hook)(void);
#define PAUSE_ARCHIVE ((u32*)0x002D0000)
#define GFX_STREAM ((u16*)&main_objects[0x2E])
#define GFX_OUTPUT ((u16*)&main_objects[0x2F])
enum {
    V_MAP,
    V_BOOT,
    V_GFX,
    V_PAUSE_ENTER,
    V_PAUSE_LEAVE,
    V_EXIT,
};
struct VideoRow {
    u8 kind;
    u8 arg;
    u32 address;
};
static const struct VideoRow video_rows[] = {
    { V_MAP, 1, 0x25E5A000 },
    { V_MAP, 2, 0x25E7B000 },
    { V_MAP, 4, 0x25E6C000 },
    { V_MAP, 8, 0x25E34000 },
    { V_MAP, 3, 0x25E5A000 },
    { V_BOOT },
    { V_GFX },
    { V_PAUSE_ENTER },
    { V_PAUSE_LEAVE },
    { V_EXIT, 7 },
};
static const u32 video_expected[][8] = {
#include "saturn_platform_video_proto_expected.inc"
};
#define PAUSE_VRAM(bank) ((volatile u16*)(0x25E70000 + ((bank) << 14)))
static u16 pause_vram_saved[4 * 0x100];
static s32 exit_code;
static void exit_hook(s32 code)
{
    exit_code = code + 0x100;
}
static u32 proto_video(u32 row)
{
    static const u16 stream[] = { 0x7000, 0x1234, 0x1001, 0x0000, 0x0003, 0x0000, 0x0000 };
    const struct VideoRow* r = &video_rows[row];
    void (*saved_hook)(void) = saturn_cd_error_hook;
    u32 seen[8], i;
    for (i = 0; i < 8; i++)
        seen[i] = 0;
    for (i = 0; i < 0x90; i++)
        saturn_vdp2_shadow[i] = (u16)(0x3100 + i * 0x0203);
    switch (r->kind) {
    case V_MAP:
        saturn_vdp2_set_map_offset(r->arg, r->address);
        break;
    case V_BOOT:
        memset(saturn_vdp2_ram_control_config, 0x77, 6);
        boot_vdp2_setup();
        seen[0] = platform_hash(2166136261u, saturn_vdp2_ram_control_config, 6);
        break;
    case V_GFX:
        for (i = 0; i < COUNT(stream); i++)
            GFX_STREAM[i] = stream[i];
        for (i = 0; i < 16; i++)
            GFX_OUTPUT[i] = 0xEEEE;
        saturn_gfx_source = (u32)GFX_STREAM;
        saturn_gfx_destination = (u32)GFX_OUTPUT;
        saturn_decompress_gfx_job();
        seen[0] = platform_hash(2166136261u, GFX_OUTPUT, 32);
        seen[1] = GFX_OUTPUT[0] | (u32)GFX_OUTPUT[2] << 16;
        break;
    case V_PAUSE_ENTER:
        PAUSE_ARCHIVE[0] = 8;
        PAUSE_ARCHIVE[1] = 8 + 0x400;
        for (i = 0; i < 0x200; i++)
            ((u16*)((u8*)PAUSE_ARCHIVE + 8))[i] = (u16)(0x4000 + i * 5);
        for (i = 0; i < 0x100; i++)
            ((u16*)((u8*)PAUSE_ARCHIVE + 8 + 0x400))[i] = (u16)(0x6100 + i * 3);
        for (i = 0; i < 0x200; i++)
            saturn_color_ram_shadow[i] = (u16)(0x0800 + i * 7);
        need_palette_load = 0x40;
        for (i = 0; i < 4 * 0x100; i++)
            pause_vram_saved[i] = PAUSE_VRAM(i >> 8)[i & 0xFF];
        saturn_pause_enter();
        for (i = 0; i < 4; i++)
            seen[i < 2 ? 0 : 1] ^= platform_hash(2166136261u, PAUSE_VRAM(i), 0x200) + i;
        for (i = 0; i < 4 * 0x100; i++)
            *(PAUSE_VRAM(i >> 8) + (i & 0xFF)) = pause_vram_saved[i];
        break;
    case V_PAUSE_LEAVE:
        for (i = 0; i < 0x200; i++)
            saturn_pause_palette_save[i] = (u16)(0x5000 + i * 11);
        for (i = 0; i < 0x90; i++)
            saturn_pause_shadow_save[i] = (u16)(0x2200 + i * 13);
        need_palette_load = 0x40;
        saturn_pause_leave();
        break;
    case V_EXIT:
        exit_code = 0;
        saturn_cd_error_hook = (void (*)(void))exit_hook;
        saturn_system_exit(r->arg);
        saturn_cd_error_hook = saved_hook;
        seen[0] = (u32)exit_code;
        break;
    }
    seen[2] = platform_hash(2166136261u, saturn_vdp2_shadow, 0x120);
    seen[3] = saturn_vdp2_shadow[0x3C / 2] | (u32)saturn_vdp2_shadow[0x40 / 2] << 16;
    seen[4] = saturn_vdp2_shadow[0x44 / 2] | (u32)saturn_vdp2_shadow[0x48 / 2] << 16;
    seen[5] = saturn_vdp2_shadow[0x4C / 2] | (u32)saturn_vdp2_shadow[0x20 / 2] << 16;
    seen[6] = platform_hash(2166136261u, saturn_color_ram_shadow, 0x400)
        ^ platform_hash(2166136261u, saturn_pause_palette_save, 0x400);
    seen[7] = platform_hash(2166136261u, saturn_pause_shadow_save, 0x120) ^ need_palette_load;
    return c_test_observe(3, row, seen, video_expected[row], 8);
}
#define PROTO_VIDEO_CASES COUNT(video_rows)

void saturn_archive_metadata(void);
s32 saturn_cd_check_result(s32 result, volatile u8* retries, u32 allow_restart);
void saturn_archive_queue_reset(void);
extern u8 saturn_archive_header[2048];
extern u32 saturn_stage_graphics_offsets[];
extern volatile u32 saturn_archive_metadata_pointer;
extern volatile s32 saturn_cd_error;
extern volatile struct {
    u32 paths[16];
    u8 read_index, write_index, busy, padding;
} saturn_archive_queue;
enum { C_METADATA,
    C_CHECK,
    C_QUEUE_RESET };
struct CdRow {
    u8 kind;
    u8 retries;
    s32 value;
};
static const struct CdRow cd_rows[] = {
    { C_METADATA, 0, 0x01234567 },
    { C_METADATA, 0, 0 },
    { C_CHECK, 2, 3 },
    { C_CHECK, 0, 3 },
    { C_CHECK, 4, -7 },
    { C_CHECK, 4, 1 },
    { C_QUEUE_RESET },
};
static const u32 cd_expected[][6] = {
#include "saturn_platform_cd_proto_expected.inc"
};
static volatile u8 cd_retries;
static s32 cd_hook_code;
static void cd_hook(s32 code)
{
    cd_hook_code = code + 0x100;
}
static u32 proto_cd(u32 row)
{
    const struct CdRow* r = &cd_rows[row];
    void (*saved_hook)(void) = saturn_cd_error_hook;
    u8* table = saturn_archive_header + 0x400;
    u8* destination = (u8*)saturn_stage_graphics_offsets;
    u32 seen[6], i, result = 0xEE;
    for (i = 0; i < 0x40; i++)
        table[i] = (u8)(0x31 + i * 5);
    for (i = 0; i < 4; i++)
        table[4 + i] = (u8)(r->value >> (24 - i * 8));
    for (i = 0; i < 0x80; i++)
        destination[i] = (u8)(0xC0 ^ i);
    for (i = 0; i < sizeof(saturn_archive_queue); i++)
        ((volatile u8*)&saturn_archive_queue)[i] = (u8)(0x51 + i * 3);
    saturn_archive_metadata_pointer = 0x2468ACE0;
    saturn_cd_error = 0x7777;
    cd_retries = r->retries;
    cd_hook_code = 0;
    saturn_cd_error_hook = (void (*)(void))cd_hook;
    switch (r->kind) {
    case C_METADATA:
        saturn_archive_metadata();
        break;
    case C_CHECK:
        result = (u32)saturn_cd_check_result(r->value, &cd_retries, 0);
        break;
    case C_QUEUE_RESET:
        saturn_archive_queue_reset();
        break;
    }
    saturn_cd_error_hook = saved_hook;
    seen[0] = result;
    seen[1] = platform_hash(2166136261u, destination, 0x80);
    seen[2] = saturn_archive_metadata_pointer;
    seen[3] = (u32)saturn_cd_error;
    seen[4] = cd_retries | (u32)cd_hook_code << 8;
    seen[5] = platform_hash(2166136261u, &saturn_archive_queue, sizeof(saturn_archive_queue));
    return c_test_observe(4, row, seen, cd_expected[row], 6);
}
#define PROTO_CD_CASES COUNT(cd_rows)
#else
#define PROTO_DEBUG_CASES 0
#define PROTO_WIPE_CASES 0
#define PROTO_TEXT_CASES 0
#define PROTO_VIDEO_CASES 0
#define PROTO_CD_CASES 0
#define proto_cd NULL
#define proto_debug NULL
#define proto_wipe NULL
#define proto_text NULL
#define proto_video NULL
#endif

const struct CTestGroup c_test_groups[] = {
    { "proto_saturn_debug", 0, 0, PROTO_DEBUG_CASES, proto_debug },
    { "proto_saturn_wipe", 0, 0, PROTO_WIPE_CASES, proto_wipe },
    { "proto_saturn_text", 0, 0, PROTO_TEXT_CASES, proto_text },
    { "proto_saturn_video", 0, 0, PROTO_VIDEO_CASES, proto_video },
    { "proto_saturn_cd", 0, 0, PROTO_CD_CASES, proto_cd },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_DEBUG_CASES + PROTO_WIPE_CASES + PROTO_TEXT_CASES + PROTO_VIDEO_CASES + PROTO_CD_CASES;

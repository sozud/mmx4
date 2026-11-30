#include "test_runtime.h"
#include "main/effects/effect_01_tile_animator.h"
#include "main/CB184.h"
#include "main/tile_effects.h"
u8 tile_effect_is_visible(s16, s16, s16, s16);

#include "support/tile_effects.h"
TILE_OBSERVE(6, 1)
TILE_OBSERVE(6, 2)
TILE_OBSERVE(7, 1)
TILE_OBSERVE(7, 2)
TILE_OBSERVE(8, 1)
TILE_OBSERVE(8, 2)
TILE_OBSERVE(9, 1)
TILE_OBSERVE(9, 2)
static const CTestCase tile_effect_apply_cases[]
    = { TILE_ENTRY(6, 1) TILE_ENTRY(6, 2) TILE_ENTRY(7, 1) TILE_ENTRY(7, 2) TILE_ENTRY(8, 1) TILE_ENTRY(8, 2) TILE_ENTRY(9, 1) TILE_ENTRY(9, 2) };

#ifdef MMX4_SATURN
static const u32 tile_effect_apply_cases_expected[] = { 0xCAFEu, 0xA120u, 0xCAFEu, 0xA120u, 0xCAFEu, 0xBEEFu, 0xCAFEu, 0xBEEFu };
#else
static const u32 tile_effect_apply_cases_expected[] = { 0xA120u, 0xBEEFu, 0xA120u, 0xA120u, 0xCAFEu, 0xBEEFu, 0xCAFEu, 0xBEEFu };
#endif
static u32 test_tile_effect_above_view(u32 row)
{
    static const u32 expected = 0;
    u32 seen = tile_effect_is_visible(0, 0x100, 0x40, 0);
    return c_test_observe(0, row, &seen, &expected, 1);
}

#ifndef MMX4_SATURN
static u32 test_tile_effect_chain(u32 row)
{
    struct TileEffectRecord** saved_table = tile_effect_tables[0];
    u32 i, j, k;
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(background_objects, 0, sizeof(background_objects));
    memset(records, 0, sizeof(records));
    tile_effect_tables[0] = table;
    table[0] = &records[0];
    tiles[0] = 0xA120;
    tiles[1] = 0xA121;
    tiles[2] = 0xA122;
    records[0].packed_count = 3;
    records[0].x = records[0].y = 1;
    records[0].tiles = &tiles[0];
    records[0].has_next = 1;
    records[1].packed_count = 2;
    records[1].x = 0x31;
    records[1].y = 0x21;
    records[1].tiles = &tiles[1];
    records[2].packed_count = 2;
    records[2].x = 0x51;
    records[2].y = 0x51;
    records[2].tiles = &tiles[2];
    for (i = 0; i < 3; i++)
        for (j = 0; j < 32; j++)
            for (k = 0; k < 32; k++)
                D_801441C8[i][j][k] = 0xCAFE;
    refresh_visible_tile_effect(0, -1, -1);
    tile_effect_tables[0] = saved_table;
    for (i = 0; i < 3; i++)
        for (j = 0; j < 32; j++)
            for (k = 0; k < 32; k++)
                assert(D_801441C8[i][j][k] == (i == 0 && j == 0 && k == 0 ? 0xA120 : i == 0 && j == 2 && k == 3 ? 0xA121
                                                                                                                : 0xCAFE));
    return 1;
}
#define CHAIN_CASES 1
#else
#define test_tile_effect_chain NULL
#define CHAIN_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
#include "saturn/game_low.h"
#include "saturn/platform.h"
extern u16 saturn_tile_column, saturn_tile_row;
extern u16* saturn_tile_source;
static const struct {
    u8 packed_count, apply, staging;
    s16 x, y, view_x;
} proto_tile_run_rows[] = {
    { 7, 0, 0, 0x2E0, 0x10, 0x200 },
    { 6, 0, 0, 0x20, 0xE0, 0 },
    { 5, 1, 0, 0xE0, 0x10, -0x70 },
    { 3, 1, 0, -8, 0x10, 0x100 },
    { 3, 0, 2, 0x20, 0x10, 0 },
    { 3, 1, 2, 0x20, -0x28, 0 },
};
static u32 proto_tile_runs(u32 row)
{
    static const u32 expected[][8] = {
#include "CB184_tile_runs_proto_expected.inc"
    };
    struct TileEffectRecord** saved_table = tile_effect_tables[0];
    u8* saved_map = SP_BG_TILEMAP;
    u16* saved_pixels = SP_BG_TILE_PIXELS;
    u32* saved_cells = SP_BG_TILE_ATTRS;
    u8 width = layout_width, height = layout_height;
    u16 size = layout_size;
    u32 i, seen[8], hash;
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(background_objects, 0, sizeof(background_objects));
    memset(records, 0, sizeof(records));
    memset(saturn_tile_staging, 0, 0x200);
    tile_effect_tables[0] = table;
    table[0] = &records[0];
    SP_BG_TILEMAP = tilemap;
    TEST_BG_TILE_PIXELS = (u8*)&pixels[1];
    SP_BG_TILE_ATTRS = cells;
    tilemap[0] = 0;
    layout_width = layout_height = 1;
    layout_size = 1;
    for (i = 0; i < COUNT(pixels); i++)
        pixels[i] = 0xBEEF;
    for (i = 0; i < 3; i++) {
        tiles[i] = 0xA120 + i;
        cells[0x2120 + i] = 0x112233 * (i + 1);
    }
    records[0].tiles = &tiles[0];
    records[0].packed_count = proto_tile_run_rows[row].packed_count;
    records[0].x = proto_tile_run_rows[row].x;
    records[0].y = proto_tile_run_rows[row].y;
    background_objects[0].x_pos.i.hi = proto_tile_run_rows[row].view_x;
    saturn_vdp2_field = 0;
    saturn_tile_staging_offset = proto_tile_run_rows[row].staging;
    saturn_tile_column_offset = 0x100;
    if (proto_tile_run_rows[row].apply)
        apply_tile_effect(0, 0, 0);
    else
        refresh_visible_tile_effect(0, 0, 0);
    seen[0] = saturn_tile_staging_offset | (u32)saturn_tile_column_offset << 16;
    seen[1] = saturn_tile_run_state | (u32)saturn_tile_screen_state << 8 | (u32)saturn_tile_run_length << 16;
    seen[2] = saturn_tile_run_start | (u32)saturn_tile_column_start << 16;
    seen[3] = saturn_tile_column | (u32)saturn_tile_row << 16;
    for (i = 0, hash = 0; i < 0x40; i++)
        hash = hash * 31 + saturn_tile_staging[i] + saturn_tile_staging[0x100 + i] * 7;
    seen[4] = hash;
    for (i = 0, hash = 0; i < COUNT(pixels); i++)
        hash = hash * 33 + pixels[i];
    seen[5] = hash;
    seen[6] = saturn_tile_run_destination;
    seen[7] = (u32)(saturn_tile_source - &pixels[1]);
    tile_effect_tables[0] = saved_table;
    SP_BG_TILEMAP = saved_map;
    TEST_BG_TILE_PIXELS = (u8*)saved_pixels;
    SP_BG_TILE_ATTRS = saved_cells;
    layout_width = width;
    layout_height = height;
    layout_size = size;
    return c_test_observe(1, row, seen, expected[row], 8);
}
#define PROTO_TILE_RUN_CASES COUNT(proto_tile_run_rows)
#else
#define PROTO_TILE_RUN_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_tile_runs", 0, 0, PROTO_TILE_RUN_CASES, proto_tile_runs },
#endif
    { "tile_effect_apply", tile_effect_apply_cases, tile_effect_apply_cases_expected, COUNT(tile_effect_apply_cases), 0 },
    { "tile_effect_above_view", 0, 0, 1, test_tile_effect_above_view },
    { "tile_effect_chain", 0, 0, CHAIN_CASES, test_tile_effect_chain },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_TILE_RUN_CASES + COUNT(tile_effect_apply_cases) + 1 + CHAIN_CASES;

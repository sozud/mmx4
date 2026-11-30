#include "test_runtime.h"
#include "main/effects/effect_17_freeze_blast.h"
#include "weapon_resources.h"

void func_800B94B8(struct EffectObj* self);

static u32 metadata[32];
static s32 frames[32];
static u32 spawn(u32 row)
{
    static const u32 expected[5] = { 0x150C080Au, 0x150C1807u, 0x150C2806u, 0x150C380Bu, 0x01600190u };
    struct EffectObj blast;
    u8* old_frames = TEST_MENU_FRAMES;
    u32* old_metadata = D_801406A8;
    u32 observed[5], i;
    c_test_zero_words((u32*)main_objects, sizeof(main_objects) / 4);
    for (i = 4; i < COUNT(main_objects); i++)
        main_objects[i].active = 1;
    for (i = 0; i < COUNT(metadata); i++) {
        metadata[i] = (i + 1) * 128;
        frames[i] = (i + 1) * 64;
    }
    D_801406A8 = metadata;
#ifdef MMX4_SATURN
    saturn_stage_graphics_offsets_pointer = metadata;
#endif
    TEST_MENU_FRAMES = (u8*)frames;
    engine_obj.stage = 0;
    engine_obj.substage = 0;
    memset(&blast, 0, sizeof(blast));
    blast.active = 1;
    blast.id = 17;
    blast.unk2 = 0;
    cur_random = 0x1234;
    func_800B94B8(&blast);
    for (i = 0; i < 4; i++) {
        struct MainObj* enemy = &main_objects[i];
        assert(enemy->active == 0x41 && enemy->unk40 == (u16)OBJECT_STAGE_TEXTURE(func_8002938C(0x15)) && enemy->unk42 == (u16)OBJECT_STAGE_CLUT(0x15));
        assert(enemy->sprite_frames == (const u8*)SP_ARCHIVE_ENTRY(SP_MENU_FRAMES, func_8002938C(0x15)));
        observed[i] = (u8)enemy->unk2 | (u32)(u16)enemy->x_pos.i.hi << 8 | (u32)(u8)enemy->id << 24;
    }
    observed[4] = (u16)main_objects[0].y_pos.i.hi | (u32)(u16)main_objects[2].y_pos.i.hi << 16;
    D_801406A8 = old_metadata;
    TEST_MENU_FRAMES = old_frames;
    return c_test_observe(0, row, observed, expected, 5);
}

#ifndef VERSION_DEMO
void freeze_blast_finish(struct EffectObj*);
static u32 freeze_finish(u8 count)
{
    struct EffectObj obj;
    memset(&obj, 0, sizeof(obj));
    obj.active = 1;
    obj.ext.effect_17.timer = count;
    engine_obj.character_state.fields.active = 1;
    freeze_blast_finish(&obj);
    return (u8)obj.active | (u32)obj.ext.effect_17.timer << 8 | (u32)engine_obj.character_state.fields.active << 16;
}
static u32 fz_end(void) { return freeze_finish(2); }
static u32 fz_tick(void) { return freeze_finish(1); }
static const CTestCase freeze_blast_finish_cases[] = {
    fz_end,
    fz_tick,
};
static const u32 freeze_blast_finish_cases_expected[] = { 0x100u, 0x10001u };
#define FREEZE_FINISH_CASES COUNT(freeze_blast_finish_cases)
#else
#define FREEZE_FINISH_CASES 0
#endif

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_800B91E0(struct EffectObj*);
extern u16 g_FilterAmountG;
#define FB(field, value) PS(struct EffectObj, field, value)
#define FB_FLASH(red) (void (*)(void))(func_800B91E0), PP_VOID, (red)
static const struct ProtoPoke proto_flash_base[] = { FB(id, 17), FB(state, 1), FB(unk2, 0) };
static const struct ProtoObjectRow proto_flash_rows[] = {
    { FB_FLASH(30), { FB(ext.effect_17.phase, 0), FB(ext.effect_17.timer, 2) } },
    { FB_FLASH(0), { FB(ext.effect_17.phase, 0), FB(ext.effect_17.timer, 2) } },
    { FB_FLASH(0), { FB(ext.effect_17.phase, 0), FB(ext.effect_17.timer, 1) } },
};
#undef FB
#undef FB_FLASH
static const u32 proto_flash_expected[][8] = {
#include "effect_17_freeze_blast_flash_proto_expected.inc"
};
static void proto_flash_setup(void* object, u32 row)
{
    (void)object;
    g_FilterAmountR = (u16)proto_flash_rows[row].arg;
    g_FilterAmountG = 0;
    g_FilterAmountB = 0;
    need_palette_load = 0;
}
static u32 proto_flash_filters(u32 result)
{
    result = proto_hash(result, &g_FilterAmountR, sizeof(g_FilterAmountR));
    result = proto_hash(result, &g_FilterAmountG, sizeof(g_FilterAmountG));
    result = proto_hash(result, &g_FilterAmountB, sizeof(g_FilterAmountB));
    return proto_hash(result, &need_palette_load, sizeof(need_palette_load));
}
static u32 proto_flash(u32 row)
{
    u32 seen;
    proto_object_extra = proto_flash_filters;
    seen = proto_object_case_at(1, row, proto_flash_rows, proto_flash_expected, proto_flash_base,
        COUNT(proto_flash_base), NULL, proto_flash_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_FLASH_CASES COUNT(proto_flash_rows)

#ifdef VERSION_SATURN_PROTO
void func_800B9354(struct EffectObj*);
static const struct ProtoObjectRow proto_tiles_rows[] = {
    { (void (*)(void))func_800B9354, PP_VOID, 0, { PS(struct EffectObj, unk2, 1) } },
};
static const u32 proto_tiles_expected[][8] = {
#include "effect_17_freeze_blast_tiles_proto_expected.inc"
};
static u32 proto_tiles_layout(u32 result)
{
    u32 size = layout_size * 3u;
    return proto_hash(result, D_80141BE8, size < 0x1000 ? size : 0x1000);
}
static u32 proto_freeze_tiles(u32 row)
{
    u32 seen;
    proto_object_extra = proto_tiles_layout;
    seen = proto_object_case_at(2, row, proto_tiles_rows, proto_tiles_expected, proto_flash_base,
        COUNT(proto_flash_base), NULL, NULL, &effect_objects[COUNT(effect_objects) - 1],
        sizeof(struct EffectObj), COUNT(main_objects), PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_TILES_CASES COUNT(proto_tiles_rows)

void func_8009E058_demo(struct EffectObj*);
static const struct ProtoObjectRow proto_end_rows[] = {
    { (void (*)(void))func_8009E058_demo, PP_VOID, 0,
        { PS(struct EffectObj, state, 2), PS(struct EffectObj, unk2, 0), PP_ENG(unk10, 1), PP_ENG(unk11, 2),
            PP_ENG(unk12, 3), PP_ENG(unk13, 4), PO_SEED(1) } },
};
static const u32 proto_end_expected[][8] = {
#include "effect_17_freeze_blast_end_proto_expected.inc"
};
static u32 proto_freeze_end(u32 row)
{
    return proto_object_case_at(3, row, proto_end_rows, proto_end_expected, proto_flash_base,
        COUNT(proto_flash_base), NULL, NULL, &effect_objects[COUNT(effect_objects) - 1],
        sizeof(struct EffectObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_END_CASES COUNT(proto_end_rows)
#else
#define PROTO_TILES_CASES 0
#define PROTO_END_CASES 0
#endif
#else
#define PROTO_FLASH_CASES 0
#define PROTO_TILES_CASES 0
#define PROTO_END_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_freeze_blast_flash", 0, 0, PROTO_FLASH_CASES, proto_flash },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_freeze_blast_tiles", 0, 0, PROTO_TILES_CASES, proto_freeze_tiles },
    { "proto_freeze_blast_end", 0, 0, PROTO_END_CASES, proto_freeze_end },
#endif
#ifndef VERSION_DEMO
    { "freeze_blast_finish", freeze_blast_finish_cases, freeze_blast_finish_cases_expected, COUNT(freeze_blast_finish_cases), 0 },
#endif
    { "first_group_into_four_free_slots", NULL, NULL, 1, spawn },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_FLASH_CASES + PROTO_TILES_CASES + PROTO_END_CASES + 1 + FREEZE_FINISH_CASES;

#include "test_runtime.h"
#include "support/platform_fixture.h"
#include "main/items/item_10_spark_machine.h"

#ifndef VERSION_DEMO
#include "support/pool_full.h"
static u32 pool_full_spark_machine_spawn_spark_a(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    spark_machine_spawn_spark_a(&pf_item);
    pf_item_expected.tail_ext.unk2.timer = 10;
    actual = pf_finish(0);
    return actual;
}
static u32 pool_full_spark_machine_spawn_spark_b(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    spark_machine_spawn_spark_b(&pf_item);
    pf_item_expected.tail_ext.unk2.previous_value = 15;
    actual = pf_finish(0);
    return actual;
}
static u32 pool_full_spark_machine_spawn_spark_c(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    spark_machine_spawn_spark_c(&pf_item);
    pf_item_expected.tail_ext.unk2.value = 12;
    actual = pf_finish(0);
    return actual;
}
static const CTestCase pool_full_cases[] = {
    pool_full_spark_machine_spawn_spark_a,
    pool_full_spark_machine_spawn_spark_b,
    pool_full_spark_machine_spawn_spark_c,
};

static const u32 pool_full_cases_expected[] = { 0x50000u, 0x50000u, 0x50000u };
#define POOL_FULL_CASES COUNT(pool_full_cases)
#else
#define POOL_FULL_CASES 0
#endif
#include "support/state_cases.h"

static u32 spark_pages[0x100];
static s32 spark_frames[0x100];
#define si state_room.item
#define SPARK(s) (state_reset(0, 0, 0), si.state = s, si.x_pos.i.hi = 0x80, si.y_pos.i.hi = 0x60)
#define SPARK_SEEN() (state_extra = si.tail_ext.unk1.unk84.bytes[3] | (u32)(u8)si.tail_ext.unk2.timer << 8 | (u32)(u8)misc_objects[1].active << 16 | (u32)(u8)misc_objects[2].id << 24)
static void sp_init(void)
{
    SPARK(0);
    test_stage_graphics(spark_pages);
    TEST_MENU_FRAMES = (u8*)spark_frames;
    spark_machine_update(&si);
    SPARK_SEEN();
}
static void sp_idle(void)
{
    SPARK(1);
    spark_machine_update(&si);
}
static void sp_hit(void)
{
    SPARK(1);
    so.hp = 5;
    state_hit((struct MainObj*)&si, 0, 0, 1);
    spark_machine_update(&si);
    state_extra = (u8)so.hp;
}
static void sp_deflect(void)
{
    SPARK(1);
    so.hp = 5;
    si.unk42 = 0x8000;
    state_hit((struct MainObj*)&si, 0, 0xFF, 1);
    spark_machine_update(&si);
}
static void sp_destroyed(void)
{
    SPARK(1);
    so.hp = 1;
    state_hit((struct MainObj*)&si, 0, 0, 1);
    cur_random = 1;
    spark_machine_update(&si);
    si.unk42 = 0;
    SPARK_SEEN();
}
static void sp_sparking_done(void)
{
    SPARK(2);
    si.tail_ext.unk1.unk84.bytes[3] = 1;
    si.tail_ext.unk2.timer = 2;
    si.tail_ext.unk2.previous_value = 2;
    si.tail_ext.unk2.value = 2;
    spark_machine_update(&si);
    SPARK_SEEN();
}
static void sp_sparking_a(void)
{
    SPARK(2);
    si.tail_ext.unk1.unk84.bytes[3] = 3;
    si.tail_ext.unk2.previous_value = 2;
    si.tail_ext.unk2.value = 2;
    cur_random = 1;
    spark_machine_update(&si);
    SPARK_SEEN();
}
static void sp_sparking_b(void)
{
    SPARK(2);
    si.tail_ext.unk1.unk84.bytes[3] = 3;
    si.tail_ext.unk2.timer = 2;
    si.tail_ext.unk2.value = 2;
    cur_random = 2;
    spark_machine_update(&si);
    SPARK_SEEN();
}
static void sp_sparking_c(void)
{
    SPARK(2);
    si.tail_ext.unk1.unk84.bytes[3] = 3;
    si.tail_ext.unk2.timer = 2;
    si.tail_ext.unk2.previous_value = 2;
    cur_random = 3;
    spark_machine_update(&si);
    SPARK_SEEN();
}
static void sp_broken(void)
{
    SPARK(4);
    spark_machine_update(&si);
}

static void (*const spark_machine_states_cases[])(void) = {
    sp_init,
    sp_idle,
    sp_hit,
    sp_deflect,
    sp_destroyed,
    sp_sparking_done,
    sp_sparking_a,
    sp_sparking_b,
    sp_sparking_c,
    sp_broken,
};
static const u32 spark_machine_states_expected[] = { 1u, 0xFF000041u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x30000u | OBJECT_CLUT(0x7986), 0x1000u, 0u, 1u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 1u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 4u, 0x2100u, 1u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0u, 0x2100u, 2u, 0xFF000000u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x9410078u, 0x41002100u, 3u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x40000u, 0x100u, 0u, 2u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x40000u, 0xA02u, 0x41000000u, 2u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x40000u, 0x102u, 0x41000000u, 2u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x40000u, 0x102u, 0x41000000u, 4u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x40000u, 0u, 0u };

static u32 test_spark_machine_states(u32 row)
{
    return object_run(spark_machine_states_cases[row], row, &spark_machine_states_expected[row * 10]);
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_800A5790_demo(struct ItemObj*);
void func_800A59A0_demo(struct ItemObj*);
#define SPK_THREE_FREE 0x80
#define SPK_INIT 0x40
static const struct ProtoPoke proto_spark_base[] = { PS(struct ItemObj, id, 10) };
static const struct ProtoObjectRow proto_spark_rows[] = {
    { PP_CALL(func_800A59A0_demo), { PO(hp, 1) }, SPK_INIT | PO_HIT },
    { PP_CALL(func_800A59A0_demo), { PO(hp, 0x10) }, SPK_INIT | PO_HIT },
    { PP_CALL(func_800A59A0_demo), { 0 }, SPK_INIT },
};
static const u32 proto_spark_expected[][8] = {
#include "item_10_spark_machine_proto_expected.inc"
};
static void proto_spark_setup(void* object, u32 row)
{
    const struct ProtoObjectRow* r = &proto_spark_rows[row];
    struct ItemObj* self = object;
    u32 i;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    if (r->pools & SPK_THREE_FREE) {
        FILL_ACTIVE(misc_objects, COUNT(misc_objects), 1);
        for (i = COUNT(misc_objects) - 3; i < COUNT(misc_objects); i++)
            misc_objects[i].active = 0;
    }
    if (r->pools & SPK_INIT) {
        func_800A5790_demo(self);
        for (i = 0; i < COUNT(r->pokes) && r->pokes[i].size; i++)
            proto_object_poke((struct MainObj*)self, &r->pokes[i]);
    }
}
static u32 proto_spark(u32 row)
{
    return proto_object_case_at(1, row, proto_spark_rows, proto_spark_expected, proto_spark_base,
        COUNT(proto_spark_base), NULL, proto_spark_setup,
        &item_objects[COUNT(item_objects) - 1], sizeof(struct ItemObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_SPARK_CASES COUNT(proto_spark_rows)
#else
#define PROTO_SPARK_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_spark_machine", 0, 0, PROTO_SPARK_CASES, proto_spark },
#endif
    { "spark_machine_states", 0, 0, COUNT(spark_machine_states_cases), test_spark_machine_states },
#ifndef VERSION_DEMO
    { "pool_full", pool_full_cases, pool_full_cases_expected, COUNT(pool_full_cases), 0 },
#endif
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SPARK_CASES + COUNT(spark_machine_states_cases) + POOL_FULL_CASES;

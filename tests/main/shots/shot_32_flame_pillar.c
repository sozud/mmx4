#include "test_runtime.h"

#include "support/state_cases.h"
#include "support/shot_flight.h"
#include "main/shots/shot_32_flame_pillar.h"

static u32 pillar_frames[0x40], pillar_pages[0x40];
#define PILLAR(st, kind, setup) (SHOT_FLIGHT(st, 0, (memset(&engine_obj, 0, sizeof(engine_obj)), TEST_MENU_FRAMES = (u8*)pillar_frames, D_801406A8 = pillar_pages, sf.unk2 = kind, sf.animation_step.fields.relative_step = 1, setup)), flame_pillar_update(&sf))
static void pillar_init_near(void)
{
    PILLAR(0, 0, 0);
}
static void pillar_init_far(void) { PILLAR(0, 1, 0); }
static void pillar_burns(void) { PILLAR(1, 0, 0); }
static void pillar_ends(void) { PILLAR(1, 0, sf.animation_step.fields.relative_step = -1); }
static void pillar_despawn(void) { PILLAR(2, 0, 0); }
static void (*const pillar_cases[])(void) = {
    pillar_init_near,
    pillar_init_far,
    pillar_burns,
    pillar_ends,
    pillar_despawn,
};
static const u32 pillar_expected[] = {
    0x1u,
    0xFF000001u,
    0xA00000u,
    0x780000u,
    0x0u,
    0x0u,
    0x0u,
    0x30000u | VISUAL_STAGE_PALETTE(14),
    0x0u,
    0x0u,
    0x1u,
    0xFF000101u,
    0xC00000u,
    0x780000u,
    0x0u,
    0x0u,
    0x0u,
    0x30000u | VISUAL_STAGE_PALETTE(14),
    0x0u,
    0x0u,
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x0u,
    0x0u,
    0x2u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
};
static u32 test_pillar(u32 row)
{
    return object_run(pillar_cases[row], row, &pillar_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
static const struct ProtoPoke proto_pillar_base[] = { PS(struct ShotObj, id, 32), PO_OWN(active, 1), PO_OWN(id, 0x20),
    PO_OWN(x_pos.i.hi, 0x100), PO_OWN(y_pos.i.hi, 0x80) };
static const struct ProtoObjectRow proto_pillar_rows[] = {
    { PP_CALL(func_800A0170), { PS(struct ShotObj, unk2, 0) } },
    { PP_CALL(func_800A0170), { PS(struct ShotObj, unk2, 1) } },
};
static const u32 proto_pillar_expected[][8] = {
#include "shot_32_flame_pillar_init_proto_expected.inc"
};
static void proto_pillar_setup(void* object, u32 row)
{
    (void)row;
    ((struct ShotObj*)object)->unk7C = (struct WeaponObj*)&main_objects[PO_SLOT];
}
static u32 proto_pillar(u32 row)
{
    return proto_object_case_at(1, row, proto_pillar_rows, proto_pillar_expected, proto_pillar_base,
        COUNT(proto_pillar_base), NULL, proto_pillar_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_PILLAR_CASES COUNT(proto_pillar_rows)
#else
#define PROTO_PILLAR_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_flame_pillar_init", 0, 0, PROTO_PILLAR_CASES, proto_pillar },
#endif
    { "flame_pillar_states", 0, 0, COUNT(pillar_cases), test_pillar },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_PILLAR_CASES + COUNT(pillar_cases);

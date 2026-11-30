#include "test_runtime.h"

#include "support/state_cases.h"
#include "main/shots/shot_31_slash_beast_crescent.h"

void slash_beast_crescent_fly(struct ShotObj*);
#define sc state_room.shot
#define CRESCENT(st, kind, face, setup) (state_reset(0, 0, 0), memset(weapon_objects, 0, sizeof(weapon_objects)), sc.active = 1, sc.state = st, sc.unk2 = kind, sc.unk15 = face, sc.unk42 = 0x8123, sc.x_pos.i.hi = 0x80, sc.y_pos.i.hi = 0x60, g_Player.x_pos.i.hi = 0x400, setup, slash_beast_crescent_update(&sc))
static void crescent_init_level_left(void)
{
    CRESCENT(0, 0, 0, 0);
}
static void crescent_init_level_right(void) { CRESCENT(0, 0, PLAYER_FACING_RIGHT, 0); }
static void crescent_init_low_left(void) { CRESCENT(0, 1, 0, 0); }
static void crescent_init_low_right(void) { CRESCENT(0, 1, PLAYER_FACING_RIGHT, 0); }
static void crescent_destroyed(void) { CRESCENT(1, 0, 0, (((struct MainObj*)&sc)->hp = 1, state_hit((struct MainObj*)&sc, 0, 0, 1))); }
static void crescent_off_screen(void) { CRESCENT(1, 0, 0, sc.x_pos.i.hi = 0x200); }
static void crescent_despawn(void) { CRESCENT(2, 0, 0, 0); }
static void (*const crescent_cases[])(void) = {
    crescent_init_level_left,
    crescent_init_level_right,
    crescent_init_low_left,
    crescent_init_low_right,
    crescent_destroyed,
    crescent_off_screen,
    crescent_despawn,
};
static const u32 crescent_expected[] = {
    0x1u,
    0xFF000001u,
    0x380000u,
    0x5A0000u,
    0xFFFB0000u,
    0x0u,
    0x0u,
    0x50123u,
    0x0u,
    0x0u,
    0x1u,
    0xFF400001u,
    0xC80000u,
    0x5A0000u,
    0x50000u,
    0x0u,
    0x0u,
    0x50123u,
    0x0u,
    0x0u,
    0x1u,
    0xFF000101u,
    0x440000u,
    0x2D0000u,
    0xFFFC76E7u,
    0x38919u,
    0x0u,
    0x50123u,
    0x0u,
    0x0u,
    0x1u,
    0xFF400101u,
    0xBC0000u,
    0x2D0000u,
    0x38919u,
    0x38919u,
    0x0u,
    0x50123u,
    0x0u,
    0x0u,
    0x2u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x48123u,
    0x0u,
    0x2100u,
    0x2u,
    0x1u,
    0x2000000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x48123u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x58123u,
    0x0u,
    0x0u,
};
static u32 test_crescent(u32 row)
{
    return object_run(crescent_cases[row], row, &crescent_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_8009FF4C(struct ShotObj*);
extern union AnimationStep* D_800D3D50_demo[];
#define CS(field, value) PS(struct ShotObj, field, value)
static const struct ProtoPoke proto_crescent_base[] = {
    CS(id, 31),
    CS(unk42, 0x8123),
    CS(x_pos.i.hi, 0x100),
    CS(y_pos.i.hi, 0x80),
};
static const struct ProtoObjectRow proto_crescent_rows[] = {
    { PP_CALL(func_8009FF4C), { CS(unk2, 0), CS(unk15, 0) } },
    { PP_CALL(func_8009FF4C), { CS(unk2, 0), CS(unk15, PLAYER_FACING_RIGHT) } },
    { PP_CALL(func_8009FF4C), { CS(unk2, 1), CS(unk15, 0) } },
    { PP_CALL(func_8009FF4C), { CS(unk2, 1), CS(unk15, PLAYER_FACING_RIGHT) } },
};
#undef CS
static const u32 proto_crescent_expected[][8] = {
#include "shot_31_slash_beast_crescent_proto_expected.inc"
};
static void proto_crescent_setup(void* object, u32 row)
{
    (void)row;
    ((struct ShotObj*)object)->animation_table = (u32**)D_800D3D50_demo;
}
static u32 proto_crescent(u32 row)
{
    return proto_object_case_at(1, row, proto_crescent_rows, proto_crescent_expected, proto_crescent_base,
        COUNT(proto_crescent_base), NULL, proto_crescent_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_CRESCENT_CASES COUNT(proto_crescent_rows)
#else
#define PROTO_CRESCENT_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_slash_beast_crescent", 0, 0, PROTO_CRESCENT_CASES, proto_crescent },
#endif
    { "slash_beast_crescent_states", 0, 0, COUNT(crescent_cases), test_crescent },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_CRESCENT_CASES + COUNT(crescent_cases);

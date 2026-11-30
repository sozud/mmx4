#include "test_runtime.h"
#include "main/shots/shot_14_dash_gunner_shot.h"
#include "support/state_cases.h"

extern u8 dash_gunner_shot_hit_box[4];
static struct Unk_unk68 gunner_player_box = { 0, 0, 12, 24 };
#define ss state_room.shot
#define DGS(st, setup) (state_reset(0, 0, 0), memset(&g_Player, 0, sizeof(g_Player)), memset(&engine_obj, 0, sizeof(engine_obj)), g_Player.x_pos.i.hi = 0x400, ss.active = 0x41, ss.state = st, ss.unk2 = 2, ss.x_pos.i.hi = 0x780, ss.y_pos.i.hi = 0x60, ss.unk60 = 3, ss.unk50.data = dash_gunner_shot_hit_box, setup, dash_gunner_shot_update(&ss), state_extra = (u8)g_Player.hp | (u32)g_Player.hurt_type << 8)
#define PLAYER_AT(x) (engine_obj.stage = 3, background_objects[0].x_pos.i.hi = x - 0xA0, g_Player.x_pos.i.hi = x, g_Player.y_pos.i.hi = 0x60, g_Player.hp = 30, g_Player.unk54 = (const u32*)&gunner_player_box, ss.x_pos.i.hi = x)
static void dgs_start_left(void)
{
    DGS(0, 0);
}
static void dgs_start_right(void) { DGS(0, ss.unk15 = PLAYER_FACING_RIGHT); }
static void dgs_hits_early(void) { DGS(1, PLAYER_AT(0x7B6)); }
static void dgs_spares_late(void) { DGS(1, PLAYER_AT(0x7B7)); }
static void dgs_gone(void) { DGS(1, ss.x_pos.i.hi = 0x1000); }
static void (*const dash_gunner_shot_steps_cases[])(void) = {
    dgs_start_left,
    dgs_start_right,
    dgs_hits_early,
    dgs_spares_late,
    dgs_gone,
};
static const u32 dash_gunner_shot_steps_expected[] = {
    0x1u,
    0xFF000241u,
    0x77A0000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x1u,
    0xFF400241u,
    0x7860000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x1u,
    0x241u,
    0x7B60000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x19Bu,
    0u,
    0x1u,
    0x241u,
    0x7B70000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x1Eu,
    0u,
    0x2u,
    0x241u,
    0x10000000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
};
static u32 test_dash_gunner_shot_steps(u32 row)
{
    return object_run(dash_gunner_shot_steps_cases[row], row, &dash_gunner_shot_steps_expected[row * 10]);
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void dash_gunner_shot_fly(struct ShotObj*);
#define DG(field, value) PS(struct ShotObj, field, value)
static const struct ProtoPoke proto_dash_shot_base[] = {
    DG(id, 14),
    DG(state, 1),
    DG(unk60, 3),
    PO_STEP(2, 0, 1),
};
static const struct ProtoObjectRow proto_dash_shot_rows[] = {
    { PP_CALL(dash_gunner_shot_fly), { DG(unk2, 0x80), PP_ENG(stage, 3), PP(x_pos.i.hi, 0x9B6) } },
    { PP_CALL(dash_gunner_shot_fly), { DG(unk2, 4), PP_ENG(stage, 3), PP(x_pos.i.hi, 0x9B7) } },
    { PP_CALL(dash_gunner_shot_fly), { PO(hp, 1) }, PO_HIT },
};
#undef DG
static const u32 proto_dash_shot_expected[][8] = {
#include "shot_14_dash_gunner_shot_fly_proto_expected.inc"
};
static void proto_dash_shot_setup(void* object, u32 row)
{
    struct ShotObj* self = object;
    s8* hurt = (s8*)&misc_objects[COUNT(misc_objects) - 3];
    (void)row;
    hurt[0] = hurt[1] = -16;
    hurt[2] = hurt[3] = 32;
    ((struct MainObj*)&g_Player)->hurt_box = hurt;
    ((struct MainObj*)&g_Player)->invincibility_timer = 0;
    self->unk50.data = dash_gunner_shot_hit_box;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_dash_shot(u32 row)
{
    return proto_object_case_at(1, row, proto_dash_shot_rows, proto_dash_shot_expected, proto_dash_shot_base,
        COUNT(proto_dash_shot_base), NULL, proto_dash_shot_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_DASH_SHOT_CASES COUNT(proto_dash_shot_rows)
#else
#define PROTO_DASH_SHOT_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_dash_gunner_shot_fly", 0, 0, PROTO_DASH_SHOT_CASES, proto_dash_shot },
#endif
    { "dash_gunner_shot_steps", 0, 0, COUNT(dash_gunner_shot_steps_cases), test_dash_gunner_shot_steps },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_DASH_SHOT_CASES + COUNT(dash_gunner_shot_steps_cases);

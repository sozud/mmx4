#include "test_runtime.h"
#include "main/shots/shot_10_dragon_spread_shot.h"
#include "main/shots/shot_35_walrus_ice.h"
#include "main/55C4.h"
#include "main/collision_bounds.h"
extern u32* D_80137E08;
extern u8* D_80141EE8[6];

static const u32 dragon_spread_shot_fly_expected[] = { 0u, 1u };
static u32 test_dragon_spread_shot_fly(u32 row)
{
    u32 observed_values[2];
    struct ShotObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&D_80137E08, 0, sizeof(D_80137E08));
    memset(&D_80139234, 0, sizeof(D_80139234));
    memset(&D_8013924C, 0, sizeof(D_8013924C));
    memset(&D_8013E198, 0, sizeof(D_8013E198));
    memset(&D_80141EE8, 0, sizeof(D_80141EE8));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    memset(&background_objects, 0, sizeof(background_objects));
    memset(&cur_random, 0, sizeof(cur_random));

    memset(&qux_object, 0, sizeof(qux_object));
    memset(&visual_objects, 0, sizeof(visual_objects));
    memset(&weapon_objects, 0, sizeof(weapon_objects));
    obj.unk84.value = 0;
    obj.state = 0;
    dragon_spread_shot_fly(&obj);
    observed_values[0] = (u32)obj.state;
    observed_values[1] = (u32)obj.unk84.value;
    return c_test_observe(0, row, observed_values, dragon_spread_shot_fly_expected, 2);
}

#include "support/projectile_damage.h"
DAMAGE_CASE(0)
DAMAGE_CASE(1)
static const CTestCase dragon_spread_shot_damage_cases[] = { DAMAGE_ENTRY(0) DAMAGE_ENTRY(1) };

static const u32 dragon_spread_shot_damage_cases_expected[] = { 0x12340A02u, 0x92340002u };
#include "support/state_cases.h"
static u32 spread_shot_down_early(void)
{
    state_reset(0, 0, 0);
    state_room.shot.active = 0x41;
    state_room.shot.state = 1;
    state_room.shot.unk84.value = 2;
    state_room.shot.x_pos.i.hi = 0x80;
    state_room.shot.y_pos.i.hi = 0x60;
    so.hp = 1;
    state_hit(&so, 0, 0, 1);
    dragon_spread_shot_fly(&state_room.shot);
    return state_room.shot.state | (u32)(visual_objects[0].active != 0) << 8 | (u32)(visual_objects[1].active != 0) << 9;
}
static const CTestCase dragon_spread_shot_early_cases[] = { spread_shot_down_early };
static const u32 dragon_spread_shot_early_cases_expected[] = { 0x102u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_8009B424(struct ShotObj*);
static const struct ProtoPoke proto_spread_base[] = { PS(struct ShotObj, id, 10), PS(struct ShotObj, state, 0),
    PS(struct ShotObj, unk2, 2) };
static const struct ProtoObjectRow proto_spread_exec_rows[] = {
    { PP_CALL(func_8009B424), { PS(struct ShotObj, x_vel.val, 0x10000), PS(struct ShotObj, y_vel.val, -0x10000), PS(struct ShotObj, unk42, 0x8001), PS(struct ShotObj, unk84.value, 3) } },
};
static const u32 proto_spread_exec_expected[][8] = {
#include "shot_10_dragon_spread_shot_exec_proto_expected.inc"
};
static void proto_spread_exec_setup(void* object, u32 row)
{
    struct ShotObj* self = object;
    (void)row;
    self->bg_offset = g_Player.bg_offset;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_spread_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_spread_exec_rows, proto_spread_exec_expected, proto_spread_base,
        COUNT(proto_spread_base), NULL, proto_spread_exec_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_SPREAD_CASES COUNT(proto_spread_exec_rows)
#else
#define PROTO_SPREAD_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_dragon_spread_shot_exec", 0, 0, PROTO_SPREAD_CASES, proto_spread_exec },
#endif
    { "dragon_spread_shot_early", dragon_spread_shot_early_cases, dragon_spread_shot_early_cases_expected, COUNT(dragon_spread_shot_early_cases), 0 },
    { "dragon_spread_shot_fly", 0, 0, 1, test_dragon_spread_shot_fly },
    { "dragon_spread_shot_damage", dragon_spread_shot_damage_cases, dragon_spread_shot_damage_cases_expected, COUNT(dragon_spread_shot_damage_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SPREAD_CASES + 1 + COUNT(dragon_spread_shot_damage_cases) + COUNT(dragon_spread_shot_early_cases);

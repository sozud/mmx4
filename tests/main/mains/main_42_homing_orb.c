#include "test_runtime.h"
#include "main/mains/main_42_homing_orb.h"
#include "main/55C4.h"
#include "support/state_cases.h"
void homing_orb_leave(struct MainObj* arg0);
void homing_orb_start_idle(struct MainObj* arg0);
extern union AnimationStep* homing_orb_animations[7];

static u32 lunge_case(u32 mode)
{
    struct MainObj obj, before;
    struct MiscObj pool_before[64];
    struct PlayerObj player_before = g_Player;
    u32 i, leaving = mode >= 3, free_slot = mode == 2 || mode == 4;
    memset(&obj, 0, sizeof(obj));
    memset(misc_objects, 0, sizeof(misc_objects));
    for (i = 0; i < 64; i++) {
        misc_objects[i].active = 1;
        misc_objects[i].id = 0x27;
        misc_objects[i].state = 0x28;
    }
    if (free_slot)
        misc_objects[63].active = 0;
    obj.active = 0x41;
    obj.id = 42;
    obj.state = 1;
    obj.unk5 = 3;
    obj.unk6 = 2;
    obj.unk7C = mode == 0 ? 91 : 2;
    obj.ext.main_42.background_relative = leaving ? 5 : 4;
    obj.ext.main_42.unk84 = &misc_objects[17];
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.x_accel = 65536;
    obj.gravity = 8192;
    obj.animation_table = (const u8* const*)homing_orb_animations;
    set_animation(&obj, 0);
    before = obj;
    memcpy(pool_before, misc_objects, sizeof(pool_before));
    homing_orb_lunge(&obj);
    if (mode == 0) {
        before.unk7C = 89;
        before.x_accel = -65536;
        before.gravity = -8192;
        before.x_speed = 65536;
        before.y_speed = 8192;
        before.animation_step.fields.duration = 2;
    } else {
        before.unk5 = leaving ? 4 : 2;
        before.unk7C = leaving ? 0 : 180;
        before.unk17 = leaving ? 3 : 0;
        before.previous_animation_index = 0xFF;
        before.animation_cursor = (const u8*)homing_orb_animations[before.unk17];
        before.animation_step = *homing_orb_animations[before.unk17];
        before.animation_step.fields.duration--;
        if (leaving) {
            before.ext.main_42.unk84 = NULL;
            before.x_speed = -65536;
            before.y_speed = 2 * 65536 - 8192;
            before.y_pos.val -= 2 * 65536;
        } else
            before.x_accel = before.gravity = before.x_speed = before.y_speed = 0;
        if (free_slot) {
            pool_before[63].active = 0x41;
            pool_before[63].id = 14;
            pool_before[63].ext.pointer.unk50 = &obj;
            pool_before[63].x_pos.val = obj.x_pos.val;
            pool_before[63].y_pos.val = before.y_pos.val + (leaving ? 2 * 65536 : 0);
            pool_before[63].unk2 = 0;
            before.ext.main_42.unk84 = &misc_objects[63];
        }
    }
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    for (i = 0; i < sizeof(pool_before) / 4; i++)
        assert(((u32*)misc_objects)[i] == ((u32*)pool_before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return (u8)obj.unk5 | ((u32)(u16)obj.unk7C << 8) | ((u32)misc_objects[63].active << 24);
}
static const u32 homing_orb_lunge_pool_cases_expected[] = { 0x1005903u, 0x100B402u, 0x4100B402u, 0x1000004u, 0x41000004u };

#define HO(step) (state_reset(step, 0, 0), so.x_pos.i.hi = 0x80, so.y_pos.i.hi = 0x60)
static void ho_leave(void)
{
    HO(5);
    so.x_speed = 0x20000;
    homing_orb_leave(&so);
}
static void ho_idle(void)
{
    HO(1);
    homing_orb_start_idle(&so);
}

void homing_orb_main(struct MainObj*);
#define HOM(timer, setup) (HO(2), memset(weapon_objects, 0, sizeof(weapon_objects)), state_terrain(0), g_Player.unk68 = NULL, so.active = 0x41, so.state = 1, so.unk7C = timer, setup, homing_orb_main(&so), state_extra = (u16)so.unk7C)
static void ho_main_killed(void)
{
    HOM(2, (so.hp = 1, state_hit(&so, 0, 0, 1)));
}
static void ho_main_wait(void) { HOM(2, 0); }
static void ho_main_off_screen(void) { HOM(1, so.x_pos.i.hi = 0x300); }
static void (*const homing_orb_states_cases[])(void) = {
    ho_leave,
    ho_idle,
    ho_main_killed,
    ho_main_wait,
    ho_main_off_screen,
};
static const u32 homing_orb_states_expected[] = {
    0x5u,
    0x0u,
    0x820000u,
    0x20000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x2u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x2u,
    0x41002100u,
    0x2u,
    0x1u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x41000000u,
    0x0u,
    0x5Au,
    0x3000000u,
    0x0u,
    0x0u,
    0xFFF71523u,
    0x1u,
    0x0u,
    0x5Au,
    0x0u,
};

static u32 test_homing_orb_states(u32 row)
{
    return state_run(homing_orb_states_cases[row], row, &homing_orb_states_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
void homing_orb_wait(struct MainObj* self);
void homing_orb_main(struct MainObj* self);
#include "support/proto_object_fixture.h"
static const struct ProtoPoke proto_orb_base[] = { PO(id, 0x2A), PO(x_pos.i.hi, 0x100), PO(y_pos.i.hi, 0x80),
    PP(x_pos.i.hi, 0x180) };
static const struct ProtoObjectRow proto_orb_rows[] = {
    { PP_CALL(homing_orb_wait), { PO(unk7C, 1) } },
    { PP_CALL(homing_orb_lunge),
        { PO(unk5, 3), PO(unk7C, 0x2E), PO(x_accel, 0x100), PO(gravity, 0x80), PO(x_speed, 0x10000) } },
    { PP_CALL(homing_orb_lunge), { PO(unk5, 3), PO(unk7C, 2), PO(ext.main_42.background_relative, 2) } },
    { PP_CALL(homing_orb_main), { PO(unk7C, 0x30), PO(x_pos.i.hi, 0x2000) } },
};
static const u32 proto_orb_expected[][8] = {
#include "main_42_homing_orb_proto_expected.inc"
};
static u32 proto_orb(u32 row)
{
    return proto_object_case_at(1, row, proto_orb_rows, proto_orb_expected, proto_orb_base, COUNT(proto_orb_base),
        (void (*)(void*))func_80062D9C, NULL, &main_objects[PO_SLOT], sizeof(struct MainObj),
        PO_SLOT, PO_MORE);
}
#define PROTO_ORB_CASES COUNT(proto_orb_rows)
#else
#define PROTO_ORB_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_homing_orb", 0, 0, PROTO_ORB_CASES, proto_orb },
#endif
    { "homing_orb_states", 0, 0, COUNT(homing_orb_states_cases), test_homing_orb_states },
    { "homing_orb_lunge_pool", NULL, homing_orb_lunge_pool_cases_expected, COUNT(homing_orb_lunge_pool_cases_expected), lunge_case },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_ORB_CASES + COUNT(homing_orb_states_cases) + COUNT(homing_orb_lunge_pool_cases_expected);

#include "test_runtime.h"
#include "main/mains/main_30_regen_turret.h"
#include "main/55C4.h"
#include "support/state_cases.h"
void regen_turret_start_idle(struct MainObj* arg0);
extern union AnimationStep* regen_turret_animations[];

static u32 turret_case(u32 mode)
{
    struct MainObj obj, expected;
    struct ShotObj shots[32];
    struct PlayerObj player_before;
    struct Unk_unk68 box = { -2, -2, 4, 4 };
    u32 i, facing = mode == 2 || mode == 3 || mode == 5;
    s16 player_x = mode == 4 ? 100 : mode == 2 || mode == 3 ? 99
                                                            : 101;
    memset(&obj, 0, sizeof(obj));
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(&g_Player, 0, sizeof(g_Player));
    for (i = 0; i < 32; i++) {
        struct ShotObj* s = &shot_objects[i];
        s->active = 1;
        s->id = 39;
        s->state = 40;
        s->unk2 = 9;
        s->unk5 = 3;
        s->unk6 = 4;
        s->unk7 = 5;
        s->x_pos.val = 50 * 65536 + 0xBEEF;
        s->y_pos.val = 60 * 65536 + 0xCAFE;
        s->unk50.data = (const u8*)&box;
        s->unk54 = (const u8*)&box;
        s->unk68 = &box;
        s->unk98 = s->unk61 = s->unk64 = s->unk65 = s->unk66 = 7;
        s->unk72 = s->unk73 = s->unk76 = s->unk77 = 7;
        OBJ_UNK78_SET(*s, 7);
        OBJ_UNK74_SET(*s, 7);
        s->unk62 = s->unk63 = s->unk7A = s->unk75 = 7;
    }
    if (mode == 0 || mode == 2 || mode == 5)
        shot_objects[31].active = 0;
    g_Player.x_pos.val = player_x * 65536 + 0x4321;
    player_before = g_Player;
    obj.active = 0x41;
    obj.id = 30;
    obj.state = 1;
    obj.unk5 = 3;
    obj.unk6 = 2;
    obj.unk15 = facing ? PLAYER_FACING_RIGHT : 0;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)regen_turret_animations;
    set_animation(&obj, 1);
    if (mode < 6) {
        obj.animation_cursor = (const u8*)&regen_turret_animations[1][5];
        obj.animation_step = regen_turret_animations[1][5];
        assert(obj.animation_step.packed == C_TEST_STEP(0x06FB0001));
    } else if (mode == 7)
        obj.animation_step.fields.duration = 1;
    expected = obj;
    memcpy(shots, shot_objects, sizeof(shots));
    if (mode < 6) {
        expected.unk5 = 2;
        expected.unk17 = 10;
        expected.previous_animation_index = 0xFF;
        expected.animation_cursor = (const u8*)regen_turret_animations[10];
        expected.animation_step = regen_turret_animations[10][0];
        if (mode == 0 || mode == 2) {
            struct ShotObj* s = &shots[31];
            s->active = 0x41;
            s->id = 0xF;
            s->unk7C = WEAPON_OBJECT(&obj);
            s->state = s->unk5 = s->unk6 = 0;
            s->unk50.data = NULL;
            s->unk54 = NULL;
            s->unk68 = NULL;
            s->unk98 = s->unk61 = s->unk64 = s->unk65 = s->unk66 = 0;
            s->unk72 = s->unk73 = s->unk76 = s->unk77 = 0;
            OBJ_UNK78_SET(*s, 0);
            OBJ_UNK74_SET(*s, 0);
            s->unk62 = s->unk63 = s->unk7A = s->unk75 = 0;
        }
    } else if (mode == 6)
        expected.animation_step.fields.duration = 4;
    else {
        expected.animation_cursor = (const u8*)&regen_turret_animations[1][1];
        expected.animation_step = regen_turret_animations[1][1];
    }
    regen_turret_fire(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(shot_objects, shots, sizeof(shots));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    return obj.unk17 | ((u32)(u8)obj.unk5 << 8) | ((u32)(u8)shot_objects[31].active << 16);
}
static const u32 regen_turret_facing_pool_cases_expected[] = { 0x41020Au, 0x1020Au, 0x41020Au, 0x1020Au, 0x1020Au, 0x20Au, 0x10301u, 0x10301u };

static const u32 regen_turret_rebuild_expected[] = { 0u, 0u, 0u, 0u, 0u, 0x70u, 0x76u, 0x3E80000u, 0x3E80000u, 6u };
static u32 test_regen_turret_rebuild(u32 row)
{
    u32 observed_values[10];
    struct MainObj obj, before;
    u8 spawn_record;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&background_objects, 0, sizeof(background_objects));
    obj.active = 0x45;
    obj.id = 30;
    obj.x_pos.val = 65536000;
    obj.y_pos.val = 65536000;
    func_8005B438(&obj);
    obj.state = 2;
    obj.unk5 = 1;
    set_animation(&obj, 2);
    spawn_record = 0xF1;
    obj.backref = &spawn_record;
    before = obj;
    regen_turret_rebuild(&obj);
    before.active = 0;
    before.id = 0;
    before.unk2 = 0;
    before.on_screen = 0;
    before.state = 0;
    before.unk5 = 0;
    before.unk6 = 0;
    before.unk7 = 0;
    --before.animation_step.fields.duration;
    c_test_same_words(&obj, &before, sizeof(obj));
    observed_values[0] = (u32)obj.active;
    observed_values[1] = (u32)obj.id;
    observed_values[2] = (u32)obj.state;
    observed_values[3] = (u32)obj.unk5;
    observed_values[4] = (u32)obj.on_screen;
    observed_values[5] = spawn_record;
    observed_values[6] = (u32)obj.animation_step.fields.duration;
    observed_values[7] = (u32)obj.x_pos.val;
    observed_values[8] = (u32)obj.y_pos.val;
    observed_values[9] = (u32)(u8)obj.hp;
    return c_test_observe(0, row, observed_values, regen_turret_rebuild_expected, 10);
}

static void rt_idle(void)
{
    state_reset(1, 0, 0);
    regen_turret_start_idle(&so);
}

void func_8005B438(struct MainObj*);
void regen_turret_idle(struct MainObj*);
void regen_turret_main(struct MainObj*);
void regen_turret_rebuild_wait(struct MainObj*);
void regen_turret_rebuild_finish(struct MainObj*);
void regen_turret_rebuild(struct MainObj*);
#define RT(step, setup) (state_reset(step, 0, 0), memset(weapon_objects, 0, sizeof(weapon_objects)), so.state = 1, so.x_pos.i.hi = 0x80, so.y_pos.i.hi = 0x60, so.hp = 6, setup)
#define RTX() (state_extra = so.state | (u32)so.active << 8)
static void rt_init_right(void)
{
    RT(0, (so.state = 0, so.unk2 = 1, func_8005B438(&so))), RTX();
}
static void rt_idle_end(void) { RT(2, so.animation_step.fields.relative_step = -1), regen_turret_idle(&so), RTX(); }
static void rt_main_break(void) { RT(2, (so.active = 1, so.hp = 1, state_hit(&so, 0, 0, 1))), regen_turret_main(&so), RTX(); }
static void rt_main_on_screen(void) { RT(2, 0), regen_turret_main(&so), RTX(); }
static void rt_main_away(void) { RT(2, (so.active = 1, so.x_pos.i.hi = 0x1000)), regen_turret_main(&so), RTX(); }
static void rt_rebuild_wait_end(void) { RT(1, (so.state = 2, so.animation_step.fields.relative_step = -1)), regen_turret_rebuild_wait(&so), RTX(); }
static void rt_rebuild_finish_end(void) { RT(2, (so.state = 2, so.active = 5, so.animation_step.fields.relative_step = -1)), regen_turret_rebuild_finish(&so), RTX(); }
static void rt_rebuild_finish_run(void) { RT(2, so.state = 2), regen_turret_rebuild_finish(&so), RTX(); }
static void rt_rebuild_on_screen(void) { RT(1, so.state = 2), regen_turret_rebuild(&so), RTX(); }
static void (*const regen_turret_misc_cases[])(void) = {
    rt_idle,
    rt_init_right,
    rt_idle_end,
    rt_main_break,
    rt_main_on_screen,
    rt_main_away,
    rt_rebuild_wait_end,
    rt_rebuild_finish_end,
    rt_rebuild_finish_run,
    rt_rebuild_on_screen,
};
static const u32 regen_turret_misc_expected[] = {
    2u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0xAu,
    0u,
    0u,
    0u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x60003u,
    0x1u,
    0x0u,
    0x3u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x60000u,
    0x1u,
    0x0u,
    0x0u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x502u,
    0x5002100u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x60000u,
    0x1u,
    0x0u,
    0x0u,
    0x0u,
    0x10000000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x60000u,
    0x0u,
    0x0u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x3u,
    0x60000u,
    0x2u,
    0x0u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x60000u,
    0x101u,
    0x1000000u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x60000u,
    0x2u,
    0x0u,
    0x1u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x60000u,
    0x2u,
    0x0u,
};

static u32 test_regen_turret_misc(u32 row)
{
    return state_run(regen_turret_misc_cases[row], row, &regen_turret_misc_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void regen_turret_main(struct MainObj*);
void regen_turret_rebuild_finish(struct MainObj*);
static const struct ProtoPoke proto_turret_base[] = { PO(id, 0x1E), PO(x_pos.i.hi, 0x100), PO(y_pos.i.hi, 0x80),
    PP(x_pos.i.hi, 0x180) };
static const struct ProtoObjectRow proto_turret_rows[] = {
    { PP_CALL(regen_turret_fire), { PO(unk5, 4), PO_STEP(2, 0, 0xFF), PO(unk15, 0) } },
    { PP_CALL(regen_turret_main), { PO(unk5, 2), PO(hp, 1) }, PO_HIT },
    { PP_CALL(regen_turret_rebuild_finish), { PO(state, 2), PO(unk5, 3), PO_STEP(2, 0, 0xFF), PO(hp, 2) } },
};
static const u32 proto_turret_expected[][8] = {
#include "main_30_regen_turret_proto_expected.inc"
};
static void proto_turret_setup(struct MainObj* self, u32 row)
{
    (void)self;
    (void)row;
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
}
static u32 proto_turret(u32 row)
{
    return proto_object_case(1, row, proto_turret_rows, proto_turret_expected, proto_turret_base,
        COUNT(proto_turret_base), func_8005B438, proto_turret_setup);
}
#define PROTO_TURRET_CASES COUNT(proto_turret_rows)
#else
#define PROTO_TURRET_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_regen_turret", 0, 0, PROTO_TURRET_CASES, proto_turret },
#endif
    { "regen_turret_misc", 0, 0, COUNT(regen_turret_misc_cases), test_regen_turret_misc },
    { "regen_turret_facing_pool", NULL, regen_turret_facing_pool_cases_expected, COUNT(regen_turret_facing_pool_cases_expected), turret_case },
    { "regen_turret_rebuild", 0, 0, 1, test_regen_turret_rebuild },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_TURRET_CASES + COUNT(regen_turret_misc_cases) + COUNT(regen_turret_facing_pool_cases_expected) + 1;

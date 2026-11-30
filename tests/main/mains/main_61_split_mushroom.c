#include "test_runtime.h"
#include "support/platform_fixture.h"
#include "main/mains/main_61_split_mushroom.h"
#include "main/55C4.h"
#include "main/collision_bounds.h"
void split_mushroom_combo(struct MainObj* arg0);
void split_mushroom_spore_rain(struct MainObj* arg0);
void split_mushroom_wall_jump(struct MainObj* arg0);
void func_8007877C(struct MainObj*);
void split_mushroom_stun(struct MainObj* arg0);
extern s16 split_mushroom_hop_speeds[4];
void split_mushroom_face_player(struct AnimatedObj*);

static u32 hop_case(u32 observation)
{
    struct MainObj obj, before;
    struct PlayerObj player_before;
    s16 speeds_before[4];
    u32 i;
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.unk6 = 1;
    obj.unk7 = 0x27;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)split_mushroom_animations;
    set_animation(&obj, 0);
    obj.animation_step.fields.duration = 2;
    obj.animation_step.fields.event = 1;
    memcpy(speeds_before, split_mushroom_hop_speeds, sizeof(speeds_before));
    split_mushroom_hop_speeds[0] = -1;
    D_8013E198[2] = -1;
    before = obj;
    player_before = g_Player;
    func_8007A2B4(&obj);
    before.x_pos = obj.x_pos;
    before.y_pos = obj.y_pos;
    before.x_speed = obj.x_speed;
    before.y_speed = obj.y_speed;
    before.gravity = 0x3800;
    before.unk6 = 3;
    before.unk7 = 0;
    before.animation_step.fields.duration = 1;
    for (i = 0; i < sizeof(obj); i++)
        assert(((u8*)&obj)[i] == ((u8*)&before)[i]);
    for (i = 0; i < sizeof(g_Player); i++)
        assert(((u8*)&g_Player)[i] == ((u8*)&player_before)[i]);
    assert(split_mushroom_hop_speeds[0] == -1 && D_8013E198[2] == -1);
    for (i = 1; i < 4; i++)
        assert(split_mushroom_hop_speeds[i] == speeds_before[i]);
    switch (observation) {
    case 0:
        return obj.x_pos.val;
    case 1:
        return obj.y_pos.val;
    case 2:
        return obj.x_speed;
    case 3:
        return obj.y_speed;
    case 4:
        return obj.gravity;
    default:
        return C_TEST_STEP(obj.animation_step.packed);
    }
}
static const u32 mushroom_hop_signed_speed_cases_expected[] = { 0x1471234u, 0xC85678u, 0xE30000u, 0xFFFFC800u, 0x3800u, 0x10101u };

static u32 reunion_case(u32 mode, u32 observation)
{
    struct MainObj obj, partner, before, partner_before;
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(&partner, 0, sizeof(partner));
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.on_screen = 1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    partner.x_pos = obj.x_pos;
    partner.y_pos.val = (mode ? 204 : 196) * 65536 + 0x5678;
    partner.ext.main_61.split = 0x27;
    obj.ext.main_61.partner = &partner;
    before = obj;
    partner_before = partner;
    func_80079824(&obj);
    before.x_pos = obj.x_pos;
    before.y_pos = obj.y_pos;
    before.x_speed = obj.x_speed;
    before.y_speed = obj.y_speed;
    c_test_same_words(&obj, &before, sizeof(obj));
    c_test_same_words(&partner, &partner_before, sizeof(partner));
    if (observation == 0)
        return obj.x_pos.val;
    if (observation == 1)
        return obj.y_pos.val;
    if (observation == 2)
        return obj.x_speed;
    return obj.y_speed;
}
static const u32 mushroom_reunion_vertical_cases_expected[] = { 0x641234u, 0xC45678u, 0x0u, 0x40000u, 0x641234u, 0xCC5678u, 0x0u, 0xFFFC0000u };
static u32 mushroom_reunion_vertical_cases_row(u32 row)
{
    return reunion_case(row / 4, row % 4);
}

static u32 intro_case(u32 mode)
{
    struct MainObj obj, before;
    struct EffectObj pool_before[32];
    struct PlayerObj player_before;
    struct EngineObj engine_before;
    u32 i, triggered = mode >= 2, free_slot = mode == 3 || mode == 5;
    memset(&obj, 0, sizeof(obj));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(effect_objects, 0, sizeof(effect_objects));
    for (i = 0; i < 32; i++) {
        effect_objects[i].active = 1;
        effect_objects[i].id = 0x27;
        effect_objects[i].state = 0x28;
    }
    if (free_slot)
        effect_objects[17].active = 0;
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.unk6 = 0;
    obj.unk7 = 0x25;
    engine_obj.stage = mode < 4 ? 3 : 12;
    engine_obj.cur_character = mode == 1 || mode == 2 ? 1 : 0;
    g_Player.y_pos.i.hi = mode == 0 ? 0x1CC : mode == 1 ? 0x1CB
                                                        : 0x1CA;
    g_Player.script_state = -1;
    g_Player.script_action = 0x26;
    g_Player.script_facing = 0x27;
    before = obj;
    player_before = g_Player;
    engine_before = engine_obj;
    memcpy(pool_before, effect_objects, sizeof(pool_before));
    split_mushroom_intro_wait_player(&obj);
    if (triggered) {
        before.unk6 = 1;
        player_before.script_state = 1;
        player_before.script_action = 0x14;
        player_before.script_facing = mode < 4 ? 0 : PLAYER_FACING_RIGHT;
        SPIKE_IMMUNE_SET(player_before, 1);
        engine_before.gameplay_locked = 1;
        if (free_slot) {
            before.ext.main_61.data.effect = &effect_objects[17];
            pool_before[17].active = 1;
            pool_before[17].id = 0x18;
        }
    }
    c_test_same_words(&obj, &before, sizeof(obj));
    c_test_same_words(effect_objects, pool_before, sizeof(pool_before));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    return (u8)obj.unk6 | ((u32)C_TEST_PSX_FACING(g_Player.script_facing) << 8) | ((u32)effect_objects[17].id << 16);
}
static const u32 split_mushroom_intro_pools_cases_expected[] = { 0x272700u, 0x272700u, 0x270001u, 0x180001u, 0x274001u, 0x184001u };

struct func_80079824_case {
    u32 obj_x_pos_hi, child_0_x_pos_hi, obj_y_pos_hi, child_0_y_pos_hi;
    u32 expected[4];
};
static const struct func_80079824_case func_80079824_cases[] = {
    { 0, 0, 0, 0, { 0u, 0u, 0u, 0u } },
    { 4350, 4352, 13376, 13378, { 0u, 0u, 0u, 0u } },
    { -8192, 16, 0, 0, { 0u, 0u, 0x40000u, 0u } },
};
static u32 test_func_80079824(u32 row)
{
    const struct func_80079824_case* c = &func_80079824_cases[row];
    u32 observed_values[4];
    struct MainObj obj;
    struct MainObj child_0;
    memset(&obj, 0, sizeof(obj));
    memset(&child_0, 0, sizeof(child_0));
    obj.x_pos.i.hi = c->obj_x_pos_hi;
    child_0.x_pos.i.hi = c->child_0_x_pos_hi;
    obj.y_pos.i.hi = c->obj_y_pos_hi;
    child_0.y_pos.i.hi = c->child_0_y_pos_hi;
    obj.ext.main_61.partner = &child_0;
    func_80079824(&obj);
    observed_values[0] = (u32)child_0.ext.main_61.split;
    observed_values[1] = (u32)obj.on_screen;
    observed_values[2] = (u32)obj.x_speed;
    observed_values[3] = (u32)obj.y_speed;
    return c_test_observe(0, row, observed_values, c->expected, 4);
}

struct split_mushroom_face_player_case {
    u32 x_pos;
    u32 expected[1];
};
static const struct split_mushroom_face_player_case split_mushroom_face_player_cases[] = {
    { 1, { 0u } },
    { 0, { 0x40u } },
};
static u32 test_split_mushroom_face_player(u32 row)
{
    const struct split_mushroom_face_player_case* c = &split_mushroom_face_player_cases[row];
    u32 observed_values[1];
    struct AnimatedObj obj;
    memset(&obj, 0, sizeof(obj));
    obj.x_pos.val = c->x_pos;
    g_Player.x_pos.val = 0;
    split_mushroom_face_player(&obj);
    observed_values[0] = C_TEST_PSX_FACING(obj.unk15);
    return c_test_observe(0, row, observed_values, c->expected, 1);
}

#include "support/boss_death_flash.h"
BOSS_DEATH_FLASH_TESTS(split_mushroom_death_flash, split_mushroom_death_explode, 2)

#ifndef VERSION_DEMO
#include "support/pool_full.h"
static u32 pool_full_split_mushroom_spawn_afterimage(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    split_mushroom_spawn_afterimage(&pf_self);
    actual = pf_finish(0);
    return actual;
}
static const CTestCase pool_full_cases[] = {
    pool_full_split_mushroom_spawn_afterimage,
};
static const u32 pool_full_cases_expected[] = { 0x50000u };
#define POOL_FULL_CASES COUNT(pool_full_cases)
#else
#define POOL_FULL_CASES 0
#endif

static const u32 split_mushroom_death_flash_cases_expected[] = { 0x10501u, 0x10502u, 0x10502u, 0x50001u, 0xF0F01u, 0x5FB01u, 0x50001u };
#include "support/state_cases.h"

static struct MainObj mushroom_partner;
static u32 mushroom_pages[3];
static s32 mushroom_frames[8];
static Palette mushroom_bank[60];
static Palette mushroom_palettes[70];
#define SPLIT(a, b) (state_reset(a, b, 0), memset(&mushroom_partner, 0, sizeof(mushroom_partner)), so.ext.main_61.partner = &mushroom_partner)
#define MUSHROOM() (state_extra = so.ext.main_61.split | so.ext.main_61.merge << 8 | so.ext.main_61.blink_timer << 16 | (u32)mushroom_partner.unk5 << 24)
static void sm_init_highway(void)
{
    SPLIT(0, 0);
    test_stage_graphics(mushroom_pages);
    TEST_PALETTE_BANK = (u8*)mushroom_bank;
    TEST_PALETTE = (u8*)mushroom_palettes;
    engine_obj.stage = 3;
    func_8007877C(&so);
    MUSHROOM();
}
static void sm_init_rematch(void)
{
    SPLIT(0, 0);
    test_stage_graphics(mushroom_pages);
    TEST_MENU_FRAMES = (u8*)mushroom_frames;
    TEST_PALETTE_BANK = (u8*)mushroom_bank;
    TEST_PALETTE = (u8*)mushroom_palettes;
    engine_obj.stage = 0xC;
    func_8007877C(&so);
}
static void sm_stun_start(void)
{
    SPLIT(2, 0);
    so.unk7E = 1;
    so.animation_step.fields.event = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_start_clone(void)
{
    SPLIT(2, 0);
    so.unk2 = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_wait(void)
{
    SPLIT(2, 1);
    so.unk7C = 2;
    split_mushroom_stun(&so);
}
static void sm_stun_wait_whole(void)
{
    SPLIT(2, 1);
    so.unk7C = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_wait_merge(void)
{
    SPLIT(2, 1);
    so.unk7C = 1;
    so.ext.main_61.split = 1;
    so.ext.main_61.merge = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_wait_clone_merge(void)
{
    SPLIT(2, 1);
    so.unk7C = 1;
    so.ext.main_61.split = 1;
    so.unk2 = 1;
    mushroom_partner.ext.main_61.merge = 1;
    mushroom_partner.unk15 = PLAYER_FACING_RIGHT;
    split_mushroom_stun(&so);
    MUSHROOM();
}
static void sm_stun_wait_split(void)
{
    SPLIT(2, 1);
    so.unk7C = 1;
    so.ext.main_61.split = 1;
    so.unk2 = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_fall(void)
{
    SPLIT(2, 2);
    so.collision_flags = 8;
    split_mushroom_stun(&so);
}
static void sm_stun_falling(void)
{
    SPLIT(2, 2);
    so.y_speed = -0x10000;
    split_mushroom_stun(&so);
}
static void sm_stun_merge(void)
{
    SPLIT(2, 3);
    split_mushroom_stun(&so);
    MUSHROOM();
}
static void sm_stun_merge_wait(void)
{
    SPLIT(2, 3);
    so.ext.main_61.split = 1;
    split_mushroom_stun(&so);
}
static void sm_stun_land(void)
{
    SPLIT(2, 5);
    so.collision_flags = 8;
    split_mushroom_stun(&so);
}
static void sm_stun_land_fall(void)
{
    SPLIT(2, 5);
    so.y_speed = -0x10000;
    split_mushroom_stun(&so);
}
static void sm_split_center(void)
{
    SPLIT(2, 6);
    so.unk7C = 1;
    so.x_pos.i.hi = 0x40;
    split_mushroom_stun(&so);
    MUSHROOM();
}
static void sm_split_edge(void)
{
    SPLIT(2, 6);
    so.unk7C = 1;
    so.x_pos.i.hi = 0x100;
    split_mushroom_stun(&so);
}
static void sm_split_mirror(void)
{
    SPLIT(2, 6);
    so.unk7C = 1;
    mushroom_partner.unk5 = 6;
    mushroom_partner.unk15 = PLAYER_FACING_RIGHT;
    split_mushroom_stun(&so);
}
static void sm_split_wait(void)
{
    SPLIT(2, 6);
    so.unk7C = 2;
    split_mushroom_stun(&so);
}
static void sm_sync_time(void)
{
    SPLIT(6, 5);
    so.unk7C = 1;
    split_mushroom_combo(&so);
}
static void sm_sync_partner(void)
{
    SPLIT(6, 5);
    so.unk7C = 3;
    so.unk2 = 1;
    mushroom_partner.unk5 = 6;
    mushroom_partner.unk6 = 5;
    split_mushroom_combo(&so);
    MUSHROOM();
}
static void sm_sync_wait(void)
{
    SPLIT(6, 5);
    so.unk7C = 3;
    so.unk2 = 1;
    split_mushroom_combo(&so);
}
static void sm_hop_land(void)
{
    SPLIT(6, 1);
    so.collision_flags = 8;
    split_mushroom_combo(&so);
}
static void sm_hop_land_split(void)
{
    SPLIT(6, 1);
    so.collision_flags = 8;
    so.unk7 = 1;
    so.ext.main_61.split_done = 1;
    split_mushroom_combo(&so);
}
static void sm_hop_rise(void)
{
    SPLIT(6, 1);
    so.y_speed = 0x10000;
    so.ext.main_61.stunned = 1;
    split_mushroom_combo(&so);
}
static void sm_hop_near(void)
{
    SPLIT(6, 1);
    so.ext.main_61.combo_count = 1;
    so.x_pos.i.hi = 0x10;
    split_mushroom_combo(&so);
}
static void sm_hop_wall_left(void)
{
    SPLIT(6, 1);
    so.ext.main_61.combo_count = 1;
    so.unk7E = 1;
    so.collision_flags = 2;
    split_mushroom_combo(&so);
}
static void sm_hop_wall_right(void)
{
    SPLIT(6, 1);
    so.ext.main_61.combo_count = 1;
    so.unk7E = 1;
    so.unk15 = PLAYER_FACING_RIGHT;
    so.collision_flags = 1;
    split_mushroom_combo(&so);
}
static void sm_spore_split_a(void)
{
    SPLIT(3, 2);
    so.unk7C = 1;
    main_objects[0x2F].active = 0;
    cur_random = 1;
    split_mushroom_spore_rain(&so);
}
static void sm_spore_split_b(void)
{
    SPLIT(3, 2);
    so.unk7C = 1;
    main_objects[0x2F].active = 0;
    cur_random = 2;
    split_mushroom_spore_rain(&so);
}
static void sm_spore_wait(void)
{
    SPLIT(3, 2);
    so.unk7C = 2;
    split_mushroom_spore_rain(&so);
}
static void sm_wall_jump(void)
{
    SPLIT(7, 0);
    so.animation_step.fields.event = 1;
    so.x_pos.i.hi = 0x40;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_jump_far(void)
{
    SPLIT(7, 0);
    so.animation_step.fields.event = 1;
    so.x_pos.i.hi = 0x100;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_air_turn(void)
{
    SPLIT(7, 1);
    so.y_speed = 0x10000;
    so.gravity = 0x20000;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_air_left(void)
{
    SPLIT(7, 1);
    so.unk7 = 1;
    so.collision_flags = 2;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_air_right(void)
{
    SPLIT(7, 1);
    so.unk7 = 1;
    so.unk15 = PLAYER_FACING_RIGHT;
    so.collision_flags = 1;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_shot(void)
{
    SPLIT(7, 3);
    so.unk7C = 1;
    so.unk7E = 2;
    split_mushroom_wall_jump(&so);
}
static void sm_wall_shot_last(void)
{
    SPLIT(7, 3);
    so.unk7C = 1;
    split_mushroom_wall_jump(&so);
}

static void (*const split_mushroom_states_cases[])(void) = {
    sm_init_highway,
    sm_init_rematch,
    sm_stun_start,
    sm_stun_start_clone,
    sm_stun_wait,
    sm_stun_wait_whole,
    sm_stun_wait_merge,
    sm_stun_wait_clone_merge,
    sm_stun_wait_split,
    sm_stun_fall,
    sm_stun_falling,
    sm_stun_merge,
    sm_stun_merge_wait,
    sm_stun_land,
    sm_stun_land_fall,
    sm_split_center,
    sm_split_edge,
    sm_split_mirror,
    sm_split_wait,
    sm_sync_time,
    sm_sync_partner,
    sm_sync_wait,
    sm_hop_land,
    sm_hop_land_split,
    sm_hop_rise,
    sm_hop_near,
    sm_hop_wall_left,
    sm_hop_wall_right,
    sm_spore_split_a,
    sm_spore_split_b,
    sm_spore_wait,
    sm_wall_jump,
    sm_wall_jump_far,
    sm_wall_air_turn,
    sm_wall_air_left,
    sm_wall_air_right,
    sm_wall_shot,
    sm_wall_shot_last,
};
static const u32 split_mushroom_states_expected[] = { 0x101u, 0xFF400000u, 0u, 0u, 0u, 0u, 0x380000u, 0x20000u, 0u, 0u, 0x101u, 0xFF000000u, 0u, 0u, 0u, 0u, 0x380000u, 0x20000u | OBJECT_CLUT(0x7888), 0u, 0u, 0x10200u, 0u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0u, 0x200u, 0x100u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0u, 0x10200u, 0u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x20200u, 0u, 0u, 0u, 0u, 0u, 0x380000u, 0x50000u, 0u, 0u, 0x30200u, 0u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x40200u, 0x400100u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0xFF0001u, 0u, 0x50200u, 0x100u, 0u, 0u, 0u, 0u, 0x380000u, 0x50000u, 0u, 0u, 0x700u, 0xFF000000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x20200u, 0u, 0u, 0x10000u, 0u, 0xFFFF0000u, 0u, 0x50000u, 0u, 0u, 0x20200u, 0u, 0u, 0u, 0u, 0u, 0x380000u, 0x50000u, 0u, 0u, 0x30200u, 0u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x60200u, 0xFF000000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x50200u, 0u, 0u, 0x10000u, 0u, 0xFFFF0000u, 0u, 0x50000u, 0u, 0u, 0x70600u, 0xFF400000u, 0x400000u, 0u, 0u, 0u, 0u, 0x50000u, 1u, 0u, 0x70600u, 0xFF000000u, 0x1000000u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x70600u, 0xFF000000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x60200u, 0u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x40500u, 0u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x40500u, 0x100u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0x5000000u, 0u, 0x50600u, 0x100u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x1050600u, 0xFF400000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x1050600u, 0xFF400000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x1010600u, 0xFF000000u, 0u, 0xFFFF0000u, 0u, 0x10000u, 0u, 0x50000u, 0u, 0u, 0x20600u, 0u, 0x100000u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0u, 0x600u, 0x400000u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0x41000000u, 0x600u, 0u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0x41000000u, 0x30300u, 0xFF400000u, 0u, 0u, 0xFFFD4000u, 0u, 0x380000u, 0x50000u, 0u, 0u, 0x30300u, 0xFF000000u, 0u, 0u, 0x2C000u, 0u, 0x380000u, 0x50000u, 0u, 0u, 0x20300u, 0u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0u, 0x10700u, 0x400000u, 0x448000u, 0xFFF8F956u, 0x48000u, 0x6CEAAu, 0x380000u, 0x40000u, 0u, 0u, 0x10700u, 0u, 0xFB9556u, 0xFFF8F956u, 0xFFFB9556u, 0x6CEAAu, 0x380000u, 0x40000u, 0u, 0u, 0x1010700u, 0xFF000000u, 0u, 0xFFFF0000u, 0u, 0xFFFF0000u, 0x2000000u, 0x40000u, 0u, 0u, 0x1020700u, 0xFF000000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x1020700u, 0xFF400000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x30700u, 0u, 0u, 0u, 0u, 0u, 0u, 0x40000u, 0u, 0x410000u, 0x40700u, 0xFF000000u, 0u, 0u, 0u, 0u, 0u, 0x50000u, 0u, 0u };

static u32 test_split_mushroom_states(u32 row)
{
    return object_run(split_mushroom_states_cases[row], row, &split_mushroom_states_expected[row * 10]);
}

#define MAIN(setup)                                                                                                                                       \
    do {                                                                                                                                                  \
        u8 immune = SPIKE_IMMUNE(g_Player), delay = g_Player.update_delay_request;                                                                        \
        SPLIT(2, 1);                                                                                                                                      \
        mushroom_partner.animation_table = so.animation_table;                                                                                            \
        so.unk7C = 5;                                                                                                                                     \
        so.hp = 0x30;                                                                                                                                     \
        so.ext.main_61.active = 1;                                                                                                                        \
        so.ext.main_61.split_hits = 1;                                                                                                                    \
        so.x_pos.i.hi = 0x80;                                                                                                                             \
        so.y_pos.i.hi = 0x60;                                                                                                                             \
        cur_random = 0;                                                                                                                                   \
        setup;                                                                                                                                            \
        func_800788E4(&so);                                                                                                                               \
        state_extra = so.ext.main_61.flash_timer | so.ext.main_61.hit_lock << 8 | so.ext.main_61.stunned << 16 | (u32)so.ext.main_61.merge << 24;         \
        state_extra ^= so.ext.main_61.speed_level << 4 | (u32)mushroom_partner.unk5 << 12 | (u32)so.on_screen << 20 | (u32)mushroom_partner.active << 28; \
        SPIKE_IMMUNE_SET(g_Player, immune);                                                                                                               \
        g_Player.update_delay_request = delay;                                                                                                            \
    } while (0)
static void smm_idle(void)
{
    MAIN();
}
static void smm_inactive(void) { MAIN(so.ext.main_61.active = 0); }
static void smm_tired(void) { MAIN(so.hp = 0x18); }
static void smm_paused(void) { MAIN((so.unk5 = 1, so.unk6 = 0)); }
static void smm_killed(void) { MAIN((state_hit(&so, 0, 0, 0x40))); }
static void smm_killed_split(void) { MAIN((state_hit(&so, 0, 0, 0x40), so.ext.main_61.split = 1, mushroom_partner.active = 1)); }
static void smm_hit(void) { MAIN((state_hit(&so, 0, 0, 1))); }
static void smm_hit_spores(void) { MAIN((state_hit(&so, 0, 0, 1), cur_random = 0x1234)); }
static void smm_hit_fast(void) { MAIN((state_hit(&so, 0x18, 0, 1))); }
static void smm_stun(void) { MAIN((state_hit(&so, 1, 0, 1))); }
static void smm_stun_split(void) { MAIN((state_hit(&so, 0xA, 0, 1), so.ext.main_61.split = 1)); }
static void smm_stun_split_again(void) { MAIN((state_hit(&so, 0x20, 0, 1), so.ext.main_61.split = 1, so.ext.main_61.split_hits = 2)); }
static void smm_stunned(void) { MAIN((state_hit(&so, 1, 0, 1), so.ext.main_61.stunned = 1)); }
static void smm_reflect(void) { MAIN((state_hit(&so, 0, 0xFF, 1))); }
static void smm_locked(void) { MAIN((state_hit(&so, 0, 0, 1), so.ext.main_61.hit_lock = 1)); }
static void smm_whole(void) { MAIN((state_hit(&so, 0, 0, 1), so.ext.main_61.split = 0xFF)); }
static void smm_flash_end(void) { MAIN(so.ext.main_61.flash_timer = 1); }
static void smm_flash_odd(void) { MAIN(so.ext.main_61.flash_timer = 4); }
static void smm_flash_even(void) { MAIN(so.ext.main_61.flash_timer = 3); }
static void smm_blink_on(void) { MAIN(so.ext.main_61.blink_timer = 2); }
static void smm_blink_off(void) { MAIN(so.ext.main_61.blink_timer = 3); }
static void smm_clone_hit(void) { MAIN((so.unk2 = 1, state_hit(&so, 0, 0, 1))); }
static void smm_clone_killed(void) { MAIN((so.unk2 = 1, so.ext.main_61.split = 1, mushroom_partner.active = 1, state_hit(&so, 0, 0, 0x40))); }
static void smm_clone_stun(void) { MAIN((so.unk2 = 1, so.ext.main_61.split = 1, state_hit(&so, 1, 0, 1))); }

static void (*const split_mushroom_main_cases[])(void) = {
    smm_idle,
    smm_inactive,
    smm_tired,
    smm_paused,
    smm_killed,
    smm_killed_split,
    smm_hit,
    smm_hit_spores,
    smm_hit_fast,
    smm_stun,
    smm_stun_split,
    smm_stun_split_again,
    smm_stunned,
    smm_reflect,
    smm_locked,
    smm_whole,
    smm_flash_end,
    smm_flash_odd,
    smm_flash_even,
    smm_blink_on,
    smm_blink_off,
    smm_clone_hit,
    smm_clone_killed,
    smm_clone_stun,
};
static const u32 split_mushroom_main_expected[] = { 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100010u, 0u, 0x10100u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 1u, 0x10002u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0u, 0x2100u, 0x10002u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0u, 0x2100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x100040u, 0x412100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x100040u, 0x2100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x100106u, 0x412100u, 0x200u, 0xFF000000u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x110040u, 0x2100u, 0x200u, 0xFF000000u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x1112040u, 0x2100u, 0x200u, 0xFF000000u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x112040u, 0x2100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x110040u, 0x2100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0x2100u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x58000u, 0x100003u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100002u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0u, 0u, 0x10200u, 0x100u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u, 0x10200u, 0x100u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x10100000u, 0u, 0x10200u, 0x100u, 0x800000u, 0x600000u, 0u, 0u, 0u, 0x50000u, 0x100000u, 0u };

static u32 test_split_mushroom_main(u32 row)
{
    return object_run(split_mushroom_main_cases[row], row, &split_mushroom_main_expected[row * 10]);
}

#ifndef VERSION_DEMO
void func_8007AE2C(struct MainObj*);
void split_mushroom_combo_swing(struct MainObj*);
static struct MiscObj misc_expected[64];
static struct ShotObj shots_expected[32];
static u32 attack(u32 row)
{
    struct MainObj obj, expected, partner, partner_before;
    struct PlayerObj player_before;
    struct EngineObj engine_before;
    struct BackgroundObj background_expected;
    u32 slam = row % 2, slots = row / 2 % 3, face = row / 6 % 2, layer = row / 12, available = slam && slots == 2 ? 4 : slots, i;
    engine_obj.stage = 3;
    engine_obj.substage = 1;
    engine_before = engine_obj;
    g_Player.bg_offset = layer;
    player_before = g_Player;
    background_objects[0].unk34 = 0;
    background_expected = background_objects[0];
    c_test_zero_words((u32*)misc_objects, sizeof(misc_objects) / 4);
    for (i = 0; i < COUNT(misc_objects); i++)
        misc_objects[i].active = !slam && i >= 64 - available ? 0 : 1;
    memcpy(misc_expected, misc_objects, sizeof(misc_expected));
    c_test_zero_words((u32*)shot_objects, sizeof(shot_objects) / 4);
    for (i = 0; i < COUNT(shot_objects); i++)
        shot_objects[i].active = slam && i >= 32 - available ? 0 : 1;
    memcpy(shots_expected, shot_objects, sizeof(shots_expected));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.hp = slam ? 24 : 48;
    obj.ext.main_61.split = 1;
    obj.ext.main_61.active = 1;
    obj.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    obj.bg_offset = layer;
    obj.x_pos.i.hi = 5972;
    obj.y_pos.i.hi = 363;
    obj.animation_table = (const u8* const*)split_mushroom_animations;
    memset(&partner, 0, sizeof(partner));
    partner.active = 0x41;
    partner.id = 61;
    partner.unk2 = 1;
    partner.state = 1;
    partner.hp = 48;
    partner.ext.main_61.split = 1;
    partner.animation_table = obj.animation_table;
    partner.ext.main_61.partner = &obj;
    obj.ext.main_61.partner = &partner;
    partner_before = partner;
    D_8013E198[2] = -1;
    func_8007B6BC(ANIMATED_OBJECT(&obj));
    if (!slam) {
        for (i = 0; i < 39; i++)
            func_8007A4EC(&obj);
        assert(obj.unk5 == 5 && obj.unk6 == 0 && obj.unk7C == 1 && obj.unk7E == 3);
    } else {
        obj.unk6 = 2;
        obj.unk7C = 20;
        set_animation(&obj, 7);
        for (i = 0; i < 20; i++)
            split_mushroom_combo_swing(&obj);
        assert(obj.unk5 == 6 && obj.unk6 == 3 && obj.animation_step.packed == C_TEST_STEP(0x23000101) && obj.gravity == 0x3800);
        obj.collision_flags = 8;
    }
    expected = obj;
    expected.unk7C = slam ? 48 : 0;
    expected.unk6 = slam ? 4 : 1;
    expected.animation_cursor = (const u8*)split_mushroom_animations[slam ? 9 : 5] + (slam ? 0 : 16);
    expected.animation_step.packed = C_TEST_STEP(slam ? 0x24010002 : 0x1C010002);
    if (slam) {
        expected.unk17 = 9;
        expected.previous_animation_index = 255;
        expected.y_speed = -0x3800;
        background_expected.unk37 = 16;
        background_expected.unk46 = background_expected.unk3E.bytes[1] = 8;
        background_expected.unk3D = background_expected.unk3B = 2;
        background_expected.unk34 |= 1;
    } else {
        expected.x_speed = face ? 0x64E38 : (s32)0xFFF9B1C8;
        expected.y_speed = expected.gravity = 0;
    }
    for (i = 0; i < available; i++) {
        if (slam) {
            struct ShotObj* s = &shots_expected[32 - available + i];
            s->active = 0x41;
            s->id = 39;
            s->unk2 = i;
            s->unk40 = obj.unk40;
            s->unk42 = obj.unk42;
            s->animation_table = (u32**)obj.animation_table;
            s->unk3C = (void*)obj.sprite_frames;
            s->unk15 = obj.unk15;
            s->bg_offset = layer;
            s->x_pos = obj.x_pos;
            s->y_pos = obj.y_pos;
            s->unk7C = WEAPON_OBJECT(&obj);
        } else if (i == 0) {
            struct MiscObj* m = &misc_expected[64 - available];
            m->active = 0x41;
            m->id = 22;
            m->unk2 = 8;
            m->unk15 = obj.unk15;
            m->x_pos.i.hi = obj.x_pos.i.hi;
            m->y_pos.i.hi = obj.y_pos.i.hi;
            m->bg_offset = layer;
            m->animation_table = (u32**)obj.animation_table;
            m->unk40 = obj.unk40;
            m->unk3C = (void*)obj.sprite_frames;
            m->unk16 = VISUAL_SATURN_LAYER(5);
            m->ext.misc_22.owner = &obj;
            m->ext.misc_22.timer = 36;
            m->unk42 = obj.unk42 & 0x7FFF;
            m->unk17 = 24;
            m->previous_animation_index = 255;
            m->animation_cursor = split_mushroom_animations[24];
            m->animation_step.packed = C_TEST_STEP(0x78010001);
            m->unk6 = 1;
        }
    }
    if (slam)
        func_8007AE2C(&obj);
    else
        func_8007A4EC(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&partner, &partner_before, sizeof(partner));
    c_test_same_words(misc_objects, misc_expected, sizeof(misc_expected));
    c_test_same_words(shot_objects, shots_expected, sizeof(shots_expected));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    c_test_same_words(&background_objects[0], &background_expected, sizeof(background_expected));
    assert(D_8013E198[2] == -1);
    return 1;
}
#define ATTACK_CASES 36
#else
#define ATTACK_CASES 0
#endif

extern struct Unk_unk68 D_80107BF8[];
static const u8 weapons[] = { 0, 24, 25 };
static struct WeaponObj weapons_expected[16];
static struct VisualObj visuals_before[32];
#define SAME(a, b) assert(c_test_word_difference((const u32*)&(a), (const u32*)&(b), sizeof(a) / 4) == 0)
static u32 hit_visual_exhaustion(u32 row)
{
    struct MainObj obj, expected;
    struct MainObj* current = SP_CUR_MAIN_OBJ;
    struct PlayerObj player_before;
    struct EngineObj engine_before = engine_obj;
    struct BackgroundObj backgrounds_before[3];
    u32 weapon = weapons[row % 3], facing = row / 3 % 2, low = row / 6, i;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    g_Player.hp = 24;
    player_before = g_Player;
    memset(background_objects, 0, sizeof(background_objects));
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    memset(visual_objects, 0, sizeof(visual_objects));
    for (i = 0; i < 32; i++) {
        visual_objects[i].active = 1;
        visual_objects[i].id = 39;
    }
    memcpy(visuals_before, visual_objects, sizeof(visuals_before));
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.unk5 = 2;
    obj.unk6 = 1;
    obj.unk7C = 2;
    obj.on_screen = 7;
    obj.unk15 = facing ? PLAYER_FACING_RIGHT : 0;
    obj.unk42 = 0x9234;
    obj.hp = low ? 31 : 48;
    obj.x_pos.val = 160 * 65536 + 0x1234;
    obj.y_pos.val = 120 * 65536 + 0x5678;
    obj.hurt_box = &split_mushroom_hurt_box;
    obj.attack_box = &split_mushroom_attack_box;
    obj.collision_data = D_80107BF8;
    obj.ext.main_61.active = 1;
    obj.ext.main_61.stunned = 1;
    obj.animation_table = (const u8* const*)split_mushroom_animations;
    set_animation(&obj, 19);
    weapon_objects[0].active = 0x21;
    weapon_objects[0].id = weapon;
    weapon_objects[0].unk15 = obj.unk15;
    weapon_objects[0].x_pos = obj.x_pos;
    weapon_objects[0].y_pos = obj.y_pos;
    weapon_objects[0].unk50 = (const u8*)&split_mushroom_hurt_box;
    memcpy(weapons_expected, weapon_objects, sizeof(weapons_expected));
    expected = obj;
    expected.unk18 = obj.x_pos;
    expected.unk1C = obj.y_pos;
    expected.unk7C = 1;
    expected.hp--;
    expected.collision_data = D_801060F0;
    expected.on_screen = 1;
    expected.ext.main_61.speed_level = low;
    expected.ext.main_61.flash_timer = weapon == 0 ? 64 : 6;
    expected.ext.main_61.hit_lock = weapon != 0;
    ((s16*)&weapons_expected[0].unk80)[0] = facing ? 161 : 159;
    ((s16*)&weapons_expected[0].unk80)[1] = 121;
    weapons_expected[0].unk98 = weapon == 0;
    D_8013E198[0] = D_8013E198[1] = D_8013E198[5] = -1;
    cur_random = 0x1234;
    SP_CUR_MAIN_OBJ = &obj;
    func_800788E4(&obj);
    assert(SP_CUR_MAIN_OBJ == &obj);
    SP_CUR_MAIN_OBJ = current;
    SAME(obj, expected);
    SAME(g_Player, player_before);
    SAME(engine_obj, engine_before);
    SAME(background_objects, backgrounds_before);
    SAME(weapon_objects, weapons_expected);
    SAME(visual_objects, visuals_before);
    assert(cur_random == 0x366A);
    return 1;
}

static struct ShotObj pool_expected[32];
static u32 spores(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before;
    u32 slots = row == 2 ? 5 : row, i;
    engine_obj.stage = 3;
    engine_obj.substage = 1;
    engine_before = engine_obj;
    D_8013E198[2] = -1;
    c_test_zero_words((u32*)shot_objects, sizeof(shot_objects) / 4);
    for (i = 0; i < COUNT(shot_objects); i++)
        shot_objects[i].active = i >= 32 - slots ? 0 : 1;
    memcpy(pool_expected, shot_objects, sizeof(pool_expected));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 61;
    obj.state = 1;
    obj.unk5 = 1;
    obj.unk6 = 4;
    obj.x_pos.val = 160 * 65536 + 0x1234;
    obj.y_pos.val = 120 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)split_mushroom_animations;
    set_animation_frame(ANIMATED_OBJECT(&obj), 17, 3);
    assert(obj.animation_step.packed == C_TEST_STEP(0x4D010002));
    obj.animation_step.fields.duration = 1;
    expected = obj;
    expected.animation_cursor += 4;
    expected.animation_step.packed = C_TEST_STEP(0x4F010101);
    for (i = 0; i < slots; i++) {
        struct ShotObj* s = &pool_expected[32 - slots + i];
        s->active = 0x41;
        s->id = 39;
        s->unk2 = i;
        s->animation_table = (u32**)obj.animation_table;
        s->x_pos = obj.x_pos;
        s->y_pos = obj.y_pos;
        s->unk7C = WEAPON_OBJECT(&obj);
        s->state = 7;
    }
    func_800793AC(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(shot_objects, pool_expected, sizeof(pool_expected));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_8013E198[2] == -1);
    return 1;
}

void split_mushroom_spore_rain_split(struct MainObj*);
void split_mushroom_wall_jump_cling(struct MainObj*);
static struct MainObj expected_mains[48];
static struct ShotObj expected_shots[32];
static struct VisualObj expected_visuals[32];
static struct MiscObj expected_misc[64];
static u32 full(u32 row)
{
    struct MainObj* obj = &main_objects[0];
    struct PlayerObj player = g_Player;
    struct EngineObj engine;
    u32 i;
    engine_obj.stage = 3;
    engine_obj.substage = 1;
    engine = engine_obj;
    background_objects[0].x_pos.val = 5812 * 65536;
    background_objects[0].y_pos.val = 243 * 65536;
    c_test_zero_words((u32*)main_objects, sizeof(main_objects) / 4);
    for (i = 0; i < COUNT(main_objects); i++)
        main_objects[i].active = 1;
    c_test_zero_words((u32*)shot_objects, sizeof(shot_objects) / 4);
    for (i = 0; i < COUNT(shot_objects); i++)
        shot_objects[i].active = 1;
    memcpy(expected_shots, shot_objects, sizeof(expected_shots));
    c_test_zero_words((u32*)visual_objects, sizeof(visual_objects) / 4);
    for (i = 0; i < COUNT(visual_objects); i++)
        visual_objects[i].active = 1;
    memcpy(expected_visuals, visual_objects, sizeof(expected_visuals));
    c_test_zero_words((u32*)misc_objects, sizeof(misc_objects) / 4);
    for (i = 0; i < COUNT(misc_objects); i++)
        misc_objects[i].active = 1;
    memcpy(expected_misc, misc_objects, sizeof(expected_misc));
    obj->active = 0x41;
    obj->id = 61;
    obj->state = 1;
    obj->hp = 48;
    obj->x_pos.i.hi = 5972;
    obj->y_pos.i.hi = 363;
    obj->animation_table = (const u8* const*)split_mushroom_animations;
    D_8013E198[2] = -1;
    if (row) {
        obj->unk5 = 3;
        set_animation(obj, 2);
        for (i = 0; i < 7; i++)
            func_80079A8C(obj);
        assert(obj->unk6 == 1 && obj->unk7C == 48);
        for (i = 0; i < 48; i++)
            func_80079B50(obj);
        assert(obj->unk6 == 2 && obj->unk7C == 240 && obj->unk17 == 4);
        for (i = 0; i < 239; i++)
            split_mushroom_spore_rain_split(obj);
        assert(obj->unk7C == 1);
    } else {
        obj->unk5 = 7;
        obj->unk6 = 2;
        obj->unk7C = 40;
        set_animation(obj, 6);
        for (i = 0; i < 40; i++)
            split_mushroom_wall_jump_cling(obj);
        assert(obj->unk6 == 3 && obj->unk7C == 40 && obj->unk7E == 6);
        for (i = 0; i < 39; i++)
            func_8007B418(obj);
        assert(obj->unk7C == 1 && obj->animation_step.packed == C_TEST_STEP(0x76010016));
    }
    memcpy(expected_mains, main_objects, sizeof(expected_mains));
    cur_random = 0x1234;
    if (row) {
        struct MainObj* e = &expected_mains[0];
        e->unk7C = 0;
        e->ext.main_61.split = 1;
        e->ext.main_61.stunned = 0;
        e->unk6 = 3;
        e->unk17 = 3;
        e->previous_animation_index = 255;
        e->animation_cursor = split_mushroom_animations[3];
        e->animation_step.packed = *(u32*)split_mushroom_animations[3];
        e->unk15 = 0;
        e->x_speed = 0x2C000;
        e->gravity = 0x3800;
        e->x_accel = e->y_speed = 0;
        split_mushroom_spore_rain_split(obj);
    } else {
        expected_mains[0].unk7C = 40;
        expected_mains[0].unk7E = 5;
        expected_mains[0].animation_step.packed = C_TEST_STEP(0x76010015);
        func_8007B418(obj);
    }
    assert(c_test_word_difference((u32*)main_objects, (u32*)expected_mains, sizeof(expected_mains) / 4) == 0);
    assert(c_test_word_difference((u32*)shot_objects, (u32*)expected_shots, sizeof(expected_shots) / 4) == 0);
    assert(c_test_word_difference((u32*)visual_objects, (u32*)expected_visuals, sizeof(expected_visuals) / 4) == 0);
    assert(c_test_word_difference((u32*)misc_objects, (u32*)expected_misc, sizeof(expected_misc) / 4) == 0);
    c_test_same_words(&g_Player, &player, sizeof(player));
    c_test_same_words(&engine_obj, &engine, sizeof(engine));
    assert(cur_random == (row ? 0x366A : 0x1234) && D_8013E198[2] == -1);
    return 1;
}

void split_mushroom_update(struct MainObj*);
void split_mushroom_intro(struct MainObj*);
void split_mushroom_walk(struct MainObj*);
void split_mushroom_dash(struct MainObj*);

static struct MainObj mo, mp;
static s8 mo_script;
static void mo_reset(u8 unk5, u8 unk6)
{
    memset(&mo, 0, sizeof(mo));
    memset(&mp, 0, sizeof(mp));
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(visual_objects, 0, sizeof(visual_objects));
    memset(misc_objects, 0, sizeof(misc_objects));
    memset(effect_objects, 0, sizeof(effect_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    memset(background_objects, 0, sizeof(background_objects));
    memset(&g_Player, 0, sizeof(g_Player));
    background_objects[0].x_pos.i.hi = 0x16B4;
    background_objects[0].y_pos.i.hi = 0xF3;
    engine_obj.stage = 3;
    cur_random = 0;
    D_80141F50[2] = state_sound_rows;
    mo.active = 0x41;
    mo.id = 61;
    mo.state = 1;
    mo.unk5 = unk5;
    mo.unk6 = unk6;
    mo.hp = 0x30;
    mo.x_pos.i.hi = 0x1754;
    mo.y_pos.i.hi = 0x16B;
    mo.animation_table = (const u8* const*)split_mushroom_animations;
    set_animation(&mo, 0);
    mo.ext.main_61.partner = &mp;
    mp.active = 0x41;
    mp.id = 61;
    mp.unk2 = 1;
    mp.state = 1;
    mp.hp = 0x30;
    mp.animation_table = mo.animation_table;
    mp.ext.main_61.partner = &mo;
}
static void mo_step(s8 event)
{
    mo.animation_step.fields.duration = 5;
    mo.animation_step.fields.event = event;
    mo.animation_step.fields.relative_step = 1;
}

static void smx_death(void)
{
    struct EngineObj engine = engine_obj;
    mo_reset(0, 0);
    mo.state = 2;
    mo.unk42 = 0x8123;
    g_Player.stun_timer = 3;
    g_Player.unk15 = PLAYER_FACING_RIGHT;
    split_mushroom_update(&mo);
    assert(mo.unk5 == 1 && mo.unk17 == 0x15 && mo.unk7C == 0x7F && mo.unk7E == 0x19 && mo.invincibility_timer == 0x19 && mo.unk42 == 0x123);
    assert(g_Player.stun_timer == 0 && g_Player.script_action == 0x14 && g_Player.script_facing == PLAYER_FACING_RIGHT);
    mo.unk5 = 2;
    mo.unk7E = 0;
    mo.ext.main_61.data.effect = &effect_objects[5];
    effect_objects[5].active = 1;
    effect_objects[5].unk7 = 1;
    split_mushroom_update(&mo);
    assert(mo.unk7E == 0 && mo.unk42 == 0x123 && mo.active == 0x41);
    effect_objects[5].unk7 = 0;
    split_mushroom_update(&mo);
    assert(mo.unk7E == 5 && mo.unk42 == 0x8123);
    split_mushroom_update(&mo);
    assert(mo.unk7E == 4 && mo.unk42 == 0x8123);
    effect_objects[5].active = 0;
    engine_obj.enable_boss = 1;
    engine_obj.boss_ptr = &mo;
    engine_obj.unkF = 0;
    split_mushroom_update(&mo);
    assert(mo.active == 0 && mo.state == 0 && mo.ext.raw[0] == 0 && engine_obj.enable_boss == 0 && engine_obj.boss_ptr == NULL && engine_obj.unkF == 0x10);
    mo_reset(2, 0);
    mo.state = 2;
    mo.ext.main_61.data.effect = &effect_objects[5];
    engine_obj.stage = 0xC;
    engine_obj.checkpoint = 0;
    engine_obj.character_state.bytes[6] = 0;
    split_mushroom_update(&mo);
    assert(mo.active == 0 && (u8)engine_obj.unkF == 0x80 && engine_obj.character_state.bytes[6] == 1 && engine_obj.checkpoint == 9);
    engine_obj = engine;
}
static void smx_intro_drop(void)
{
    struct EngineObj engine = engine_obj;
    mo_reset(1, 1);
    mo_script = 1;
    mo.ext.main_61.data.script = &mo_script;
    engine_obj.enable_boss = 0;
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 1 && engine_obj.enable_boss == 0);
    mo_script = 0;
    engine_obj.unk25 = 1;
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 2 && engine_obj.enable_boss == 1 && engine_obj.unk25 == 0 && engine_obj.boss_ptr == &mo);
    assert(mo.y_pos.i.hi == 0xD3 && mo.ext.main_61.active == 1 && mo.unk7C == 2);
    engine_obj = engine;
    mo.y_speed = 0x10000;
    mo.gravity = 0x3800;
    split_mushroom_intro(&mo);
    assert(mo.unk7C == 2 && mo.unk6 == 2 && mo.y_speed == 0xC800);
    mo.collision_flags = 8;
    split_mushroom_intro(&mo);
    assert(mo.unk7C == 1 && mo.y_speed == 0x5C800);
    mo.unk7C = 0;
    mo.collision_flags = 0;
    mo.y_speed = 0x10000;
    split_mushroom_intro(&mo);
    assert(mo.unk7C == 0 && mo.unk17 == 0);
    mo.y_speed = -0x10000;
    mo.collision_flags = 8;
    split_mushroom_intro(&mo);
    assert(mo.unk7C == 0xFF && mo.unk17 == 0xA && mo.unk6 == 3 && mo.y_speed == -0x13800);
    mo_step(0);
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 3);
    mo_step(1);
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 4 && mo.unk17 == 17);
}
static void smx_intro_talk(void)
{
    struct EngineObj engine = engine_obj;
    mo_reset(1, 4);
    engine_obj.character_state.bytes[8] = 1;
    abc_object.unkC = 0;
    mo_step(2);
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 5 && abc_object.unkC == 0x80 && abc_object.unkA == 0x3C && engine_obj.character_state.bytes[8] == 1);
    abc_object.unkC = 0;
    engine_obj.stage = 0xC;
    mo.unk6 = 4;
    mo_step(2);
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 5 && abc_object.unkC == 0);
    abc_object.unkC = 0x80;
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 5);
    abc_object.unkC = 0;
    engine_obj.unk36.value = 0;
    split_mushroom_intro(&mo);
    assert(mo.unk6 == 6 && mo.unk17 == 0 && mo.unk7E == 3 && engine_obj.unk36.value == 0x3C);
    mo.hp = 0x10;
    D_80173C84 = 0;
    engine_obj.unk36.timer = 2;
    split_mushroom_intro(&mo);
    assert(mo.hp == 0x10 && engine_obj.unk36.timer == 1 && mo.unk7E == 3);
    engine_obj.unk36.timer = 0;
    split_mushroom_intro(&mo);
    assert(mo.hp == 0x11 && mo.unk7E == 2);
    mo.unk7E = 1;
    mo.hp = 0x2F;
    g_Player.script_state = 1;
    split_mushroom_intro(&mo);
    assert(mo.hp == 0x30 && mo.unk7E == 3 && mo.unk17 == 2 && mo.unk5 == 7 && mo.unk6 == 0 && g_Player.script_state == 0);
    engine_obj = engine;
}
static void smx_main_hits(void)
{
    u32 i;
    mo_reset(6, 5);
    mo.unk7C = 5;
    mo.ext.main_61.active = 1;
    SPIKE_IMMUNE_SET(g_Player, 1);
    state_hit(&mo, 0, 0, 1);
    cur_random = 0;
    func_800788E4(&mo);
    assert(mo.unk7C == 4 && mo.unk5 == 6 && mo.ext.main_61.flash_timer == 0x40 && mo.collision_data == D_801060F0 && shot_objects[0].active == 0 && cur_random == 0);
    assert(visual_objects[1].active == 0x41 && visual_objects[1].id == 0x22);
    mo_reset(2, 1);
    mo.unk7C = 5;
    mo.ext.main_61.active = 1;
    for (i = 0; i < COUNT(shot_objects); i++)
        shot_objects[i].active = 1;
    state_hit(&mo, 0, 0, 1);
    cur_random = 0;
    func_800788E4(&mo);
    assert(mo.ext.main_61.flash_timer == 0x40 && shot_objects[0].id == 0 && shot_objects[31].id == 0 && visual_objects[1].active == 0x41);
}
static void smx_stun_counts(void)
{
    mo_reset(2, 0);
    mo.unk7E = 2;
    mo_step(0);
    split_mushroom_stun(&mo);
    assert(mo.unk7E == 1 && mo.unk6 == 0);
    mo_reset(2, 1);
    mo.unk7C = 1;
    mo.ext.main_61.split = 1;
    split_mushroom_stun(&mo);
    assert(mo.unk6 == 5 && mo.gravity == 0x3800 && mo.ext.main_61.blink_timer == 0);
}
static void smx_spore_rain(void)
{
    mo_reset(3, 1);
    mo.unk7C = 1;
    mo.unk42 = 0x8123;
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 2 && mo.unk7C == 0xF0 && mo.unk17 == 4);
    assert(visual_objects[29].active == 0x41 && visual_objects[30].active == 0 && misc_objects[29].active == 0x41 && misc_objects[30].active == 0);
    assert(visual_objects[0].x_pos.i.hi == 0x16A4 && visual_objects[0].y_pos.i.hi == 0xD3 && visual_objects[0].unk16 == 0x13 && visual_objects[0].unk42 == 0x123);
    assert(visual_objects[4].x_pos.i.hi == 0x18A4 && visual_objects[0].unk50 == (struct PlayerObj*)&mo && visual_objects[0].unk5C.fields.unk5E == 0x104);
    assert(visual_objects[15].x_pos.i.hi == 0x16C4 && visual_objects[15].y_pos.i.hi == 0x73 && visual_objects[15].unk16 == 0x12);
    assert(misc_objects[0].x_pos.i.hi == 0x16E4 && misc_objects[0].unk16 == 0x13 && misc_objects[0].id == 0x1E && misc_objects[0].ext.misc_30.owner == &mo);
    assert(misc_objects[15].x_pos.i.hi == 0x1704 && misc_objects[15].unk16 == 0x12 && misc_objects[15].ext.misc_30.unk56 == 0x164);
}
static void smx_spore_land(void)
{
    mo_reset(3, 3);
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 3);
    mo.collision_flags = 8;
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 4 && mo.unk17 == 0xA);
    mo_step(0);
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 4);
    mo.ext.main_61.blink_timer = 5;
    mo_step(1);
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 5 && mo.unk7C == 0x1E && mo.unk17 == 0 && mo.ext.main_61.blink_timer == 0);
    mo.unk7C = 2;
    mo.y_speed = 0x1000;
    split_mushroom_spore_rain(&mo);
    assert(mo.unk6 == 5 && mo.unk7C == 1 && mo.y_speed == 0x1000);
    split_mushroom_spore_rain(&mo);
    assert(mo.unk5 == 4 && mo.unk6 == 0 && mo.unk7C == 6 && mo.y_speed == 0);
    mo.unk2 = 1;
    mo.unk5 = 3;
    mo.unk6 = 5;
    mo.unk7C = 1;
    split_mushroom_spore_rain(&mo);
    assert(mo.unk5 == 4 && mo.unk6 == 2 && mo.unk7C == 6 && mo.unk17 == 2);
}
static void smx_walk(void)
{
    mo_reset(4, 0);
    mo.ext.main_61.speed_level = 1;
    split_mushroom_walk(&mo);
    assert(mo.unk6 == 1 && mo.unk17 == 1 && mo.x_speed == -FIXED(4.5));
    mo.unk6 = 0;
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo.ext.main_61.speed_level = 2;
    split_mushroom_walk(&mo);
    assert(mo.x_speed == FIXED(6));
    mo.unk15 = 0;
    mo.x_speed = -0x10000;
    mo.collision_flags = 1;
    split_mushroom_walk(&mo);
    assert(mo.x_pos.i.hi == 0x1753 && mo.unk15 == 0 && mo.unk6 == 1);
    mo.collision_flags = 2;
    mo.unk7C = 2;
    split_mushroom_walk(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk7C == 1 && mo.unk6 == 2 && mo.unk17 == 2);
    mo.unk15 = 0;
    mo.unk6 = 1;
    split_mushroom_walk(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk5 == 5 && mo.unk6 == 0 && mo.unk7C == 0x28 && mo.unk7E == 3 && mo.contact_damage == 6);
    mo.unk5 = 4;
    mo.unk6 = 1;
    split_mushroom_walk(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk5 == 4 && mo.unk6 == 1);
    mo.collision_flags = 1;
    mo.unk7C = 2;
    split_mushroom_walk(&mo);
    assert(mo.unk15 == 0 && mo.unk7C == 1 && mo.unk6 == 2);
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo.unk6 = 1;
    mo.hp = 0x18;
    split_mushroom_walk(&mo);
    assert(mo.unk15 == 0 && mo.unk5 == 6 && mo.unk6 == 0 && mo.unk7C == 0x28 && mo.unk7E == 1 && mo.ext.main_61.combo_count == 2 && mo.contact_damage == 9);
}
static void smx_walk_hop(void)
{
    mo_reset(4, 2);
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo_step(0);
    split_mushroom_walk(&mo);
    assert(mo.unk6 == 2 && mo.x_speed == 0);
    mo_step(1);
    split_mushroom_walk(&mo);
    assert(mo.unk6 == 3 && mo.unk7 == 0 && mo.x_speed == 0x38C00 && mo.y_speed == 0x6E400 && mo.gravity == 0x3800);
    split_mushroom_walk(&mo);
    assert(mo.unk7 == 0 && mo.y_speed == 0x6AC00);
    mo.y_speed = 0x1000;
    split_mushroom_walk(&mo);
    assert(mo.unk7 == 1 && mo.unk17 == 3);
    mo.collision_flags = 8;
    split_mushroom_walk(&mo);
    assert(mo.unk17 == 0xA && mo.unk6 == 4);
    mo_step(0);
    split_mushroom_walk(&mo);
    assert(mo.unk6 == 4 && mo.unk15 == PLAYER_FACING_RIGHT);
    mo.unk7C = 2;
    mo_step(1);
    split_mushroom_walk(&mo);
    assert(mo.unk6 == 0 && mo.unk15 == 0 && mo.unk7C == 1);
    mo.unk2 = 1;
    mo.unk6 = 4;
    mp.hp = 0x10;
    mo_step(1);
    split_mushroom_walk(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk5 == 6 && mo.unk7C == 0x50 && mo.contact_damage == 9);
}
static void smx_dash(void)
{
    mo_reset(5, 0);
    mo.unk7C = 1;
    mo.unk7E = 2;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 1 && mo.x_speed == (s32)0xFFF9B1C8 && mo.y_speed == 0x5D31C && mo.gravity == 0x3800 && misc_objects[0].active == 0);
    mo.x_speed = 0;
    mo.y_speed = 0;
    mo.gravity = 0;
    mo.collision_flags = 1;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 1 && mo.unk7E == 2);
    mo.collision_flags = 2;
    split_mushroom_dash(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk7E == 1 && mo.unk7C == 0xA && mo.unk6 == 0 && misc_objects[0].id == 0x16 && misc_objects[0].ext.misc_22.timer == 0xA);
    assert(background_objects[0].unk36 == 0x10);
    mo.unk15 = 0;
    mo.unk6 = 1;
    background_objects[0].unk36 = 0;
    split_mushroom_dash(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk17 == 3 && mo.unk6 == 2 && mo.gravity == 0x3800 && background_objects[0].unk36 == 0);
    mo.unk6 = 1;
    mo.unk7E = 2;
    mo.gravity = 0;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 1 && mo.unk7E == 2);
    mo.collision_flags = 1;
    split_mushroom_dash(&mo);
    assert(mo.unk15 == 0 && mo.unk7E == 1 && mo.unk6 == 0 && background_objects[0].unk36 == 0);
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo.unk6 = 1;
    background_objects[0].unk34 = 0;
    split_mushroom_dash(&mo);
    assert(mo.unk15 == 0 && mo.unk6 == 2 && background_objects[0].unk36 == 0x10);
    mo.collision_flags = 0;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 2);
    mo.collision_flags = 8;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 3 && mo.unk17 == 0xA);
    mo_step(0);
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 3);
    mo_step(1);
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 4 && mo.contact_damage == 5 && mo.unk17 == 0 && mo.unk7C == 0x28);
    mo.unk7C = 2;
    split_mushroom_dash(&mo);
    assert(mo.unk6 == 4 && mo.unk7C == 1);
    split_mushroom_dash(&mo);
    assert(mo.unk5 == 4 && mo.unk6 == 0 && mo.unk7C == 6);
    mo.unk2 = 1;
    mo.unk5 = 5;
    mo.unk6 = 4;
    mo.unk7C = 1;
    split_mushroom_dash(&mo);
    assert(mo.unk5 == 4 && mo.unk6 == 2 && mo.unk7C == 6 && mo.unk17 == 2);
}
static void smx_combo_jump(void)
{
    static const struct {
        s8 count;
        u8 right;
        s32 x_speed, y_speed;
    } jumps[] = { { 0, 0, -0x26AAA, 0x52400 }, { 0, 1, 0x28000, 0x52400 }, { 1, 0, -0x338E3, 0x59B1C }, { 1, 1, 0x35555, 0x59B1C } };
    u32 i;
    mo_reset(6, 0);
    mo.unk7C = 2;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 0 && mo.unk7C == 1 && mo.x_speed == 0);
    for (i = 0; i < COUNT(jumps); i++) {
        mo_reset(6, 0);
        mo.unk7C = 1;
        mo.unk7 = 1;
        mo.ext.main_61.combo_count = jumps[i].count;
        mo.unk15 = jumps[i].right ? PLAYER_FACING_RIGHT : 0;
        split_mushroom_combo(&mo);
        assert(mo.unk6 == 1 && mo.unk7 == 0 && mo.x_speed == jumps[i].x_speed && mo.y_speed == jumps[i].y_speed && mo.gravity == 0x3800);
    }
}
static void smx_combo_dash(void)
{
    mo_reset(6, 1);
    mo.unk7 = 1;
    mo.ext.main_61.stunned = 1;
    mo.y_speed = -0x1000;
    split_mushroom_combo(&mo);
    assert(mo.ext.main_61.stunned == 0 && mo.unk6 == 1);
    mo_reset(6, 1);
    mo.ext.main_61.combo_count = 1;
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo.collision_flags = 2;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 1 && mo.unk7C == 0);
    background_objects[0].unk34 = 0x10;
    mo.unk7E = 1;
    mo.collision_flags = 1;
    split_mushroom_combo(&mo);
    assert(mo.unk15 == 0 && mo.unk7E == 0 && mo.unk7C == 0xA && mo.unk6 == 0 && misc_objects[0].id == 0x16 && background_objects[0].unk36 == 0);
    mo.unk6 = 1;
    mo.unk7E = 1;
    mo.collision_flags = 2;
    split_mushroom_combo(&mo);
    assert(mo.unk15 == PLAYER_FACING_RIGHT && mo.unk7E == 0 && mo.unk6 == 0 && misc_objects[1].id == 0x16 && background_objects[0].unk36 == 0);
}
static void smx_combo_slam(void)
{
    mo_reset(6, 3);
    mo.unk2 = 1;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 3 && shot_objects[0].active == 0);
    background_objects[0].unk34 = 1;
    mo.collision_flags = 8;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 4 && mo.unk7C == 0x30 && mo.unk17 == 9 && background_objects[0].unk37 == 0);
    assert(shot_objects[3].active == 0x41 && shot_objects[3].unk2 == 3 && shot_objects[3].unk7C == (struct WeaponObj*)&mp && shot_objects[4].active == 0);
    mo.unk7C = 2;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 4 && mo.unk7C == 1);
    mo.ext.main_61.combo_count = 2;
    split_mushroom_combo(&mo);
    assert(mo.ext.main_61.combo_count == 1 && mo.unk17 == 5 && mo.unk6 == 0 && mo.unk7C == 0x28 && mo.unk7E == 1);
    mo.unk6 = 4;
    mo.unk7C = 1;
    split_mushroom_combo(&mo);
    assert(mo.ext.main_61.combo_count == 0 && mo.unk17 == 0xF && mo.unk6 == 6);
    mo_step(0);
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 6);
    mo_step(1);
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 7 && mo.unk17 == 2);
    mo_step(0);
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 7);
    mo_step(1);
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 0 && mo.unk7C == 1);
    mo.unk2 = 0;
    mo.unk6 = 5;
    mo.unk7C = 3;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 5 && mo.unk7C == 2);
    mo.unk2 = 1;
    mp.unk5 = 6;
    mp.unk6 = 4;
    split_mushroom_combo(&mo);
    assert(mo.unk6 == 5 && mo.unk7C == 1 && mp.unk6 == 4);
}
static void smx_wall_jump(void)
{
    mo_reset(7, 0);
    mo_step(0);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 0 && mo.terrain_box == NULL);
    mo.unk6 = 1;
    mo.unk15 = PLAYER_FACING_RIGHT;
    mo.y_speed = 0x10000;
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 1 && mo.unk7 == 0);
    mo.unk2 = 1;
    mo.unk6 = 3;
    mo.unk7C = 1;
    mo.unk7E = 2;
    split_mushroom_wall_jump(&mo);
    assert(mo.unk7C == 0x28 && mo.unk7E == 1 && shot_objects[0].unk7C == (struct WeaponObj*)&mp && shot_objects[0].state == 4 && shot_objects[0].unk15 == 0);
    assert(shot_objects[0].unk42 == OBJECT_CLUT(0x78CC));
    mo.unk6 = 4;
    mo_step(0);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 4);
    mo.x_speed = 0x10000;
    mo_step(1);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 5 && mo.unk15 == 0 && mo.x_speed == 0 && mo.gravity == FIXED(0.21875) && mo.unk17 == 3);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 5);
    mo.collision_flags = 8;
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 6);
    mo_step(0);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk6 == 6);
    mo_step(1);
    split_mushroom_wall_jump(&mo);
    assert(mo.unk5 == 3 && mo.unk6 == 0 && mo.unk17 == 2);
}
static void (*const smx_cases[])(void) = {
    smx_death,
    smx_intro_drop,
    smx_intro_talk,
    smx_main_hits,
    smx_stun_counts,
    smx_spore_rain,
    smx_spore_land,
    smx_walk,
    smx_walk_hop,
    smx_dash,
    smx_combo_jump,
    smx_combo_dash,
    smx_combo_slam,
    smx_wall_jump,
};
static u32 smx_run(u32 row)
{
    smx_cases[row]();
    return 1;
}

void func_8007AB1C(struct MainObj*);
static void smb_combo_player_right(void) { SPLIT(5, 4), so.ext.main_61.combo_count = 1, so.x_pos.i.hi = 0x80, g_Player.x_pos.i.hi = 0x9B, so.unk15 = PLAYER_FACING_RIGHT, func_8007AB1C(&so), MUSHROOM(); }
static void (*const split_mushroom_combo_cases[])(void) = {
    smb_combo_player_right,
};
static const u32 split_mushroom_combo_expected[] = {
    0x205u,
    0x14u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x0u,
    0x0u,
    0x0u,
};
static u32 test_split_mushroom_combo(u32 row)
{
    return state_run(split_mushroom_combo_cases[row], row, &split_mushroom_combo_expected[row * 10]);
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_8007877C(struct MainObj* self);
void func_800793AC(struct MainObj* self);
void func_80079B50(struct MainObj* self);
void func_8007A444(struct MainObj* self);
void func_8007AB1C(struct MainObj* self);
void func_8007AE2C(struct MainObj* self);
void func_8007B418(struct MainObj* self);
void func_8007B6BC(struct AnimatedObj* self);
void func_80081564_demo(struct MainObj* self);
void split_mushroom_walk_move(struct MainObj* self);
void split_mushroom_walk_fall(struct MainObj* self);
void split_mushroom_dash_bounce(struct MainObj* self);
void split_mushroom_dash_land(struct MainObj* self);
void split_mushroom_death_finish(struct MainObj* self);
#define RIGHT PO(unk15, PLAYER_FACING_RIGHT)
#define LEFT PO(unk15, 0)
#define CLONE PO(unk2, 1)
static const struct ProtoPoke split_mushroom_base[] = {
    PO(id, 0x3D),
    PO(x_pos.i.hi, 0x100),
    PO(y_pos.i.hi, 0x80),
    PP(x_pos.i.hi, 0x180),
};
static const struct ProtoObjectRow proto_mushroom_rows[] = {
    { PP_CALL(func_80079B50), { PO(unk7C, 2) } },
    { PP_CALL(func_80079B50), { PO(unk7C, 1) } },
    { PP_CALL(func_8007AE2C), { PO(collision_flags, 0) } },
    { PP_CALL(func_8007AE2C), { PO(collision_flags, 8) } },
    { PP_CALL(func_8007AE2C), { PO(collision_flags, 8), CLONE } },
    { PP_CALL(func_800793AC), { PO_STEP(2, 1, 1), CLONE } },
    { PP_CALL(split_mushroom_walk_move), { LEFT, PO(collision_flags, 2), PO(unk7C, 2) } },
    { PP_CALL(split_mushroom_walk_move), { LEFT, PO(collision_flags, 2), PO(unk7C, 1), PO(hp, 0x20) } },
    { PP_CALL(split_mushroom_walk_move), { RIGHT, PO(collision_flags, 1), PO(unk7C, 2) } },
    { PP_CALL(split_mushroom_walk_move), { RIGHT, PO(collision_flags, 1), PO(unk7C, 1), PO(hp, 0x10) } },
    { PP_CALL(split_mushroom_walk_fall), { PO(unk7, 0), PO(y_speed, -0x10000), PO(collision_flags, 8) } },
    { PP_CALL(func_8007A444), { PO_STEP(2, 1, 1), PO(unk7C, 2) } },
    { PP_CALL(func_8007A444), { PO_STEP(2, 1, 1), PO(unk7C, 1), PO(hp, 0x20) } },
    { PP_CALL(func_8007B6BC), { CLONE } },
    { PP_CALL(func_80081564_demo), { PO(unk7C, 1), LEFT, PO(unk7E, 3) } },
    { PP_CALL(func_80081564_demo), { PO(unk7C, 1), RIGHT, PO(unk7E, 1) } },
    { PP_CALL(split_mushroom_dash_bounce), { LEFT, PO(collision_flags, 2), PO(unk7E, 2) } },
    { PP_CALL(split_mushroom_dash_bounce), { LEFT, PO(collision_flags, 2), PO(unk7E, 1) } },
    { PP_CALL(split_mushroom_dash_bounce), { RIGHT, PO(collision_flags, 1), PO(unk7E, 2) } },
    { PP_CALL(split_mushroom_dash_bounce), { RIGHT, PO(collision_flags, 1), PO(unk7E, 1) } },
    { PP_CALL(split_mushroom_dash_land), { PO(collision_flags, 8) } },
    { PP_CALL(func_8007AB1C), { PO(ext.main_61.combo_count, 1), PO(unk7E, 0), PP(x_pos.i.hi, 0x104), LEFT, PO(collision_flags, 2) } },
    { PP_CALL(func_8007B418), { PO(unk7C, 1), PO(unk7E, 0) } },
    { PP_CALL(func_8007B418), { PO(unk7C, 1), PO(unk7E, 2) } },
    { PP_CALL(split_mushroom_death_finish), { PO(unk7E, 0) } },
    { PP_CALL(split_mushroom_death_finish), { PO(unk7E, 3) } },
    { PP_CALL(split_mushroom_death_finish), { PO(unk7E, 3) } },
};
static const u32 proto_mushroom_expected[][8] = {
#include "main_61_split_mushroom_proto_expected.inc"
};
static void proto_mushroom_setup(struct MainObj* self, u32 row)
{
    struct MainObj* partner = &main_objects[PO_SLOT - 1];
    struct EffectObj* effect = &effect_objects[COUNT(effect_objects) - 1];
    memset(partner, 0, sizeof(*partner));
    partner->hp = 0x10;
    self->ext.main_61.partner = partner;
    if (proto_mushroom_rows[row].routine == (void (*)(void))split_mushroom_death_finish) {
        memset(effect, 0, sizeof(*effect));
        effect->active = row + 1 != COUNT(proto_mushroom_rows);
        effect->unk7 = row + 2 == COUNT(proto_mushroom_rows);
        self->ext.main_61.data.effect = effect;
    }
}
static u32 proto_mushroom(u32 row)
{
    return proto_object_case(1, row, proto_mushroom_rows, proto_mushroom_expected, split_mushroom_base,
        COUNT(split_mushroom_base), func_8007877C, proto_mushroom_setup);
}
#define PROTO_MUSHROOM_CASES COUNT(proto_mushroom_rows)

void split_mushroom_intro_fill_health(struct MainObj* self);
void split_mushroom_combo_repeat(struct MainObj* self);
static const struct ProtoObjectRow proto_mushroom_more_rows[] = {
    { PP_CALL(split_mushroom_intro_fill_health), { PO(unk7E, 1), PO(hp, 0x10) } },
    { PP_CALL(split_mushroom_intro_fill_health), { PO(unk7E, 2), PO(hp, 0x2F) } },
    { PP_CALL(split_mushroom_combo_repeat), { PO(unk7C, 1), PO(ext.main_61.combo_count, 1) } },
    { PP_CALL(split_mushroom_combo_repeat), { PO(unk7C, 1), PO(ext.main_61.combo_count, 2) } },
};
static const u32 proto_mushroom_more_expected[][8] = {
#include "main_61_split_mushroom_more_proto_expected.inc"
};
static void proto_mushroom_more_setup(void* object, u32 row)
{
    (void)row;
    proto_mushroom_setup(object, 0);
}
static u32 proto_mushroom_more(u32 row)
{
    return proto_object_case_at(2, row, proto_mushroom_more_rows, proto_mushroom_more_expected, split_mushroom_base,
        COUNT(split_mushroom_base), (void (*)(void*))func_8007877C,
        proto_mushroom_more_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
}
#define PROTO_MUSHROOM_MORE_CASES COUNT(proto_mushroom_more_rows)

static const struct ProtoObjectRow proto_mushroom_wait_rows[] = {
    { PP_CALL(split_mushroom_intro_wait_player), { PO(unk6, 0), PP_ENG(stage, 3), PP(y_pos.i.hi, 0x1C0) } },
};
static const u32 proto_mushroom_wait_expected[][8] = {
#include "main_61_split_mushroom_wait_proto_expected.inc"
};
static u32 proto_mushroom_wait(u32 row)
{
    return proto_object_case_at(3, row, proto_mushroom_wait_rows, proto_mushroom_wait_expected, split_mushroom_base,
        COUNT(split_mushroom_base), (void (*)(void*))func_8007877C,
        proto_mushroom_more_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
}
#define PROTO_MUSHROOM_WAIT_CASES COUNT(proto_mushroom_wait_rows)
#else
#define PROTO_MUSHROOM_CASES 0
#define PROTO_MUSHROOM_MORE_CASES 0
#define PROTO_MUSHROOM_WAIT_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
void split_mushroom_intro_start_health_bar(struct MainObj* self);
void func_80079A8C(struct MainObj* self);
void split_mushroom_dash_recover(struct MainObj* self);
void split_mushroom_combo_swing(struct MainObj* self);
void split_mushroom_wall_jump_cling(struct MainObj* self);
void split_mushroom_wall_jump_land(struct MainObj* self);
static const struct ProtoObjectRow proto_mushroom_steps_rows[] = {
    { PP_CALL(split_mushroom_intro_start_health_bar), { PO(unk7E, 0) } },
    { PP_CALL(func_80079A8C), { PO_STEP(2, 1, 1) } },
    { PP_CALL(split_mushroom_dash_recover), { PO_STEP(2, 1, 1) } },
    { PP_CALL(split_mushroom_combo_swing), { PO(unk7C, 1) } },
    { PP_CALL(split_mushroom_wall_jump_cling), { PO(unk7C, 1) } },
    { PP_CALL(split_mushroom_wall_jump_land), { PO(collision_flags, 8), PO(y_speed, 0), PO(gravity, 0x3800) } },
};
static const u32 proto_mushroom_steps_expected[][8] = {
#include "main_61_split_mushroom_steps_proto_expected.inc"
};
static void proto_mushroom_steps_setup(void* object, u32 row)
{
    proto_mushroom_more_setup(object, row);
    abc_object.unkC = 0;
}
static u32 proto_mushroom_steps_dialogue(u32 result)
{
    return proto_hash(result, &abc_object, sizeof(abc_object));
}
static u32 proto_mushroom_steps(u32 row)
{
    u32 seen;
    proto_object_extra = proto_mushroom_steps_dialogue;
    seen = proto_object_case_at(4, row, proto_mushroom_steps_rows, proto_mushroom_steps_expected, split_mushroom_base,
        COUNT(split_mushroom_base), (void (*)(void*))func_8007877C,
        proto_mushroom_steps_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
    proto_object_extra = NULL;
    return seen;
}

void split_mushroom_walk_start(struct MainObj* self);
void split_mushroom_dash_finish(struct MainObj* self);
void split_mushroom_combo_end(struct MainObj* self);
void split_mushroom_combo_restart(struct MainObj* self);
void split_mushroom_wall_jump_finish(struct MainObj* self);
static const struct ProtoObjectRow proto_mushroom_finish_rows[] = {
    { PP_CALL(split_mushroom_walk_start), { LEFT, PO(ext.main_61.speed_level, 1) } },
    { PP_CALL(split_mushroom_walk_start), { RIGHT, PO(ext.main_61.speed_level, 2) } },
    { PP_CALL(split_mushroom_dash_finish), { PO(unk7C, 1), PO(unk5, 3), PO(unk6, 3) } },
    { PP_CALL(split_mushroom_dash_finish), { PO(unk7C, 1), PO(unk5, 3), PO(unk6, 3), CLONE } },
    { PP_CALL(split_mushroom_combo_end), { PO_STEP(2, 1, 1) } },
    { PP_CALL(split_mushroom_combo_restart), { PO_STEP(2, 1, 1) } },
    { PP_CALL(split_mushroom_wall_jump_finish), { PO_STEP(2, 1, 1) } },
    { PP_CALL(func_8007B418), { PO(unk7C, 1), PO(unk7E, 2), CLONE } },
};
static const u32 proto_mushroom_finish_expected[][8] = {
#include "main_61_split_mushroom_finish_proto_expected.inc"
};
static void proto_mushroom_finish_setup(void* object, u32 row)
{
    proto_mushroom_more_setup(object, row);
    memset(shot_objects, 0, sizeof(shot_objects));
}
static u32 proto_mushroom_finish(u32 row)
{
    return proto_object_case_at(5, row, proto_mushroom_finish_rows, proto_mushroom_finish_expected,
        split_mushroom_base, COUNT(split_mushroom_base), (void (*)(void*))func_8007877C,
        proto_mushroom_finish_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        0);
}

static const struct ProtoObjectRow proto_mushroom_hits_rows[] = {
    { PP_CALL(func_800788E4), { PO(unk5, 5), PO(unk6, 4), PO(unk7C, 2), PO(hp, 0x20), PO(ext.main_61.split, 0), PO(ext.main_61.hit_lock, 0), PO(ext.main_61.flash_timer, 0), PO(ext.main_61.blink_timer, 0), PO_SEED(0) },
        PO_HIT },
    { PP_CALL(func_800793AC), { PO_STEP(2, 2, 1) } },
    { (void (*)(void))func_800788E4, PP_VOID, 0x18,
        { PO(unk5, 5), PO(unk6, 4), PO(unk7C, 2), PO(hp, 0x20), PO(ext.main_61.split, 0), PO(ext.main_61.hit_lock, 0),
            PO(ext.main_61.flash_timer, 0), PO(ext.main_61.blink_timer, 0), PO_SEED(0) },
        PO_HIT },
};
static const u32 proto_mushroom_hits_expected[][8] = {
#include "main_61_split_mushroom_hits_proto_expected.inc"
};
static void proto_mushroom_hits_setup(void* object, u32 row)
{
    proto_mushroom_more_setup(object, row);
    memset(shot_objects, 0, sizeof(shot_objects));
}
static void proto_mushroom_hits_before(void* object, u32 row)
{
    struct MainObj* self = object;
    u8* table = (u8*)&misc_objects[COUNT(misc_objects) - 3];
    u32 i;
    if (!(proto_mushroom_hits_rows[row].pools & PO_HIT))
        return;
    for (i = 0; i < 0x40; i += 2)
        table[i] = 0, table[i + 1] = 1;
    self->collision_data = (const void*)table;
    if (proto_mushroom_hits_rows[row].arg)
        weapon_objects[0].id = proto_mushroom_hits_rows[row].arg;
}
static u32 proto_mushroom_hits(u32 row)
{
    u32 seen;
    proto_object_extra = proto_mushroom_steps_dialogue;
    proto_object_before = proto_mushroom_hits_before;
    seen = proto_object_case_at(6, row, proto_mushroom_hits_rows, proto_mushroom_hits_expected, split_mushroom_base,
        COUNT(split_mushroom_base), (void (*)(void*))func_8007877C,
        proto_mushroom_hits_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
    proto_object_extra = NULL;
    proto_object_before = NULL;
    return seen;
}
#define PROTO_MUSHROOM_STEPS_CASES \
    (COUNT(proto_mushroom_steps_rows) + COUNT(proto_mushroom_finish_rows) + COUNT(proto_mushroom_hits_rows))
#else
#define PROTO_MUSHROOM_STEPS_CASES 0
#endif
const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_split_mushroom", 0, 0, PROTO_MUSHROOM_CASES, proto_mushroom },
    { "proto_split_mushroom_more", 0, 0, PROTO_MUSHROOM_MORE_CASES, proto_mushroom_more },
    { "proto_split_mushroom_wait", 0, 0, PROTO_MUSHROOM_WAIT_CASES, proto_mushroom_wait },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_split_mushroom_steps", 0, 0, COUNT(proto_mushroom_steps_rows), proto_mushroom_steps },
    { "proto_split_mushroom_finish", 0, 0, COUNT(proto_mushroom_finish_rows), proto_mushroom_finish },
    { "proto_split_mushroom_hits", 0, 0, COUNT(proto_mushroom_hits_rows), proto_mushroom_hits },
#endif
    { "split_mushroom_main", 0, 0, COUNT(split_mushroom_main_cases), test_split_mushroom_main },
    { "split_mushroom_states", 0, 0, COUNT(split_mushroom_states_cases), test_split_mushroom_states },
    { "mushroom_hop_signed_speed", NULL, mushroom_hop_signed_speed_cases_expected, COUNT(mushroom_hop_signed_speed_cases_expected), hop_case },
    { "mushroom_reunion_vertical", NULL, mushroom_reunion_vertical_cases_expected, COUNT(mushroom_reunion_vertical_cases_expected), mushroom_reunion_vertical_cases_row },
    { "split_mushroom_intro_pools", NULL, split_mushroom_intro_pools_cases_expected, COUNT(split_mushroom_intro_pools_cases_expected), intro_case },
    { "func_80079824", 0, 0, 3, test_func_80079824 },
    { "split_mushroom_face_player", 0, 0, 2, test_split_mushroom_face_player },
    { "split_mushroom_death_flash", split_mushroom_death_flash_cases, split_mushroom_death_flash_cases_expected, COUNT(split_mushroom_death_flash_cases), 0 },
#ifndef VERSION_DEMO
    { "pool_full", pool_full_cases, pool_full_cases_expected, COUNT(pool_full_cases), 0 },
    { "own_Mushroom_dash_first_smoke_and_grounded_combo_slam_full_partial_pools", NULL, NULL, 36, attack },
#endif
    { "full_visual_pool_with_normal_and_short_hit_flashes", NULL, NULL, 12, hit_visual_exhaustion },
    { "actual_intro_talk_animation_event_zero_one_five_spore_slots", NULL, NULL, 3, spores },
    { "own_Mushroom_wall_first_shot_or_spore_split_clock_full_32_shot_or_48_main_slots", NULL, NULL, 2, full },
    { "split_mushroom_state_steps", NULL, NULL, COUNT(smx_cases), smx_run },
    { "split_mushroom_combo", 0, 0, COUNT(split_mushroom_combo_cases), test_split_mushroom_combo },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_MUSHROOM_CASES + PROTO_MUSHROOM_MORE_CASES + PROTO_MUSHROOM_WAIT_CASES + PROTO_MUSHROOM_STEPS_CASES + COUNT(split_mushroom_main_cases) + COUNT(split_mushroom_states_cases) + COUNT(mushroom_hop_signed_speed_cases_expected) + COUNT(mushroom_reunion_vertical_cases_expected) + COUNT(split_mushroom_intro_pools_cases_expected) + 3 + 2 + COUNT(split_mushroom_death_flash_cases) + POOL_FULL_CASES + ATTACK_CASES + 12 + 3 + 2 + COUNT(smx_cases) + COUNT(split_mushroom_combo_cases);

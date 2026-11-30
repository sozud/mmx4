#include "test_runtime.h"
#include "main/mains/main_41_data_hopper.h"
#include "main/mains/main_56_jet_stingray.h"
#include "main/visuals/visual_23_jet_stingray_fx.h"
#include "main/55C4.h"
#include "main/collision_bounds.h"
#include "support/state_cases.h"
void jet_stingray_intro_setup(struct MainObj*);
void jet_stingray_vortex_finish(struct MainObj*);
void jet_stingray_choose_pattern(struct MainObj*);
extern u32* D_80137E08;
extern u8* D_80141EE8[6];
extern struct Unk_unk68 jet_stingray_ambush_drop_attack_box;

static struct DamageInput {
    u8 character, weapon, timer, hp;
};
static const struct DamageInput inputs[] = {
    { 1, 24, 0, 40 },
    { 1, 33, 0, 40 },
    { 1, 0, 0, 40 },
    { 1, 1, 0, 40 },
    { 0, 11, 0, 40 },
    { 0, 0, 0, 40 },
    { 1, 26, 2, 40 },
    { 1, 34, 0, 40 },
};
static u32 damage_case(u32 mode, u32 observation)
{
    struct MainObj obj, before;
    struct PlayerObj player_before;
    struct WeaponObj weapon_before;
    struct EngineObj engine_before;
    struct Unk_unk68 attack = { 0, 0, 8, 8 }, hurt = { 0, 0, 8, 8 };
    struct WeaponObj* weapon = &weapon_objects[0];
    u32 i, actual, collision = ~0u;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(background_objects, 0, sizeof(background_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    for (i = 0; i < COUNT(visual_objects); i++)
        visual_objects[i].active = 1;
    for (i = 0; i < COUNT(D_8013E198); i++)
        D_8013E198[i] = -1;
    obj.active = 0x41;
    obj.id = 56;
    obj.state = 1;
    obj.unk5 = 1;
    obj.unk6 = 0x27;
    obj.unk7 = 0x35;
    obj.hp = inputs[mode].hp;
    obj.unk42 = 0x1234;
    obj.bg_offset = 0;
    obj.x_pos.val = 100 * 65536 + 0x1357;
    obj.y_pos.val = 100 * 65536 + 0x2468;
    obj.hurt_box = &hurt;
    obj.collision_data = D_801079F8;
    obj.ext.main_56.flash_timer = inputs[mode].timer;
    weapon->active = 1;
    weapon->id = inputs[mode].weapon;
    weapon->unk64 = 2;
    weapon->bg_offset = 0;
    weapon->unk50 = &attack;
    weapon->x_pos.val = obj.x_pos.val;
    weapon->y_pos.val = obj.y_pos.val;
    weapon->unk98 = 0x27;
    g_Player.active = 0x41;
    g_Player.hp = 20;
    SPIKE_IMMUNE_SET(g_Player, 1);
    engine_obj.cur_character = inputs[mode].character;
    before = obj;
    player_before = g_Player;
    weapon_before = *weapon;
    engine_before = engine_obj;
    func_80071D30(&obj);
    before.state = obj.state;
    before.unk5 = obj.unk5;
    before.unk6 = obj.unk6;
    before.unk7 = obj.unk7;
    before.hp = obj.hp;
    before.unk42 = obj.unk42;
    before.unk63 = obj.unk63;
    before.unk65 = obj.unk65;
    before.ext.main_56.flash_timer = obj.ext.main_56.flash_timer;
    before.collision_data = obj.collision_data;
    before.on_screen = obj.on_screen;
    weapon_before.unk80 = weapon->unk80;
    weapon_before.unk98 = weapon->unk98;
    player_before.update_delay_request = g_Player.update_delay_request;
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    for (i = 0; i < sizeof(*weapon) / 4; i++)
        assert(((u32*)weapon)[i] == ((u32*)&weapon_before)[i]);
    for (i = 0; i < sizeof(engine_obj) / 4; i++)
        assert(((u32*)&engine_obj)[i] == ((u32*)&engine_before)[i]);
    for (i = 1; i < COUNT(weapon_objects); i++)
        assert(weapon_objects[i].active == 0);
    for (i = 0; i < COUNT(visual_objects); i++)
        assert(visual_objects[i].active == 1);
    for (i = 0; i < COUNT(D_8013E198); i++)
        assert(D_8013E198[i] == -1);
    assert(obj.hurt_box == &hurt && weapon->unk50 == &attack);
    assert(hurt.unk2 == 8 && hurt.unk3 == 8 && attack.unk2 == 8 && attack.unk3 == 8);
    if (obj.collision_data == D_801079F8)
        collision = 0;
    if (obj.collision_data == D_801060F0)
        collision = 1;
    assert(collision != ~0u);
    switch (observation) {
    case 0:
        actual = (u8)obj.state | ((u32)(u8)obj.unk5 << 8) | ((u32)(u8)obj.unk6 << 16) | ((u32)(u8)obj.unk7 << 24);
        break;
    case 1:
        actual = (u8)obj.hp | ((u32)(u8)obj.unk63 << 8) | ((u32)(u8)obj.unk65 << 16) | ((u32)obj.on_screen << 24);
        break;
    case 2:
        actual = obj.unk42 | ((u32)obj.ext.main_56.flash_timer << 16) | (collision << 24);
        break;
    case 3:
        actual = weapon->unk80.word;
        break;
    default:
        actual = (u8)weapon->unk98 | ((u32)g_Player.update_delay_request << 8) | ((u32)SPIKE_IMMUNE(g_Player) << 16);
        break;
    }
    return actual;
}
#ifdef VERSION_DEMO
static const u32 stingray_damage_dispatch_cases_expected[] = { 0x201u, 0x1020026u, 0x1409234u, 0x680068u, 0x27u, 0x201u, 0x102FF28u, 0x1401234u, 0x680068u, 0x27u, 0x201u, 0x1020027u, 0x1409234u, 0x680068u, 0x1u, 0x201u, 0x102FF28u, 0x1401234u, 0x680068u, 0x27u, 0x201u, 0x102FF28u, 0x1401234u, 0x680068u, 0x27u, 0x201u, 0x1020027u, 0x1409234u, 0x680068u, 0x1u, 0x201u, 0x1020027u, 0x1401234u, 0x680068u, 0x127u, 0x201u, 0x102FF28u, 0x1401234u, 0x680068u, 0x27u };
#else
static const u32 stingray_damage_dispatch_cases_expected[] = { 0x201u, 0x1020027u, 0x9234u, 0x680068u, 0x10027u, 0x103u, 0x20024u, 0x9234u, 0x680068u, 0x10127u, 0x201u, 0x1020027u, 0x1409234u, 0x680068u, 0x10001u, 0x201u, 0x102FF28u, 0x1234u, 0x680068u, 0x10027u, 0x103u, 0x20023u, 0x9234u, 0x680068u, 0x10027u, 0x201u, 0x1020027u, 0x1409234u, 0x680068u, 0x10001u, 0x201u, 0x1020026u, 0x19234u, 0x680068u, 0x10127u, 0x201u, 0x1020026u, 0x1409234u, 0x680068u, 0x10127u };
#endif
static u32 stingray_damage_dispatch_cases_row(u32 row)
{
    return damage_case(row / 5, row % 5);
}

static const u32 frames[] = { 0x11223344, 0x55667788 };
static u32 vortex_case(u32 mode)
{
    struct MainObj obj, expected;
    struct VisualObj pool[32];
    struct PlayerObj player_before = g_Player;
    struct BackgroundObj backgrounds[3];
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(visual_objects, 0, sizeof(visual_objects));
    memcpy(backgrounds, background_objects, sizeof(backgrounds));
    for (i = 0; i < 6; i++)
        D_8013E198[i] = -1;
    for (i = 0; i < 32; i++) {
        visual_objects[i].active = 1;
        visual_objects[i].id = 39;
        visual_objects[i].state = 40;
        visual_objects[i].unk2 = 9;
        visual_objects[i].unk5 = 3;
        visual_objects[i].unk6 = 4;
        visual_objects[i].x_pos.val = 50 * 65536 + 0xBEEF;
        visual_objects[i].y_pos.val = 60 * 65536 + 0xCAFE;
    }
    if (mode == 2)
        visual_objects[31].active = 0;
    obj.active = 0x41;
    obj.id = 56;
    obj.state = 1;
    obj.unk5 = 7;
    obj.unk6 = 0;
    obj.unk7C = mode == 0 ? 2 : 1;
    obj.unk15 = PLAYER_FACING_RIGHT;
    obj.bg_offset = 2;
    obj.unk40 = 0x1234;
    obj.unk42 = 0x5678;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.sprite_frames = (const u8*)frames;
    obj.animation_table = (const u8* const*)jet_stingray_animations;
    set_animation(&obj, 0);
    expected = obj;
    memcpy(pool, visual_objects, sizeof(pool));
    expected.unk7C--;
    if (mode) {
        expected.unk6 = 1;
        expected.unk7C = 240;
        expected.unk17 = 3;
        expected.previous_animation_index = 0xFF;
        expected.animation_cursor = (const u8*)jet_stingray_animations[3];
        memcpy(&expected.animation_step, jet_stingray_animations[3], sizeof(expected.animation_step));
        if (mode == 2) {
            struct VisualObj* child = &pool[31];
            child->active = 0x41;
            child->id = 0x17;
            child->unk40 = obj.unk40;
            child->animation_table = ANIMATED_OBJECT(&obj)->animation_table;
            child->unk3C = (void*)obj.sprite_frames;
            child->unk42 = obj.unk42;
            child->unk15 = obj.unk15;
            child->bg_offset = obj.bg_offset;
            child->x_pos = obj.x_pos;
            child->y_pos = obj.y_pos;
            child->unk50 = PLAYER_OBJECT(&obj);
            child->unk2 = 0;
            expected.ext.main_56.object.visual = &visual_objects[31];
        }
    }
    jet_stingray_vortex_spawn(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(pool) / 4; i++)
        assert(((u32*)visual_objects)[i] == ((u32*)pool)[i]);
    for (i = 0; i < sizeof(backgrounds) / 4; i++)
        assert(((u32*)background_objects)[i] == ((u32*)backgrounds)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    for (i = 0; i < 6; i++)
        assert(D_8013E198[i] == -1);
    assert(frames[0] == 0x11223344);
    assert(frames[1] == 0x55667788);
    return (u16)obj.unk7C | ((u32)obj.unk17 << 16) | ((u32)(u8)visual_objects[31].active << 24);
}
static const u32 stingray_vortex_visual_pool_cases_expected[] = { 0x1000001u, 0x10300F0u, 0x410300F0u };

static const u32 jet_stingray_ambush_return_expected[] = { 2u, 0u, 0u, 0u, 0x120u, 0xFFFFFFB0u };
static u32 test_jet_stingray_ambush_return(u32 row)
{
    u32 observed_values[6];
    struct MainObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&background_objects, 0, sizeof(background_objects));
    obj.unk7C = 1;
    obj.x_pos.i.hi = 8192;
    jet_stingray_ambush_return(&obj);
    observed_values[0] = (u32)obj.unk5;
    observed_values[1] = (u32)obj.unk6;
    observed_values[2] = (u32)obj.unk7;
    observed_values[3] = (u32)obj.unk7C;
    observed_values[4] = (u32)obj.x_pos.i.hi;
    observed_values[5] = (u32)obj.y_pos.i.hi;
    return c_test_observe(0, row, observed_values, jet_stingray_ambush_return_expected, 6);
}

struct jet_stingray_ambush_rise_case {
    u32 unk7;
    u32 expected[7];
};
static const struct jet_stingray_ambush_rise_case jet_stingray_ambush_rise_cases[] = {
    { -1, { 0u, 0u, 0xFFFFFFFFu, 0u, 0u, 0u, 0u } },
    { 1, { 0u, 0u, 1u, 0u, 0u, 0u, 0u } },
};
static u32 test_jet_stingray_ambush_rise(u32 row)
{
    const struct jet_stingray_ambush_rise_case* c = &jet_stingray_ambush_rise_cases[row];
    u32 observed_values[7];
    struct MainObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&background_objects, 0, sizeof(background_objects));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&jet_stingray_ambush_attack_box, 0, sizeof(jet_stingray_ambush_attack_box));
    memset(&D_80137E08, 0, sizeof(D_80137E08));
    memset(&D_80139234, 0, sizeof(D_80139234));
    memset(&D_8013924C, 0, sizeof(D_8013924C));
    memset(&D_8013E198, 0, sizeof(D_8013E198));
    memset(&D_80141EE8, 0, sizeof(D_80141EE8));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    obj.unk7 = c->unk7;
    jet_stingray_ambush_rise(&obj);
    observed_values[0] = (u32)obj.ext.main_56.flags;
    observed_values[1] = (u32)obj.unk6;
    observed_values[2] = (u32)obj.unk7;
    observed_values[3] = (u32)obj.unk7C;
    observed_values[4] = (u32)obj.x_pos.val;
    observed_values[5] = (u32)obj.y_pos.val;
    observed_values[6] = (u32)obj.y_speed;
    return c_test_observe(0, row, observed_values, c->expected, 7);
}

struct jet_stingray_intro_warning_case {
    u32 unk6, pool_0_full;
    u32 expected[6];
};
static const struct jet_stingray_intro_warning_case jet_stingray_intro_warning_cases[] = {
    { -1, 0, { 0u, 0u, 0u, 0u, 0xFFFFFFFFu, 0u } },
    { 0, 255, { 1u, 0u, 0u, 0u, 0u, 0u } },
};
static u32 test_jet_stingray_intro_warning(u32 row)
{
    const struct jet_stingray_intro_warning_case* c = &jet_stingray_intro_warning_cases[row];
    u32 observed_values[6];
    struct MainObj obj;
    struct EffectObj child_0;
    u8 pool_0_full;
    memset(&obj, 0, sizeof(obj));
    memset(&child_0, 0, sizeof(child_0));
    memset(&effect_objects, 0, sizeof(effect_objects));
    obj.unk6 = c->unk6;
    pool_0_full = c->pool_0_full;
    obj.ext.main_56.object.effect = NULL;
    {
        u32 slot;
        for (slot = 0; slot < 32; ++slot)
            effect_objects[slot].active = pool_0_full ? 1 : 0;
    }
    jet_stingray_intro_warning(&obj);
    observed_values[0] = (u32)effect_objects[0].active;
    observed_values[1] = (u32)effect_objects[0].id;
    observed_values[2] = (u32)obj.on_screen;
    observed_values[3] = (u32)obj.unk5;
    observed_values[4] = (u32)obj.unk6;
    observed_values[5] = (u32)obj.unk7C;
    return c_test_observe(0, row, observed_values, c->expected, 6);
}

#include "support/pool_full.h"
static u32 pool_full_jet_stingray_death_explode(void)
{
    u32 actual;
    pf_prepare();
    pf_self.unk7C = 1;
    pf_self.unk7E = 1;
    pf_snapshot();
    pf_expected.unk7C = 0;
    pf_expected.unk7E = 0;
    pf_expected.on_screen = 1;
    jet_stingray_death_explode(&pf_self);
    pf_expected.unk5++;
    actual = pf_finish(0);
    return actual;
}
static const CTestCase pool_full_cases[] = {
    pool_full_jet_stingray_death_explode,
};
static const u32 pool_full_cases_expected[] = { 0x1u };

static u32 jet_stingray_ambush_drop_case(u32 mode)
{
    struct MainObj boss, boss_before;
    struct PlayerObj player_before = g_Player;
    u32 i;
    memset(&boss, 0, sizeof(boss));
    boss.active = 0x41;
    boss.id = 56;
    boss.state = 1;
    boss.unk6 = 1;
    boss.unk7 = mode == 3 ? 0 : mode == 4 ? 3
                                          : 2;
    boss.unk7C = 1;
    boss.ext.main_56.flags = 0xFF;
    boss.animation_table = (const u8* const*)jet_stingray_animations;
    set_animation(&boss, 0);
    boss_before = boss;
    if (mode == 3) {
        boss_before.unk7 = 1;
        boss_before.unk7C = 0;
        boss_before.x_pos = g_Player.x_pos;
        boss_before.y_speed = -9 * 65536;
        boss_before.ext.main_56.flags = 0xFE;
        boss_before.attack_box = (const u8*)&jet_stingray_ambush_drop_attack_box;
        boss_before.unk17 = 8;
        boss_before.previous_animation_index = 0xFF;
        boss_before.animation_cursor = jet_stingray_animations[8];
        memcpy(&boss_before.animation_step, jet_stingray_animations[8], sizeof(boss_before.animation_step));
    } else if (mode == 5) {
        boss_before.unk7 = 0;
        boss_before.unk7C = 40;
        boss_before.unk6 = 2;
    }
    jet_stingray_ambush_drop(&boss);
    for (i = 0; i < sizeof(boss) / 4; i++)
        assert(((u32*)&boss)[i] == ((u32*)&boss_before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return (u8)boss.unk6 | ((u32)(u8)boss.unk7 << 8) | ((u32)boss.unk17 << 16);
}
#define CASE(m)                                   \
    static u32 jet_stingray_ambush_drop_##m(void) \
    {                                             \
        return jet_stingray_ambush_drop_case(m);  \
    }
CASE(3)
CASE(4)
CASE(5)
#undef CASE
static const CTestCase jet_stingray_ambush_drop_start_cases[]
    = {
          jet_stingray_ambush_drop_3,
          jet_stingray_ambush_drop_4,
          jet_stingray_ambush_drop_5,
      };
static const u32 jet_stingray_ambush_drop_start_cases_expected[] = { 0x80101u, 0x301u, 0x2u };

#include "support/ambush_rise_and_hopper_blink.h"
RESET_CASE(0)
RESET_CASE(3)
static const CTestCase jet_stingray_ambush_rise_start_cases[] = { RESET_ENTRY(0) RESET_ENTRY(3) };
static const u32 jet_stingray_ambush_rise_start_cases_expected[] = { 0x7010103u, 0x30103u };

#ifndef VERSION_DEMO
#include "support/jet_stingray_animation_wait.h"
JET_WAIT_CASE(0, 0)
JET_WAIT_CASE(0, 1)
JET_WAIT_CASE(2, 0)
JET_WAIT_CASE(2, 1)
static const CTestCase jet_stingray_intro_warning_wait_cases[] = { JET_WAIT_ENTRY(0, 0) JET_WAIT_ENTRY(0, 1) JET_WAIT_ENTRY(2, 0) JET_WAIT_ENTRY(2, 1) };

static const u32 jet_stingray_intro_warning_wait_cases_expected[] = { 0x5F010003u, 0x2u, 0x10009u, 0x301u };
#define WARNING_WAIT_CASES COUNT(jet_stingray_intro_warning_wait_cases)
#else
#define WARNING_WAIT_CASES 0
#endif
static struct PlayerObj stingray_player;
static u32 stingray_pages[8];
#define INTRO(capsule, stage_id)                                 \
    do {                                                         \
        u8 stage = engine_obj.stage;                             \
        u32* pages = D_801406A8;                                 \
        u8* frames = TEST_MENU_FRAMES;                           \
        stingray_player = g_Player;                              \
        state_reset(1, 0, 0);                                    \
        g_Player.capsule_state = capsule;                        \
        g_Player.bg_offset = 0;                                  \
        engine_obj.stage = stage_id;                             \
        D_801406A8 = stingray_pages;                             \
        TEST_MENU_FRAMES = (u8*)stingray_pages;                  \
        background_objects[0].unk1E = 0x100;                     \
        background_objects[0].unk22 = 0x80;                      \
        jet_stingray_intro_setup(&so);                           \
        state_extra = (u8)g_Player.script_state | so.unk42 << 8; \
        so.unk42 = 0;                                            \
        g_Player = stingray_player;                              \
        engine_obj.stage = stage;                                \
        D_801406A8 = pages;                                      \
        TEST_MENU_FRAMES = frames;                               \
    } while (0)
#ifndef VERSION_DEMO
static void js_intro_wait(void)
{
    INTRO(1, 0);
}
static void js_intro(void) { INTRO(0, 0); }
static void js_intro_rematch(void) { INTRO(0, 0xC); }
#define JS_FIRST 0
#else
#define JS_FIRST 3
#endif
static void js_vortex_wait(void)
{
    state_reset(5, 3, 0);
    so.unk7C = 2;
    jet_stingray_vortex_finish(&so);
}
static void js_vortex_done(void)
{
    state_reset(5, 3, 0);
    so.unk7C = 1;
    jet_stingray_vortex_finish(&so);
}
static void js_pattern_dead(void)
{
    state_reset(2, 0, 0);
    so.hp = 0;
    cur_random = 0x1234;
    jet_stingray_choose_pattern(&so);
    state_extra = so.ext.main_56.pattern != NULL;
}

static void (*const jet_stingray_states_cases[])(void) = {
#ifndef VERSION_DEMO
    js_intro_wait,
    js_intro,
    js_intro_rematch,
#endif
    js_vortex_wait,
    js_vortex_done,
    js_pattern_dead,
};
static const u32 jet_stingray_states_expected[] = { 1u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 2u, 0u, 0x20B0000u, 0u, 0u, 0u, 0u, 0u, 1u, 0u, 2u, 0u, 0x20B0000u, 0u, 0u, 0u, 0u, 0u, OBJECT_CLUT(0x7888) << 8 | 1u, 0u, 0x305u, 1u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 2u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 1u, 0u };

static u32 test_jet_stingray_states(u32 row)
{
    return state_run(jet_stingray_states_cases[row], row, &jet_stingray_states_expected[(row + JS_FIRST) * 10]);
}

extern void* jet_stingray_animations[45];
static u32 resource[16];
static struct ShotObj expected_pool[32];
static u32 missile(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before;
    u32 wide = row % 2, full = row / 2 % 2, face = row / 4 % 2, layer = row / 8, i;
    engine_obj.stage = 5;
    engine_obj.substage = 1;
    engine_before = engine_obj;
    D_8013E198[2] = -1;
    for (i = 0; i < COUNT(resource); i++)
        resource[i] = i < 8 ? 32 + i * 4 : 0x13570000 + i;
    c_test_zero_words((u32*)shot_objects, sizeof(shot_objects) / 4);
    for (i = 0; i < COUNT(shot_objects); i++)
        shot_objects[i].active = i == 31 && !full ? 0 : 1;
    memcpy(expected_pool, shot_objects, sizeof(expected_pool));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 56;
    obj.state = 1;
    obj.hp = 48;
    obj.unk5 = wide ? 9 : 8;
    obj.unk7 = 2;
    obj.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    obj.bg_offset = layer;
    obj.x_pos.val = 160 * 65536 + 0x1234;
    obj.y_pos.val = 120 * 65536 + 0x5678;
    obj.unk40 = 7;
    obj.unk42 = 0x78C0;
    obj.sprite_frames = (u8*)resource;
    obj.animation_table = (const u8* const*)jet_stingray_animations;
    set_animation_frame(ANIMATED_OBJECT(&obj), 9, 5);
    assert(obj.animation_step.packed == C_TEST_STEP(0x2F010102));
    expected = obj;
    expected.animation_step.packed = C_TEST_STEP(0x2F010001);
    if (!full) {
        struct ShotObj* s = &expected_pool[31];
        s->active = 0x41;
        s->id = 34;
        s->unk2 = wide ? 3 : 2;
        s->unk40 = obj.unk40;
        s->animation_table = (u32**)obj.animation_table;
        s->unk3C = (void*)obj.sprite_frames;
        s->unk42 = obj.unk42;
        s->bg_offset = layer;
        s->x_pos = obj.x_pos;
        s->y_pos = obj.y_pos;
        s->unk7C = WEAPON_OBJECT(&obj);
        s->unk15 = obj.unk15;
    }
    func_80071740(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(shot_objects, expected_pool, sizeof(expected_pool));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_8013E198[2] == -1);
    for (i = 0; i < COUNT(resource); i++)
        assert(resource[i] == (i < 8 ? 32 + i * 4 : 0x13570000 + i));
    return 1;
}

#ifndef VERSION_DEMO
extern void* jet_stingray_animations[45];
static struct VisualObj pool_expected[32];
static u32 splash(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before;
    struct VisualObj* result;
    u32 full = row % 2, face = row / 2 % 2, layer = row / 4, i;
    engine_obj.stage = 5;
    engine_obj.substage = 1;
    engine_before = engine_obj;
    c_test_zero_words((u32*)visual_objects, sizeof(visual_objects) / 4);
    for (i = 0; i < COUNT(visual_objects); i++)
        visual_objects[i].active = i == 31 && !full ? 0 : 1;
    memcpy(pool_expected, visual_objects, sizeof(pool_expected));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 56;
    obj.state = 1;
    obj.bg_offset = layer;
    obj.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    obj.unk40 = 7;
    obj.x_pos.val = 160 * 65536 + 0x1234;
    obj.y_pos.val = 120 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)jet_stingray_animations;
    expected = obj;
    D_8013E198[2] = -1;
    if (!full) {
        struct VisualObj* v = &pool_expected[31];
        v->active = 0x41;
        v->id = 23;
        v->unk2 = 2;
        v->x_pos = obj.x_pos;
        v->y_pos.val = obj.y_pos.val - 8 * 65536;
        v->unk40 = obj.unk40;
        v->animation_table = (u32**)obj.animation_table;
        v->unk15 = obj.unk15;
        v->bg_offset = layer;
        v->unk50 = PLAYER_OBJECT(&obj);
    }
    result = jet_stingray_spawn_splash(&obj);
    assert(result == (full ? NULL : &visual_objects[31]));
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(visual_objects, pool_expected, sizeof(pool_expected));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_8013E198[2] == -1);
    return 1;
}

extern void* jet_stingray_animations[45];
extern s16 jet_stingray_vortex_debris_offsets[24];
static struct VisualObj pool_expected_jet_stingray_vortex_capacity[32];
static u8 roll(u16* seed)
{
    u32 high = (u16)(*seed * 3) >> 8;
    *seed = ((*seed + high) & 255) | high << 8;
    return *seed;
}
static u32 vortex(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_expected;
    struct EngineObj engine_before;
    struct MainBssState main_before;
    struct BackgroundObj background_before;
    u32 free = row % 2, face = row / 2 % 2, high = row / 4 % 2, layer = row / 16, i, x_index, y_index;
    u16 seed = row / 8 % 2 ? 0x1234 : 119;
    engine_obj.stage = 5;
    engine_obj.substage = 1;
    engine_before = engine_obj;
    main_bss_state.frame_counter = 0;
    main_before = main_bss_state;
    background_objects[0].unk1E = 16986;
    background_objects[0].unk22 = high ? -200 : 0;
    background_before = background_objects[0];
    g_Player.active = 0x41;
    g_Player.state = 1;
    g_Player.hp = 24;
    g_Player.x_pos.i.hi = 17226;
    g_Player.y_pos.i.hi = 218;
    player_expected = g_Player;
    player_expected.x_pos.i.hi -= 3;
    c_test_zero_words((u32*)visual_objects, sizeof(visual_objects) / 4);
    for (i = 0; i < COUNT(visual_objects); i++)
        visual_objects[i].active = i == 31 && free ? 0 : 1;
    memcpy(pool_expected_jet_stingray_vortex_capacity, visual_objects, sizeof(pool_expected_jet_stingray_vortex_capacity));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 56;
    obj.state = 1;
    obj.hp = 48;
    obj.unk5 = 4;
    obj.unk6 = 2;
    obj.unk7C = 60;
    obj.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    obj.bg_offset = layer;
    obj.x_pos.i.hi = 17146;
    obj.y_pos.i.hi = 138;
    obj.animation_table = (const u8* const*)jet_stingray_animations;
    obj.ext.main_56.object.visual = &visual_objects[0];
    visual_objects[0].active = 0x41;
    visual_objects[0].id = 23;
    visual_objects[0].unk50 = PLAYER_OBJECT(&obj);
    pool_expected_jet_stingray_vortex_capacity[0] = visual_objects[0];
    set_animation(&obj, 3);
    for (i = 0; i < 181; i++)
        animate_object(&obj);
    expected = obj;
    expected.unk7C--;
    cur_random = seed;
    x_index = (face ? 8 : 0) + (roll(&seed) & 7);
    y_index = 16 + (roll(&seed) & 7);
    if (free) {
        struct VisualObj* v = &pool_expected_jet_stingray_vortex_capacity[31];
        v->active = 0x41;
        v->id = 23;
        v->unk2 = 1;
        v->x_pos.i.hi = background_objects[0].unk1E + jet_stingray_vortex_debris_offsets[x_index];
        v->y_pos.i.hi = background_objects[0].unk22 + jet_stingray_vortex_debris_offsets[y_index];
        v->animation_table = (u32**)obj.animation_table;
        v->unk40 = obj.unk40;
        v->unk3C = (void*)obj.sprite_frames;
        v->unk42 = obj.unk42;
        v->unk15 = obj.unk15;
        v->bg_offset = layer;
        v->unk50 = PLAYER_OBJECT(&obj);
        v->x_vel.val = face ? -0x38000 : 0x38000;
        v->y_vel.val = obj.y_pos.i.hi < v->y_pos.i.hi ? 0x10000 : -0x10000;
    }
    func_80070A38(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(visual_objects, pool_expected_jet_stingray_vortex_capacity, sizeof(pool_expected_jet_stingray_vortex_capacity));
    c_test_same_words(&g_Player, &player_expected, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    c_test_same_words(&main_bss_state, &main_before, sizeof(main_bss_state));
    c_test_same_words(&background_objects[0], &background_before, sizeof(background_before));
    assert(cur_random == seed);
    return 1;
}
#define SPLASH_VORTEX_CASES (12 + 48)
#else
#define SPLASH_VORTEX_CASES 0
#endif

void jet_stingray_intro(struct MainObj*);
void jet_stingray_swim(struct MainObj*);
void jet_stingray_swim_next(struct MainObj*);
void jet_stingray_land(struct MainObj*);
void jet_stingray_vortex(struct MainObj*);
void jet_stingray_dash(struct MainObj*);
void jet_stingray_leap(struct MainObj*);
void jet_stingray_missiles(struct MainObj*);
void jet_stingray_missiles_wide(struct MainObj*);
void jet_stingray_stagger(struct MainObj*);
void jet_stingray_death(struct MainObj*);
extern struct Unk_unk68 jet_stingray_swim_attack_box;
extern struct Unk_unk68 jet_stingray_swim_hurt_box;
extern struct Unk_unk68 jet_stingray_ambush_hurt_box;
extern struct Unk_unk68 jet_stingray_dash_attack_box;
extern struct Unk_unk68 jet_stingray_dash_hurt_box;
extern struct Unk_unk68 jet_stingray_leap_attack_box;
extern struct Unk_unk68 jet_stingray_leap_hurt_boxes[6];
extern u8 jet_stingray_bubble_index;

static struct MainObj jr;
static void jr_reset(u8 state, u8 unk5, u8 unk6, u8 unk7)
{
    memset(&jr, 0, sizeof(jr));
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(visual_objects, 0, sizeof(visual_objects));
    memset(effect_objects, 0, sizeof(effect_objects));
    memset(misc_objects, 0, sizeof(misc_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    memset(background_objects, 0, sizeof(background_objects));
    memset(&g_Player, 0, sizeof(g_Player));
    state_terrain(0);
    main_bss_state.frame_counter = 1;
    engine_obj.unk36.timer = 0;
    engine_obj.gameplay_locked = 0;
    D_80173C84 = 0;
    cur_random = 0;
    jr.active = 0x41;
    jr.id = 56;
    jr.state = state;
    jr.unk5 = unk5;
    jr.unk6 = unk6;
    jr.unk7 = unk7;
    jr.x_pos.i.hi = 160;
    jr.y_pos.i.hi = 120;
    jr.collision_data = D_801079F8;
    jr.animation_table = (const u8* const*)jet_stingray_animations;
    set_animation(&jr, 0);
}
static void jr_step(s8 duration, s8 event, s8 relative_step)
{
    jr.animation_step.fields.duration = duration;
    jr.animation_step.fields.event = event;
    jr.animation_step.fields.relative_step = relative_step;
}

static void jr_intro_warning(void)
{
    jr_reset(0, 1, 0, 0);
    jet_stingray_update(&jr);
    assert(jr.unk6 == 1 && effect_objects[0].active == 1 && effect_objects[0].id == 0x18);
    assert(jr.ext.main_56.object.effect == &effect_objects[0] && jr.on_screen == 0);
    jet_stingray_update(&jr);
    assert(jr.unk6 == 1);
    effect_objects[0].active = 0;
    jet_stingray_update(&jr);
    assert(jr.unk6 == 2 && jr.unk7C == 0x3C);
    jr.unk7C = 2;
    jet_stingray_update(&jr);
    assert(jr.unk7C == 1 && jr.unk5 == 1 && jr.unk6 == 2);
    jet_stingray_update(&jr);
    assert(jr.unk5 == 2 && jr.unk6 == 0 && jr.unk17 == 0x1D);
}
static void jr_intro_emerge(void)
{
    jr_reset(0, 2, 0, 0);
    jr_step(5, 0, 1);
    jet_stingray_intro(&jr);
    assert(jr.unk5 == 2 && jr.on_screen == C_TEST_VISIBLE(jr.unk16) && visual_objects[0].active == 0);
    jr_step(5, 0, 0);
    jet_stingray_intro(&jr);
    assert(jr.unk5 == 3 && jr.unk7C == 0x1E && jr.y_speed == FIXED(1) && jr.unk17 == 0x26);
    assert(engine_obj.enable_boss == 1 && engine_obj.unk25 == 1 && engine_obj.boss_ptr == &jr && jet_stingray_bubble_index == 3);
    assert(visual_objects[0].id == 0x17 && visual_objects[0].unk2 == 1 && visual_objects[0].y_vel.val == FIXED(0.875));
    assert(visual_objects[0].x_pos.i.hi == 128 && visual_objects[1].x_pos.i.hi == 160 && visual_objects[2].x_pos.i.hi == 192);
    assert(visual_objects[2].y_pos.i.hi == 144 && visual_objects[3].active == 0);
}
static void jr_intro_rise(void)
{
    jr_reset(0, 3, 0, 0);
    jr.unk7C = 2;
    jr.y_speed = FIXED(1);
    jet_stingray_intro(&jr);
    assert(jr.unk7C == 1 && jr.unk5 == 3 && jr.y_pos.i.hi == 119);
    jet_stingray_intro(&jr);
    assert(jr.unk5 == 4 && jr.y_speed == 0 && jr.y_pos.i.hi == 118 && jr.unk17 == 0x27);
}
static void jr_intro_pose(void)
{
    jr_reset(0, 4, 0, 0);
    engine_obj.stage = 0;
    engine_obj.character_state.bytes[8] = 0;
    jr_step(5, 0, 1);
    jet_stingray_intro(&jr);
    assert(jr.unk6 == 0);
    jr_step(5, 1, 1);
    jet_stingray_intro(&jr);
    assert(jr.unk6 == 1 && engine_obj.character_state.bytes[8] == 0);
    jr.unk6 = 0;
    engine_obj.stage = 5;
    abc_object.unkC = 0x80;
    jr_step(5, 1, 1);
    jet_stingray_intro(&jr);
    assert(jr.unk6 == 1 && engine_obj.character_state.bytes[8] == 1 && abc_object.unk10 == (s16)(0x8000 | 0xD));
    abc_object.unkC = 1;
    jet_stingray_intro(&jr);
    assert(jr.unk5 == 4 && jr.unk6 == 1);
    abc_object.unkC = 0;
    jet_stingray_intro(&jr);
    assert(jr.unk5 == 5 && jr.unk6 == 0 && jr.unk7C == 2);
}
static void jr_intro_fill_health(void)
{
    jr_reset(0, 5, 0, 0);
    jr.unk7C = 2;
    engine_obj.unk36.timer = 5;
    D_80173C84 = 1;
    jr_step(5, 0, 0);
    jet_stingray_intro(&jr);
    assert(jr.hp == 0 && jr.unk7C == 2);
    engine_obj.unk36.timer = 0;
    jr_step(5, 0, 1);
    jet_stingray_intro(&jr);
    assert(jr.hp == 0);
    jr_step(5, 0, 0);
    jet_stingray_intro(&jr);
    assert(jr.hp == 1 && jr.unk7C == 1);
    jr_step(5, 0, 0);
    jet_stingray_intro(&jr);
    assert(jr.hp == 2 && jr.unk7C == 2);
    jr.hp = 0x30;
    jr_step(5, 0, 0);
    jet_stingray_intro(&jr);
    assert(jr.hp == 0x30 && jr.unk5 == 6 && jr.unk7C == 0x3C);
}
static void jr_intro_finish(void)
{
    jr_reset(0, 6, 0, 0);
    jr.unk7C = 2;
    g_Player.script_state = 1;
    jet_stingray_intro(&jr);
    assert(jr.unk7C == 1 && jr.state == 0);
    jr.unk6 = 3;
    jr.unk7 = 4;
    jet_stingray_intro(&jr);
    assert(jr.state == 1 && jr.unk5 == 2 && jr.unk6 == 0 && jr.unk7 == 0 && g_Player.script_state == 0);
}
static void jr_fight(u8 character, u8 weapon, u8 kind, u8 hp, u8 flash)
{
    jr_reset(1, 1, 0, 0);
    jr.hp = hp;
    jr.ext.main_56.flash_timer = flash;
    engine_obj.cur_character = character;
    if (weapon != 0xFF)
        state_hit(&jr, weapon, kind, 1);
    jet_stingray_update(&jr);
}
static void jr_fight_unhit(void)
{
    jr_fight(CHARACTER_X, 0xFF, 0, 10, 3);
    assert(jr.state == 1 && jr.unk5 == 2 && jr.ext.main_56.flash_timer == 2 && jr.hp == 10);
}
static void jr_fight_lethal(void)
{
    jr_fight(CHARACTER_X, 0, 0, 1, 0);
    assert(jr.state == 2 && jr.unk5 == 0 && (jr.unk42 & 0x8000) == 0 && SPIKE_IMMUNE(g_Player) == 1 && jr.hp == 0);
}
static void jr_fight_x_staggers(void)
{
    jr_fight(CHARACTER_X, 2, 0, 10, 0);
    assert(jr.state == 3 && jr.unk6 == 0 && jr.unk7 == 0 && jr.hp == 9);
}
static void jr_fight_x_hit_while_flashing(void)
{
    jr_fight(CHARACTER_X, 0, 0, 10, 3);
    assert(jr.state == 1 && jr.hp == 9 && jr.ext.main_56.flash_timer == 2 && jr.collision_data == state_damage);
}
static void jr_fight_x_immune(void)
{
    jr_fight(CHARACTER_X, 0, 0xFF, 10, 0);
    assert(jr.state == 1 && jr.hp == 10 && jr.ext.main_56.flash_timer == 0 && jr.collision_data == D_801079F8);
}
static void jr_fight_zero_ignored(void)
{
    jr_fight(CHARACTER_ZERO, 0x19, 0, 10, 0);
    assert(jr.state == 1 && jr.hp == 9 && jr.ext.main_56.flash_timer == 0 && jr.collision_data == D_801079F8);
}
static void jr_swim_splash(void)
{
    jr_reset(1, 2, 0, 0);
    state_terrain(0x24);
    jr.ext.main_56.flags = 2;
    jr.terrain_box = &jet_stingray_terrain_box;
    jr.collision_flags = 8;
    jet_stingray_swim(&jr);
    assert(jr.unk6 == 1 && jr.contact_damage == 6 && jr.attack_box == &jet_stingray_swim_attack_box && jr.hurt_box == &jet_stingray_swim_hurt_box);
    assert(jr.terrain_box == NULL && jr.air_state == 1 && jr.collision_flags == 0 && jr.unk17 == 1);
    assert(jr.ext.main_56.flags == 2 && visual_objects[0].active == 0x41 && visual_objects[0].id == 0x17 && visual_objects[0].unk2 == 2);
    assert(visual_objects[0].y_pos.i.hi == 112 && visual_objects[0].unk50 == PLAYER_OBJECT(&jr));
    jr.x_pos.i.hi = 100;
    jet_stingray_swim(&jr);
    assert(visual_objects[1].active == 0);
    jr.ext.main_56.flags = 0;
    state_terrain(0);
    jet_stingray_swim(&jr);
    assert(visual_objects[1].active == 0 && jr.ext.main_56.flags == 0);
}
static void jr_swim_targets(void)
{
    static const s16 spots[][3] = { { 0x40, 0x98, 1 }, { 0x3F, 0x97, 1 }, { 100, 0x98, 0 }, { 0x40, 0x50, 0 }, { 0x120, 0x98, 1 } };
    u32 i;
    for (i = 0; i < COUNT(spots); i++) {
        jr_reset(1, 2, 1, 0);
        jr.x_pos.i.hi = spots[i][0];
        jr.y_pos.i.hi = spots[i][1];
        func_80070514(&jr);
        assert(jr.unk15 == (i < 4 ? PLAYER_FACING_RIGHT : 0) && jr.unk6 == 1 + spots[i][2]);
        if (spots[i][2])
            assert(jr.x_speed == 0 && jr.y_speed == 0 && jr.unk7C == 0);
    }
    assert(jr.unk6 == 2);
    jr_reset(1, 2, 1, 0);
    jr.x_pos.i.hi = 100;
    jr.y_pos.i.hi = 0x98;
    func_80070514(&jr);
    assert(jr.x_speed == -0x20000 && jr.y_speed == 0);
}
static void jr_swim_next(void)
{
    jr_reset(1, 2, 2, 3);
    jr.hp = 0x10;
    jr.unk7C = 1;
    jet_stingray_swim_next(&jr);
    assert(jr.unk7C == 0 && jr.unk5 == 2 && jr.unk6 == 2);
    jet_stingray_swim_next(&jr);
    assert(jr.unk5 == 9 && jr.unk6 == 0 && jr.unk7 == 0);
    jet_stingray_swim_next(&jr);
    assert(jr.unk5 == 7 && *jr.ext.main_56.pattern == 0xFF);
    jet_stingray_swim_next(&jr);
    assert(jr.unk5 == 9);
}
static void jr_land(void)
{
    jr_reset(1, 3, 0, 0);
    state_terrain(0x24);
    jr.ext.main_56.flags = 1;
    jet_stingray_land(&jr);
    assert(jr.unk6 == 0 && jr.air_state == -1 && jr.terrain_box == &jet_stingray_terrain_box && jr.y_speed == -FIXED(2));
    assert(jr.y_pos.i.hi == 122 && jr.ext.main_56.flags == 2 && visual_objects[0].id == 0x17 && visual_objects[0].unk2 == 2);
    jr.collision_flags = 8;
    jet_stingray_land(&jr);
    assert(jr.unk6 == 1 && jr.air_state == 0 && jr.y_speed == 0 && jr.unk7C == 0x28 && jr.unk17 == 0);
    assert(jr.attack_box == &jet_stingray_land_attack_box && jr.hurt_box == &jet_stingray_land_hurt_box && visual_objects[1].active == 0);
    jr.collision_flags = 0;
    jet_stingray_land(&jr);
    assert(jr.unk6 == 1);
    jr.collision_flags = 8;
    jet_stingray_land(&jr);
    assert(jr.unk6 == 2 && jr.unk7C == 0x28);
    jr.unk7C = 2;
    state_terrain(0);
    jet_stingray_land(&jr);
    assert(jr.unk7C == 1 && jr.unk5 == 3);
    jet_stingray_land(&jr);
    assert(jr.unk5 == 4 && jr.unk6 == 0);
}
static void jr_vortex(void)
{
    jr_reset(1, 4, 0, 0);
    jr.ext.main_56.vortex_result = 2;
    jet_stingray_vortex(&jr);
    assert(jr.unk7 == 1 && jr.unk6 == 0 && jr.ext.main_56.vortex_result == 0 && jr.unk17 == 2);
    jr_step(5, 0, 0);
    jet_stingray_vortex(&jr);
    assert(jr.unk6 == 1 && jr.unk7 == 0 && jr.unk7C == 0x14);
    jr.unk6 = 3;
    effect_objects[0].active = 1;
    jr.ext.main_56.object.effect = &effect_objects[0];
    jet_stingray_vortex(&jr);
    assert(jr.unk5 == 4 && jr.unk6 == 3);
    effect_objects[0].active = 0;
    jet_stingray_vortex(&jr);
    assert(jr.unk5 == 6 && jr.unk6 == 0);
}
#ifndef VERSION_DEMO
static void jr_vortex_pull(void)
{
    jr_reset(1, 4, 2, 0);
    jr.unk7C = 3;
    g_Player.x_pos.i.hi = 200;
    g_Player.y_pos.i.hi = 200;
    func_80070A38(&jr);
    assert(g_Player.x_pos.i.hi == 197 && g_Player.y_pos.i.hi == 200 && jr.unk6 == 2 && jr.unk7C == 2);
    g_Player.x_pos.i.hi = 200;
    g_Player.y_pos.i.hi = 100;
    func_80070A38(&jr);
    assert(g_Player.x_pos.i.hi == 197 && g_Player.y_pos.i.hi == 102 && jr.unk6 == 2 && jr.unk7C == 1);
    g_Player.x_pos.i.hi = 150;
    g_Player.y_pos.i.hi = 100;
    func_80070A38(&jr);
    assert(g_Player.x_pos.i.hi == 153 && g_Player.y_pos.i.hi == 102 && jr.unk6 == 3 && jr.ext.main_56.vortex_result == 2);
    jr.unk6 = 2;
    g_Player.x_pos.i.hi = 300;
    g_Player.y_pos.i.hi = 300;
    func_80070A38(&jr);
    assert(jr.unk6 == 3 && jr.unk7C == 0 && jr.ext.main_56.vortex_result == 1 && visual_objects[0].active == 0);
}
#endif
static void jr_ambush_exit(void)
{
    jr_reset(1, 5, 0, 0);
    jr.ext.main_56.flags = 0xFF;
    jr.on_screen = 1;
    func_800710D4(&jr);
    assert(jr.unk7 == 1 && jr.unk6 == 0 && jr.ext.main_56.flags == 0xFC && jr.contact_damage == 9 && jr.y_speed == FIXED(9));
    assert(jr.attack_box == &jet_stingray_ambush_attack_box && jr.hurt_box == &jet_stingray_ambush_hurt_box && jr.unk17 == 7);
    jr.on_screen = 0;
    func_800710D4(&jr);
    assert(jr.unk6 == 1 && jr.unk7 == 0 && jr.unk7C == 0x3C);
}
static void jr_ambush_surface(void)
{
    jr_reset(1, 5, 3, 0);
    jr.unk7C = 100;
    jr.y_pos.i.hi = 0x130;
    func_800710D4(&jr);
    assert(jr.unk7C == 99 && jr.ext.main_56.flags == 0 && visual_objects[0].active == 0);
    state_terrain(0x10);
    func_800710D4(&jr);
    assert(jr.ext.main_56.flags == 1 && visual_objects[3].active == 0x41 && visual_objects[4].active == 0);
    assert(visual_objects[0].x_pos.i.hi == 181 && visual_objects[0].y_pos.i.hi == 0x128 && visual_objects[3].unk2 == 1);
    state_terrain(0x38);
    func_800710D4(&jr);
    assert(visual_objects[4].active == 0);
    jr.ext.main_56.flags = 0;
    jr.y_pos.i.hi = 0x120;
    func_800710D4(&jr);
    assert(jr.ext.main_56.flags == 0 && visual_objects[4].active == 0);
    state_terrain(0x24);
    func_800710D4(&jr);
    assert(jr.ext.main_56.flags == 2 && visual_objects[4].unk2 == 2);
    func_800710D4(&jr);
    assert(visual_objects[5].active == 0);
}
static void jr_ambush_drop_rise_return(void)
{
    jr_reset(1, 5, 1, 0);
    jr.unk7C = 2;
    jet_stingray_ambush_drop(&jr);
    assert(jr.unk7 == 0 && jr.unk7C == 1);
    jr.unk7 = 1;
    jet_stingray_ambush_drop(&jr);
    assert(jr.unk7 == 1);
    jr.on_screen = 1;
    jet_stingray_ambush_drop(&jr);
    assert(jr.unk7 == 2);
    jet_stingray_ambush_drop(&jr);
    assert(jr.unk7 == 2);
    jr.on_screen = 0;
    jet_stingray_ambush_drop(&jr);
    assert(jr.unk6 == 2 && jr.unk7 == 0 && jr.unk7C == 0x28);
    jr.unk7C = 2;
    jet_stingray_ambush_rise(&jr);
    assert(jr.unk7 == 0 && jr.unk7C == 1);
    jr.unk7 = 1;
    jet_stingray_ambush_rise(&jr);
    assert(jr.unk7 == 1);
    jr.on_screen = 1;
    jet_stingray_ambush_rise(&jr);
    assert(jr.unk7 == 2);
    jet_stingray_ambush_rise(&jr);
    assert(jr.unk7 == 2);
    jr.on_screen = 0;
    jet_stingray_ambush_rise(&jr);
    assert(jr.unk6 == 3 && jr.unk7 == 0 && jr.unk7C == 0x5A);
    jr.unk7C = 2;
    jet_stingray_ambush_return(&jr);
    assert(jr.unk7C == 1 && jr.unk5 == 5);
    background_objects[0].unk1E = 0x100;
    background_objects[0].y_pos.i.hi = 0x200;
    jet_stingray_ambush_return(&jr);
    assert(jr.unk5 == 2 && jr.x_pos.i.hi == 0x220 && jr.y_pos.i.hi == 0x1B0);
    jr.unk5 = 5;
    jr.unk7C = 1;
    jr.x_pos.i.hi = 0x19F;
    background_objects[0].x_pos.i.hi = 0x100;
    jet_stingray_ambush_return(&jr);
    assert(jr.unk5 == 2 && jr.x_pos.i.hi == 0x140);
}
static void jr_dash(void)
{
    jr_reset(1, 6, 0, 0);
    jr.x_speed = 0x10000;
    jet_stingray_dash(&jr);
    assert(jr.unk7 == 1 && jr.unk6 == 0 && jr.contact_damage == 9 && jr.x_speed == 0 && jr.unk17 == 5);
    jr_step(5, 0, 0);
    jet_stingray_dash(&jr);
    assert(jr.unk6 == 1 && jr.unk7 == 0 && jr.unk7C == 0x14);
    jr.unk7C = 2;
    jet_stingray_dash(&jr);
    assert(jr.unk7C == 1 && jr.unk7 == 0);
    jet_stingray_dash(&jr);
    assert(jr.unk7 == 1 && jr.x_speed == FIXED(-6) && jr.attack_box == &jet_stingray_dash_attack_box && jr.hurt_box == &jet_stingray_dash_hurt_box);
    assert(jr.unk17 == 6 && jr.x_pos.i.hi == 154);
    jr.unk7 = 0;
    jr.unk7C = 1;
    jr.unk15 = PLAYER_FACING_RIGHT;
    jet_stingray_dash(&jr);
    assert(jr.x_speed == FIXED(6));
    jr.on_screen = 1;
    jet_stingray_dash(&jr);
    assert(jr.unk6 == 1);
    jr.on_screen = 0;
    background_objects[0].unk22 = 0x100;
    jet_stingray_dash(&jr);
    assert(jr.unk6 == 2 && jr.unk7 == 0 && jr.unk7C == 0x78 && jr.x_speed == 0 && jr.y_pos.i.hi == 0xB0);
}
static void jr_dash_return(void)
{
    jr_reset(1, 6, 2, 0);
    jr.unk7C = 2;
    background_objects[0].unk1E = 0x100;
    background_objects[0].x_pos.i.hi = 161;
    background_objects[0].y_pos.i.hi = 0x200;
    jet_stingray_dash(&jr);
    assert(jr.unk7C == 1 && jr.unk5 == 6);
    jet_stingray_dash(&jr);
    assert(jr.unk5 == 2 && jr.unk6 == 0 && jr.x_pos.i.hi == 0x140 && jr.y_pos.i.hi == 0x1B0);
    jr.unk5 = 6;
    jr.unk6 = 2;
    jr.unk7C = 1;
    jr.x_pos.i.hi = 161;
    jet_stingray_dash(&jr);
    assert(jr.x_pos.i.hi == 0x220);
}
static void jr_leap(void)
{
    jr_reset(1, 7, 0, 0);
    jr.ext.main_56.flags = 3;
    jet_stingray_leap(&jr);
    assert(jr.unk6 == 1 && jr.contact_damage == 7 && jr.attack_box == &jet_stingray_leap_attack_box && jr.hurt_box == jet_stingray_leap_hurt_boxes);
    assert(jr.x_accel == 0 && jr.ext.main_56.flags == 1 && jr.unk17 == 4);
    assert(jr.x_pos.i.hi == 155 && jr.y_pos.val == FIXED(129.5) && jr.y_speed == FIXED(-9.5) + FIXED(0.2578125));
    jr.unk6 = 0;
    jr.unk15 = PLAYER_FACING_RIGHT;
    state_terrain(0x24);
    jet_stingray_leap(&jr);
    assert(jr.x_speed == 0x50000 && jr.ext.main_56.flags == 3 && visual_objects[0].id == 0x17 && visual_objects[0].unk2 == 2);
    jet_stingray_leap(&jr);
    assert(jr.unk6 == 1 && visual_objects[1].active == 0);
    jr.y_speed = 1;
    jet_stingray_leap(&jr);
    assert(jr.unk6 == 2 && jr.y_speed == FIXED(0.8125) && jr.gravity == -FIXED(0.8125));
    assert(jr.ext.main_56.flags == 3 && visual_objects[1].unk2 == 2);
    jr.on_screen = 1;
    jet_stingray_leap(&jr);
    assert(jr.unk6 == 2 && jr.unk5 == 7);
    jr.on_screen = 0;
    background_objects[0].unk1E = 0x100;
    background_objects[0].x_pos.i.hi = 0x400;
    background_objects[0].y_pos.i.hi = 0x200;
    jet_stingray_leap(&jr);
    assert(jr.unk5 == 2 && jr.unk6 == 0 && jr.x_pos.i.hi == 0x140 + 5 && jr.y_pos.i.hi < 0x1B0);
    jr.unk5 = 7;
    jr.unk6 = 2;
    background_objects[0].x_pos.i.hi = 0;
    jet_stingray_leap(&jr);
    assert(jr.unk5 == 2 && jr.x_pos.i.hi == 0x220 + 5);
}
static void jr_missiles(void)
{
    jr_reset(1, 8, 0, 0);
    jet_stingray_missiles(&jr);
    assert(jr.unk7 == 1 && jr.unk7C == 0x31);
    jr.unk7C = 1;
    jet_stingray_missiles(&jr);
    assert(jr.unk7 == 2 && jr.unk7E == 3 && jr.unk17 == 9);
    jr_step(5, 0, 1);
    jet_stingray_missiles(&jr);
    assert(jr.unk6 == 0 && shot_objects[0].active == 0);
    jr_step(5, 2, 1);
    jet_stingray_missiles(&jr);
    assert(jr.unk6 == 1 && jr.unk7C == 0x14 && jr.animation_step.fields.event == 0);
    jr.unk5 = 9;
    jr.unk6 = 0;
    jr.unk7 = 1;
    jr.unk7C = 1;
    jet_stingray_missiles_wide(&jr);
    assert(jr.unk7E == 4 && jr.unk7 == 2);
}
static void jr_missiles_repeat_finish(void)
{
    jr_reset(1, 8, 1, 0);
    jr.unk7C = 1;
    jr.unk7E = 1;
    jet_stingray_missiles(&jr);
    assert(jr.unk7C == 0 && jr.unk6 == 1);
    jet_stingray_missiles(&jr);
    assert(jr.unk6 == 0 && jr.unk7E == 0);
    jr.unk6 = 1;
    jr.unk7 = 3;
    jet_stingray_missiles(&jr);
    assert(jr.unk6 == 2 && jr.unk7 == 0 && jr.unk17 == 0xA);
    jr.unk7C = 3;
    jr_step(5, 0, 1);
    jet_stingray_missiles(&jr);
    assert(jr.unk7 == 0 && jr.unk7C == 2);
    jr_step(5, 0, 0);
    jet_stingray_missiles(&jr);
    assert(jr.unk7 == 1 && jr.unk7C == 0x27 && jr.unk17 == 1 && jr.animation_cursor == (const u8*)jet_stingray_animations[1] + 8);
    jr.unk7C = 1;
    jet_stingray_missiles(&jr);
    assert(jr.unk5 == 2 && jr.unk6 == 1 && jr.unk7 == 0);
}
static void jr_stagger(void)
{
    jr_reset(3, 1, 0, 0);
    jr.unk42 = 0x8123;
    jet_stingray_stagger(&jr);
    assert(jr.collision_data == D_801060F0 && jr.unk42 == 0x123 && jr.unk6 == 1 && jr.unk17 == 0x16);
    jr_step(5, 0, 1);
    jet_stingray_stagger(&jr);
    assert(jr.unk7 == 0);
    jr_step(5, 0, 0);
    jet_stingray_stagger(&jr);
    assert(jr.unk7 == 1 && jr.unk7C == 0x78);
    jr.unk7C = 2;
    jet_stingray_stagger(&jr);
    assert(jr.unk7C == 1 && jr.unk6 == 1);
    jet_stingray_stagger(&jr);
    assert(jr.unk6 == 2 && jr.unk7 == 0 && jr.unk7C == 0xA && jr.ext.main_56.unk89.value == 5);
    jr.unk7C = 2;
    jet_stingray_stagger(&jr);
    assert(jr.unk7C == 1 && jr.x_pos.i.hi == 165 && jr.ext.main_56.unk89.signed_value == -5);
    jet_stingray_stagger(&jr);
    assert(jr.unk6 == 3 && jr.unk17 == 0x17 && misc_objects[5].active == 0x41 && misc_objects[5].id == 3 && misc_objects[6].active == 0);
    jr_step(5, 0, 1);
    jet_stingray_stagger(&jr);
    assert(jr.unk6 == 3);
    jr_step(5, 0, 0);
    jr.x_speed = 0x10000;
    jet_stingray_stagger(&jr);
    assert(jr.unk6 == 4 && jr.y_speed == FIXED(8) && jr.x_speed == 0 && jr.unk17 == 7);
    jr.on_screen = 1;
    jet_stingray_stagger(&jr);
    assert(jr.state == 3 && jr.y_pos.i.hi == 112);
    jr.on_screen = 0;
    jet_stingray_stagger(&jr);
    assert(jr.state == 1 && jr.unk5 == 2 && jr.unk6 == 0 && jr.unk7 == 0 && jr.collision_data == D_801079F8);
}
static void jr_death_finish_stage(void)
{
    jr_reset(2, 2, 0, 0);
    effect_objects[0].active = 1;
    effect_objects[0].unk7 = 1;
    jr.ext.main_56.object.effect = &effect_objects[0];
    jr.on_screen = 1;
    jet_stingray_death(&jr);
    assert(jr.unk5 == 2 && jr.on_screen == 0 && jr.unk42 == 0);
    effect_objects[0].unk7 = 0;
    jet_stingray_death(&jr);
    assert(jr.unk42 == 0x8000 && jr.unk7E == 5 && jr.on_screen == C_TEST_VISIBLE(jr.unk16));
    jr.unk7E = 2;
    jet_stingray_death(&jr);
    assert(jr.unk42 == 0x8000 && jr.unk7E == 1);
    effect_objects[0].active = 0;
    engine_obj.stage = 5;
    engine_obj.checkpoint = 1;
    engine_obj.unkF = 0;
    jet_stingray_death(&jr);
    assert(jr.active == 0 && engine_obj.unkF == 0x10 && engine_obj.checkpoint == 1);
}
static void (*const jr_cases[])(void) = {
    jr_intro_warning,
    jr_intro_emerge,
    jr_intro_rise,
    jr_intro_pose,
    jr_intro_fill_health,
    jr_intro_finish,
    jr_fight_unhit,
    jr_fight_lethal,
    jr_fight_x_staggers,
    jr_fight_x_hit_while_flashing,
    jr_fight_x_immune,
    jr_fight_zero_ignored,
    jr_swim_splash,
    jr_swim_targets,
    jr_swim_next,
    jr_land,
    jr_vortex,
#ifndef VERSION_DEMO
    jr_vortex_pull,
#endif
    jr_ambush_exit,
    jr_ambush_surface,
    jr_ambush_drop_rise_return,
    jr_dash,
    jr_dash_return,
    jr_leap,
    jr_missiles,
    jr_missiles_repeat_finish,
    jr_stagger,
    jr_death_finish_stage,
};
static u32 jr_run(u32 row)
{
    jr_cases[row]();
    return 1;
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_800799BC_demo(struct MainObj* self);
void func_80070514(struct MainObj* self);
void func_80071740(struct MainObj* self);
void func_8007A38C_demo(struct MainObj* self);
void func_8007A48C_demo(struct MainObj* self);
void func_8007A94C_demo(struct MainObj* self);
void jet_stingray_ambush_drop(struct MainObj* self);
void jet_stingray_ambush_exit(struct MainObj* self);
void jet_stingray_ambush_return(struct MainObj* self);
void jet_stingray_ambush_rise(struct MainObj* self);
void jet_stingray_dash_return(struct MainObj* self);
void jet_stingray_dash_start(struct MainObj* self);
void jet_stingray_land(struct MainObj* self);
void jet_stingray_leap_return(struct MainObj* self);
void jet_stingray_stagger_wait(struct MainObj* self);
void jet_stingray_swim_next(struct MainObj* self);
void jet_stingray_vortex_spawn(struct MainObj* self);
void jet_stingray_vortex_start(struct MainObj* self);
#define RIGHT PO(unk15, PLAYER_FACING_RIGHT)
#define LEFT PO(unk15, 0)
#define LEFT_OF_SCREEN PO(x_pos.i.hi, -0x100)
#define RIGHT_OF_SCREEN PO(x_pos.i.hi, 0x7F00)
static const struct ProtoPoke jet_stingray_base[] = {
    PO(id, 0x38),
    PO(x_pos.i.hi, 0x80),
    PO(y_pos.i.hi, 0x60),
    PP(x_pos.i.hi, 0x90),
    PP(y_pos.i.hi, 0x80),
};
static const struct ProtoObjectRow proto_stingray_rows[] = {
    { PP_CALL(func_80071740), { PO(unk7, 0), PO(unk5, 9), PO_STEP(2, 1, 1) } },
    { PP_CALL(func_80071740), { PO(unk7, 0), PO(unk5, 8), PO_STEP(2, 0, 1) } },
    { PP_CALL(func_80071740), { PO(unk7, 1), PO(unk5, 8), PO_STEP(2, 1, 1) } },
    { PP_CALL(func_80071740), { PO(unk7, 1), PO_STEP(2, 2, 1) } },
    { PP_CALL(func_80070514), { PO(x_pos.i.hi, 0x20), PO(y_pos.i.hi, 0x60) } },
    { PP_CALL(func_80070514), { PO(x_pos.i.hi, 0x110), PO(y_pos.i.hi, 0x30) } },
    { PP_CALL(jet_stingray_vortex_start), { PO(unk7, 0), PO_STEP(2, 0, 0) } },
    { PP_CALL(jet_stingray_vortex_spawn), { PO(unk7C, 1) } },
    { PP_CALL(func_8007A38C_demo), { PP(x_pos.i.hi, 0x10), PO(unk7C, 2) } },
    { PP_CALL(func_8007A38C_demo), { PP(x_pos.i.hi, 0x100), PO(unk7C, 1) } },
    { PP_CALL(func_8007A48C_demo), { PO(unk7C, 2), PO(ext.main_56.vortex_result, 2) } },
    { PP_CALL(func_8007A48C_demo), { PO(unk7C, 3), PO(ext.main_56.vortex_result, 1) } },
    { PP_CALL(jet_stingray_land), { PO(unk6, 0), PO(collision_flags, 8) } },
    { PP_CALL(jet_stingray_land), { PO(unk6, 1), PO(collision_flags, 0) } },
    { PP_CALL(jet_stingray_land), { PO(unk6, 2), PO(unk7C, 1) } },
    { PP_CALL(jet_stingray_land), { PO(unk6, 3) } },
    { PP_CALL(jet_stingray_dash_start), { PO(unk7, 0), PO_STEP(2, 0, 0) } },
    { PP_CALL(func_8007A94C_demo), { PO(unk7, 0), PO(unk7C, 2) } },
    { PP_CALL(func_8007A94C_demo), { PO(unk7, 0), PO(unk7C, 1), LEFT } },
    { PP_CALL(func_8007A94C_demo), { PO(unk7, 0), PO(unk7C, 1), RIGHT } },
    { PP_CALL(func_8007A94C_demo), { PO(unk7, 1), PO(on_screen, 0) } },
    { PP_CALL(jet_stingray_dash_return), { PO(unk7C, 1), LEFT_OF_SCREEN } },
    { PP_CALL(jet_stingray_dash_return), { PO(unk7C, 1), RIGHT_OF_SCREEN } },
    { PP_CALL(jet_stingray_ambush_drop), { PO(unk7, 0), PO(unk7C, 2) } },
    { PP_CALL(jet_stingray_ambush_drop), { PO(unk7, 0), PO(unk7C, 1) } },
    { PP_CALL(jet_stingray_ambush_drop), { PO(unk7, 1), PO(on_screen, 1) } },
    { PP_CALL(jet_stingray_ambush_drop), { PO(unk7, 2), PO(on_screen, 0) } },
    { PP_CALL(jet_stingray_ambush_rise), { PO(unk7, 0), PO(unk7C, 2) } },
    { PP_CALL(jet_stingray_ambush_rise), { PO(unk7, 0), PO(unk7C, 1) } },
    { PP_CALL(jet_stingray_ambush_rise), { PO(unk7, 1), PO(on_screen, 1) } },
    { PP_CALL(jet_stingray_ambush_rise), { PO(unk7, 2), PO(on_screen, 0) } },
    { PP_CALL(jet_stingray_ambush_exit), { PO(unk7, 0), PO(on_screen, 1) } },
    { PP_CALL(jet_stingray_ambush_exit), { PO(unk7, 1), PO(on_screen, 0) } },
    { PP_CALL(jet_stingray_ambush_return), { PO(unk7C, 1), LEFT_OF_SCREEN } },
    { PP_CALL(jet_stingray_ambush_return), { PO(unk7C, 1), RIGHT_OF_SCREEN } },
    { PP_CALL(jet_stingray_leap_return), { PO(on_screen, 0), LEFT_OF_SCREEN } },
    { PP_CALL(jet_stingray_leap_return), { PO(on_screen, 0), RIGHT_OF_SCREEN } },
    { PP_CALL(jet_stingray_stagger_wait), { PO(unk7, 0), PO_STEP(2, 0, 0) } },
    { PP_CALL(jet_stingray_stagger_wait), { PO(unk7, 1), PO(unk7C, 1), PO_STEP(2, 0, 1) } },
    { PP_CALL(jet_stingray_swim_next), { PO(unk7C, 2) } },
    { PP_CALL(jet_stingray_swim_next), { PO(unk7C, 0), PO_SEED(0) } },
    { PP_CALL(jet_stingray_swim_next), { PO(unk7C, 0), PO_SEED(1), PO(unk7E, 0x1FF) } },
};
static const u32 proto_stingray_expected[][8] = {
#include "main_56_jet_stingray_proto_expected.inc"
};
static void proto_stingray_setup(struct MainObj* self, u32 row)
{
    struct VisualObj* visual = &visual_objects[COUNT(visual_objects) - 1];
    u8* steps = (u8*)&main_objects[PO_SLOT - 1];
    if (proto_stingray_rows[row].routine == (void (*)(void))func_8007A48C_demo) {
        visual->active = self->unk7C == 1;
        self->ext.main_56.object.visual = visual;
        self->unk7C = 0;
    }
    if (self->unk7E >= 0x100) {
        steps[0] = (u8)self->unk7E;
        self->ext.main_56.pattern = steps;
        self->unk7E = 0;
    }
}
static u32 proto_stingray(u32 row)
{
    return proto_object_case(1, row, proto_stingray_rows, proto_stingray_expected, jet_stingray_base,
        COUNT(jet_stingray_base), func_800799BC_demo, proto_stingray_setup);
}
#define PROTO_STINGRAY_CASES COUNT(proto_stingray_rows)
#else
#define PROTO_STINGRAY_CASES 0
#endif

#ifdef VERSION_DEMO
void jet_stingray_intro_pose(struct MainObj*);
void jet_stingray_intro_fill_health(struct MainObj*);
void jet_stingray_death_finish(struct MainObj*);
static const struct ProtoObjectRow proto_stingray_intro_rows[] = {
    { PP_CALL(jet_stingray_intro_pose), { PO(unk6, 0), PO_STEP(2, 1, 1) } },
    { PP_CALL(jet_stingray_intro_pose), { PO(unk6, 0), PO_STEP(2, 0, 1) } },
    { PP_CALL(jet_stingray_intro_pose), { PO(unk6, 1), PO(unk7C, 0) } },
    { PP_CALL(jet_stingray_intro_fill_health), { PO_STEP(2, 0, 0), PO(hp, 0x10), PO(unk7C, 1) } },
    { PP_CALL(jet_stingray_intro_fill_health), { PO_STEP(2, 0, 0), PO(hp, 0x30) } },
    { PP_CALL(jet_stingray_death_finish), { PO(unk7C, 0) } },
    { PP_CALL(jet_stingray_death_finish), { PO(unk7C, 3) } },
    { PP_CALL(jet_stingray_death_finish), { PO(unk7C, 1), PO(unk7E, 0) } },
};
static const u32 proto_stingray_intro_expected[][8] = {
#include "main_56_jet_stingray_intro_proto_expected.inc"
};
static void proto_stingray_intro_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    void (*routine)(void) = proto_stingray_intro_rows[row].routine;
    if (routine == (void (*)(void))jet_stingray_intro_pose) {
        abc_object.unkC = (u8)self->unk7C;
        self->unk7C = 0;
    } else if (routine == (void (*)(void))jet_stingray_death_finish) {
        struct EffectObj* effect = &effect_objects[COUNT(effect_objects) - 1];
        memset(effect, 0, sizeof(*effect));
        effect->active = self->unk7C & 1;
        effect->unk7 = self->unk7C >> 1;
        self->ext.main_56.object.effect = effect;
        self->unk7C = 0;
    }
}
static u32 proto_stingray_intro_dialogue(u32 result)
{
    return proto_hash(result, &abc_object, sizeof(abc_object));
}
static u32 proto_stingray_intro(u32 row)
{
    u32 seen;
    proto_object_extra = proto_stingray_intro_dialogue;
    seen = proto_object_case_at(2, row, proto_stingray_intro_rows, proto_stingray_intro_expected, jet_stingray_base,
        COUNT(jet_stingray_base), (void (*)(void*))func_800799BC_demo,
        proto_stingray_intro_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_STINGRAY_INTRO_CASES COUNT(proto_stingray_intro_rows)

static const struct ProtoObjectRow proto_stingray_warning_rows[] = {
    { PP_CALL(jet_stingray_intro_warning), { PO(unk6, 0) } },
    { PP_CALL(jet_stingray_intro_warning), { PO(unk6, 1) } },
};
static const u32 proto_stingray_warning_expected[][8] = {
#include "main_56_jet_stingray_warning_proto_expected.inc"
};
static void proto_stingray_warning_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    struct EffectObj* effect = &effect_objects[COUNT(effect_objects) - 1];
    (void)row;
    if (self->unk6 == 1) {
        memset(effect, 0, sizeof(*effect));
        self->ext.main_56.object.effect = effect;
    }
}
static u32 proto_stingray_warning(u32 row)
{
    return proto_object_case_at(3, row, proto_stingray_warning_rows, proto_stingray_warning_expected,
        jet_stingray_base, COUNT(jet_stingray_base), (void (*)(void*))func_800799BC_demo,
        proto_stingray_warning_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
}
#define PROTO_STINGRAY_WARNING_CASES COUNT(proto_stingray_warning_rows)
#else
#define PROTO_STINGRAY_INTRO_CASES 0
#define PROTO_STINGRAY_WARNING_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
void func_80079B14_demo(struct MainObj* self);
void func_8007AB20_demo(struct MainObj* self);
void jet_stingray_leap_fall(struct MainObj* self);
void func_8007B028_demo(struct MainObj* self);
void func_8007B0A0_demo(struct MainObj* self);
void jet_stingray_stagger_return(struct MainObj* self);
#define JS_MOVING PO(x_speed, 0x10000), PO(y_speed, 0x20000)
static const struct ProtoObjectRow proto_stingray_steps_rows[] = {
    { PP_CALL(func_80079B14_demo), { PO(unk5, 1), PO_STEP(2, 0, 0) } },
    { PP_CALL(func_80079B14_demo), { PO(unk5, 1), PO_STEP(2, 0, 1) } },
    { PP_CALL(func_8007AB20_demo), { PO(unk6, 0), LEFT } },
    { PP_CALL(func_8007AB20_demo), { PO(unk6, 0), RIGHT } },
    { PP_CALL(jet_stingray_leap_fall), { PO(unk6, 1), PO(y_speed, 0x10000), PO(gravity, -0x4200) } },
    { PP_CALL(func_8007B028_demo), { PO(unk6, 1), PO(unk7C, 2), PO(ext.main_56.unk89.value, 5) } },
    { PP_CALL(func_8007B028_demo), { PO(unk6, 1), PO(unk7C, 1), PO(ext.main_56.unk89.value, 5) } },
    { PP_CALL(func_8007B0A0_demo), { PO(unk6, 2), PO_STEP(2, 0, 0), JS_MOVING } },
    { PP_CALL(func_8007B0A0_demo), { PO(unk6, 2), PO_STEP(2, 0, 1), JS_MOVING } },
    { PP_CALL(jet_stingray_stagger_return), { PO(state, 2), PO(unk6, 3), PO(unk7, 1), PO(on_screen, 0), JS_MOVING } },
};
#undef JS_MOVING
static const u32 proto_stingray_steps_expected[][8] = {
#include "main_56_jet_stingray_steps_proto_expected.inc"
};
static u32 proto_stingray_steps(u32 row)
{
    return proto_object_case_at(4, row, proto_stingray_steps_rows, proto_stingray_steps_expected, jet_stingray_base,
        COUNT(jet_stingray_base), (void (*)(void*))func_800799BC_demo, NULL,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}

void jet_stingray_death_explode(struct MainObj* self);
void func_80071D30(struct MainObj* self);
s32 jet_stingray_at_target(struct MainObj* self, s32 arg1, s32 arg2);
static s32 proto_stingray_at_target(struct MainObj* self)
{
    return jet_stingray_at_target(self, 0x40, 0x40);
}
#define JS_AT_TARGET 0x400
static const struct ProtoObjectRow proto_stingray_more_rows[] = {
    { PP_CHECK(proto_stingray_at_target), { PO(unk7E, JS_AT_TARGET) } },
    { PP_CALL(func_8007A38C_demo), { PO(unk6, 1), PO(unk7C, 0x10), PP(y_pos.i.hi, 0x50) } },
    { PP_CALL(func_80071740), { PO(unk7, 1), PO(unk5, 9), PO_STEP(2, 1, 1) } },
    { PP_CALL(func_80071D30), { PO(state, 1), PO(unk5, 2), PO(hp, 1) }, PO_HIT },
    { PP_CALL(jet_stingray_death_explode), { PO(unk7C, 1), PO(unk7E, 0), PO(ext.main_56.unk89.value, 0x20) } },
    { PP_CALL(jet_stingray_dash_start), { PO(unk7, 1), PO_STEP(2, 0, 0), PO(unk6, 1), PO(unk7C, 0) } },
};
static const u32 proto_stingray_more_expected[][8] = {
#include "main_56_jet_stingray_more_proto_expected.inc"
};
static void proto_stingray_more_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    (void)row;
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(effect_objects, 0, sizeof(effect_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    if (self->unk7E == JS_AT_TARGET) {
        self->x_pos.val = background_objects[self->bg_offset].x_pos.val + FIXED(0x40);
        self->y_pos.val = background_objects[self->bg_offset].y_pos.val + FIXED(0x40) - FIXED(1);
        self->unk7E = 0;
    }
}
#undef JS_AT_TARGET
static u32 proto_stingray_more(u32 row)
{
    return proto_object_case_at(5, row, proto_stingray_more_rows, proto_stingray_more_expected, jet_stingray_base,
        COUNT(jet_stingray_base), (void (*)(void*))func_800799BC_demo,
        proto_stingray_more_setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT,
        PO_MORE);
}
void func_8007B29C_demo(struct MainObj* self);
static const struct ProtoObjectRow proto_stingray_exec_rows[] = {
    { PP_CALL(func_8007B29C_demo), { PO(state, 2), PO(unk5, 0), PO(unk7C, 0), PO(unk7E, 0) } },
};
static const u32 proto_stingray_exec_expected[][8] = {
#include "main_56_jet_stingray_exec_proto_expected.inc"
};
static u32 proto_stingray_exec(u32 row)
{
    return proto_object_case_at(6, row, proto_stingray_exec_rows, proto_stingray_exec_expected, jet_stingray_base,
        COUNT(jet_stingray_base), (void (*)(void*))func_800799BC_demo, NULL,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
#define PROTO_STINGRAY_STEPS_CASES \
    (COUNT(proto_stingray_steps_rows) + COUNT(proto_stingray_more_rows) + COUNT(proto_stingray_exec_rows))
#else
#define PROTO_STINGRAY_STEPS_CASES 0
#endif
const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_jet_stingray", 0, 0, PROTO_STINGRAY_CASES, proto_stingray },
    { "proto_jet_stingray_intro", 0, 0, PROTO_STINGRAY_INTRO_CASES, proto_stingray_intro },
    { "proto_jet_stingray_warning", 0, 0, PROTO_STINGRAY_WARNING_CASES, proto_stingray_warning },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_jet_stingray_steps", 0, 0, COUNT(proto_stingray_steps_rows), proto_stingray_steps },
    { "proto_jet_stingray_more", 0, 0, COUNT(proto_stingray_more_rows), proto_stingray_more },
    { "proto_jet_stingray_exec", 0, 0, COUNT(proto_stingray_exec_rows), proto_stingray_exec },
#endif
    { "jet_stingray_states", 0, 0, COUNT(jet_stingray_states_cases), test_jet_stingray_states },
    { "stingray_damage_dispatch", NULL, stingray_damage_dispatch_cases_expected, COUNT(stingray_damage_dispatch_cases_expected), stingray_damage_dispatch_cases_row },
    { "stingray_vortex_visual_pool", NULL, stingray_vortex_visual_pool_cases_expected, COUNT(stingray_vortex_visual_pool_cases_expected), vortex_case },
    { "jet_stingray_ambush_return", 0, 0, 1, test_jet_stingray_ambush_return },
    { "jet_stingray_ambush_rise", 0, 0, 2, test_jet_stingray_ambush_rise },
    { "jet_stingray_intro_warning", 0, 0, 2, test_jet_stingray_intro_warning },
    { "pool_full", pool_full_cases, pool_full_cases_expected, COUNT(pool_full_cases), 0 },
    { "jet_stingray_ambush_drop_start", jet_stingray_ambush_drop_start_cases, jet_stingray_ambush_drop_start_cases_expected, COUNT(jet_stingray_ambush_drop_start_cases), 0 },
    { "jet_stingray_ambush_rise_start", jet_stingray_ambush_rise_start_cases, jet_stingray_ambush_rise_start_cases_expected, COUNT(jet_stingray_ambush_rise_start_cases), 0 },
#ifndef VERSION_DEMO
    { "jet_stingray_intro_warning_wait", jet_stingray_intro_warning_wait_cases, jet_stingray_intro_warning_wait_cases_expected, COUNT(jet_stingray_intro_warning_wait_cases), 0 },
#endif
    { "Jet_own_animation_event_narrow_wide_full_last_missile_slot", NULL, NULL, 24, missile },
#ifndef VERSION_DEMO
    { "real_boss_splash_full_visual_pool_and_last_slot_all_layers", NULL, NULL, 12, splash },
    { "own_Jet_vortex_water_debris_full_visual_pool_two_draws_all_layers", NULL, NULL, 48, vortex },
#endif
    { "jet_stingray_state_steps", NULL, NULL, COUNT(jr_cases), jr_run },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_STINGRAY_CASES + PROTO_STINGRAY_INTRO_CASES + PROTO_STINGRAY_WARNING_CASES + PROTO_STINGRAY_STEPS_CASES + COUNT(jet_stingray_states_cases) + COUNT(stingray_damage_dispatch_cases_expected) + COUNT(stingray_vortex_visual_pool_cases_expected) + 1 + 2 + 2 + COUNT(pool_full_cases) + COUNT(jet_stingray_ambush_drop_start_cases) + COUNT(jet_stingray_ambush_rise_start_cases) + WARNING_WAIT_CASES + 24 + SPLASH_VORTEX_CASES + COUNT(jr_cases);

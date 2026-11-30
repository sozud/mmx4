#include "test_runtime.h"
#include "main/quads/quad_09_aiming_laser_beam.h"
#include "main/visuals/visual_18_aiming_laser_scope.h"
#include "main/weapons/weapon_01_lightning_web.h"
#include "main/weapons/weapon_02_frost_tower.h"
#include "main/weapons/weapon_06_aiming_laser_charged.h"
#include "main/weapons/weapon_07_double_cyclone.h"
#include "main/player_weapon.h"
#include "main/sprite_animations.h"
#include "main/player_animations.h"
#include "main/55C4.h"
void func_800963E8(struct WeaponObj*, struct PlayerObj*);
extern struct Unk_unk68 aiming_laser_charged_box[];
extern u32* D_80137E08;
extern u8* D_80141EE8[6];

#ifndef VERSION_DEMO
static u32 lock_case(u32 mode, u32 observation)
{
    struct WeaponObj obj, expected_weapon, before_weapons[16];
    struct PlayerObj player;
    struct MainObj target, before_target, occupied[3];
    struct MainObj* before_slots[3];
    struct Unk_unk68 box = { 0, 0, 4, 4 };
    s32 result;
    u32 i, j;
    memset(&obj, 0, sizeof(obj));
    memset(&player, 0, sizeof(player));
    memset(&target, 0, sizeof(target));
    memset(occupied, 0, sizeof(occupied));
    memset(&g_Player, 0, sizeof(g_Player));
    g_Player.bg_offset = -1;
    D_8013E198[0] = -1;
    memset(weapon_objects, 0, sizeof(weapon_objects));
    for (i = 0; i < COUNT(weapon_objects); i++)
        weapon_objects[i].active = 1;
    if (mode == 6)
        weapon_objects[5].active = 0;
    memcpy(before_weapons, weapon_objects, sizeof(before_weapons));
    obj.active = 1;
    obj.id = 6;
    obj.bg_offset = -1;
    obj.on_screen = 1;
    obj.x_pos.val = target.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = target.y_pos.val = 100 * 65536 + 0x2468;
    obj.unk50 = &box;
    target.active = mode == 8 ? 5 : 1;
    target.hp = mode == 3 ? 0 : 16;
    target.unk7A = mode == 2;
    target.hurt_box = &box;
    player.special_shot_count = 3;
    if (mode == 7)
        player.weapon_06_slots[0] = &target;
    if (mode == 9)
        target.x_pos.val += 0x400000;
    if (mode < 2)
        player.weapon_06_slots[mode + 1] = &target;
    if (mode == 4 || mode == 6) {
        player.weapon_06_slots[0] = &occupied[0];
        player.weapon_06_slots[1] = &occupied[1];
        if (mode == 4)
            player.weapon_06_slots[2] = &occupied[2];
    }
    for (i = 0; i < 3; i++)
        before_slots[i] = player.weapon_06_slots[i];
    before_target = target;
    result = aiming_laser_try_lock_on(&obj, &player, &target);
    assert(D_8013E198[0] == -1);

    assert(box.unk0 == 0 && box.unk1 == 0 && box.unk2 == 4 && box.unk3 == 4);
    assert(obj.active == 1 && obj.id == 6 && obj.bg_offset == -1);
    assert(obj.x_pos.val == 100 * 65536 + 0x1234 && obj.y_pos.val == 100 * 65536 + 0x2468);
    assert(obj.unk50 == (mode == 5 || mode == 6 ? NULL : &box));
    for (i = 0; i < sizeof(target); i++)
        assert(((u8*)&target)[i] == ((u8*)&before_target)[i]);
    for (i = 0; i < 3; i++)
        assert(player.weapon_06_slots[i] == (mode == 6 && i == 2 ? &target : before_slots[i]));
    assert(g_Player.bg_offset == -1);
    for (i = 0; i < COUNT(weapon_objects); i++) {
        expected_weapon = before_weapons[i];
        if (mode == 6 && i == 5) {
            expected_weapon.active = 1;
            expected_weapon.id = 6;
            expected_weapon.unk2 = 2;
            expected_weapon.bg_offset = -1;
            expected_weapon.owner = PLAYER_OBJECT(&target);
        }
        for (j = 0; j < sizeof(expected_weapon); j++)
            assert(((u8*)&weapon_objects[i])[j] == ((u8*)&expected_weapon)[j]);
    }
    if (observation == 0)
        return (u32)result;
    if (observation == 1)
        return (u8)player.special_shot_count | ((u32)(u8)obj.on_screen << 8);
    return (u8)weapon_objects[5].active | ((u32)(u8)weapon_objects[5].id << 8) | ((u32)(u8)weapon_objects[5].unk2 << 16) | ((u32)(u8)weapon_objects[5].bg_offset << 24);
}
#define OBSERVE(mode, field)                                 \
    static u32 aiming_lock_slots_lock_##mode##_##field(void) \
    {                                                        \
        return lock_case(mode, field);                       \
    }
#define MODE(mode) OBSERVE(mode, 0) OBSERVE(mode, 1) OBSERVE(mode, 2)
MODE(0)
MODE(1)
MODE(2)
MODE(3)
MODE(4)
MODE(5)
MODE(6)
OBSERVE(7, 0)
OBSERVE(8, 0)
OBSERVE(9, 0)
#define ENTRY(mode, field) aiming_lock_slots_lock_##mode##_##field,
#define ENTRIES(mode) ENTRY(mode, 0) ENTRY(mode, 1) ENTRY(mode, 2)
static const CTestCase aiming_lock_slots_cases[]
    = { ENTRIES(0) ENTRIES(1) ENTRIES(2) ENTRIES(3) ENTRIES(4) ENTRIES(5) ENTRIES(6) ENTRY(7, 0) ENTRY(8, 0) ENTRY(9, 0) };
static const u32 aiming_lock_slots_cases_expected[] = { 0x0u, 0x103u, 0x1u, 0x0u, 0x103u, 0x1u, 0x0u, 0x103u, 0x1u, 0x0u, 0x103u, 0x1u, 0x0u, 0x103u, 0x1u, 0x1u, 0x103u, 0x1u, 0x1u, 0x104u, 0xFF020601u, 0x0u, 0x0u, 0x0u };
#define LOCK_SLOT_CASES COUNT(aiming_lock_slots_cases)
#else
#define LOCK_SLOT_CASES 0
#endif
#undef OBSERVE
#undef MODE
#undef ENTRY
#undef ENTRIES

static u32 aiming_marker_dispatch_keyframe = C_TEST_STEP(0x2A010102u);
static s32 gfx_archive[16], sprite_archive[32];
static struct Unk_unk68 aiming_marker_dispatch_sentinel = { 0, 0, 4, 4 };

static u32 marker_case(u32 mode, u32 observation)
{
    struct WeaponObj obj;
    struct MainObj owner, before_owner;
    struct PlayerObj expected_player;
    struct QuadObj before_quads[32], expected_quad;
    u32 i, j, actual;
    memset(&obj, 0, sizeof(obj));
    memset(&owner, 0, sizeof(owner));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(g_QuadObjects, 0, sizeof(g_QuadObjects));
    for (i = 0; i < COUNT(g_QuadObjects); i++)
        g_QuadObjects[i].active = 1;
    g_QuadObjects[7].active = 0;
    memcpy(before_quads, g_QuadObjects, sizeof(before_quads));
    for (i = 0; i < COUNT(gfx_archive); i++)
        gfx_archive[i] = 0x11223344;
    for (i = 0; i < COUNT(sprite_archive); i++)
        sprite_archive[i] = 0x55667788;
    gfx_archive[7] = 32;
    sprite_archive[15] = 64;
    TEST_PLAYER_GFX = (u8*)gfx_archive;
    TEST_SPRITE_FRAMES = (u8*)sprite_archive;
    owner.active = 1;
    owner.hp = 16;
    owner.x_pos.val = 300 * 65536 + 0x1234;
    owner.y_pos.val = 400 * 65536 + 0x2468;
    before_owner = owner;
    g_Player.weapon = 6;
    g_Player.hp = 16;
    g_Player.bg_offset = -1;
    g_Player.special_shot_count = 6;
    g_Player.weapon_06_slots[1] = &owner;
    g_Player.shot_fired = mode == 1;
    g_Player.shot_type = 6;
    expected_player = g_Player;
    if (mode == 3) {
        expected_player.special_shot_count = 5;
        expected_player.weapon_06_slots[1] = NULL;
    }
    obj.active = 1;
    obj.id = 6;
    obj.state = mode;
    obj.unk2 = 1;
    obj.on_screen = 1;
    obj.bg_offset = -1;
    obj.owner = PLAYER_OBJECT(&owner);
    obj.unk50 = &aiming_marker_dispatch_sentinel;
    obj.unk64 = 9;
    obj.ext.weapon_6.direction = 8;
    obj.ext.weapon_6.lifetime = mode == 2 ? 0 : 7;
    obj.ext.weapon_6.timer = 6;
    obj.animation_cursor = &aiming_marker_dispatch_keyframe;
    obj.animation_step.packed = aiming_marker_dispatch_keyframe;
    func_800961B0(&obj);
    assert(obj.owner == PLAYER_OBJECT(&owner) && obj.bg_offset == -1);
    assert(obj.x_pos.val == owner.x_pos.val && obj.y_pos.val == owner.y_pos.val);
    assert(obj.unk50 == (mode == 0 ? (void*)&aiming_marker_dispatch_sentinel : mode == 1 ? (void*)aiming_laser_marker_box
                                                                                         : NULL));
    if (mode == 0) {
        assert(obj.unk38 == (u8*)&gfx_archive[8] && obj.unk3C == (u8*)&sprite_archive[16]);
        assert(obj.animation_table == D_8011C0E4 && obj.animation_cursor == D_8011C0E4[2]);
        assert(obj.unk17 == 2 && obj.previous_animation_index == 0xFF);
    } else {
        assert(obj.unk38 == NULL && obj.unk3C == NULL && obj.animation_cursor == &aiming_marker_dispatch_keyframe);
    }
    for (i = 0; i < sizeof(owner); i++)
        assert(((u8*)&owner)[i] == ((u8*)&before_owner)[i]);
    for (i = 0; i < sizeof(g_Player); i++)
        assert(((u8*)&g_Player)[i] == ((u8*)&expected_player)[i]);
    for (i = 0; i < COUNT(g_QuadObjects); i++) {
        expected_quad = before_quads[i];
        if (mode == 1 && i == 7) {
            expected_quad.active = 1;
            expected_quad.id = 9;
            expected_quad.unk2 = 1;
            expected_quad.unk5C = PLAYER_OBJECT(&owner);
        }
        for (j = 0; j < sizeof(expected_quad); j++)
            assert(((u8*)&g_QuadObjects[i])[j] == ((u8*)&expected_quad)[j]);
    }
    for (i = 0; i < COUNT(gfx_archive); i++)
        assert(gfx_archive[i] == (i == 7 ? 32 : 0x11223344));
    for (i = 0; i < COUNT(sprite_archive); i++)
        assert(sprite_archive[i] == (i == 15 ? 64 : 0x55667788));
    assert(aiming_marker_dispatch_keyframe == C_TEST_STEP(0x2A010102u) && aiming_marker_dispatch_sentinel.unk2 == 4 && aiming_marker_dispatch_sentinel.unk3 == 4);
    if (observation == 0)
        return (u8)obj.active | ((u32)(u8)obj.id << 8) | ((u32)(u8)obj.state << 16) | ((u32)(u8)obj.on_screen << 24);
    if (observation == 1)
        return obj.ext.weapon_6.lifetime | ((u32)obj.ext.weapon_6.timer << 8) | ((u32)(u8)obj.unk64 << 16);
    if (observation == 2)
        return C_TEST_STEP(obj.animation_step.packed);
    actual = (u8)g_Player.special_shot_count | ((u32)(u8)g_QuadObjects[7].active << 8) | ((u32)(u8)g_QuadObjects[7].id << 16) | ((u32)(u8)g_QuadObjects[7].unk2 << 24);
    return actual;
}
#define OBSERVE(mode, field)                                        \
    static u32 aiming_marker_dispatch_marker_##mode##_##field(void) \
    {                                                               \
        return marker_case(mode, field);                            \
    }
#define MODE(mode) OBSERVE(mode, 0) OBSERVE(mode, 1) OBSERVE(mode, 2) OBSERVE(mode, 3)
MODE(0)
MODE(1)
MODE(2)
MODE(3)
#define ENTRY(mode, field) aiming_marker_dispatch_marker_##mode##_##field,
#define ENTRIES(mode) ENTRY(mode, 0) ENTRY(mode, 1) ENTRY(mode, 2) ENTRY(mode, 3)
static const CTestCase aiming_marker_dispatch_cases[]
    = { ENTRIES(0) ENTRIES(1) ENTRIES(2) ENTRIES(3) };
static const u32 aiming_marker_dispatch_cases_expected[] = { 0x10601u, 0x90607u, 0x8010001u, 0x6u, 0x20601u, 0x1063Cu, 0x2A010101u, 0x1090106u, 0x30601u, 0x90600u, 0x2A010101u, 0x6u, 0x0u, 0x90607u, 0x2A010102u, 0x5u };
#undef OBSERVE
#undef MODE
#undef ENTRY
#undef ENTRIES

static u32 aiming_reticle_hiding_keyframe = C_TEST_STEP(0x2A010102u);
static struct Unk_unk68 box = { -20, -20, 40, 40 };

static u32 reticle_case(u32 mode, u32 observation)
{
    struct WeaponObj obj;
    struct PlayerObj player, before_player;
    u32 i;
    s8 threshold = player_weapon_energy.charge.initial_thresholds[0];
    assert(threshold > 0);
    memset(&obj, 0, sizeof(obj));
    memset(&player, 0, sizeof(player));
    memset(main_objects, 0, sizeof(main_objects));
    obj.active = 1;
    obj.id = 6;
    obj.unk2 = 3;
    obj.state = 1;
    obj.on_screen = 1;
    obj.bg_offset = -1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 100 * 65536 + 0x2468;
    obj.ext.weapon_6.direction = 8;
    obj.unk50 = &box;
    obj.animation_cursor = &aiming_reticle_hiding_keyframe;
    obj.animation_step.packed = aiming_reticle_hiding_keyframe;
    player.unk15 = PLAYER_FACING_RIGHT;
    player.x_pos.val = 100 * 65536 + 0x5678;
    player.y_pos.val = 100 * 65536 + 0x6789;
    player.weapon_energy[6] = mode == 0 ? threshold - 1 : threshold;
    player.special_shot_count = mode == 2 ? 3 : 0;
    player.hurt_phase = mode == 3 ? 1 : 0;
    before_player = player;
    func_800963E8(&obj, &player);
    assert(obj.active == 1 && obj.id == 6 && obj.state == 1 && obj.unk2 == 3);
    assert(obj.bg_offset == -1 && obj.animation_cursor == &aiming_reticle_hiding_keyframe);
    assert(obj.unk50 == (mode == 1 ? NULL : &box));
    assert(aiming_reticle_hiding_keyframe == C_TEST_STEP(0x2A010102u));
    assert(box.unk0 == -20 && box.unk1 == -20 && box.unk2 == 40 && box.unk3 == 40);
    for (i = 0; i < sizeof(player); i++)
        assert(((u8*)&player)[i] == ((u8*)&before_player)[i]);
    assert(((unsigned long)main_objects & 3) == 0 && sizeof(main_objects) % 4 == 0);
    for (i = 0; i < sizeof(main_objects) / 4; i++)
        assert(((u32*)main_objects)[i] == 0);
    if (mode != 1) {
        assert(obj.x_pos.val == 100 * 65536 + 0x1234 && obj.y_pos.val == 100 * 65536 + 0x2468);
        assert(obj.on_screen == 0 && obj.animation_step.packed == aiming_reticle_hiding_keyframe);
    }
    if (observation == 0)
        return (u8)obj.on_screen | ((u32)obj.ext.weapon_6.direction << 8) | ((u32)obj.ext.weapon_6.adjusted_direction << 16) | ((u32)C_TEST_PSX_FACING(obj.unk15) << 24);
    if (observation == 1)
        return (u32)obj.x_pos.val;
    if (observation == 2)
        return (u32)obj.y_pos.val;
    if (observation == 3)
        return (u32)obj.x_vel.val;
    if (observation == 4)
        return (u32)obj.y_vel.val;
    return C_TEST_STEP(obj.animation_step.packed);
}
#define OBSERVE(mode, field)                                        \
    static u32 aiming_reticle_hiding_reticle_##mode##_##field(void) \
    {                                                               \
        return reticle_case(mode, field);                           \
    }
#define MODE(mode) OBSERVE(mode, 0) OBSERVE(mode, 1) OBSERVE(mode, 2) \
    OBSERVE(mode, 3) OBSERVE(mode, 4) OBSERVE(mode, 5)
MODE(0)
MODE(1)
MODE(2)
MODE(3)
#define ENTRY(mode, field) aiming_reticle_hiding_reticle_##mode##_##field,
#define ENTRIES(mode) ENTRY(mode, 0) ENTRY(mode, 1) ENTRY(mode, 2) \
    ENTRY(mode, 3) ENTRY(mode, 4) ENTRY(mode, 5)
static const CTestCase aiming_reticle_hiding_cases[]
    = { ENTRIES(0) ENTRIES(1) ENTRIES(2) ENTRIES(3) };
static const u32 aiming_reticle_hiding_cases_expected[] = { 0x800u, 0x641234u, 0x642468u, 0x0u, 0x0u, 0x2A010102u, 0x40080801u, 0xC45678u, 0x646789u, 0x10000u, 0x0u, 0x2A010101u, 0x800u, 0x641234u, 0x642468u, 0x0u, 0x0u, 0x2A010102u, 0x800u, 0x641234u, 0x642468u, 0x0u, 0x0u, 0x2A010102u };
#undef OBSERVE
#undef MODE
#undef ENTRY
#undef ENTRIES

static u8 charged_aiming_thresholds_sentinel = 0x5A;

static u32 threshold_case(u32 mode, u32 observation)
{
    struct WeaponObj obj;
    struct PlayerObj before_player;
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    obj.active = 1;
    obj.id = 0xF;
    obj.state = 1;
    obj.unk5 = mode;
    obj.unk64 = 9;
    obj.unk50 = &charged_aiming_thresholds_sentinel;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x2468;
    obj.ext.weapon_6.direction = 8;
    obj.ext.weapon_6.lifetime = mode == 0 ? 211 : mode == 1 ? 31
                                                            : 60;
    obj.ext.weapon_6.timer = 6;
    g_Player.unk15 = PLAYER_FACING_RIGHT;
    g_Player.animation_step.fields.frame_index = 4;
    g_Player.x_pos.val = 300 * 65536 + 0x5678;
    g_Player.y_pos.val = 400 * 65536 + 0x6789;
    before_player = g_Player;
    func_80096B54(&obj);
    assert(obj.active == 1 && obj.id == 0xF && obj.state == 1);
    assert(obj.unk50 == (mode == 0 ? (void*)aiming_laser_charged_box : mode == 1 ? NULL
                                                                                 : &charged_aiming_thresholds_sentinel));
    assert(charged_aiming_thresholds_sentinel == 0x5A);
    for (i = 0; i < sizeof(g_Player); i++)
        assert(((u8*)&g_Player)[i] == ((u8*)&before_player)[i]);
    if (observation == 0)
        return (u8)obj.state | ((u32)(u8)obj.unk5 << 8) | ((u32)(u8)obj.unk64 << 16) | ((u32)C_TEST_PSX_FACING(obj.unk15) << 24);
    if (observation == 1)
        return obj.ext.weapon_6.direction | ((u32)obj.ext.weapon_6.adjusted_direction << 8) | ((u32)obj.ext.weapon_6.lifetime << 16) | ((u32)obj.ext.weapon_6.timer << 24);
    if (observation == 2)
        return (u32)obj.x_pos.val;
    if (observation == 3)
        return (u32)obj.y_pos.val;
    if (observation == 4)
        return (u32)obj.x_vel.val;
    return (u32)obj.y_vel.val;
}
#define OBSERVE(mode, field)                                              \
    static u32 charged_aiming_thresholds_threshold_##mode##_##field(void) \
    {                                                                     \
        return threshold_case(mode, field);                               \
    }
#define MODE(mode) OBSERVE(mode, 0) OBSERVE(mode, 1) OBSERVE(mode, 2) \
    OBSERVE(mode, 3) OBSERVE(mode, 4) OBSERVE(mode, 5)
MODE(0)
MODE(1)
MODE(2)
#define ENTRY(mode, field) charged_aiming_thresholds_threshold_##mode##_##field,
#define ENTRIES(mode) ENTRY(mode, 0) ENTRY(mode, 1) ENTRY(mode, 2) \
    ENTRY(mode, 3) ENTRY(mode, 4) ENTRY(mode, 5)
static const CTestCase charged_aiming_thresholds_cases[]
    = { ENTRIES(0) ENTRIES(1) ENTRIES(2) };
static const u32 charged_aiming_thresholds_cases_expected[] = { 0x40010101u, 0x6D20808u, 0x1B01234u, 0x1862468u, 0x10000u, 0x0u, 0x40090201u, 0x61E0808u, 0x1B01234u, 0x1862468u, 0x10000u, 0x0u, 0x40090201u, 0x63B0808u, 0x1B01234u, 0x1862468u, 0x10000u, 0x0u };
#undef OBSERVE
#undef MODE
#undef ENTRY
#undef ENTRIES

struct aiming_laser_marker_wait_fire_case {
    u32 shot_type, pool_0_full;
    u32 expected[7];
};
static const struct aiming_laser_marker_wait_fire_case aiming_laser_marker_wait_fire_cases[] = {
    { 0, 0, { 0u, 0u, 0u, 0u, 0u, 0u, 0u } },
    { 6, 255, { 1u, 0u, 0u, 0x3Cu, 6u, 1u, 1u } },
};
static u32 test_aiming_laser_marker_wait_fire(u32 row)
{
    const struct aiming_laser_marker_wait_fire_case* c = &aiming_laser_marker_wait_fire_cases[row];
    u32 observed_values[7];
    struct WeaponObj obj;
    struct PlayerObj argument_obj_1;
    struct PlayerObj argument_obj_2;
    memset(&obj, 0, sizeof(obj));
    memset(&argument_obj_1, 0, sizeof(argument_obj_1));
    memset(&argument_obj_2, 0, sizeof(argument_obj_2));
    memset(&g_QuadObjects, 0, sizeof(g_QuadObjects));
    memset(&background_objects, 0, sizeof(background_objects));
    argument_obj_1.shot_fired = -1;
    argument_obj_1.shot_type = c->shot_type;
    FILL_ACTIVE(g_QuadObjects, 32, c->pool_0_full ? 1 : 0);
    aiming_laser_marker_wait_fire(&obj, &argument_obj_1, &argument_obj_2);
    observed_values[0] = (u32)g_QuadObjects[0].active;
    observed_values[1] = (u32)g_QuadObjects[0].id;
    observed_values[2] = (u32)g_QuadObjects[0].unk2;
    observed_values[3] = (u32)obj.ext.weapon_6.lifetime;
    observed_values[4] = (u32)obj.ext.weapon_6.timer;
    observed_values[5] = (u32)obj.state;
    observed_values[6] = (u32)obj.unk64;
    return c_test_observe(0, row, observed_values, c->expected, 7);
}

struct func_80096B54_case {
    u32 lifetime, unk5, direction, held, timer;
    u32 expected[6];
};
static const struct func_80096B54_case func_80096B54_cases[] = {
    { 0, 0, 0, 0, 0, { 0u, 0u, 0u, 3u, 0u, 0u } },
    { 255, -1, 24, 0, 0, { 0x18u, 0xFEu, 0u, 0u, 0xFFFFFFFFu, 0u } },
    { 31, 1, 24, 0, 0, { 0x18u, 0x1Eu, 0u, 0u, 2u, 0u } },
    { 255, 1, 0, 2056, 0, { 1u, 0xFEu, 6u, 0u, 1u, 1u } },
    { 255, 1, 16, 0, 255, { 0x10u, 0xFEu, 0xFEu, 0u, 1u, 0u } },
    { 255, 1, 24, 3084, 0, { 0x18u, 0xFEu, 6u, 0u, 1u, 1u } },
};
static u32 test_func_80096B54(u32 row)
{
    const struct func_80096B54_case* c = &func_80096B54_cases[row];
    u32 observed_values[6];
    struct WeaponObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    obj.ext.weapon_6.lifetime = c->lifetime;
    obj.unk5 = c->unk5;
    obj.ext.weapon_6.direction = c->direction;
    g_Player.input.buttons.held = c->held;
    obj.ext.weapon_6.timer = c->timer;
    func_80096B54(&obj);
    observed_values[0] = (u32)obj.ext.weapon_6.direction;
    observed_values[1] = (u32)obj.ext.weapon_6.lifetime;
    observed_values[2] = (u32)obj.ext.weapon_6.timer;
    observed_values[3] = (u32)obj.state;
    observed_values[4] = (u32)obj.unk5;
    observed_values[5] = (u32)obj.unk64;
    return c_test_observe(0, row, observed_values, c->expected, 6);
}

#include "support/charged_dispatch.h"
CHARGED_BASIC(2)
CHARGED_CASE(2, 4)
CHARGED_CASE(2, 5)
static const CTestCase aiming_laser_charged_dispatch_cases[] = { CHARGED_BASIC_ENTRIES(2) CHARGED_ENTRIES(2, 4) CHARGED_ENTRIES(2, 5) };
static const u32 aiming_laser_charged_dispatch_cases_expected[] = { 0x1000391u, 0x605u, 0x0u, 0x505u, 0x0u, 0x505u, 0x0u, 0x505u, 0x0u, 0x505u, 0x0u, 0x505u };

#include "support/aiming_cancellation.h"
AIMING_CANCEL_MODE(0, 0)
AIMING_CANCEL_SIX(1)
static const CTestCase aiming_laser_cancellation_cases[] = { AIMING_CANCEL_ENTRIES(0, 0) AIMING_CANCEL_SIX_ENTRIES(1) };

static const u32 aiming_laser_cancellation_cases_expected[] = { 0x0u, 0x641234u, 0xC82468u, 0x6u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u, 0x0u, 0x12C3456u, 0x1904567u, 0x5u };

static struct QuadObj expected_pool[32];
static u32 beam(u32 row)
{
    struct WeaponObj obj, expected;
    struct PlayerObj player_before;
    struct EngineObj engine_before = engine_obj;
    u32 available = row % 5, face = row / 5, i;
    memset(&g_Player, 0, sizeof(g_Player));
    g_Player.active = 0x41;
    g_Player.weapon = 6;
    g_Player.hp = 24;
    g_Player.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    g_Player.animation_table = (u32**)D_80119DF0;
    set_animation(ANIMATED_OBJECT(&g_Player), 0);
    assert(g_Player.animation_step.packed == C_TEST_STEP(0x0001000B));
    g_Player.x_pos.i.hi = 160;
    g_Player.y_pos.i.hi = 120;
    player_before = g_Player;
    D_8013E198[0] = -1;
    c_test_zero_words((u32*)g_QuadObjects, sizeof(g_QuadObjects) / 4);
    for (i = 0; i < COUNT(g_QuadObjects); i++)
        g_QuadObjects[i].active = i >= 32 - available ? 0 : 1;
    memcpy(expected_pool, g_QuadObjects, sizeof(expected_pool));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x21;
    obj.id = 15;
    obj.state = 0;
    obj.x_pos.i.lo = 0x1234;
    obj.y_pos.i.lo = 0x5678;
    expected = obj;
    expected.ext.weapon_6.direction = 8;
    expected.ext.weapon_6.adjusted_direction = face ? 8 : 24;
    expected.ext.weapon_6.lifetime = 240;
    expected.ext.weapon_6.timer = 6;
    expected.unk15 = g_Player.unk15;
    expected.x_pos.i.hi = 160;
    expected.y_pos.i.hi = 120;
    expected.x_vel.val = face ? 0x10000 : -0x10000;
    expected.x_pos.val += expected.x_vel.val * 104;
    expected.state = 1;
    for (i = 0; i < available; i++) {
        struct QuadObj* q = &expected_pool[32 - available + i];
        q->active = 1;
        q->id = 10;
        q->unk2 = i;
        q->unk5C = PLAYER_OBJECT(&obj);
    }
    aiming_laser_charged_init(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(g_QuadObjects, expected_pool, sizeof(expected_pool));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_8013E198[0] == -1);
    return 1;
}

void aiming_laser_marker_fire(struct WeaponObj*);
static struct WeaponObj ap_w;
static struct MainObj ap_owner;
static u32 ap_step = C_TEST_STEP(5);
static struct Unk_unk68 ap_box = { -8, -8, 16, 16 };
static void ap_reset(u8 kind, u8 state)
{
    memset(&ap_w, 0, sizeof(ap_w));
    memset(&ap_owner, 0, sizeof(ap_owner));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(main_objects, 0, sizeof(main_objects));
    memset(weapon_objects, 0, sizeof(weapon_objects));
    memset(g_QuadObjects, 0, sizeof(g_QuadObjects));
    g_Player.weapon = 6;
    g_Player.hp = 16;
    g_Player.unk15 = PLAYER_FACING_RIGHT;
    g_Player.x_pos.i.hi = 0x80;
    g_Player.y_pos.i.hi = 0x60;
    g_Player.weapon_energy[6] = player_weapon_energy.charge.initial_thresholds[0];
    ap_w.active = 1;
    ap_w.id = 6;
    ap_w.unk2 = kind;
    ap_w.state = state;
    ap_w.ext.weapon_6.direction = 8;
    ap_w.animation_cursor = &ap_step;
    ap_w.animation_step.packed = ap_step;
}
#define AP_RETICLE() (func_800963E8(&ap_w, &g_Player), (u8)ap_w.on_screen | (u32)ap_w.ext.weapon_6.direction << 8 | (u32)ap_w.ext.weapon_6.adjusted_direction << 16 | (u32)(ap_w.unk50 == NULL) << 24)
static u32 ap_reticle_off(void)
{
    ap_reset(3, 1);
    g_Player.weapon = 5;
    func_800961B0(&ap_w);
    return (u8)ap_w.active | (u32)ap_w.state << 8 | (u32)ap_w.unk2 << 16;
}
static u32 ap_reticle_armor(void)
{
    ap_reset(3, 1);
    g_Player.weapon_energy[6] = 1;
    g_Player.armor_parts = 1;
    return AP_RETICLE();
}
static u32 ap_reticle_firing(void)
{
    ap_reset(3, 1);
    g_Player.attacking = 1;
    g_Player.last_shot_type = 6;
    return AP_RETICLE();
}
static u32 ap_reticle_up(void)
{
    ap_reset(3, 1);
    g_Player.input.buttons.held = 4;
    return AP_RETICLE();
}
static u32 ap_reticle_down(void)
{
    ap_reset(3, 1);
    g_Player.input.buttons.held = 8;
    return AP_RETICLE();
}
static u32 ap_reticle_lock(void)
{
    u32 seen;
    ap_reset(3, 1);
    main_objects[0].active = 1;
    main_objects[0].hp = 4;
    main_objects[0].hurt_box = &ap_box;
    main_objects[0].x_pos.i.hi = 0x80 + 0x60;
    main_objects[0].y_pos.i.hi = 0x60;
    seen = AP_RETICLE();
    assert(g_Player.weapon_06_slots[0] == &main_objects[0] && g_Player.weapon_06_slots[1] == NULL);
    assert(weapon_objects[0].active == 1 && weapon_objects[0].id == 6 && weapon_objects[0].unk2 == 0);
    assert(weapon_objects[0].owner == PLAYER_OBJECT(&main_objects[0]));
    return seen ^ (u32)g_Player.special_shot_count << 28;
}
static u32 ap_marker_owner_dead(void)
{
    ap_reset(1, 1);
    ap_owner.active = 1;
    ap_w.owner = PLAYER_OBJECT(&ap_owner);
    g_Player.weapon_06_slots[1] = &ap_owner;
    g_Player.special_shot_count = 2;
    func_800961B0(&ap_w);
    assert(g_Player.weapon_06_slots[1] == NULL);
    return (u8)ap_w.active | (u32)ap_w.state << 8 | (u32)(u8)g_Player.special_shot_count << 16;
}
static u32 ap_marker_no_shot(void)
{
    ap_reset(1, 1);
    g_Player.shot_type = 6;
    aiming_laser_marker_wait_fire(&ap_w, &g_Player, PLAYER_OBJECT(&ap_owner));
    assert(g_QuadObjects[0].active == 0);
    return ap_w.state | (u32)ap_w.ext.weapon_6.lifetime << 8 | (u32)(ap_w.unk50 == NULL) << 16;
}
#define AP_FIRE(t) (ap_reset(1, 2), ap_w.unk64 = 3, ap_w.ext.weapon_6.lifetime = 7, ap_w.ext.weapon_6.timer = t, aiming_laser_marker_fire(&ap_w), ap_w.ext.weapon_6.lifetime | (u32)ap_w.ext.weapon_6.timer << 8 | (u32)(u8)ap_w.unk64 << 16 | (u32)ap_w.state << 24)
static u32 ap_fire_pulse(void)
{
    return AP_FIRE(0);
}
static u32 ap_fire_count(void) { return AP_FIRE(3); }
static u32 ap_reticle_top(void)
{
    ap_reset(3, 1);
    ap_w.ext.weapon_6.direction = 0;
    g_Player.input.buttons.held = 4;
    return AP_RETICLE();
}
static u32 ap_reticle_bottom(void)
{
    ap_reset(3, 1);
    ap_w.ext.weapon_6.direction = 0x10;
    g_Player.input.buttons.held = 8;
    return AP_RETICLE();
}
static const CTestCase aiming_paths_cases[] = {
    ap_reticle_off,
    ap_reticle_armor,
    ap_reticle_firing,
    ap_reticle_up,
    ap_reticle_down,
    ap_reticle_lock,
    ap_marker_owner_dead,
    ap_marker_no_shot,
    ap_fire_pulse,
    ap_fire_count,
    ap_reticle_top,
    ap_reticle_bottom,
};
static const u32 aiming_paths_cases_expected[] = { 0u, 0x1080801u, 0x1000800u, 0x1070701u, 0x1090901u, 0x11080801u, 0x10000u, 0x10001u, 0x2040606u, 0x2030206u, 0x1000001u, 0x1101001u };

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
enum { AL_TARGET = 1,
    AL_ITEM = 2,
    AL_SLOT0 = 4,
    AL_SLOT01 = 8,
    AL_TARGET_SLOT = 16,
    AL_MARKER = 32 };
#define AL(field, value) PS(struct WeaponObj, field, value)
#define AL_RUN(arg) (void (*)(void)) func_800961B0, PP_VOID, (arg)
#define AL_RETICLE AL(unk2, 3), AL(state, 1), AL(ext.weapon_6.direction, 8)
static const struct ProtoPoke proto_laser_base[] = { AL(id, 6), PP(weapon, 6), PO_OWN(active, 1), PO_OWN(hp, 0x10) };
static const struct ProtoObjectRow proto_laser_rows[] = {
    { AL_RUN(0), { AL_RETICLE, PP_ENG(unkF, 1) } },
    { AL_RUN(0), { AL(unk2, 3) } },
    { AL_RUN(0), { AL_RETICLE, PP(attacking, 1), PP(last_shot_type, 0xF) } },
    { AL_RUN(AL_TARGET | AL_SLOT01), { AL_RETICLE } },
    { AL_RUN(AL_TARGET | AL_TARGET_SLOT), { AL_RETICLE } },
    { AL_RUN(AL_MARKER), { PO_OWN(active, 0) } },
    { AL_RUN(AL_MARKER), { PO_OWN(hp, 0) } },
    { AL_RUN(AL_MARKER), { AL(state, 2), AL(ext.weapon_6.lifetime, 5), PP(input_locked, 1) } },
    { AL_RUN(AL_MARKER), { AL(state, 2), AL(ext.weapon_6.lifetime, 5), PP(actions_reset, 1) } },
    { AL_RUN(AL_MARKER), { AL(state, 2) } },
    { AL_RUN(AL_MARKER), { AL(state, 2), AL(ext.weapon_6.lifetime, 5) } },
    { AL_RUN(AL_MARKER), { AL(state, 2), AL(ext.weapon_6.lifetime, 5), AL(ext.weapon_6.timer, 3) } },
    { AL_RUN(AL_MARKER), { AL(state, 1), PP_ENG(unkF, 1) } },
    { AL_RUN(0), { AL_RETICLE, PP(unk15, 0) } },
};
static const u32 proto_laser_expected[][8] = {
#include "weapon_06_aiming_laser_proto_expected.inc"
};
static void proto_laser_setup(void* object, u32 row)
{
    struct WeaponObj* self = object;
    u32 arg = (u32)proto_laser_rows[row].arg;
    struct MainObj* target = &main_objects[PO_SLOT];
    if (arg & AL_ITEM)
        target = (struct MainObj*)&item_objects[COUNT(item_objects) - 1];
    if (arg & (AL_TARGET | AL_ITEM)) {
        s8* box = (s8*)&misc_objects[COUNT(misc_objects) - 1];
        box[0] = box[1] = -16;
        box[2] = box[3] = 32;
        target->active = 1;
        target->hurt_box = box;
        target->x_pos.i.hi = g_Player.x_pos.i.hi + (g_Player.unk15 ? 0x60 : -0x60);
        target->y_pos.i.hi = g_Player.y_pos.i.hi;
    }
    if (arg & (AL_SLOT0 | AL_SLOT01))
        g_Player.weapon_06_slots[0] = &main_objects[PO_SLOT - 1];
    if (arg & AL_SLOT01)
        g_Player.weapon_06_slots[1] = &main_objects[PO_SLOT - 2];
    if (arg & AL_TARGET_SLOT)
        g_Player.weapon_06_slots[2] = target;
    if (arg & AL_MARKER)
        self->owner = (struct PlayerObj*)&main_objects[PO_SLOT];
}
static u32 proto_laser(u32 row)
{
    return proto_object_case_at(1, row, proto_laser_rows, proto_laser_expected, proto_laser_base,
        COUNT(proto_laser_base), NULL, proto_laser_setup,
        &weapon_objects[COUNT(weapon_objects) - 1], sizeof(struct WeaponObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_LASER_CASES COUNT(proto_laser_rows)
#else
#define PROTO_LASER_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_aiming_laser", 0, 0, PROTO_LASER_CASES, proto_laser },
#endif
#ifndef VERSION_DEMO
    { "aiming_lock_slots", aiming_lock_slots_cases, aiming_lock_slots_cases_expected, COUNT(aiming_lock_slots_cases), 0 },
#endif
    { "aiming_marker_dispatch", aiming_marker_dispatch_cases, aiming_marker_dispatch_cases_expected, COUNT(aiming_marker_dispatch_cases), 0 },
    { "aiming_reticle_hiding", aiming_reticle_hiding_cases, aiming_reticle_hiding_cases_expected, COUNT(aiming_reticle_hiding_cases), 0 },
    { "charged_aiming_thresholds", charged_aiming_thresholds_cases, charged_aiming_thresholds_cases_expected, COUNT(charged_aiming_thresholds_cases), 0 },
    { "aiming_laser_marker_wait_fire", 0, 0, 2, test_aiming_laser_marker_wait_fire },
    { "func_80096B54", 0, 0, 6, test_func_80096B54 },
    { "aiming_laser_charged_dispatch", aiming_laser_charged_dispatch_cases, aiming_laser_charged_dispatch_cases_expected, COUNT(aiming_laser_charged_dispatch_cases), 0 },
    { "aiming_laser_cancellation", aiming_laser_cancellation_cases, aiming_laser_cancellation_cases_expected, COUNT(aiming_laser_cancellation_cases), 0 },
    { "X_aiming_laser_both_facings_zero_to_four_beam_slots", NULL, NULL, 10, beam },
    { "aiming_paths", aiming_paths_cases, aiming_paths_cases_expected, COUNT(aiming_paths_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_LASER_CASES + LOCK_SLOT_CASES + COUNT(aiming_marker_dispatch_cases) + COUNT(aiming_reticle_hiding_cases) + COUNT(charged_aiming_thresholds_cases) + 2 + 6 + COUNT(aiming_laser_charged_dispatch_cases) + COUNT(aiming_laser_cancellation_cases) + 10 + COUNT(aiming_paths_cases);

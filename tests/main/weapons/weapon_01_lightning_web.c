#include "test_runtime.h"
#include "main/shots/shot_41_magma_fire.h"
#include "main/weapons/weapon_01_lightning_web.h"
#include "main/weapons/weapon_02_frost_tower.h"
#include "main/weapons/weapon_06_aiming_laser_charged.h"
#include "main/weapons/weapon_07_double_cyclone.h"
#include "main/55C4.h"
#include "main/sprite_animations.h"
#include "support/state_cases.h"
#include "support/player_cases.h"
void lightning_web_charged_init(struct WeaponObj*);
extern s32 player_gfx_buf_0[1024];
extern u32* D_80137E08;
extern u8* D_80141EE8[6];

static u32 part_case(u32 mode)
{
    struct WeaponObj obj, expected;
    struct PlayerObj player_before = g_Player;
    u32 i;
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 1;
    obj.state = 2;
    obj.unk5 = 3;
    obj.ext.weapon_10.timer = mode ? 2 : 0;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.x_vel.val = 65536;
    obj.y_vel.val = 2 * 65536;
    obj.animation_table = D_8011C070;
    set_animation(&obj, 6);
    obj.animation_cursor = D_8011C070[6] + 10;
    obj.animation_step = *(union AnimationStep*)obj.animation_cursor;
    assert(obj.animation_step.packed == C_TEST_STEP(0x20000001));
    expected = obj;
    expected.unk17 = 7;
    expected.previous_animation_index = 0xFF;
    expected.animation_cursor = D_8011C070[7];
    expected.animation_step = *(union AnimationStep*)D_8011C070[7];
    if (mode) {
        expected.ext.weapon_10.timer = 1;
        expected.x_pos.val += 65536;
        expected.y_pos.val -= 2 * 65536;
    } else {
        expected.unk50 = (const u8*)lightning_web_charged_part_box;
        expected.unk64 = 1;
        expected.ext.weapon_10.timer = 120;
        expected.unk5 = 4;
    }
    lightning_web_charged_part_fly(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    return (u8)obj.unk5 | ((u32)obj.ext.weapon_10.timer << 8) | ((u32)obj.unk17 << 16);
}
static const u32 lightning_web_part_animation_reset_cases_expected[] = { 0x77804u, 0x70103u };

struct lightning_web_charged_part_fly_case {
    u32 timer;
    u32 expected[2];
};
static const struct lightning_web_charged_part_fly_case lightning_web_charged_part_fly_cases[] = {
    { 0, { 1u, 1u } },
    { 255, { 0u, 0u } },
};
static u32 test_lightning_web_charged_part_fly(u32 row)
{
    const struct lightning_web_charged_part_fly_case* c = &lightning_web_charged_part_fly_cases[row];
    u32 observed_values[2];
    struct WeaponObj obj;
    memset(&obj, 0, sizeof(obj));
    obj.ext.weapon_10.timer = c->timer;
    obj.animation_step.fields.relative_step = -1;
    lightning_web_charged_part_fly(&obj);
    observed_values[0] = (u32)obj.unk5;
    observed_values[1] = (u32)obj.unk64;
    return c_test_observe(0, row, observed_values, c->expected, 2);
}

struct lightning_web_charged_part_hold_case {
    u32 timer;
    u32 expected[3];
};
static const struct lightning_web_charged_part_hold_case lightning_web_charged_part_hold_cases[] = {
    { 255, { 0xFEu, 0u, 0u } },
    { 0, { 0x10u, 1u, 2u } },
};
static u32 test_lightning_web_charged_part_hold(u32 row)
{
    const struct lightning_web_charged_part_hold_case* c = &lightning_web_charged_part_hold_cases[row];
    u32 observed_values[3];
    struct WeaponObj obj;
    memset(&obj, 0, sizeof(obj));
    obj.ext.weapon_10.timer = c->timer;
    lightning_web_charged_part_hold(&obj);
    observed_values[0] = (u32)obj.ext.weapon_10.timer;
    observed_values[1] = (u32)obj.unk5;
    observed_values[2] = (u32)obj.unk64;
    return c_test_observe(0, row, observed_values, c->expected, 3);
}

struct lightning_web_charged_vanish_case {
    u32 relative_step;
    u32 expected[2];
};
static const struct lightning_web_charged_vanish_case lightning_web_charged_vanish_cases[] = {
    { 0, { 0u, 3u } },
    { -1, { 1u, 0u } },
};
static u32 test_lightning_web_charged_vanish(u32 row)
{
    const struct lightning_web_charged_vanish_case* c = &lightning_web_charged_vanish_cases[row];
    u32 observed_values[2];
    struct WeaponObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&background_objects, 0, sizeof(background_objects));
    memset(&player_gfx_buf_0, 0, sizeof(player_gfx_buf_0));
    memset(&player_gfx_buf_1, 0, sizeof(player_gfx_buf_1));
#ifndef MMX4_SATURN
    memset(&vram_rect_ptr, 0, sizeof(vram_rect_ptr));
#endif
    obj.animation_step.fields.relative_step = c->relative_step;
    lightning_web_charged_vanish(&obj);
    observed_values[0] = (u32)obj.on_screen;
    observed_values[1] = (u32)obj.state;
    return c_test_observe(0, row, observed_values, c->expected, 2);
}

struct lightning_web_update_case {
    u32 capsule_state, weapon, state, unk75, unk72;
    u32 expected[4];
};
static const struct lightning_web_update_case lightning_web_update_cases[] = {
    { -1, 0, 0, 0, 0, { 0u, 0u, 0u, 0u } },
    { 0, 1, 4, -1, 8, { 0u, 3u, 0u, 0u } },
};
static u32 test_lightning_web_update(u32 row)
{
    const struct lightning_web_update_case* c = &lightning_web_update_cases[row];
    u32 observed_values[4];
    struct WeaponObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&D_80137E08, 0, sizeof(D_80137E08));
    memset(&D_80139234, 0, sizeof(D_80139234));
    memset(&D_8013924C, 0, sizeof(D_8013924C));
    memset(&D_8013E198, 0, sizeof(D_8013E198));
    memset(&D_80141EE8, 0, sizeof(D_80141EE8));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    memset(&background_objects, 0, sizeof(background_objects));
    memset(&g_Entity, 0, sizeof(g_Entity));

    memset(&player_gfx_buf_0, 0, sizeof(player_gfx_buf_0));
    memset(&player_gfx_buf_1, 0, sizeof(player_gfx_buf_1));
    memset(&qux_object, 0, sizeof(qux_object));
#ifndef MMX4_SATURN
    memset(&vram_rect_ptr, 0, sizeof(vram_rect_ptr));
#endif
    obj.x_pos.val = 0;
    obj.y_pos.val = 0;
    g_Player.input_locked = 0;
    g_Player.capsule_state = c->capsule_state;
    g_Player.weapon = c->weapon;
    obj.state = c->state;
    obj.unk75 = c->unk75;
    obj.unk72 = c->unk72;
    g_Player.unk71 = 0;
    lightning_web_update(&obj);
    observed_values[0] = (u32)g_Player.unk71;
    observed_values[1] = (u32)obj.state;
    observed_values[2] = (u32)obj.unk18.val;
    observed_values[3] = (u32)obj.unk1C.val;
    return c_test_observe(0, row, observed_values, c->expected, 4);
}

#include "support/charged_dispatch.h"
CHARGED_BASIC(0)
CHARGED_CASE(0, 6)
static const CTestCase lightning_web_charged_dispatch_cases[] = { CHARGED_BASIC_ENTRIES(0) CHARGED_ENTRIES(0, 6) };
static const u32 lightning_web_charged_dispatch_cases_expected[] = { 0x1020191u, 0x605u, 0x0u, 0x605u, 0x0u, 0x605u, 0x0u, 0x605u, 0x0u, 0x504u };

#include "support/animation_endings.h"
ENDING_CASE(0)
ENDING_CASE(1)
ENDING_CASE(2)
static const CTestCase charged_vanish_ending_cases[] = { ENDING_ENTRY(0) ENDING_ENTRY(1) ENDING_ENTRY(2) };

static const u32 charged_vanish_ending_cases_expected[] = { 0x5F0003u, 0x10101u, 0x10001u };
#define sw state_room.weapon
#define WEB(kind, facing) (player_reset(1, 0, 0), memset(&state_room, 0, sizeof(state_room)), memset(&shot_objects[0], 0, sizeof(shot_objects[0])), memset(&effect_objects[0], 0, sizeof(effect_objects[0])), pl.unk15 = facing, sw.active = 1, sw.id = 1, sw.unk2 = kind, lightning_web_charged_init(&sw), state_extra = sw.ext.weapon_10.timer | sw.unk49 << 8)
static void lwc_init_left(void)
{
    WEB(2, 0);
}
static void lwc_init_right(void) { WEB(2, 0x40); }
static void lwc_init_part(void) { WEB(3, 0); }

static void (*const lightning_web_charged_init_states_cases[])(void) = {
    lwc_init_left,
    lwc_init_right,
    lwc_init_part,
};
static const u32 lightning_web_charged_init_states_expected[] = { 1u, 0xFF000201u, 0x640000u, 0xC80000u, 0xFFF80000u, 0u, 0u, 0x20000u | OBJECT_CLUT(0x7801), 0x110u, 0u, 1u, 0xFF400201u, 0x640000u, 0xC80000u, 0x80000u, 0u, 0u, 0x20000u | OBJECT_CLUT(0x7801), 0x110u, 0u, 1u, 0xFF000301u, 0x640000u, 0xC80000u, 0xFFF80000u, 0u, 0u, 0x20000u | OBJECT_CLUT(0x7801), 0x110u, 0u };

static u32 test_lightning_web_charged_init_states(u32 row)
{
    return object_run(lightning_web_charged_init_states_cases[row], row, &lightning_web_charged_init_states_expected[row * 10]);
}

extern struct Unk_unk68 lightning_web_charged_net_box[];
void lightning_web_charged_fade(struct WeaponObj*);
void lightning_web_charged_fly(struct WeaponObj*);
void lightning_web_charged_hold(struct WeaponObj*);
void lightning_web_charged_part_drift(struct WeaponObj*);
void lightning_web_charged_spread(struct WeaponObj*);

static const u32 web_words[4][11] = {
    { C_TEST_STEP(0x00010002), C_TEST_STEP(0x04010002), C_TEST_STEP(0x02010002), C_TEST_STEP(0x08010002), C_TEST_STEP(0x01010002), C_TEST_STEP(0x04010002), C_TEST_STEP(0x03010002), C_TEST_STEP(0x08F90002) },
    { C_TEST_STEP(0x07010001), C_TEST_STEP(0x1E010001), C_TEST_STEP(0x0A010001), C_TEST_STEP(0x1F010001), C_TEST_STEP(0x07010001), C_TEST_STEP(0x1F010001), C_TEST_STEP(0x0A010001), C_TEST_STEP(0x20010001), C_TEST_STEP(0x05010001), C_TEST_STEP(0x20010001), C_TEST_STEP(0x20000001) },
    { C_TEST_STEP(0x06010001), C_TEST_STEP(0x21010001), C_TEST_STEP(0x09010001), C_TEST_STEP(0x22010001), C_TEST_STEP(0x06010001), C_TEST_STEP(0x21010001), C_TEST_STEP(0x09010001), C_TEST_STEP(0x23F90001) },
    { C_TEST_STEP(0x20010001), C_TEST_STEP(0x05010001), C_TEST_STEP(0x20010001), C_TEST_STEP(0x0A010001), C_TEST_STEP(0x1F010001), C_TEST_STEP(0x07010001), C_TEST_STEP(0x1F010001), C_TEST_STEP(0x0A010001), C_TEST_STEP(0x1E010001), C_TEST_STEP(0x07010001), C_TEST_STEP(0x07000060) },
};
static const u8 web_animations[] = { 0, 6, 7, 8 };
static const u8 web_lengths[] = { 8, 11, 8, 11 };
static const u8 web_timers[] = { 0, 1, 60 };
static struct WeaponObj pool_before[16];
static struct BackgroundObj backgrounds_before[3];

static void expect_animation(struct WeaponObj* obj, u32 bank, u32 frame)
{
    obj->unk17 = web_animations[bank];
    obj->previous_animation_index = 0xFF;
    obj->animation_cursor = D_8011C070[web_animations[bank]] + frame;
    obj->animation_step.packed = web_words[bank][frame];
}

static u32 charged_web_step(u32 row)
{
    struct WeaponObj obj, expected;
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before = engine_obj;
    struct MainBssState main_before = main_bss_state;
    u32 phase = row % 5, edge = row / 5 % 3, facing = row / 15 % 2, buzz = row / 30;
    u32 bank = phase == 0 ? 0 : phase == 1 ? 1
                                           : 2,
        frame = edge == 0 ? 0 : edge == 1 ? web_lengths[bank] - 2
                                          : web_lengths[bank] - 1;
    u32 i, j;
    for (i = 0; i < 6; i++)
        D_8013E198[i] = -1;
    memcpy(pool_before, weapon_objects, sizeof(pool_before));
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    for (i = 0; i < 4; i++)
        for (j = 0; j < web_lengths[i]; j++)
            assert(D_8011C070[web_animations[i]][j].packed == web_words[i][j]);
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 10;
    obj.unk2 = phase == 4 ? 1 : 0;
    obj.state = phase == 4 ? 2 : 1;
    obj.unk5 = phase == 4 ? 2 : phase;
    obj.unk15 = facing ? PLAYER_FACING_RIGHT : 0;
    obj.unk64 = 1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.x_vel.val = facing ? 0x18000 : -0x18000;
    obj.y_vel.val = 0x23456;
    obj.unk50 = (const u8*)lightning_web_charged_part_box;
    obj.animation_table = D_8011C070;
    expect_animation(&obj, bank, frame);
    obj.previous_animation_index = 0x35;
    obj.ext.weapon_10.timer = web_timers[edge];
    obj.ext.weapon_10.unk8F = 0;
    obj.ext.weapon_10.unk90 = 9;
    ((u8*)&obj.ext.weapon_10.timer)[4] = buzz ? 1 : 0;
    expected = obj;
    if (!(phase == 0 || phase == 3) || obj.ext.weapon_10.timer != 0) {
        if (bank == 0)
            expected.animation_step.fields.duration = 1;
        else {
            i = frame + (s8)(C_TEST_PSX_WORD(web_words[bank][frame]) >> 16);
            assert(i < web_lengths[bank]);
            expected.animation_cursor = D_8011C070[web_animations[bank]] + i;
            expected.animation_step.packed = web_words[bank][i];
        }
    }
    if (phase == 0) {
        if (edge == 0) {
            expect_animation(&expected, 1, 0);
            expected.unk15 = 0;
            expected.unk5++;
        } else {
            expected.x_pos.val += obj.x_vel.val;
            expected.y_pos.val -= obj.y_vel.val;
            expected.ext.weapon_10.timer--;
        }
        lightning_web_charged_fly(&obj);
    } else if (phase == 1) {
        if (edge != 0) {
            expect_animation(&expected, 2, 0);
            expected.unk50 = (const u8*)lightning_web_charged_net_box;
            expected.unk64 = 2;
            expected.ext.weapon_10.timer = 60;
            expected.ext.weapon_10.unk90 = 0;
            expected.unk5++;
        }
        lightning_web_charged_spread(&obj);
    } else if (phase == 2) {
        ((u8*)&expected.ext.weapon_10.timer)[4] = buzz ? 0 : 10;
        if (edge == 0) {
            expected.ext.weapon_10.timer = 152;
            expected.ext.weapon_10.unk8F = 1;
            expected.unk5++;
        } else
            expected.ext.weapon_10.timer--;
        lightning_web_charged_hold(&obj);
    } else if (phase == 3) {
        if (edge == 0) {
            expect_animation(&expected, 3, 0);
            expected.unk50 = NULL;
            expected.state = 4;
        } else {
            expected.ext.weapon_10.timer--;
            ((u8*)&expected.ext.weapon_10.timer)[4] = buzz ? 0 : 10;
        }
        lightning_web_charged_fade(&obj);
    } else {
        if (edge == 0) {
            expect_animation(&expected, 3, 0);
            expected.unk50 = NULL;
            expected.state = 4;
        } else {
            expected.ext.weapon_10.timer--;
            expected.x_pos.val += obj.x_vel.val;
            expected.y_pos.val -= obj.y_vel.val;
        }
        lightning_web_charged_part_drift(&obj);
    }
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    c_test_same_words(&main_bss_state, &main_before, sizeof(main_bss_state));
    c_test_same_words(weapon_objects, pool_before, sizeof(pool_before));
    c_test_same_words(background_objects, backgrounds_before, sizeof(backgrounds_before));
    return 1;
}

void lightning_web_charged_update(struct WeaponObj*);

static u32 gfx[16], frames[16];
static struct WeaponObj part;

static u32 init(u32 index)
{
    u32 hash, i;

    c_test_zero_words((u32*)&part, sizeof(part) / 4);
    c_test_zero_words((u32*)&g_Player, sizeof(g_Player) / 4);
    for (i = 0; i < 16; i++)
        gfx[i] = frames[i] = 0x40 + i * 4;
    TEST_PLAYER_GFX = (u8*)gfx;
    TEST_SPRITE_FRAMES = (u8*)frames;
    g_Player.weapon = 1;
    part.active = 1;
    part.id = 10;
    part.unk2 = index;
    part.unk15 = PLAYER_FACING_RIGHT;
    part.x_pos.val = 0x01234567;
    part.y_pos.val = 0x00ABCDEF;
    lightning_web_charged_update(&part);
    assert(part.state == 1 && part.unk15 == 0 && part.unk16 == VISUAL_SATURN_LAYER(1) && part.unk49 == 2);
    assert(part.unk40 == WEAPON_TEXTURE_SPECIAL_2 && part.unk42 == OBJECT_CLUT(0x7801) && part.animation_table == (void*)D_8011C070);
    assert(part.unk38 == (u8*)gfx + 0x48 && part.unk3C == (u8*)frames + 0x68);
    assert(part.x_pos.val == 0x01234567 && part.y_pos.val == 0x00ABCDEF);
    hash = part.x_vel.val;
    hash = hash * 31 + part.y_vel.val;
    hash = hash * 31 + C_TEST_PSX_WORD(part.animation_step.packed);
    return hash * 31 + (u32)((u8*)part.animation_cursor - (u8*)D_8011C070[6]);
}

static u32 run(u32 row)
{
    static const u8 indexes[] = { 1, 2, 3, 4, 5, 6, 7, 8, 0x41, 0x48 };
    static const u32 expected[COUNT(indexes)] = {
        2862284831u,
        753066655u,
        3894607903u,
        2593610695u,
        128122911u,
        2237341087u,
        3390767135u,
        396797047u,
        2862284831u,
        396797047u,
    };
    u32 hash = init(indexes[row]);
    return c_test_observe(0, row, &hash, &expected[row], 1);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void lightning_web_init(struct WeaponObj*);
void lightning_web_charged_hold(struct WeaponObj*);
void lightning_web_charged_fade(struct WeaponObj*);
#define LW(field, value) PS(struct WeaponObj, field, value)
#define LW_HOLD LW(animation_step.packed, 2u << 24 | 1u << 8)
static const struct ProtoPoke proto_web_base[] = { LW(id, 1), PP(unk15, 0) };
static const struct ProtoObjectRow proto_web_rows[] = {
    { PP_CALL(lightning_web_init), { PP(unk15, PLAYER_FACING_RIGHT) } },
    { PP_CALL(lightning_web_charged_hold), { LW(id, 10), LW(state, 2), LW(unk5, 2), LW_HOLD, LW(ext.weapon_10.timer, 0) } },
    { PP_CALL(lightning_web_charged_hold), { LW(id, 10), LW(state, 2), LW(unk5, 2), LW_HOLD, LW(ext.weapon_10.timer, 5) } },
    { PP_CALL(lightning_web_charged_fade), { LW(id, 10), LW(state, 2), LW(unk5, 3), LW_HOLD, LW(ext.weapon_10.timer, 0) } },
    { PP_CALL(lightning_web_charged_fade), { LW(id, 10), LW(state, 2), LW(unk5, 3), LW_HOLD, LW(ext.weapon_10.timer, 5) } },
};
static const u32 proto_web_expected[][8] = {
#include "weapon_01_lightning_web_proto_expected.inc"
};
static void proto_web_setup(void* object, u32 row)
{
    struct WeaponObj* self = object;
    (void)row;
    self->animation_table = D_8011C070;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    self->unk50 = (const u8*)lightning_web_charged_net_box;
}
static u32 proto_web(u32 row)
{
    return proto_object_case_at(1, row, proto_web_rows, proto_web_expected, proto_web_base, COUNT(proto_web_base), NULL,
        proto_web_setup, &weapon_objects[COUNT(weapon_objects) - 1], sizeof(struct WeaponObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_WEB_CASES COUNT(proto_web_rows)

void lightning_web_fly(struct WeaponObj*);
void lightning_web_main(struct WeaponObj*);
extern struct Unk_unk68 lightning_web_terrain_box[];
static const struct ProtoObjectRow proto_web_flight_rows[] = {
    { PP_CALL(lightning_web_fly), { LW(ext.weapon_1.timer, 1) } },
    { (void (*)(void))lightning_web_main, PP_VOID, 0x400, { LW(state, 2) } },
    { PP_CALL(lightning_web_update),
        { LW(state, 4), LW(unk5, 1), LW_HOLD, LW(unk75, 1), LW(unk72, 0), LW(unk76, 0), PP(weapon, 1), PP(input_locked, 0),
            PP(unk71, 0) } },
};
static const u32 proto_web_flight_expected[][8] = {
#include "weapon_01_lightning_web_flight_proto_expected.inc"
};
static void proto_web_flight_setup(void* object, u32 row)
{
    struct WeaponObj* self = object;
    const struct Unk_unk68* net;
    const struct Unk_unk68* player;
    self->x_pos.val += proto_web_flight_rows[row].arg << 16;
    if (proto_web_flight_rows[row].routine != (void (*)(void))lightning_web_update)
        return;
    self->unk68 = lightning_web_terrain_box;
    net = self->unk68;
    player = g_Player.unk68;
    self->x_pos.val = g_Player.x_pos.val + ((s32)player->unk0 - net->unk0) * 0x10000;
    self->y_pos.val = g_Player.y_pos.val + ((s32)player->unk1 - net->unk1 - net->unk3 - player->unk3) * 0x10000;
}
static u32 proto_web_flight(u32 row)
{
    return proto_object_case_at(2, row, proto_web_flight_rows, proto_web_flight_expected, proto_web_base,
        COUNT(proto_web_base), (void (*)(void*))lightning_web_init, proto_web_flight_setup,
        &weapon_objects[COUNT(weapon_objects) - 1], sizeof(struct WeaponObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_WEB_FLIGHT_CASES COUNT(proto_web_flight_rows)

void lightning_web_charged_main(struct WeaponObj*);
void lightning_web_charged_part_main(struct WeaponObj*);
static const struct ProtoObjectRow proto_web_charged_rows[] = {
    { PP_CALL(lightning_web_charged_main),
        { LW(id, 10), LW(state, 2), LW(unk2, 2), LW(unk5, 2), LW_HOLD, LW(ext.weapon_10.timer, 5) } },
    { PP_CALL(lightning_web_charged_part_main),
        { LW(id, 10), LW(state, 2), LW(unk2, 2), LW(unk5, 2), LW_HOLD, LW(ext.weapon_10.timer, 5),
            LW(x_vel.val, 0x10000), LW(y_vel.val, -0x10000) } },
};
static const u32 proto_web_charged_expected[][8] = {
#include "weapon_01_lightning_web_charged_main_proto_expected.inc"
};
static u32 proto_web_charged(u32 row)
{
    return proto_object_case_at(3, row, proto_web_charged_rows, proto_web_charged_expected, proto_web_base,
        COUNT(proto_web_base), NULL, proto_web_setup,
        &weapon_objects[COUNT(weapon_objects) - 1], sizeof(struct WeaponObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_WEB_CHARGED_CASES COUNT(proto_web_charged_rows)
#undef LW_HOLD
#undef LW
#else
#define PROTO_WEB_CASES 0
#define PROTO_WEB_FLIGHT_CASES 0
#define PROTO_WEB_CHARGED_CASES 0
#endif

static u32 web_paths(u32 index);
const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_lightning_web", 0, 0, PROTO_WEB_CASES, proto_web },
    { "proto_lightning_web_flight", 0, 0, PROTO_WEB_FLIGHT_CASES, proto_web_flight },
    { "proto_lightning_web_charged_main", 0, 0, PROTO_WEB_CHARGED_CASES, proto_web_charged },
#endif
    { "web_paths", 0, 0, 21, web_paths },
    { "lightning_web_charged_init_states", 0, 0, COUNT(lightning_web_charged_init_states_cases), test_lightning_web_charged_init_states },
    { "lightning_web_part_animation_reset", NULL, lightning_web_part_animation_reset_cases_expected, COUNT(lightning_web_part_animation_reset_cases_expected), part_case },
    { "lightning_web_charged_part_fly", 0, 0, 2, test_lightning_web_charged_part_fly },
    { "lightning_web_charged_part_hold", 0, 0, 2, test_lightning_web_charged_part_hold },
    { "lightning_web_charged_vanish", 0, 0, 2, test_lightning_web_charged_vanish },
    { "lightning_web_update", 0, 0, 2, test_lightning_web_update },
    { "lightning_web_charged_dispatch", lightning_web_charged_dispatch_cases, lightning_web_charged_dispatch_cases_expected, COUNT(lightning_web_charged_dispatch_cases), 0 },
    { "charged_vanish_ending", charged_vanish_ending_cases, charged_vanish_ending_cases_expected, COUNT(charged_vanish_ending_cases), 0 },
    { "charged_web_steps", NULL, NULL, 60, charged_web_step },
    { "charged_part_entry_angles", NULL, NULL, 10, run },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_WEB_CASES + PROTO_WEB_FLIGHT_CASES + PROTO_WEB_CHARGED_CASES + COUNT(lightning_web_charged_init_states_cases) + COUNT(lightning_web_part_animation_reset_cases_expected) + 2 + 2 + 2 + 2 + COUNT(lightning_web_charged_dispatch_cases) + COUNT(charged_vanish_ending_cases) + 60 + 10 + 21;

#include "support/player_gfx_archive.h"
void lightning_web_init(struct WeaponObj*);
void lightning_web_fly(struct WeaponObj*);
void lightning_web_main(struct WeaponObj*);
void lightning_web_spread(struct WeaponObj*);
void lightning_web_hang(struct WeaponObj*);
void lightning_web_stuck(struct WeaponObj*);
void lightning_web_release(struct WeaponObj*);
void lightning_web_charged_part_wait(struct WeaponObj*);
void lightning_web_charged_draw(struct WeaponObj*);
extern union AnimationStep* D_8011C070[];
static struct {
    u32 root[9];
    u32 bank[256];
    u16 stream[24];
} web_gfx;
static s32 web_frames[0x12];
static u32 web_paths(u32 index)
{
    static const u8 scenarios[] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 20, 21 };
    u32 row = scenarios[index];
    struct WeaponObj obj, owner;
    memset(&obj, 0, sizeof(obj));
    memset(&owner, 0, sizeof(owner));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&g_Entity, 0, sizeof(g_Entity));
    memset(&qux_object, 0, sizeof(qux_object));
    memset(background_objects, 0, sizeof(background_objects));
    memset(D_8013E198, -1, sizeof(D_8013E198));
    GFX_QUEUE_RESET();
    gfx_archive_fill();
    memcpy(web_gfx.bank, gfx_archive.bank, sizeof(web_gfx.bank) + sizeof(web_gfx.stream));
    web_gfx.root[2] = 0x24;
    TEST_PLAYER_GFX = (u8*)&web_gfx;
    TEST_SPRITE_FRAMES = (u8*)web_frames;
    g_Player.weapon = 1;
    g_Player.hp = 16;
    g_Player.shot_count = 2;
    g_Player.special_shot_count = 1;
    g_Player.unk71 = 0xF;
    g_Player.x_pos.i.hi = 100;
    g_Player.y_pos.i.hi = 100;
    obj.active = 0x41;
    obj.id = 1;
    obj.state = 2;
    obj.x_pos.i.hi = 100;
    obj.y_pos.i.hi = 100;
    obj.x_vel.val = 0x80000;
    obj.unk38 = (u8*)web_gfx.bank;
    obj.animation_table = D_8011C070;
    set_animation(&obj, 2);
    obj.previous_animation_index = obj.animation_step.fields.frame_index;
    obj.animation_step.fields.duration = 2;
    obj.animation_step.fields.relative_step = 1;
    obj.unk50 = (const u8*)&state_hit_box;
    obj.ext.weapon_1.lifetime = 5;
    obj.ext.weapon_1.timer = 5;
    switch (row) {
    case 0:
    case 1:
        g_Player.input_locked = row == 0;
        obj.state = 4;
        obj.unk75 = row == 1;
        obj.unk72 = 4;
        lightning_web_update(&obj);
        assert(obj.active == (row == 0 ? 0 : 0x41) && g_Player.shot_count == (row == 0 ? 1 : 2));
        assert(g_Player.unk71 == (row == 1 ? 0xB : 0xF));
        break;
    case 2:
    case 3:
        obj.state = 0;
        g_Player.unk15 = row == 2 ? PLAYER_FACING_RIGHT : 0;
        lightning_web_init(&obj);
        assert(obj.state == 1 && obj.unk15 == g_Player.unk15 && obj.x_vel.val == (row == 2 ? 0x80000 : -0x80000));
        assert(obj.ext.weapon_1.lifetime == 0x69 && obj.ext.weapon_1.timer == 0x10 && obj.unk38 == (u8*)web_gfx.bank);
        break;
    case 4:
    case 5:
        obj.state = 1;
        obj.ext.weapon_1.timer = row == 4 ? 1 : 5;
        lightning_web_fly(&obj);
        assert(obj.state == (row == 4 ? 2 : 1) && obj.unk16 == (row == 4 ? 3 : 0));
        assert(obj.x_pos.i.hi == (row == 4 ? 100 : 108));
        break;
    case 6:
    case 7:
    case 8:
    case 9:
        if (row == 6)
            obj.x_pos.i.hi = 0x400;
        obj.ext.weapon_1.lifetime = row == 7 ? 1 : 5;
        obj.unk72 = row == 8 ? 8 : 0;
        obj.unk75 = 1;
        lightning_web_main(&obj);
        assert(obj.state == (row == 6 ? 3 : row <= 8 ? 4
                                                     : 2)
            && obj.unk75 == (row == 9));
        assert(obj.unk17 == (row == 7 || row == 8 ? 3 : 2) && obj.ext.weapon_1.lifetime == (row == 6 ? 5 : row == 7 ? 0
                                                                                                                    : 4));
        break;
    case 10:
        obj.animation_step.fields.relative_step = 0;
        lightning_web_spread(&obj);
        assert(obj.unk5 == 1 && obj.unk75 == 1 && obj.unk17 == 2 && obj.unk68 != NULL);
        break;
    case 11:
    case 12:
    case 13:
    case 14:
        obj.unk5 = 1;
        obj.unk76 = row != 13;
        obj.unk72 = row == 11 ? 1 : row == 14 ? 0
                                              : 2;
        obj.unk15 = row == 11 ? 0 : PLAYER_FACING_RIGHT;
        lightning_web_hang(&obj);
        assert(obj.unk5 == (row <= 12 ? 2 : 1) && obj.unk17 == (row <= 12 ? 4 : 2));
        assert(obj.unk15 == (row == 12 ? 0 : PLAYER_FACING_RIGHT));
        break;
    case 15:
    case 16:
        obj.unk5 = 2;
        obj.unk76 = row == 16;
        lightning_web_stuck(&obj);
        assert(obj.unk5 == (row == 15 ? 3 : 2) && obj.unk17 == (row == 15 ? 5 : 2));
        break;
    case 17:
    case 18:
        obj.unk5 = 3;
        obj.unk75 = 1;
        obj.animation_step.fields.relative_step = row == 17 ? 0 : 1;
        lightning_web_release(&obj);
        assert(obj.state == (row == 17 ? 4 : 2) && obj.unk75 == (row == 18));
        break;
    case 20:
        owner.ext.weapon_10.unk8F = 1;
        owner.x_pos.i.hi = 140;
        owner.y_pos.i.hi = 90;
        obj.owner = (struct MainObj*)&owner;
        obj.on_screen = 0;
        lightning_web_charged_part_wait(&obj);
        assert(obj.on_screen == 1 && obj.x_pos.i.hi == 140 && obj.y_pos.i.hi == 90 && obj.ext.weapon_10.timer == 0x10);
        break;
    default:
        obj.unk2 = 1;
        obj.previous_animation_index = 0xFF;
        lightning_web_charged_draw(&obj);
        assert(obj.previous_animation_index == GFX_DECODED_FRAME(obj.animation_step.fields.frame_index));
#ifndef MMX4_SATURN
        assert(vram_rect_ptr == vram_rect_ptrs + 1 && vram_rect_ptrs[0].rect.y == 0x40);
#endif
        break;
    }
    return 1;
}

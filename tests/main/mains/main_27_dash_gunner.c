#include "test_runtime.h"
#include "main/mains/main_27_dash_gunner.h"
#include "main/55C4.h"
#include "main/collision_bounds.h"
#include "main/object_motion.h"
#include "support/state_cases.h"
void dash_gunner_dash_brake(struct MainObj*);
void func_80059590(struct MainObj*);
extern union AnimationStep* dash_gunner_animations[12];
extern struct StageObjectRecord stage_object_records_10_0[62];
extern struct StageObjectRecord stage_object_records_3_1[71];
extern struct StageObjectRecord stage_object_records_3_0[58];
extern struct Unk_unk68 dash_gunner_box_0, dash_gunner_box_1, dash_gunner_box_2, dash_gunner_box_3, dash_gunner_box_4,
    dash_gunner_box_5, dash_gunner_box_6, dash_gunner_box_7, dash_gunner_box_8, dash_gunner_box_9;
static struct Unk_unk68* const dash_gunner_boxes[10] = {
    &dash_gunner_box_0,
    &dash_gunner_box_1,
    &dash_gunner_box_2,
    &dash_gunner_box_3,
    &dash_gunner_box_4,
    &dash_gunner_box_5,
    &dash_gunner_box_6,
    &dash_gunner_box_7,
    &dash_gunner_box_8,
    &dash_gunner_box_9,
};
extern struct Unk_unk68* D_8013B828;
extern struct Unk_unk68* D_8013B82C;
extern struct Unk_unk68* D_8013B830;
extern struct Unk_unk68* D_8013B834;

static u8 stop_entries[82 * 4];
static void expected_animation(struct MainObj* obj, u32 index)
{
    obj->unk17 = index;
    obj->previous_animation_index = 0xFF;
    ANIMATED_OBJECT(obj)->animation_cursor = dash_gunner_animations[index];
    obj->animation_step = *dash_gunner_animations[index];
}
static u32 dash_gunner_animation_transitions_dash_case(u32 mode)
{
    static const s16 player_x[8] = { 90, 110, 102, 98, 90, 110, 110, 100 };
    struct MainObj obj, expected;
    struct PlayerObj player_expected;
    struct BackgroundObj backgrounds_before[3];
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(stop_entries, 0, sizeof(stop_entries));
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    for (i = 0; i < 6; i++)
        D_8013E198[i] = -1;
    D_80141F50[2] = stop_entries;
    cur_random = 119;
    obj.active = 0x41;
    obj.id = 27;
    obj.state = 1;
    obj.unk5 = 6;
    obj.unk6 = 3;
    obj.unk15 = mode == 1 || mode == 3 || mode == 5 ? PLAYER_FACING_RIGHT : 0;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 100 * 65536 + 0x5678;
    obj.x_speed = 12345;
    obj.y_speed = 2 * 65536;
    obj.x_accel = 777;
    obj.ext.main_27.unk8C = mode >= 4 && mode <= 6 ? 1 : 9;
    obj.ext.main_27.unk82 = mode == 7 ? 1 : 9;
    obj.ext.main_27.unk89 = 6;
    obj.ext.main_27.unk88 = mode == 2 || mode == 3;
    obj.ext.main_27.unk84 = 100 * 65536;
    obj.animation_table = (const u8* const*)dash_gunner_animations;
    set_animation(&obj, 0);
    g_Player.x_pos.val = player_x[mode] * 65536;
    g_Player.y_pos.val = 100 * 65536;
    expected = obj;
    player_expected = g_Player;
    expected.ext.main_27.unk8C--;
    if (mode == 4 || mode == 5) {
        expected_animation(&expected, 3);
        expected.x_speed = 0;
        expected.unk5 = 5;
        expected.unk6 = 0;
    } else {
        expected.ext.main_27.unk82--;
        if (mode == 7) {
            expected.ext.main_27.unk82 = 30;
            expected.unk7C = 10;
            expected.x_speed = 0;
            expected.unk5 = 7;
            expected.unk6 = 0;
        } else {
            expected.ext.main_27.unk89--;
            assert(expected.animation_step.fields.duration == 3);
            expected.animation_step.fields.duration--;
            if (mode <= 1) {
                expected.ext.main_27.unk88 = 1;
                expected_animation(&expected, 7);
            }
            if (mode == 2 || mode == 3) {
                expected.ext.main_27.unk88 = 0;
                expected_animation(&expected, 1);
            }
            expected.x_speed = mode <= 1 ? (obj.unk15 ? 4 : -4) * 65536 : (obj.unk15 ? 2 : -2) * 65536;
            expected.x_pos.val += expected.x_speed;
            expected.y_pos.val -= expected.y_speed;
        }
    }
    func_80059640(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_expected)[i]);
    for (i = 0; i < sizeof(backgrounds_before) / 4; i++)
        assert(((u32*)background_objects)[i] == ((u32*)backgrounds_before)[i]);
    for (i = 0; i < 6; i++)
        assert(D_8013E198[i] == -1);
    for (i = 0; i < sizeof(stop_entries); i++)
        assert(stop_entries[i] == 0);
    assert(D_80141F50[2] == stop_entries && cur_random == (mode == 7 ? 376 : 119));
    i = (u8)obj.unk5 | ((u32)obj.unk17 << 8) | ((u32)obj.ext.main_27.unk88 << 16) | ((u32)obj.ext.main_27.unk82 << 24);
    return i;
}
static const u32 dash_gunner_animation_transitions_cases_expected[] = { 0x8010706u, 0x8010706u, 0x8000106u, 0x8000106u, 0x9000305u, 0x9000305u, 0x8000006u, 0x1E000007u };

static u32 dash_gunner_facing_start_dash_case(u32 mode)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before;
    u32 i, facing = mode >= 2 && mode < 4, turn = mode == 1 || mode == 2;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    obj.active = 0x41;
    obj.id = 27;
    obj.state = 1;
    obj.unk5 = 3;
    obj.unk15 = facing ? PLAYER_FACING_RIGHT : 0;
    obj.unk7C = mode == 4 ? 2 : 1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.x_speed = 0x5678;
    g_Player.x_pos.i.hi = mode == 1 || mode == 3 ? 110 : 90;
    obj.animation_table = (const u8* const*)dash_gunner_animations;
    set_animation(&obj, 0);
    expected = obj;
    player_before = g_Player;
    expected.animation_step.fields.duration--;
    expected.unk7C--;
    if (mode != 4) {
        expected.ext.main_27.unk8A = 1;
        expected.unk6 = 1;
        if (turn) {
            expected.unk5 = 4;
            expected.unk7C = 1;
            expected.unk17 = 2;
            expected.previous_animation_index = 0xFF;
            expected.animation_cursor = (const u8*)dash_gunner_animations[2];
            expected.animation_step = *dash_gunner_animations[2];
        } else {
            expected.unk7C = 20;
            expected.x_speed = facing ? 4 * 65536 : -4 * 65536;
        }
    }
    dash_gunner_dash_start(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return (u16)obj.unk7C | ((u32)(u8)obj.unk5 << 16) | ((u32)obj.unk17 << 24);
}
static const u32 dash_gunner_facing_start_cases_expected[] = { 0x30014u, 0x2040001u, 0x2040001u, 0x30014u, 0x30001u };

static struct GunnerInput {
    u8 shoot, facing, direction, full;
    s16 timer;
    s32 counter;
    s16 player_x;
};
enum { DASH_TICK,
    DASH_HELD,
    DASH_TURN_RIGHT,
    DASH_TURN_LEFT,
    DASH_STOP,
    SHOOT_BLOCKED_RIGHT,
    SHOOT_BLOCKED_LEFT,
    SHOOT_FULL,
    SHOOT_SPAWN,
    SHOOT_EDGE,
    SHOOT_BURST };
static const struct GunnerInput inputs[] = {
    { 0, 0, 0, 0, 3, 5, 0x40 },
    { 0, 0, 0, 0, 3, 1, 0x40 },
    { 0, 0x40, 0, 0, 1, 5, 0x40 },
    { 0, 0, 0, 0, 1, 5, 0x100 },
    { 0, 0, 0, 0, 1, 5, 0x40 },
    { 1, 0x40, 16, 0, 5, 0, 0 },
    { 1, 0, 2, 0, 5, 0, 0 },
    { 1, 0, 16, 1, 5, 0, 0 },
    { 1, 0, 16, 0, 1, 0, 0 },
    { 1, 0x40, 8, 0, 5, 0, 0 },
    { 1, 0, 20, 0, 4, 0, 0 },
};
#define SHOT_SLOT 4
static u32 steps[2];
static u32* table[8];
static struct MainObj gunner, expected;
static struct ShotObj want_shots[0x20];

static void zero(void* target, u32 size)
{
    u32 i;
    for (i = 0; i < size / 4; i++)
        ((u32*)target)[i] = 0;
}

static u32 dash_gunner_steps_run(u32 mode)
{
    const struct GunnerInput* input = &inputs[mode];
    union AnimationStep value;
    u32 i, difference = 0, spawned = 0;
    memset(&g_Player, 0, sizeof(g_Player));
    g_Player.x_pos.i.hi = input->player_x;
    zero(shot_objects, sizeof(shot_objects));
    for (i = 0; i < 0x20; i++)
        shot_objects[i].active = input->full || i != SHOT_SLOT;
    memcpy(want_shots, shot_objects, sizeof(want_shots));
    value.fields.duration = 4;
    value.fields.event = 0;
    value.fields.relative_step = 1;
    value.fields.frame_index = 2;
    steps[0] = value.packed;
    value.fields.duration = 6;
    steps[1] = value.packed;
    for (i = 0; i < COUNT(table); i++)
        table[i] = &steps[1];
    memset(&gunner, 0, sizeof(gunner));
    gunner.active = 0x41;
    gunner.id = 0x1B;
    gunner.unk2 = 3;
    gunner.state = 1;
    gunner.unk5 = input->shoot ? 5 : 3;
    gunner.unk6 = 2;
    gunner.unk15 = input->facing;
    gunner.unk40 = 0x0321;
    gunner.unk42 = 0x0654;
    gunner.x_pos.val = 0x00801111;
    gunner.y_pos.val = 0x00602222;
    gunner.x_accel = 0x1000;
    gunner.y_speed = 0x2000;
    gunner.unk7C = input->timer;
    gunner.sprite_frames = (const u8*)&steps[0];
    gunner.animation_table = table;
    gunner.animation_cursor = &steps[0];
    gunner.animation_step.packed = steps[0];
    gunner.ext.main_27.collision_direction = input->direction;
    gunner.ext.main_27.unk89 = 7;
    gunner.ext.main_27.unk8A = 8;
    gunner.ext.main_27.unk8C = input->counter;
    expected = gunner;

    if (!input->shoot) {
        dash_gunner_dash_end(&gunner);
        if (input->counter != 1)
            expected.ext.main_27.unk8C--;
        expected.animation_step.fields.duration--;
        expected.unk7C--;
        if (expected.unk7C == 0) {
            expected.ext.main_27.unk89 = 0;
            expected.ext.main_27.unk8A = 0;
            if ((input->facing == 0 && input->player_x > 0x80) || (input->facing != 0 && input->player_x < 0x80)) {
                expected.unk7C = 0x14;
                expected.x_accel = 0;
                expected.y_speed = 0;
                expected.unk5 = 4;
            } else {
                expected.unk5 = 6;
            }
            expected.unk6 = 0;
        }
    } else {
        u32 blocked = (input->direction > 8 && input->direction < 24) ? input->facing != 0
                                                                      : (input->direction < 8 || input->direction > 24) && input->facing == 0;
        dash_gunner_shoot_fire(&gunner);
        expected.animation_step.fields.duration--;
        if (blocked) {
            expected.unk7C = 0xA;
            expected.unk6 = 3;
        } else {
            expected.unk17 = 4;
            expected.previous_animation_index = 0xFF;
            expected.animation_cursor = &steps[1];
            expected.animation_step.packed = steps[1];
            if (!input->full) {
                struct ShotObj* shot = &want_shots[SHOT_SLOT];
                shot->active = 0x41;
                shot->id = 0xE;
                shot->unk2 = gunner.unk2;
                shot->unk40 = gunner.unk40;
                shot->unk42 = gunner.unk42;
                shot->animation_table = (u32**)gunner.animation_table;
                shot->unk3C = (void*)gunner.sprite_frames;
                shot->unk15 = gunner.unk15;
                shot->bg_offset = gunner.bg_offset;
                shot->x_pos.val = gunner.x_pos.val;
                shot->y_pos.val = gunner.y_pos.val;
                shot->state = 0;
                shot->x_vel = shot_objects[SHOT_SLOT].x_vel;
                shot->y_vel = shot_objects[SHOT_SLOT].y_vel;
                assert(shot->x_vel.val % 3 == 0 && shot->y_vel.val % 3 == 0);
                spawned = 1;
            }
            if (--expected.unk7C == 0) {
                expected.unk7C = 0xA;
                expected.unk6 = 3;
            } else {
                expected.unk7E = 0x14;
                expected.unk6 = 1;
            }
        }
    }
    for (i = 0; i < sizeof(gunner) / 4; i++)
        difference |= ((u32*)&gunner)[i] ^ ((u32*)&expected)[i];
    for (i = 0; i < sizeof(want_shots) / 4; i++)
        difference |= ((u32*)shot_objects)[i] ^ ((u32*)want_shots)[i];
    assert(difference == 0);
    i = (u8)gunner.unk5 | ((u32)(u8)gunner.unk6 << 8) | ((u32)(u16)gunner.unk7C << 16) | (spawned << 31);
    i ^= (u32)shot_objects[SHOT_SLOT].x_vel.val ^ ((u32)shot_objects[SHOT_SLOT].y_vel.val << 3);
    return i;
}

static const u32 dash_gunner_steps_cases_expected[] = { 0x20203u, 0x20203u, 0x140004u, 0x140004u, 0x6u, 0xA0305u, 0xA0305u, 0x40105u, 0x7FF70305u, 0x801C0105u, 0x8011E67Cu };

static u32 turn_case(u32 mode, u32 observation)
{
    struct MainObj obj, before;
    u32 i, animation = mode == 0 ? 1 : 7;
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 27;
    obj.state = 1;
    obj.unk5 = 3;
    obj.unk6 = 1;
    obj.unk15 = mode == 2 ? PLAYER_FACING_RIGHT : 0;
    obj.ext.main_27.unk8A = mode == 0 ? 0 : 1;
    obj.x_speed = 65536;
    obj.y_speed = -65536;
    obj.unk7C = 0x7777;
    obj.hp = 0x27;
    obj.animation_table = (const u8* const*)dash_gunner_animations;
    set_animation_frame(&obj, 2, 6);
    before = obj;
    dash_gunner_turn_flip(&obj);
    before.unk15 ^= PLAYER_FACING_RIGHT;
    before.unk7C = 0x14;
    before.unk17 = animation;
    before.previous_animation_index = 0xFF;
    before.animation_cursor = (const u8*)dash_gunner_animations[animation];
    before.animation_step = *dash_gunner_animations[animation];
    if (mode == 0)
        before.unk6 = 2;
    else {
        before.unk5 = 7;
        before.unk6 = 1;
        before.x_speed = mode == 2 ? -4 * 65536 : 4 * 65536;
    }
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    return observation == 0 ? C_TEST_STEP(obj.animation_step.packed) : (u8)obj.unk5 | ((u32)(u8)obj.unk6 << 8) | ((u32)C_TEST_PSX_FACING(obj.unk15) << 16);
}
static const u32 dash_gunner_turn_animation_cases_expected[] = { 0x4010003u, 0x400203u, 0x26010002u, 0x400107u, 0x26010002u, 0x107u };
static u32 dash_gunner_turn_animation_cases_row(u32 row)
{
    return turn_case(row / 2, row % 2);
}

#include "support/enemy_world.h"

static struct MainObj* dg_spawn(u32 stage, u32 substage, u32 kind, struct StageObjectRecord* record)
{
    return world_spawn(27, stage, substage, kind, record);
}

static void dg_check_boxes(u32 first)
{
    assert(D_8013B828 == dash_gunner_boxes[first]);
    assert(D_8013B82C == dash_gunner_boxes[first + 1]);
    assert(D_8013B830 == dash_gunner_boxes[first + 3]);
    assert(D_8013B834 == dash_gunner_boxes[first + 2]);
}
static const u32 dash_gunner_dash_move_expected[] = { 1u };
static u32 test_dash_gunner_dash_move(u32 row)
{
    struct MainObj* obj = dg_spawn(3, 0, 2, &stage_object_records_3_0[25]);
    u32 observed, i;
    func_80058740(obj);
    obj->x_pos.val = 0x00CC0000;
    obj->y_pos.val = 0x00C80000;
    obj->x_speed = 0xFFFE0000;
    obj->y_speed = 0;
    obj->x_accel = 0;
    obj->gravity = 0;
    obj->unk5 = 6;
    obj->unk6 = 0;
    obj->unk7C = 0;
    obj->unk7E = 0;
    obj->unk15 = 0;
    obj->unk17 = 1;
    obj->ext.main_27.unk82 = 12;
    obj->ext.main_27.unk84 = 0;
    obj->ext.main_27.unk88 = 0;
    obj->ext.main_27.unk89 = 0;
    obj->ext.main_27.unk8A = 0;
    obj->ext.main_27.unk8B = 0;
    obj->ext.main_27.unk8C = 150;
    obj->ext.main_27.collision_direction = 0;
    obj->animation_step.packed = C_TEST_STEP(0x06010003);
    obj->previous_animation_index = 0xFF;
    obj->animation_cursor = (const u8*)(dash_gunner_animations[1] + 2);
    cur_random = 5;
    for (i = 0; i < 132; ++i) {
        if (i == 131)
            cur_random = 0;
        g_Player.x_pos.i.hi = obj->x_pos.i.hi - 100;
        g_Player.y_pos.i.hi = obj->y_pos.i.hi;
        func_80059640(obj);
    }
    assert(obj->unk5 == 7 && obj->unk6 == 0 && obj->ext.main_27.unk8C == 18);
    g_Player.x_pos.i.hi = obj->x_pos.i.hi - 100;
    for (i = 0; i < 10; ++i)
        dash_gunner_dash_start(obj);
    for (i = 0; i < 17; ++i)
        dash_gunner_dash_move(obj);
    assert(obj->unk5 == 7 && obj->unk6 == 1 && obj->ext.main_27.unk8C == 1 && obj->unk7C == 3);
    world_snapshot();
    animate_object(ANIMATED_OBJECT(world_expected));
    move_object(MOVING_OBJECT(world_expected));
    --world_expected->unk7C;
    dash_gunner_dash_move(obj);
    world_check();
    observed = obj->ext.main_27.unk8C;
    return c_test_observe(0, row, &observed, dash_gunner_dash_move_expected, 1);
}

static const u32 dash_gunner_run_move_expected[] = { 4u };
static u32 test_dash_gunner_run_move(u32 row)
{
    struct MainObj* obj = dg_spawn(10, 0, 8, &stage_object_records_10_0[28]);
    u32 observed, i;
    func_80058740(obj);
    assert(obj->unk5 == 2 && obj->unk6 == 0);
    for (i = 0; i < 47; ++i)
        dash_gunner_run_move(obj);
    assert(obj->unk5 == 2 && obj->unk6 == 0);
    assert(obj->ext.main_27.unk91 == 1 && obj->ext.main_27.unk90 == 1);
    world_snapshot();
    move_object(MOVING_OBJECT(world_expected));
    animate_object(ANIMATED_OBJECT(world_expected));
    --world_expected->ext.main_27.unk8C;
    world_expected->ext.main_27.unk91 = 96;
    world_expected->unk7C = 20;
    world_expected->y_speed = 0;
    world_expected->unk5 = 4;
    world_expected->unk6 = 0;
    dash_gunner_run_move(obj);
    dg_check_boxes(0);
    world_check();
    observed = obj->unk5;
    return c_test_observe(0, row, &observed, dash_gunner_run_move_expected, 1);
}

static const u32 func_80058740_0_expected[] = { 2u };
static u32 test_func_80058740_0(u32 row)
{
    struct MainObj* obj = dg_spawn(10, 0, 8, &stage_object_records_10_0[28]);
    u32 observed;
    world_snapshot();
    world_expected->hp = 6;
    world_expected->animation_table = (const u8* const*)dash_gunner_animations;
    world_expected->unk16 = VISUAL_SATURN_LAYER(6);
    world_expected->unk18 = world_expected->x_pos;
    world_expected->unk1C = world_expected->y_pos;
    world_expected->state = 1;
    world_expected->x_speed = -0x18000;
    world_expected->ext.main_27.unk90 = 1;
    world_expected->ext.main_27.unk91 = 48;
    world_expected->unk5 = 2;
    world_expected->contact_damage = 6;
    world_expected->terrain_box = dash_gunner_boxes[4];
    set_animation(world_expected, 1);
    func_80058740(obj);
    dg_check_boxes(0);
    world_check();
    observed = obj->unk5;
    return c_test_observe(0, row, &observed, func_80058740_0_expected, 1);
}

static const u32 func_80058740_1_expected[] = { 3u };
static u32 test_func_80058740_1(u32 row)
{
    struct MainObj* obj = dg_spawn(3, 1, 7, &stage_object_records_3_1[18]);
    u32 observed;
    world_snapshot();
    world_expected->hp = 6;
    world_expected->animation_table = (const u8* const*)dash_gunner_animations;
    world_expected->unk16 = VISUAL_SATURN_LAYER(6);
    world_expected->unk18 = world_expected->x_pos;
    world_expected->unk1C = world_expected->y_pos;
    world_expected->state = 1;
    world_expected->unk15 = PLAYER_FACING_RIGHT;
    world_expected->ext.main_27.unk82 = 30;
    world_expected->ext.main_27.unk8C = 300;
    world_expected->ext.main_27.unk89 = 20;
    world_expected->ext.main_27.unk80 = 1;
    world_expected->ext.main_27.unk88 = 1;
    world_expected->unk7A = 1;
    world_expected->unk5 = 3;
    world_expected->contact_damage = 7;
    world_expected->terrain_box = dash_gunner_boxes[9];
    set_animation(world_expected, 1);
    func_80058740(obj);
    dg_check_boxes(5);
    world_check();
    observed = obj->unk5;
    return c_test_observe(0, row, &observed, func_80058740_1_expected, 1);
}

struct func_80058AC8_0_case {
    u32 x, player_x, clamped_x;
    u32 expected[1];
};
static const struct func_80058AC8_0_case func_80058AC8_0_cases[] = {
    { 31, 31, 32, { 3u } },
    { 2433, 2433, 2432, { 3u } },
};
static u32 test_func_80058AC8_0(u32 row)
{
    const struct func_80058AC8_0_case* c = &func_80058AC8_0_cases[row];
    struct MainObj* obj = dg_spawn(3, 1, 7, &stage_object_records_3_1[18]);
    u32 observed;
    func_80058740(obj);
    obj->x_pos.i.hi = c->x;
    g_Player.x_pos.i.hi = c->player_x;
    assert(obj->unk5 == 3 && obj->unk6 == 0);
    world_snapshot();
    world_expected->unk18 = world_expected->x_pos;
    world_expected->unk1C = world_expected->y_pos;
    world_expected->x_pos.i.hi = c->clamped_x;
    func_80058AC8(obj);
    dg_check_boxes(5);
    world_check();
    observed = obj->unk5;
    return c_test_observe(0, row, &observed, c->expected, 1);
}

static const u32 func_80058AC8_1_expected[] = { 2u };
static u32 test_func_80058AC8_1(u32 row)
{
    struct MainObj* obj = dg_spawn(3, 0, 0, &stage_object_records_3_0[22]);
    u32 observed;
    func_80058740(obj);
    obj->x_pos.i.hi = 1923;
    g_Player.x_pos.i.hi = 1800;
    background_objects[0].x_pos.i.hi = 1840;
    background_objects[0].y_pos.i.hi = 100;
    assert(obj->unk5 == 2 && obj->unk6 == 0);
    world_snapshot();
    world_expected->unk18 = world_expected->x_pos;
    world_expected->unk1C = world_expected->y_pos;
    move_object(MOVING_OBJECT(world_expected));
    animate_object(ANIMATED_OBJECT(world_expected));
    --world_expected->ext.main_27.unk8C;
    world_expected->x_pos.i.hi = 1920;
    world_expected->ext.main_27.saved_unk5 = 2;
    world_expected->ext.main_27.unk84 = g_Player.x_pos.val;
    world_expected->attack_box = (const u8*)dash_gunner_boxes[2];
    world_expected->collision_data = (const u16*)D_801060F0;
    world_expected->hurt_box = (const u8*)dash_gunner_boxes[0];
    world_expected->on_screen = 1;
    func_80058AC8(obj);
    world_check();
    observed = obj->unk5;
    return c_test_observe(0, row, &observed, func_80058AC8_1_expected, 1);
}

struct func_80059640_case {
    u32 unk8C, unk15, x_pos_hi, unk82, unk89, unk88, g_Player_y_pos_hi, obj_y_pos_hi, unk84, x_pos;
    u32 collision_flags;
    u32 expected[10];
};
static const struct func_80059640_case func_80059640_cases[] = {
    { 0, 255, 0, 0, 255, 255, 0, 0, 295388, 948736, 0, { 0xFFu, 0xFFu, 0xFEu, 0xFFFFFFFFu, 0u, 0u, 0u, 0u, 0x40000u, 0u } },
    { 0, 0, -2, 0, 0, 255, 0, 0, 524353, 64, 0, { 0xFFu, 0xFFu, 0u, 0xFFFFFFFFu, 4u, 0u, 0x14u, 0xFFFFE000u, 0u, 0u } },
    { 1, 255, 0, 1, 0, 0, 0, 0, 0, 0, 0, { 0x1Eu, 0u, 0u, 0u, 7u, 0u, 0xAu, 0u, 0u, 0u } },
    { 1, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, { 0x1Eu, 0u, 0u, 0u, 7u, 0u, 0xAu, 0u, 0u, 0u } },
    { 0, 255, 0, 0, 255, 255, 0, 0, 295388, 948736, 1, { 0xFFu, 0xFFu, 0xFEu, 0xFFFFFFFFu, 4u, 0u, 0x14u, 0u, 0u, 0u } },
    { 0, 0, 0, 0, 255, 255, 0, 0, 295388, 948736, 2, { 0xFFu, 0xFFu, 0xFEu, 0xFFFFFFFFu, 4u, 0u, 0x14u, 0u, 0u, 0u } },
    { 0, 0, 15, 0, 0, 255, 0, 0, -981883, -565921, 0, { 0xFFu, 0xFFu, 0u, 0xFFFFFFFFu, 0u, 0u, 0u, 0u, 0xFFFC0000u, 0u } },
    { 0, 0, 0, 0, 255, 0, 3912, 4096, 0, 0, 0, { 0xFFu, 0u, 0xFEu, 0xFFFFFFFFu, 0u, 0u, 0u, 0u, 0xFFFE0000u, 0u } },
};
static u32 test_func_80059640(u32 row)
{
    const struct func_80059640_case* c = &func_80059640_cases[row];
    u32 observed_values[10];
    struct MainObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    memset(&cur_random, 0, sizeof(cur_random));
    obj.ext.main_27.unk8C = c->unk8C;
    obj.unk15 = c->unk15;
    obj.x_pos.i.hi = c->x_pos_hi;
    obj.ext.main_27.unk82 = c->unk82;
    obj.ext.main_27.unk89 = c->unk89;
    obj.ext.main_27.unk88 = c->unk88;
    g_Player.y_pos.i.hi = c->g_Player_y_pos_hi;
    obj.y_pos.i.hi = c->obj_y_pos_hi;
    obj.ext.main_27.unk84 = c->unk84;
    g_Player.x_pos.val = c->x_pos;
    obj.collision_flags = c->collision_flags;
    func_80059640(&obj);
    observed_values[0] = (u32)obj.ext.main_27.unk82;
    observed_values[1] = (u32)obj.ext.main_27.unk88;
    observed_values[2] = (u32)obj.ext.main_27.unk89;
    observed_values[3] = (u32)obj.ext.main_27.unk8C;
    observed_values[4] = (u32)obj.unk5;
    observed_values[5] = (u32)obj.unk6;
    observed_values[6] = (u32)obj.unk7C;
    observed_values[7] = (u32)obj.x_accel;
    observed_values[8] = (u32)obj.x_speed;
    observed_values[9] = (u32)obj.y_speed;
    return c_test_observe(0, row, observed_values, c->expected, 10);
}

#define DG(sub) (state_reset(3, sub, 0), so.x_pos.i.hi = 0x80, so.y_pos.i.hi = 0x60)
static void dg_aim_wait(void)
{
    DG(1);
    so.unk7C = 2;
    func_80059590(&so);
}
static void dg_aim_dash_left(void)
{
    DG(1);
    so.unk7C = 1;
    func_80059590(&so);
    state_extra = so.ext.main_27.unk8C;
}
static void dg_aim_dash_right(void)
{
    DG(1);
    so.unk7C = 1;
    so.unk15 = PLAYER_FACING_RIGHT;
    func_80059590(&so);
}
static void dg_aim_fire(void)
{
    DG(1);
    so.unk7C = 1;
    so.ext.main_27.unk80 = 1;
    func_80059590(&so);
    state_extra = so.ext.main_27.unk8C | so.ext.main_27.unk89 << 16;
}
static void dg_brake_slide(void)
{
    DG(2);
    so.ext.main_27.unk8C = 3;
    so.x_speed = 0x10000;
    so.x_accel = -0x1000;
    dash_gunner_dash_brake(&so);
    state_extra = so.ext.main_27.unk8C;
}
static void dg_brake_stop(void)
{
    DG(2);
    so.ext.main_27.unk8C = 1;
    dash_gunner_dash_brake(&so);
    state_extra = so.ext.main_27.unk8C;
}

static void (*const dash_gunner_aim_cases[])(void) = {
    dg_aim_wait,
    dg_aim_dash_left,
    dg_aim_dash_right,
    dg_aim_fire,
    dg_brake_slide,
    dg_brake_stop,
};
static const u32 dash_gunner_aim_expected[] = { 0x103u, 1u, 0x800000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 2u, 0u, 0x800000u, 0xFFFE8000u, 0u, 0u, 1u, 0u, 0xB4u, 0u, 2u, 0u, 0x800000u, 0x18000u, 0u, 0u, 0x4001u, 0u, 0u, 0u, 6u, 0u, 0x800000u, 0u, 0u, 0u, 1u, 0u, 0x14012Cu, 0u, 0x203u, 0u, 0x810000u, 0x11000u, 0u, 0xFFFFF000u, 0u, 0u, 2u, 0u, 0x303u, 0xAu, 0x800000u, 0u, 0u, 0u, 0u, 0u, 1u, 0u };

static u32 test_dash_gunner_aim(u32 row)
{
    return state_run(dash_gunner_aim_cases[row], row, &dash_gunner_aim_expected[row * 10]);
}

static const struct {
    s32 speed, wait;
    u8 phase, facing, mode, aim_wait, direction, aim_timer, airborne, volley, retries;
} dash_gunner_spawn_cases[] = {
    { -0x18000, 30, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0x18000, 30, 3, PLAYER_FACING_RIGHT, 0, 0, 0, 0, 1, 0, 0 },
    { 0, 300, 6, 0, 1, 30, 0, 20, 0, 0, 0 },
    { 0, 300, 3, PLAYER_FACING_RIGHT, 1, 30, 1, 20, 1, 0, 0 },
    { -0x18000, 30, 2, 0, 0, 0, 0, 0, 0, 0, 0 },
    { 0x18000, 30, 3, PLAYER_FACING_RIGHT, 0, 0, 0, 0, 1, 0, 0 },
    { 0, 300, 6, 0, 1, 30, 0, 20, 0, 0, 0 },
    { 0, 300, 3, PLAYER_FACING_RIGHT, 1, 30, 1, 20, 1, 0, 0 },
    { -0x18000, 0, 2, 0, 0, 0, 0, 0, 0, 1, 0 },
    { 0x18000, 0, 2, PLAYER_FACING_RIGHT, 0, 0, 0, 0, 0, 1, 0 },
    { -0x18000, 0, 2, 0, 0, 0, 0, 0, 0, 2, 2 },
    { 0x18000, 0, 2, PLAYER_FACING_RIGHT, 0, 0, 0, 0, 0, 2, 2 },
};

static u32 test_dash_gunner_spawn_subtypes(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before;
    u32 i, first = row >= 4 && row < 8 ? 5 : 0;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(D_80141F50, 0, sizeof(D_80141F50));
    for (i = 0; i < 6; i++)
        D_8013E198[i] = -1;
    g_Player.bg_offset = row % 3;
    player_before = g_Player;
    obj.active = 0x41;
    obj.id = 27;
    obj.unk2 = row;
    obj.x_pos.val = 0x1281234;
    obj.y_pos.val = 0x805678;
    obj.hp = 1;
    obj.invincibility_timer = 9;
    obj.air_state = 1;
    obj.collision_flags = 15;
    obj.hurt_box = obj.attack_box = (const u8*)dash_gunner_boxes[0];
    obj.x_speed = 123;
    obj.y_speed = -456;
    obj.x_accel = 789;
    obj.gravity = 321;
    obj.ext.main_27.unk8B = 1;
    expected = obj;
    expected.hp = 6;
    expected.invincibility_timer = 0;
    expected.air_state = 0;
    expected.collision_flags = 0;
    expected.bg_offset = row % 3;
    expected.animation_table = (const u8* const*)dash_gunner_animations;
    expected.unk16 = VISUAL_SATURN_LAYER(6);
    expected.hurt_box = expected.attack_box = NULL;
    expected.x_speed = dash_gunner_spawn_cases[row].speed;
    expected.y_speed = expected.x_accel = expected.gravity = 0;
    expected.unk18 = obj.x_pos;
    expected.unk1C = obj.y_pos;
    expected.unk5 = dash_gunner_spawn_cases[row].phase;
    expected.unk15 = dash_gunner_spawn_cases[row].facing;
    expected.unk7A = DEMO_ALT(dash_gunner_spawn_cases[row].airborne, 0);
    expected.ext.main_27.unk80 = dash_gunner_spawn_cases[row].mode;
    expected.ext.main_27.unk82 = dash_gunner_spawn_cases[row].aim_wait;
    expected.ext.main_27.unk88 = dash_gunner_spawn_cases[row].direction;
    expected.ext.main_27.unk89 = dash_gunner_spawn_cases[row].aim_timer;
    expected.ext.main_27.unk8B = 0;
    expected.ext.main_27.unk8C = dash_gunner_spawn_cases[row].wait;
    expected.ext.main_27.unk90 = dash_gunner_spawn_cases[row].volley;
    expected.ext.main_27.unk91 = row >= 8 ? 48 : 0;
    expected.ext.main_27.unk92 = dash_gunner_spawn_cases[row].retries;
    expected.contact_damage = first ? DEMO_ALT(7, 4) : DEMO_ALT(6, 3);
    expected.terrain_box = dash_gunner_boxes[first + 4];
    expected_animation(&expected, 1);
    expected.state = 1;
    func_80058740(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    dg_check_boxes(first);
    return 1;
}

extern union AnimationStep* dash_gunner_animations[];
static u32 stop_entries_dash_gunner_repeat_limits[0x52];
static u32 repeat(u32 row)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before = engine_obj;
    u32 mode = row % 3, timer = row / 3 % 2, repeats = row / 6 % 2, duration = row / 12 % 2, wall = row / 24 % 3, face = row / 72, i;
    memset(&obj, 0, sizeof(obj));
    memset(stop_entries_dash_gunner_repeat_limits, 0, sizeof(stop_entries_dash_gunner_repeat_limits));
    D_80141F50[2] = (u8*)stop_entries_dash_gunner_repeat_limits;
    obj.active = 0x41;
    obj.id = 27;
    obj.state = 1;
    obj.unk5 = 2;
    obj.unk6 = 1;
    obj.unk15 = face ? PLAYER_FACING_RIGHT : 0;
    obj.x_pos.val = 160 * 65536 + 0x1234;
    obj.y_pos.val = 120 * 65536 + 0x5678;
    obj.x_speed = face ? 0x20000 : -0x20000;
    obj.y_speed = 0x12345;
    obj.collision_flags = wall;
    obj.unk7C = 9;
    obj.ext.main_27.unk90 = mode;
    obj.ext.main_27.unk91 = timer ? 2 : 1;
    obj.ext.main_27.unk92 = repeats ? 2 : 1;
    obj.ext.main_27.unk8C = duration ? 2 : 1;
    obj.animation_table = (const u8* const*)dash_gunner_animations;
    set_animation(&obj, 2);
    assert(obj.animation_step.packed == C_TEST_STEP(0x0C010002));
    expected = obj;
    expected.x_pos.val += obj.x_speed;
    expected.y_pos.val -= obj.y_speed;
    expected.animation_step.fields.duration = 1;
    expected.ext.main_27.unk8C--;
    if (!duration) {
        expected.unk17 = 3;
        expected.previous_animation_index = 255;
        expected.animation_cursor = (const u8*)dash_gunner_animations[3];
        expected.animation_step.packed = C_TEST_STEP(0x12010002);
        expected.x_speed = 0;
        expected.unk5 = 5;
        expected.unk6 = 0;
    } else {
        if (mode)
            expected.ext.main_27.unk91--;
        if (mode && !timer) {
            expected.ext.main_27.unk91 = mode == 2 ? 48 : 96;
            if (mode == 2)
                expected.ext.main_27.unk92--;
            if (mode == 2 && !repeats) {
                expected.ext.main_27.unk92 = 2;
                expected.unk17 = 3;
                expected.previous_animation_index = 255;
                expected.animation_cursor = (const u8*)dash_gunner_animations[3];
                expected.animation_step.packed = C_TEST_STEP(0x12010002);
                expected.x_speed = 0;
                expected.unk5 = 5;
                expected.unk6 = 0;
            } else {
                expected.unk7C = 20;
                expected.y_speed = 0;
                expected.unk5 = 4;
                expected.unk6 = 0;
            }
        }
        if (!(mode == 2 && !timer && !repeats) && (face ? wall == 1 : wall == 2)) {
            expected.unk7C = 20;
            expected.y_speed = 0;
            expected.unk5 = 4;
            expected.unk6 = 0;
        }
    }
    dash_gunner_run_move(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_80141F50[2] == (u8*)stop_entries_dash_gunner_repeat_limits);
    for (i = 0; i < COUNT(stop_entries_dash_gunner_repeat_limits); i++)
        assert(stop_entries_dash_gunner_repeat_limits[i] == 0);
    return 1;
}

void func_80058740(struct MainObj*);
void func_80058AC8(struct MainObj*);
void dash_gunner_wait_for_player(struct MainObj*);
void dash_gunner_explode(struct MainObj*);
void dash_gunner_turn_brake(struct MainObj*);
void dash_gunner_turn_flip(struct MainObj*);
void func_80059154(struct MainObj*);
void dash_gunner_shoot_raise(struct MainObj*);
void dash_gunner_shoot_aim(struct MainObj*);
void dash_gunner_shoot_fire(struct MainObj*);
void dash_gunner_shoot_wait(struct MainObj*);
void dash_gunner_shoot_lower(struct MainObj*);
void func_80059640(struct MainObj*);
void dash_gunner_dash_move(struct MainObj*);
void dash_gunner_dash_end(struct MainObj*);
#define DG2(step, sub) (state_reset(step, sub, 0), so.x_pos.i.hi = 0x80, so.y_pos.i.hi = 0x60, so.active = 0x41, so.state = 1, memset(weapon_objects, 0, sizeof(weapon_objects)), SPIKE_IMMUNE_SET(g_Player, 1))
#define DG2X() (state_extra = so.ext.main_27.unk8B | so.ext.main_27.unk88 << 8 | (u32)so.state << 16 | (u32)so.ext.main_27.unk89 << 24)
#define DG2MAIN(setup) (DG2(5, 3), so.unk7C = 5, so.ext.main_27.saved_unk5 = 5, D_8013B828 = &dash_gunner_box_0, D_8013B82C = &dash_gunner_box_1, D_8013B830 = &dash_gunner_box_3, D_8013B834 = &dash_gunner_box_2, setup, func_80058AC8(&so), DG2X())
static void dg2_main_stage3_raised(void)
{
    DG2MAIN((engine_obj.stage = 3, so.x_pos.i.hi = 0x10, so.ext.main_27.unk8B = 1)), engine_obj.stage = 0;
}
static void dg2_main_right_front(void) { DG2MAIN((so.unk15 = PLAYER_FACING_RIGHT, g_Player.x_pos.i.hi = 0xC0)); }
static void dg2_main_defeat_behind(void) { DG2MAIN((g_Player.x_pos.i.hi = 0xC0, so.hp = 1, state_hit(&so, 0, 0, 1))); }
static void dg2_main_past_end(void) { DG2MAIN(so.x_pos.i.hi = 0x790); }
static void dg2_wait_then_hop(void) { DG2(3, 0), so.ext.main_27.unk80 = 1, so.unk7A = 1, g_Player.x_pos.i.hi = 0x140, dash_gunner_wait_for_player(&so), DG2X(); }
static void dg2_brake_stop(void) { DG2(4, 0), so.unk7C = 1, so.x_speed = 0x100, so.x_accel = 0x100, dash_gunner_turn_brake(&so), DG2X(); }
static void dg2_brake(void) { DG2(4, 0), so.unk7C = 2, so.x_speed = -0x8000, so.x_accel = 0x100, dash_gunner_turn_brake(&so), DG2X(); }
static void dg2_flip_wait(void) { DG2(4, 1), dash_gunner_turn_flip(&so), DG2X(); }
#define TURN_END(timer, hop, facing) (DG2(4, 2), so.unk7C = timer, so.ext.main_27.unk80 = hop, so.unk15 = facing, func_80059154(&so), DG2X())
static void dg2_turn_end_wait(void)
{
    TURN_END(2, 0, 0);
}
static void dg2_turn_end_left(void) { TURN_END(1, 0, 0); }
static void dg2_turn_end_right(void) { TURN_END(1, 0, PLAYER_FACING_RIGHT); }
static void dg2_turn_end_hop(void) { TURN_END(1, 1, 0); }
static void dg2_raise_lock(void) { DG2(5, 0), so.animation_step.fields.event = 2, dash_gunner_shoot_raise(&so), DG2X(); }
static void dg2_raise_done(void) { DG2(5, 0), so.animation_step.fields.event = 1, dash_gunner_shoot_raise(&so), DG2X(); }
#define AIM(count, facing) (DG2(5, 1), so.unk7E = count, so.unk15 = facing, g_Player.x_pos.i.hi = 0x40, g_Player.y_pos.i.hi = 0x60, dash_gunner_shoot_aim(&so), DG2X(), state_extra ^= so.ext.main_27.collision_direction << 8)
static void dg2_aim_wait(void)
{
    AIM(2, 0);
}
static void dg2_aim_left(void) { AIM(1, 0); }
static void dg2_aim_right(void) { AIM(1, PLAYER_FACING_RIGHT); }
static void dg2_fire_behind_left(void) { DG2(5, 2), so.unk7C = 3, so.ext.main_27.collision_direction = 25, dash_gunner_shoot_fire(&so), DG2X(); }
static void dg2_fire_right(void) { DG2(5, 2), so.unk7C = 3, so.unk15 = PLAYER_FACING_RIGHT, so.ext.main_27.collision_direction = 4, dash_gunner_shoot_fire(&so), DG2X(), state_extra ^= shot_objects[0].x_vel.val; }
static void dg2_shoot_wait_end(void) { DG2(5, 3), so.unk7C = 1, dash_gunner_shoot_wait(&so), DG2X(); }
static void dg2_lower_unlock(void) { DG2(5, 4), so.ext.main_27.unk8B = 1, so.animation_step.fields.event = 2, dash_gunner_shoot_lower(&so), DG2X(); }
static void dg2_lower_done(void) { DG2(5, 4), so.animation_step.fields.event = 1, dash_gunner_shoot_lower(&so), DG2X(); }
#define HOP(setup) (DG2(6, 0), so.ext.main_27.unk8C = 5, so.ext.main_27.unk82 = 5, so.ext.main_27.unk89 = 3, so.ext.main_27.unk84 = 0x800000, setup, func_80059640(&so), DG2X())
static void dg2_hop_right_close(void)
{
    HOP((so.unk15 = PLAYER_FACING_RIGHT, g_Player.x_pos.val = 0x820000, g_Player.y_pos.i.hi = 0x60));
}
static void dg2_dash_move_end(void) { DG2(7, 1), so.unk7C = 1, so.ext.main_27.unk8C = 5, so.x_speed = 0x40000, dash_gunner_dash_move(&so), DG2X(); }
static void dg2_dash_end_right(void) { DG2(7, 3), so.unk7C = 1, so.unk15 = PLAYER_FACING_RIGHT, so.ext.main_27.unk8C = 5, g_Player.x_pos.i.hi = 0xC0, dash_gunner_dash_end(&so), DG2X(); }
static void dg2_hop_right_turn(void) { HOP((so.unk15 = PLAYER_FACING_RIGHT, so.ext.main_27.unk89 = 0, g_Player.x_pos.i.hi = 0x40, g_Player.y_pos.i.hi = 0x200)); }
#define EXPLODE(count, tick) (DG2(0, 0), so.state = 2, so.unk7C = count, so.unk7E = tick, dash_gunner_explode(&so), DG2X())
static void dg2_explode_done(void)
{
    EXPLODE(1, 3);
}
static void dg2_explode_burst(void) { EXPLODE(5, 1); }
static void dg2_explode_wait(void) { EXPLODE(5, 3); }
static void (*const dg2_cases[])(void) = {
    dg2_main_stage3_raised,
    dg2_main_right_front,
    dg2_main_defeat_behind,
    dg2_main_past_end,
    dg2_wait_then_hop,
    dg2_brake_stop,
    dg2_brake,
    dg2_flip_wait,
    dg2_turn_end_wait,
    dg2_turn_end_left,
    dg2_turn_end_right,
    dg2_turn_end_hop,
    dg2_raise_lock,
    dg2_raise_done,
    dg2_aim_wait,
    dg2_aim_left,
    dg2_aim_right,
    dg2_fire_behind_left,
    dg2_fire_right,
    dg2_shoot_wait_end,
    dg2_lower_unlock,
    dg2_lower_done,
    dg2_hop_right_close,
    dg2_dash_move_end,
    dg2_dash_end_right,
    dg2_hop_right_turn,
    dg2_explode_done,
    dg2_explode_burst,
    dg2_explode_wait,
};
static const u32 dg2_expected[] = {
    0x305u,
    0x4u,
    0x200000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x3u,
    0x10001u,
    0x41000000u,
    0x305u,
    0x4u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x3u,
    0x10000u,
    0x41000000u,
    0x305u,
    0x60020u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x80000000u,
    0x3u,
    0x20000u,
    0x41002100u,
    0x305u,
    0x4u,
    0x7800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x3u,
    0x30000u,
    0x41000000u,
    0x7u,
    0x1u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x104u,
    0x0u,
    0x800100u,
    0x0u,
    0x0u,
    0x0u,
    0x2u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x4u,
    0x1u,
    0x7F8000u,
    0xFFFF7F00u,
    0x0u,
    0x100u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x104u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x204u,
    0x1u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x2u,
    0x0u,
    0x800000u,
    0xFFFE8000u,
    0x0u,
    0x0u,
    0x1u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x2u,
    0x0u,
    0x800000u,
    0x18000u,
    0x0u,
    0x0u,
    0x4001u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x6u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x0u,
    0x14010000u,
    0x41000000u,
    0x5u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10001u,
    0x41000000u,
    0x105u,
    0x1E0004u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x105u,
    0x10000u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x205u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x11000u,
    0x41000000u,
    0x205u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x0u,
    0x11000u,
    0x41000000u,
    0x305u,
    0xAu,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x105u,
    0x140002u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4004u,
    0x0u,
    0x31F0Fu,
    0x41410000u,
    0x405u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x6u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x405u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x505u,
    0xAu,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x1u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x6u,
    0x0u,
    0x820000u,
    0x20000u,
    0x0u,
    0x0u,
    0x4000u,
    0x0u,
    0x2010000u,
    0x41000000u,
    0x207u,
    0x0u,
    0x840000u,
    0x40000u,
    0x0u,
    0xFFFFE000u,
    0x1u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x6u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x4u,
    0x14u,
    0x800000u,
    0x0u,
    0x0u,
    0xFFFFE000u,
    0x4000u,
    0x0u,
    0x10000u,
    0x41000000u,
    0x0u,
    0x30000u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x30000u,
    0x41000000u,
    0x0u,
    0x60004u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x20000u,
    0x41002100u,
    0x0u,
    0x20004u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x20000u,
    0x41000000u,
};
static u32 dg2_run(u32 row)
{
    return state_run(dg2_cases[row], row, &dg2_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
static const struct ProtoPoke proto_gunner_base[] = { PO(id, 0x1B), PO(state, 1), PO(unk5, 1), PO(x_pos.i.hi, 0x100),
    PO(y_pos.i.hi, 0x80) };
static const struct ProtoObjectRow proto_gunner_rows[] = {
    { PP_CALL(func_80058AC8),
        { PO(unk5, 3), PO(ext.main_27.unk80, 0), PO(ext.main_27.unk8B, 1), PP(x_pos.i.hi, 0x1C0) } },
};
static const u32 proto_gunner_expected[][8] = {
#include "main_27_dash_gunner_wait_proto_expected.inc"
};
static u32 proto_gunner(u32 row)
{
    return proto_object_case_at(1, row, proto_gunner_rows, proto_gunner_expected, proto_gunner_base,
        COUNT(proto_gunner_base), NULL, NULL, &main_objects[PO_SLOT], sizeof(struct MainObj),
        PO_SLOT, PO_MORE);
}
#define PROTO_GUNNER_CASES COUNT(proto_gunner_rows)
#else
#define PROTO_GUNNER_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_dash_gunner_wait", 0, 0, PROTO_GUNNER_CASES, proto_gunner },
#endif
    { "dash_gunner_branch_steps", 0, 0, COUNT(dg2_cases), dg2_run },
    { "dash_gunner_spawn_subtypes", 0, 0, COUNT(dash_gunner_spawn_cases), test_dash_gunner_spawn_subtypes },
    { "dash_gunner_aim", 0, 0, COUNT(dash_gunner_aim_cases), test_dash_gunner_aim },
    { "dash_gunner_animation_transitions", NULL, dash_gunner_animation_transitions_cases_expected, COUNT(dash_gunner_animation_transitions_cases_expected), dash_gunner_animation_transitions_dash_case },
    { "dash_gunner_facing_start", NULL, dash_gunner_facing_start_cases_expected, COUNT(dash_gunner_facing_start_cases_expected), dash_gunner_facing_start_dash_case },
    { "dash_gunner_steps", NULL, dash_gunner_steps_cases_expected, COUNT(dash_gunner_steps_cases_expected), dash_gunner_steps_run },
    { "dash_gunner_turn_animation", NULL, dash_gunner_turn_animation_cases_expected, COUNT(dash_gunner_turn_animation_cases_expected), dash_gunner_turn_animation_cases_row },
    { "dash_gunner_dash_move", 0, 0, 1, test_dash_gunner_dash_move },
    { "dash_gunner_run_move", 0, 0, 1, test_dash_gunner_run_move },
    { "func_80058740_0", 0, 0, 1, test_func_80058740_0 },
    { "func_80058740_1", 0, 0, 1, test_func_80058740_1 },
    { "func_80058AC8_0", 0, 0, 2, test_func_80058AC8_0 },
    { "func_80058AC8_1", 0, 0, 1, test_func_80058AC8_1 },
    { "func_80059640", 0, 0, 8, test_func_80059640 },
    { "run_expiry_jump_modes_repeat_limit_and_wall_priority", NULL, NULL, 87, repeat },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_GUNNER_CASES + COUNT(dg2_cases) + COUNT(dash_gunner_spawn_cases) + COUNT(dash_gunner_aim_cases) + COUNT(dash_gunner_animation_transitions_cases_expected) + COUNT(dash_gunner_facing_start_cases_expected) + COUNT(dash_gunner_steps_cases_expected) + COUNT(dash_gunner_turn_animation_cases_expected) + 1 + 1 + 1 + 1 + 2 + 1 + 8 + 87;

#include "test_runtime.h"
#include "support/platform_fixture.h"
#include "main/items/item_09_moving_block.h"
#include "main/195B4.h"
extern u8 moving_block_terrain_box[4];

static s32 frames[128];
static u32 metadata[16];
static u32 block_case(u32 mode)
{
    struct ItemObj obj, expected;
    struct PlayerObj player_before;
    struct EngineObj engine_before;
    u32 i, result;
    memset(&obj, 0, sizeof(obj));
    for (i = 0; i < 128; i++)
        frames[i] = 0x12340000 + i;
    for (i = 0; i < 16; i++)
        metadata[i] = 0x1000 + i * 0x400;
    frames[8] = 64;
    test_stage_graphics(metadata);
    TEST_MENU_FRAMES = (u8*)frames;
    engine_obj.stage = 7;
    engine_obj.substage = 1;
    obj.active = 1;
    obj.id = 9;
    obj.state = 0;
    obj.unk2 = 0;
    obj.unk5 = 9;
    obj.unk6 = 10;
    obj.unk7 = 11;
    obj.unk16 = VISUAL_SATURN_LAYER(3);
    obj.bg_offset = -1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.x_vel.val = -12345;
    obj.y_vel.val = 54321;
    obj.unk28 = 123;
    obj.unk2C = -456;
    obj.unk5C = 9;
    obj.unk61 = 10;
    obj.unk75 = 11;
    obj.unk76 = 12;
    obj.animation_step.packed = C_TEST_STEP(0x18010003);
    obj.unk54 = moving_block_terrain_box;
    g_Player.x_pos.val = (mode == 0 ? 99 : 100) * 65536 + 0x1234;
    g_Player.bg_offset = 1;
    expected = obj;
    player_before = g_Player;
    engine_before = engine_obj;
    expected.active = 0x41;
    expected.state = 1;
    expected.bg_offset = 1;
    expected.unk40 = OBJECT_STAGE_TEXTURE(8);
    expected.unk42 = OBJECT_STAGE_CLUT(0xA1);
    expected.unk16 = VISUAL_SATURN_LAYER(6);
    expected.sprite_frames = (const u8*)frames + 64;
    expected.animation_step.fields.frame_index = 0;
    expected.unk5C = 0;
    expected.unk61 = 0;
    expected.unk54 = NULL;
    expected.unk68 = (struct Unk_unk68*)moving_block_terrain_box;
    expected.x_vel.val = mode == 0 ? -65536 : 65536;
    expected.y_vel.val = 0;
    expected.unk28 = 0;
    expected.unk2C = 0;
    expected.unk75 = 0;
    expected.unk76 = 0;
    expected.unk7C.timer16 = 100;
    ((u16*)&expected.unk7C)[1] = 200;
    assert(s_StageMainIds[7][1][8] == 0xA1 && (u8)func_8002938C(0xA1) == 8);
    assert(moving_block_motion[0].x_velocity == 65536 && moving_block_motion[0].y_velocity == 0);
    func_800C20F4(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    for (i = 0; i < 128; i++)
        assert(frames[i] == (i == 8 ? 64 : 0x12340000 + i));
    for (i = 0; i < 16; i++)
        assert(metadata[i] == 0x1000 + i * 0x400);
    assert(SP_MENU_FRAMES == frames && D_801406A8 == metadata);
    result = obj.x_vel.val;
    return result;
}
static u32 left(void)
{
    return block_case(0);
}
static u32 equal(void)
{
    return block_case(1);
}
static const CTestCase moving_block_resource_facing_cases[] = { left, equal };

static const u32 moving_block_resource_facing_cases_expected[] = { 0xFFFF0000u, 0x10000u };

extern u8 moving_block_terrain_box[4];
static const struct {
    s32 velocity;
    s16 destination;
    u8 reverse;
} motions[] = {
    { 0x18000, 103, 1 },
    { 0x18000, 104, 1 },
    { 0x18000, 105, 0 },
    { -0x18000, 135, 0 },
    { -0x18000, 136, 1 },
    { -0x18000, 137, 1 },
    { 0, 135, 0 },
    { 0, 136, 0 },
    { 0, 137, 0 },
};
static const s16 x_edges[] = { 160, -64, -65, 383, 384 };
static const u8 wait_values[] = { 0, 1, 10 };
static const u8 far_away[] = { 0, 0, 1, 0, 1 };
static u32 vertical_motion(u32 row)
{
    struct ItemObj obj, expected;
    struct PlayerObj player_before, entity_before;
    struct EngineObj engine_before = engine_obj;
    struct BackgroundObj backgrounds_before[3];
    struct RideArmorObj qux_before;
    struct MovingBlockMotion saved = moving_block_motion[0], configured;
    struct Unk_unk68 player_box = { 0, 0, 8, 16 };
    u32 motion = row % 9, edge = row / 9 % 5, wait = row / 45 % 3, fraction = (motion + edge) % 2, layer = (motion + wait) % 4, i;
    s32 camera_x = layer ? (s32)layer * 512 - 320 : 0, camera_y = layer ? (s32)layer * 256 - 240 : 0;
    s32 destination = (camera_y + motions[motion].destination) * 65536 + (fraction ? 0xFFFF : 0);
    assert(saved.x_velocity == 65536 && saved.y_velocity == 0 && saved.range == 144 && saved.vertical == 0);
    configured = saved;
    configured.x_velocity = 0;
    configured.y_velocity = motions[motion].velocity;
    configured.range = 16;
    configured.vertical = 1;
    moving_block_motion[0] = configured;
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&g_Entity, 0, sizeof(g_Entity));
    memset(&qux_object, 0, sizeof(qux_object));
    g_Player.active = 0x41;
    g_Player.unk68 = &player_box;
    g_Player.x_pos.val = (camera_x - 2000) * 65536;
    g_Player.y_pos.val = (camera_y - 2000) * 65536;
    player_before = g_Player;
    entity_before = g_Entity;
    qux_before = qux_object;
    for (i = 0; i < 3; i++) {
        memset(&background_objects[i], 0, sizeof(background_objects[i]));
        background_objects[i].x_pos.val = camera_x * 65536;
        background_objects[i].y_pos.val = camera_y * 65536;
        background_objects[i].unk24 = 0x1234 + i;
    }
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 9;
    obj.state = 1;
    obj.on_screen = 1;
    obj.bg_offset = (s32)layer - 1;
    obj.x_pos.val = (camera_x + x_edges[edge]) * 65536 + 0x1234;
    obj.y_pos.val = destination + (wait == 0 ? motions[motion].velocity : 0);
    obj.y_vel.val = motions[motion].velocity;
    obj.unk68 = (struct Unk_unk68*)moving_block_terrain_box;
    obj.unk7C.saved_pos.x = camera_x + 160;
    obj.unk7C.saved_pos.y = camera_y + 120;
    obj.ext.packed = C_TEST_PSX_WORD(0x35254700u | wait_values[wait]);
    expected = obj;
    expected.unk18 = obj.x_pos;
    expected.unk1C = obj.y_pos;
    expected.y_pos.val = destination;
    if (wait != 0)
        ((u8*)&expected.ext)[0]--;
    if (motions[motion].reverse) {
        expected.y_vel.val = -obj.y_vel.val;
        ((u8*)&expected.ext)[0] = 10;
    }
    if (far_away[edge])
        expected.state = 2;
    else
        expected.on_screen = edge == 0;
    moving_block_update(&obj);
    c_test_same_words(&moving_block_motion[0], &configured, sizeof(configured));
    moving_block_motion[0] = saved;
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&g_Entity, &entity_before, sizeof(g_Entity));
    c_test_same_words(&qux_object, &qux_before, sizeof(qux_object));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    c_test_same_words(background_objects, backgrounds_before, sizeof(backgrounds_before));
    assert(moving_block_terrain_box[0] == 0 && moving_block_terrain_box[1] == 0 && moving_block_terrain_box[2] == 24 && moving_block_terrain_box[3] == 16);
    assert(player_box.unk0 == 0 && player_box.unk1 == 0 && player_box.unk2 == 8 && player_box.unk3 == 16);
    c_test_same_words(&moving_block_motion[0], &saved, sizeof(saved));
    return 1;
}

#include "support/state_cases.h"
void func_800C229C(struct ItemObj*);
#define mb state_room.item
#define MB(vx, dx, setup) (state_reset(0, 0, 0), mb.active = 1, mb.id = 9, mb.state = 1, mb.x_pos.i.hi = 0x80 + (dx), mb.y_pos.i.hi = 0x60, mb.unk7C.saved_pos.x = 0x80, mb.unk7C.saved_pos.y = 0x60, mb.x_vel.val = vx, setup, func_800C229C(&mb), state_extra = (u8)mb.ext.item_2.unk80)
static void mb_right(void)
{
    MB(0x10000, 0, 0);
}
static void mb_left_turn(void) { MB(-0x10000, -0x8F, 0); }
static void mb_left_paused(void) { MB(-0x10000, 0, mb.ext.item_2.unk80 = 3); }
static void mb_away(void) { MB(0x10000, 0x7000, 0); }
static void (*const moving_block_states_cases[])(void) = {
    mb_right,
    mb_left_turn,
    mb_left_paused,
    mb_away,
};
static const u32 moving_block_states_expected[] = {
    0x1u,
    0x1u,
    0x810000u,
    0x600000u,
    0x10000u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x1u,
    0x1u,
    0xFFF00000u,
    0x600000u,
    0x10000u,
    0x0u,
    0x0u,
    0x50000u,
    0xAu,
    0x0u,
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0xFFFF0000u,
    0x0u,
    0x0u,
    0x50000u,
    0x2u,
    0x0u,
    0x2u,
    0x1u,
    0x70810000u,
    0x600000u,
    0xFFFF0000u,
    0x0u,
    0x0u,
    0x50000u,
    0xAu,
    0x0u,
};
static u32 test_moving_block_states(u32 row) { return object_run(moving_block_states_cases[row], row, &moving_block_states_expected[row * 10]); }
#undef mb

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
#define BLK(field, value) PS(struct ItemObj, field, value)
static const struct ProtoPoke proto_block_move_base[] = { BLK(id, 9), BLK(unk2, 1), PP_ENG(substage, 0) };
static const struct ProtoObjectRow proto_block_move_rows[] = {
    { (void (*)(void))func_800C229C, PP_VOID, 0x400, { 0 } },
};
#undef BLK
static const u32 proto_block_move_expected[][8] = {
#include "item_09_moving_block_move_proto_expected.inc"
};
static void proto_block_move_setup(void* object, u32 row)
{
    struct ItemObj* self = object;
    self->unk16 = 0x42;
    self->x_pos.val = g_Player.x_pos.val + (proto_block_move_rows[row].arg << 16);
    self->y_pos = g_Player.y_pos;
}
static u32 proto_block_move(u32 row)
{
    return proto_object_case_at(1, row, proto_block_move_rows, proto_block_move_expected, proto_block_move_base,
        COUNT(proto_block_move_base), (void (*)(void*))func_800C20F4, proto_block_move_setup,
        &item_objects[COUNT(item_objects) - 1], sizeof(struct ItemObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_BLOCK_MOVE_CASES COUNT(proto_block_move_rows)

#define BLK(field, value) PS(struct ItemObj, field, value)
void moving_block_despawn(struct ItemObj* arg0);
static const struct ProtoPoke proto_block_init_base[] = { BLK(id, 9) };
static const struct ProtoObjectRow proto_block_init_rows[] = {
    { PP_CALL(func_800C20F4), { BLK(unk2, 1), PP_ENG(substage, 1) } },
    { PP_CALL(moving_block_despawn), { BLK(unk2, 1), BLK(state, 2), BLK(on_screen, 1) } },
};
#undef BLK
static const u32 proto_block_init_expected[][8] = {
#include "item_09_moving_block_init_proto_expected.inc"
};
static void proto_block_init_setup(void* object, u32 row)
{
    struct ItemObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_block_init(u32 row)
{
    return proto_object_case_at(2, row, proto_block_init_rows, proto_block_init_expected, proto_block_init_base,
        COUNT(proto_block_init_base), NULL, proto_block_init_setup,
        &item_objects[COUNT(item_objects) - 1], sizeof(struct ItemObj), COUNT(main_objects), 0);
}
#define PROTO_BLOCK_INIT_CASES COUNT(proto_block_init_rows)
#else
#define PROTO_BLOCK_MOVE_CASES 0
#define PROTO_BLOCK_INIT_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_block_move", 0, 0, PROTO_BLOCK_MOVE_CASES, proto_block_move },
    { "proto_block_init", 0, 0, PROTO_BLOCK_INIT_CASES, proto_block_init },
#endif
    { "moving_block_resource_facing", moving_block_resource_facing_cases, moving_block_resource_facing_cases_expected, COUNT(moving_block_resource_facing_cases), 0 },
    { "defined_vertical_motion", NULL, NULL, 54, vertical_motion },
    { "moving_block_states", 0, 0, COUNT(moving_block_states_cases), test_moving_block_states },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_BLOCK_MOVE_CASES + PROTO_BLOCK_INIT_CASES + COUNT(moving_block_resource_facing_cases) + 54 + COUNT(moving_block_states_cases);

#include "test_runtime.h"
#include "support/platform_fixture.h"
#include "main/effects/effect_12_enemy_spawner.h"
#include "main/195B4.h"

static s32 frames[8] = { 16, 20, 24, 28, 1, 2, 3, 4 };
static u32 metadata[4] = { 0x400, 0x480, 0x500, 0x580 };
static u32 spawner_case(u32 mode)
{
    struct EffectObj obj, expected;
    struct MainObj inactive_child, inactive_before, pool_expected[48];
    struct EngineObj engine_expected;
    struct PlayerObj player_expected;
    struct BackgroundObj backgrounds_expected[3];
    u32 i, slot = mode == 4 ? 3 : mode == 7 ? 0
                                            : 1;
    memset(&obj, 0, sizeof(obj));
    memset(&inactive_child, 0, sizeof(inactive_child));
    memset(main_objects, 0, sizeof(main_objects));
    background_objects[0].x_pos.val = 0;
    background_objects[0].y_pos.val = 0;
    memcpy(backgrounds_expected, background_objects, sizeof(backgrounds_expected));
    for (i = 0; i < 48; i++) {
        main_objects[i].active = i == 47 && (mode == 4 || mode == 6 || mode == 7) ? 0 : 1;
        main_objects[i].id = 39;
        main_objects[i].state = 40;
        main_objects[i].unk2 = 9;
        main_objects[i].unk5 = 3;
        main_objects[i].unk6 = 4;
        main_objects[i].x_pos.val = 50 * 65536 + 0xBEEF;
        main_objects[i].y_pos.val = 60 * 65536 + 0xCAFE;
    }
    inactive_child.id = 28;
    inactive_child.state = 3;
    inactive_child.unk2 = 4;
    inactive_before = inactive_child;
    obj.active = 1;
    obj.id = 12;
    obj.state = 1;
    obj.unk6 = 7;
    obj.x_pos.val = (mode == 0 ? 700 : 100) * 65536 + 0x1234;
    obj.y_pos.val = 100 * 65536 + 0x5678;
    obj.unk5 = mode <= 2 || mode == 13 ? 0 : mode <= 7 ? 1
        : mode <= 9                                    ? 2
        : mode <= 11                                   ? 3
                                                       : 4;
    obj.ext.effect_12.child_count = mode == 3 || mode == 15 ? 0 : mode == 7 ? 1
                                                                            : 4;
    obj.ext.effect_12.child_id = 0x86;
    obj.ext.effect_12.child_subtype = 7;
    obj.ext.effect_12.cooldown = mode == 4 ? 2 : 0;
    obj.ext.effect_12.timer = mode == 10 ? 1 : 2;
    obj.ext.effect_12.spawned = mode >= 8 ? 4 : 0;
    if (mode != 3 && mode != 7 && mode != 15)
        obj.ext.effect_12.children[0] = &main_objects[0];
    if (mode == 4 || mode == 6 || mode == 12)
        obj.ext.effect_12.children[1] = &inactive_child;
    if (mode == 9)
        obj.ext.effect_12.children[3] = &main_objects[1];
    g_Player.x_pos.val = (mode == 2 ? -100 : mode == 13 ? 300
                                                        : 150)
            * 65536
        + 0xBEEF;
    engine_obj.stage = 11;
    engine_obj.substage = 1;
    test_stage_graphics(metadata);
    TEST_MENU_FRAMES = (u8*)frames;
    if (mode == 14)
        obj.unk5 = -128;
    if (mode == 15)
        obj.unk5 = 2;
    expected = obj;
    player_expected = g_Player;
    engine_expected = engine_obj;
    memcpy(pool_expected, main_objects, sizeof(pool_expected));
    if (mode == 0)
        expected.state = 2;
    else {
        if (mode == 4 || mode == 6 || mode == 12)
            expected.ext.effect_12.children[1] = NULL;
        if (mode == 1)
            expected.unk5 = 1;
        if (mode == 4 || mode == 6 || mode == 7) {
            expected.ext.effect_12.children[slot] = &main_objects[47];
            expected.ext.effect_12.spawned = 1;
            expected.ext.effect_12.cooldown = mode == 6 ? 30 : 32;
            if (mode == 7)
                expected.unk5 = 2;
            pool_expected[47].active = 0x41;
            pool_expected[47].id = 0x86;
            pool_expected[47].unk2 = 7;
            pool_expected[47].x_pos.val = obj.x_pos.val;
            pool_expected[47].y_pos.val = obj.y_pos.val;
            pool_expected[47].unk40 = OBJECT_STAGE_TEXTURE(1);
            pool_expected[47].unk42 = OBJECT_CLUT(0x784C);
            pool_expected[47].sprite_frames = (u8*)frames + 20;
        }
        if (mode == 8 || mode == 15) {
            expected.unk5 = 3;
            expected.ext.effect_12.spawned = 0;
            expected.ext.effect_12.cooldown = 0;
            expected.ext.effect_12.timer = 0x60;
        }
        if (mode == 10 || mode == 11) {
            expected.ext.effect_12.timer--;
            if (mode == 10)
                expected.unk5 = 0;
        }
    }
    assert(s_StageMainIds[11][1][1] == 0x86 && (u8)func_8002938C(0x86) == 1);
    func_800B8114(&obj);
    c_test_same_words(&obj, &expected, sizeof(obj));
    c_test_same_words(main_objects, pool_expected, sizeof(pool_expected));
    c_test_same_words(&inactive_child, &inactive_before, sizeof(inactive_child));
    c_test_same_words(&g_Player, &player_expected, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_expected, sizeof(engine_obj));
    c_test_same_words(background_objects, backgrounds_expected, sizeof(backgrounds_expected));
    for (i = 0; i < 4; i++) {
        assert(frames[i] == 16 + i * 4 && frames[i + 4] == i + 1);
        assert(metadata[i] == 0x400 + i * 0x80);
    }
    assert(D_801406A8 == metadata && SP_MENU_FRAMES == frames);
    i = obj.unk5 | ((u32)obj.ext.effect_12.cooldown << 8) | ((u32)obj.ext.effect_12.spawned << 24);
    return i;
}
static const u32 enemy_spawner_child_graph_cases_expected[] = { 0x0u, 0x1u, 0x0u, 0x1u, 0x1002001u, 0x1u, 0x1001E01u, 0x1002002u, 0x3u, 0x4000002u, 0x4000000u, 0x4000003u, 0x4000004u, 0x4000000u, 0xFFFFFF80u, 0x3u };

s32 func_800B8490(struct EffectObj*);
static const s16 spawner_offsets[3][2] = { { -0x41, 0 }, { 0, 0x130 }, { 0, -0x41 } };
static u32 spawner_away(u32 row)
{
    struct EffectObj obj;
    memset(&obj, 0, sizeof(obj));
    background_objects[0].x_pos.i.hi = 0x400;
    background_objects[0].y_pos.i.hi = 0x200;
    obj.x_pos.i.hi = 0x400 + spawner_offsets[row][0];
    obj.y_pos.i.hi = 0x200 + spawner_offsets[row][1];
    return func_800B8490(&obj);
}
static const u32 spawner_away_expected[] = { 1u, 1u, 1u };

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_800B8114(struct EffectObj*);
enum { ES_C0 = 1,
    ES_C0_ALIVE = 2,
    ES_C1 = 4,
    ES_C1_ALIVE = 8,
    ES_FAR = 16,
    ES_AWAY = 32,
    ES_LEFT = 64 };
#define ES(field, value) PS(struct EffectObj, field, value)
#define ES_RUN(arg) (void (*)(void)) func_800B8114, PP_VOID, (arg)
#define ES_STEP(n) ES(unk5, n)
#define ES_TWO ES(ext.effect_12.child_count, 2), ES(ext.effect_12.child_id, 52)
static const struct ProtoPoke proto_spawner_base[] = { ES(id, 12), ES(state, 1) };
static const struct ProtoObjectRow proto_spawner_rows[] = {
    { ES_RUN(ES_AWAY), { ES_STEP(0), ES_TWO } },
    { ES_RUN(ES_FAR), { ES_STEP(0), ES_TWO } },
    { ES_RUN(ES_C0 | ES_C1 | ES_C1_ALIVE), { ES_STEP(0), ES_TWO } },
    { ES_RUN(0), { ES_STEP(1), ES_TWO } },
    { ES_RUN(ES_C0 | ES_C0_ALIVE), { ES_STEP(1), ES_TWO, ES(ext.effect_12.spawned, 1) } },
    { ES_RUN(0), { ES_STEP(2), ES_TWO } },
    { ES_RUN(0), { ES_STEP(3), ES_TWO, ES(ext.effect_12.timer, 1) } },
    { ES_RUN(ES_LEFT), { ES_STEP(0), ES_TWO } },
    { ES_RUN(ES_C0 | ES_C0_ALIVE), { ES_STEP(4), ES_TWO, ES(ext.effect_12.timer, 5) } },
};
static const u32 proto_spawner_expected[][8] = {
#include "effect_12_enemy_spawner_proto_expected.inc"
};
static void proto_spawner_setup(void* object, u32 row)
{
    const struct ProtoObjectRow* r = &proto_spawner_rows[row];
    struct EffectObj* self = object;
    u32 arg = (u32)r->arg;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    if (arg & ES_FAR)
        self->x_pos.i.hi += 0xA0;
    if (arg & ES_AWAY)
        self->x_pos.i.hi += 0x400;
    if (arg & ES_LEFT)
        self->x_pos.i.hi -= 0x40;
    if (arg & ES_C0) {
        self->ext.effect_12.children[0] = &main_objects[PO_SLOT];
        main_objects[PO_SLOT].active = (arg & ES_C0_ALIVE) != 0;
    }
    if (arg & ES_C1) {
        self->ext.effect_12.children[1] = &main_objects[PO_SLOT - 1];
        main_objects[PO_SLOT - 1].active = (arg & ES_C1_ALIVE) != 0;
    }
    if (r->pools & PO_FULL_MISC)
        FILL_ACTIVE(main_objects, COUNT(main_objects), 1);
}
static u32 proto_spawner(u32 row)
{
    return proto_object_case_at(1, row, proto_spawner_rows, proto_spawner_expected, proto_spawner_base,
        COUNT(proto_spawner_base), NULL, proto_spawner_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_SPAWNER_CASES COUNT(proto_spawner_rows)
#else
#define PROTO_SPAWNER_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
void enemy_spawner_init(struct EffectObj*);
static const struct ProtoObjectRow proto_spawner_exec_rows[] = {
    { PP_CALL(enemy_spawner_init),
        { ES(state, 0), ES(unk2, 0x21), ES(unk5, 3), ES(ext.effect_12.children[0], 0x12345678),
            ES(ext.effect_12.cooldown, 5), ES(ext.effect_12.timer, 1), ES(ext.effect_12.spawned, 3) } },
};
static const u32 proto_spawner_exec_expected[][8] = {
#include "effect_12_enemy_spawner_exec_proto_expected.inc"
};
static void proto_spawner_exec_setup(void* object, u32 row)
{
    struct EffectObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_spawner_exec(u32 row)
{
    return proto_object_case_at(2, row, proto_spawner_exec_rows, proto_spawner_exec_expected, proto_spawner_base,
        COUNT(proto_spawner_base), NULL, proto_spawner_exec_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_SPAWNER_EXEC_CASES COUNT(proto_spawner_exec_rows)
#else
#define PROTO_SPAWNER_EXEC_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_enemy_spawner", 0, 0, PROTO_SPAWNER_CASES, proto_spawner },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_enemy_spawner_exec", 0, 0, PROTO_SPAWNER_EXEC_CASES, proto_spawner_exec },
#endif
    { "enemy_spawner_child_graph", NULL, enemy_spawner_child_graph_cases_expected, COUNT(enemy_spawner_child_graph_cases_expected), spawner_case },
    { "enemy_spawner_away_bounds", NULL, spawner_away_expected, COUNT(spawner_away_expected), spawner_away },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SPAWNER_CASES + PROTO_SPAWNER_EXEC_CASES + COUNT(enemy_spawner_child_graph_cases_expected) + COUNT(spawner_away_expected);

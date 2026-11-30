#include "test_runtime.h"
#include "main/quads/quad_10_aiming_laser_charged_beam.h"
#include "main/sprite_animations.h"

static u32 cancel_case(u32 mode)
{
    struct QuadObj obj;
    struct WeaponObj owner, before_owner;
    struct PlayerObj before_player;
    u8* history;
    u32 i, actual;
    memset(&obj, 0, sizeof(obj));
    memset(&owner, 0, sizeof(owner));
    memset(&g_Player, 0, sizeof(g_Player));
    g_Player.weapon = mode == 3 ? 0 : 6;
    g_Player.input_locked = mode == 1;
    g_Player.capsule_state = mode == 2;
    g_Player.hp = mode == 4 ? 0 : 16;
    g_Player.actions_reset = mode == 5;
    obj.active = 0x93;
    obj.id = 0xA;
    obj.state = 3;
    obj.unk2 = 3;
    obj.on_screen = 1;
    obj.unk5C = PLAYER_OBJECT(&owner);
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x2468;
    obj.ext.quad_10.progress = 120;
    history = (u8*)&obj + ((u8*)obj.ext.quad_10.history - (u8*)&obj);
    assert(history + 16 <= (u8*)&obj + sizeof(obj));
    for (i = 0; i < 16; i++)
        history[i] = i;
    owner.ext.weapon_6.adjusted_direction = 13;
    before_owner = owner;
    before_player = g_Player;
    aiming_laser_charged_beam_update(&obj);
    assert(obj.id == 0 && obj.unk2 == 0);
    assert(obj.x_pos.val == 100 * 65536 + 0x1234);
    assert(obj.y_pos.val == 200 * 65536 + 0x2468);
    assert(obj.unk5C == PLAYER_OBJECT(&owner));
    assert(obj.ext.quad_10.progress == 120 && obj.ext.quad_10.counter == 0);
    for (i = 0; i < 4; i++)
        assert(obj.vertices[i].x.val == 0 && obj.vertices[i].y.val == 0);
    assert(history[0] == (mode == 0 ? 5 : 0));
    for (i = 1; i < 16; i++)
        assert(history[i] == (mode == 0 ? i - 1 : i));
    for (i = 0; i < sizeof(owner); i++)
        assert(((u8*)&owner)[i] == ((u8*)&before_owner)[i]);
    for (i = 0; i < sizeof(g_Player); i++)
        assert(((u8*)&g_Player)[i] == ((u8*)&before_player)[i]);
    actual = (u8)obj.active | ((u32)(u8)obj.state << 8) | ((u32)(u8)obj.on_screen << 16);
    return actual;
}
static const u32 charged_beam_cancellation_cases_expected[] = { 0x0u, 0x0u, 0x0u, 0x0u, 0x0u, 0x0u };

static u32 beam_case(u32 mode, u32 observation)
{
    struct {
        u32 before;
        struct QuadObj obj;
        u32 after;
    } storage;
    struct QuadObj* obj = &storage.obj;
    struct PlayerObj player, before_player;
    struct WeaponObj owner, before_owner;
    u8* history;
    u8 initial_history[16];
    u32 i;

    memset(&storage, 0, sizeof(storage));
    memset(&player, 0, sizeof(player));
    memset(&owner, 0, sizeof(owner));
    storage.before = 0x12345678;
    storage.after = 0x9ABCDEF0;
    obj->active = 0x93;
    obj->id = 0xA;
    obj->state = mode == 0 ? 2 : 3;
    obj->unk2 = mode == 2 ? 0 : 3;
    obj->on_screen = 1;
    obj->bg_offset = -1;
    obj->unk5C = PLAYER_OBJECT(&owner);
    obj->x_pos.val = 100 * 65536 + 0x1234;
    obj->y_pos.val = 200 * 65536 + 0x2468;
    obj->ext.quad_10.counter = mode == 0 ? 30 : mode == 1 ? 0
                                                          : 1;
    obj->ext.quad_10.progress = 120;
    obj->ext.quad_10.x_step = 123;
    obj->ext.quad_10.y_step = -456;
    history = (u8*)obj + ((u8*)obj->ext.quad_10.history - (u8*)obj);
    assert(history + 16 <= (u8*)obj + sizeof(*obj));
    for (i = 0; i < 16; i++)
        history[i] = initial_history[i] = (i * 3 + 1) & 31;
    for (i = 0; i < 4; i++) {
        obj->vertices[i].x.val = (100 + i) * 65536 + 0x1357;
        obj->vertices[i].y.val = (200 + i) * 65536 + 0x2468;
    }
    player.unk15 = mode == 0 ? 0 : PLAYER_FACING_RIGHT;
    player.animation_step.fields.frame_index = 4;
    player.x_pos.val = 300 * 65536 + 0x5678;
    player.y_pos.val = 400 * 65536 + 0x6789;
    owner.ext.weapon_6.adjusted_direction = 13;
    before_player = player;
    before_owner = owner;
    if (mode == 0)
        aiming_laser_charged_beam_sweep(obj, &player, PLAYER_OBJECT(&owner));
    else
        aiming_laser_charged_beam_retract(obj, &player, PLAYER_OBJECT(&owner));

    assert(storage.before == 0x12345678 && storage.after == 0x9ABCDEF0);
    assert(obj->id == (mode == 1 ? 0 : 0xA));
    assert(obj->bg_offset == -1 && obj->unk5C == PLAYER_OBJECT(&owner));
    assert(history[0] == 5);
    for (i = 1; i < 16; i++)
        assert(history[i] == initial_history[i - 1]);
    for (i = 0; i < sizeof(player); i++)
        assert(((u8*)&player)[i] == ((u8*)&before_player)[i]);
    for (i = 0; i < sizeof(owner); i++)
        assert(((u8*)&owner)[i] == ((u8*)&before_owner)[i]);
    assert(obj->vertices[0].x.val == (mode == 1 ? 100 * 65536 + 0x1357 : 0));
    assert(obj->vertices[0].y.val == (mode == 1 ? 200 * 65536 + 0x2468 : 0));
    if (observation == 0)
        return (u8)obj->active | ((u32)(u8)obj->state << 8) | ((u32)(u8)obj->unk2 << 16) | ((u32)(u8)obj->on_screen << 24);
    if (observation == 1)
        return (u32)obj->ext.quad_10.counter;
    if (observation == 2)
        return obj->ext.quad_10.progress;
    if (observation == 3)
        return (u32)obj->x_pos.val;
    if (observation == 4)
        return (u32)obj->y_pos.val;
    if (observation == 5)
        return (u32)obj->ext.quad_10.x_step;
    if (observation == 6)
        return (u32)obj->ext.quad_10.y_step;
    i = 1 + (observation - 7) / 2;
    return (u32)((observation & 1) ? obj->vertices[i].x.val : obj->vertices[i].y.val);
}
#define OBSERVE(mode, field)                                  \
    static u32 charged_beam_edges_beam_##mode##_##field(void) \
    {                                                         \
        return beam_case(mode, field);                        \
    }
#define MODE(mode) OBSERVE(mode, 0) OBSERVE(mode, 1) OBSERVE(mode, 2) OBSERVE(mode, 3) \
    OBSERVE(mode, 4) OBSERVE(mode, 5) OBSERVE(mode, 6) OBSERVE(mode, 7)                \
        OBSERVE(mode, 8) OBSERVE(mode, 9) OBSERVE(mode, 10) OBSERVE(mode, 11) OBSERVE(mode, 12)
MODE(0)
MODE(1)
MODE(2)
#define ENTRY(mode, field) charged_beam_edges_beam_##mode##_##field,
#define ENTRIES(mode) ENTRY(mode, 0) ENTRY(mode, 1) ENTRY(mode, 2) ENTRY(mode, 3) \
    ENTRY(mode, 4) ENTRY(mode, 5) ENTRY(mode, 6) ENTRY(mode, 7) ENTRY(mode, 8)    \
        ENTRY(mode, 9) ENTRY(mode, 10) ENTRY(mode, 11) ENTRY(mode, 12)
static const CTestCase charged_beam_edges_cases[]
    = { ENTRIES(0) ENTRIES(1) ENTRIES(2) };
static const u32 charged_beam_edges_cases_expected[] = { 0x1030393u, 0x1Eu, 0x78u, 0x1121234u, 0x1862468u, 0x61F7u, 0xEC83u, 0x54DA58u, 0x54DA58u, 0x495564u, 0x6DC0ECu, 0x2DEBC8u, 0x6EDD68u, 0x0u, 0x0u, 0x78u, 0x641234u, 0xC82468u, 0x7Bu, 0xFFFFFE38u, 0x651357u, 0xC92468u, 0x661357u, 0xCA2468u, 0x671357u, 0xCB2468u, 0x1000393u, 0x0u, 0x74u, 0x1461234u, 0x1862468u, 0x61F7u, 0xFFFF137Du, 0x0u, 0xFF8C0000u, 0x18F880u, 0xFF827600u, 0x2C63ECu, 0xFF94D4A4u };
#undef OBSERVE
#undef MODE
#undef ENTRY
#undef ENTRIES

static const s32 beam_vectors[32][2] = {
    { 0x10000, 0 },
    { 0xFB14, 0x31F1 },
    { 0xEC83, 0x61F7 },
    { 0xD4DB, 0x8E39 },
    { 0xB505, 0xB505 },
    { 0x8E39, 0xD4DB },
    { 0x61F7, 0xEC83 },
    { 0x31F1, 0xFB14 },
    { 0, 0x10000 },
    { -0x31F1, 0xFB14 },
    { -0x61F7, 0xEC83 },
    { -0x8E39, 0xD4DB },
    { -0xB505, 0xB505 },
    { -0xD4DB, 0x8E39 },
    { -0xEC83, 0x61F7 },
    { -0xFB14, 0x31F1 },
    { -0x10000, 0 },
    { -0xFB14, -0x31F1 },
    { -0xEC83, -0x61F7 },
    { -0xD4DB, -0x8E39 },
    { -0xB505, -0xB505 },
    { -0x8E39, -0xD4DB },
    { -0x61F7, -0xEC83 },
    { -0x31F1, -0xFB14 },
    { 0, -0x10000 },
    { 0x31F1, -0xFB14 },
    { 0x61F7, -0xEC83 },
    { 0x8E39, -0xD4DB },
    { 0xB505, -0xB505 },
    { 0xD4DB, -0x8E39 },
    { 0xEC83, -0x61F7 },
    { 0xFB14, -0x31F1 },
};

static u32 beam_transitions(u32 row)
{
    static const u8 delays[4] = { 9, 6, 3, 0 };
    static const s16 counters[7] = { 240, 240, 211, 210, 32, 31, 30 };
    static const u8 progress[7] = { 1, 1, 117, 121, 120, 120, 120 };
    struct {
        u32 before;
        struct QuadObj value;
        u32 after;
    } got, want;
    struct QuadObj* obj = &got.value;
    struct QuadObj* expected = &want.value;
    struct WeaponObj owner, owner_before;
    struct PlayerObj player_before;
    struct EngineObj engine_before = engine_obj;
    struct MainBssState main_before = main_bss_state;
    static struct QuadObj pool_before[32];
    union PlayerFrameOffsetData offsets_before = D_8011B230;
    u32 i, d, direction = (row * 7) % 16 * 2, type = row % 4;
    u32 facing = (row / 2) % 2, layer = row % 3, mode = row / 5;
    u16 random_before = cur_random;
    u8 *history, *expected_history;
    memset(&got, 0xA5, sizeof(got));
    memset(&owner, 0, sizeof(owner));
    memset(&g_Player, 0, sizeof(g_Player));
    got.before = 0x12345678;
    got.after = 0x87654321;
    obj->active = 0x93;
    obj->id = 10;
    obj->state = mode == 0 ? 0 : mode < 4 ? 1
                                          : 2;
    obj->unk2 = type;
    obj->on_screen = 1;
    obj->unk36 = 1;
    obj->bg_offset = -1;
    obj->unk5C = PLAYER_OBJECT(&owner);
    obj->x_pos.val = 100 * 65536 + 0x1234;
    obj->y_pos.val = 200 * 65536 + 0x2468;
    obj->ext.quad_10.counter = counters[mode];
    obj->ext.quad_10.progress = progress[mode];
    history = (u8*)obj + ((u8*)obj->ext.quad_10.history - (u8*)obj);
    for (i = 0; i < 16; i++)
        history[i] = (direction + i * 3) & 31;
    owner.ext.weapon_6.adjusted_direction = (direction + 8) & 31;
    g_Player.weapon = 6;
    g_Player.hp = 16;
    g_Player.bg_offset = layer == 0 ? -1 : layer - 1;
    g_Player.unk15 = facing * PLAYER_FACING_RIGHT;
    g_Player.animation_step.fields.frame_index = 4;
    g_Player.x_pos.val = (layer == 2 ? -300 : 300) * 65536 + 0x5678;
    g_Player.y_pos.val = (layer == 2 ? -400 : 400) * 65536 + 0x6789;
    player_before = g_Player;
    owner_before = owner;
    c_test_copy_words((u32*)pool_before, (const u32*)g_QuadObjects, sizeof(pool_before) / 4);
    want = got;
    expected_history = (u8*)expected + (history - (u8*)obj);
    if (mode == 0) {
        expected->active = type == 3 ? 0x83 : 0x93;
        expected->bg_offset = g_Player.bg_offset;
        expected->unk34 = 13;
        expected->unk36 = 1;
        expected->state = 1;
        for (i = 0; i < 16; i++)
            expected_history[i] = direction;
    } else if (mode < 4) {
        expected->ext.quad_10.counter--;
        expected->ext.quad_10.progress = mode == 1 ? 5 : mode == 2 ? 121
                                                                   : 120;
        if (mode == 3)
            expected->state = 2;
    } else {
        for (i = 15; i > 0; i--)
            expected_history[i] = history[i - 1];
        expected_history[0] = direction;
        if (mode == 6)
            expected->state = 3;
        else {
            expected->ext.quad_10.counter--;
            if (type == 3)
                expected->on_screen = mode == 5;
        }
    }
    expected->x_pos.i.hi = g_Player.x_pos.i.hi + (facing ? 26 : -26);
    expected->y_pos.i.hi = g_Player.y_pos.i.hi - 10;
    expected->vertices[0].x.val = expected->vertices[0].y.val = 0;
    d = expected_history[delays[type]];
    for (i = 1; i < 4; i++) {
        u32 angle = (d + i - 2) & 31;
        s32 length = expected->ext.quad_10.progress + (i == 2 ? 12 : 0);
        expected->vertices[i].x.val = beam_vectors[angle][0] * length;
        expected->vertices[i].y.val = beam_vectors[angle][1] * length;
    }
    expected->ext.quad_10.x_step = beam_vectors[(d + 1) & 31][0];
    expected->ext.quad_10.y_step = beam_vectors[(d + 1) & 31][1];
    aiming_laser_charged_beam_update(obj);
    c_test_same_words(&got, &want, sizeof(want));
    c_test_same_words(&owner, &owner_before, sizeof(owner));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    c_test_same_words(&main_bss_state, &main_before, sizeof(main_bss_state));
    c_test_same_words(g_QuadObjects, pool_before, sizeof(pool_before));
    c_test_same_words(&D_8011B230, &offsets_before, sizeof(offsets_before));
    assert(cur_random == random_before);
    return 1;
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_800D6B9C(struct QuadObj* self, struct PlayerObj* player, struct PlayerObj* owner);
#define PROTO_BEAM (&g_QuadObjects[COUNT(g_QuadObjects) - 1])
static void proto_beam_init(void)
{
    func_800D6B9C(PROTO_BEAM, &g_Player, (struct PlayerObj*)&weapon_objects[0]);
}
static void proto_beam_sweep(void)
{
    aiming_laser_charged_beam_sweep(PROTO_BEAM, &g_Player, (struct PlayerObj*)&weapon_objects[0]);
}
void aiming_laser_charged_beam_extend(struct QuadObj*, struct PlayerObj*, struct PlayerObj*);
static void proto_beam_extend(void)
{
    aiming_laser_charged_beam_extend(PROTO_BEAM, &g_Player, (struct PlayerObj*)&weapon_objects[0]);
}
#define QB(field, value) PS(struct QuadObj, field, value)
#define QB_AIM PP_WPN(0, ext.weapon_6.adjusted_direction, 13)
static const struct ProtoPoke proto_beam_base[] = { QB(id, 0xA) };
static const struct ProtoObjectRow proto_beam_rows[] = {
    { PP_CALL_NONE(proto_beam_init), { QB(state, 1), QB(unk2, 3), QB_AIM } },
    { PP_CALL_NONE(proto_beam_init), { QB(state, 1), QB(unk2, 0), QB_AIM } },
    { PP_CALL_NONE(proto_beam_sweep), { QB(state, 2), QB(unk2, 3), QB(on_screen, 0), QB(ext.quad_10.counter, 0x22), QB(ext.quad_10.progress, 0x78), QB_AIM } },
    { PP_CALL_NONE(proto_beam_sweep), { QB(state, 2), QB(unk2, 3), QB(on_screen, 1), QB(ext.quad_10.counter, 0x21), QB(ext.quad_10.progress, 0x78), QB_AIM } },
    { PP_CALL_NONE(proto_beam_extend), { QB(state, 1), QB(unk2, 3), QB(ext.quad_10.counter, 0x40), QB(ext.quad_10.progress, 0x78), QB_AIM } },
    { PP_CALL_NONE(proto_beam_extend), { QB(state, 1), QB(unk2, 3), QB(ext.quad_10.counter, 0x40), QB(ext.quad_10.progress, 0x10), QB_AIM } },
};
#undef QB
#undef QB_AIM
static const u32 proto_beam_expected[][8] = {
#include "quad_10_charged_beam_proto_expected.inc"
};
static void proto_beam_setup(void* object, u32 row)
{
    struct QuadObj* self = object;
    (void)row;
    weapon_objects[0].active = 1;
    self->unk5C = (struct PlayerObj*)&weapon_objects[0];
}
static u32 proto_beam(u32 row)
{
    return proto_object_case_at(1, row, proto_beam_rows, proto_beam_expected, proto_beam_base,
        COUNT(proto_beam_base), NULL, proto_beam_setup, PROTO_BEAM, sizeof(struct QuadObj),
        COUNT(main_objects), PO_MORE);
}
#undef PROTO_BEAM
#define PROTO_BEAM_CASES COUNT(proto_beam_rows)
#else
#define PROTO_BEAM_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_charged_beam", 0, 0, PROTO_BEAM_CASES, proto_beam },
#endif
    { "charged_beam_cancellation", NULL, charged_beam_cancellation_cases_expected, COUNT(charged_beam_cancellation_cases_expected), cancel_case },
    { "charged_beam_edges", charged_beam_edges_cases, charged_beam_edges_cases_expected, COUNT(charged_beam_edges_cases), 0 },
    { "charged_beam_transitions", 0, 0, 30, beam_transitions },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_BEAM_CASES + COUNT(charged_beam_cancellation_cases_expected) + COUNT(charged_beam_edges_cases) + 30;

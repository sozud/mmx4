#ifndef MMX4_TESTS_PROTO_PLAYER_FIXTURE_H
#define MMX4_TESTS_PROTO_PLAYER_FIXTURE_H
#ifdef VERSION_DEMO
#include "test_runtime.h"
#include "main/player_animations_2.h"
void player_set_collision_bounds(struct PlayerObj* self);

enum { PP_PLAYER,
    PP_ENGINE,
    PP_INPUT,
    PP_WEAPON,
    PP_VISUAL,
    PP_MISC,
    PP_RAW };
struct ProtoPoke {
    u8 target, size;
    u16 offset;
    s32 value;
};
enum { PP_VOID,
    PP_RESULT,
    PP_VOID_ARG,
    PP_RESULT_ARG,
    PP_NONE,
    PP_VALUE };
struct ProtoPlayerRow {
    void (*routine)(void);
    u8 kind;
    s32 arg;
    struct ProtoPoke pokes[8];
    u8 terrain;
    u8 pools;
};
enum { PP_FULL_WEAPONS = 1,
    PP_FULL_VISUALS = 2,
    PP_FULL = 3 };
enum { PP_STAGE,
    PP_LADDER_BODY,
    PP_LADDER_TOP,
    PP_LADDER_NONE };
#define PP_STEP(duration, event, step) PP(animation_step.packed, (u32)(u8)(duration) << 24 | (u32)(u8)(event) << 16 | (u32)(u8)(step) << 8)
#define PP_FLAGS(flags) PP(unk88.bytes.collision_flags, flags)
#define PP_SIZE(type, field) sizeof(((type*)0)->field)
#define PP(field, value)                                                                                       \
    {                                                                                                          \
        PP_PLAYER, PP_SIZE(struct PlayerObj, field), __builtin_offsetof(struct PlayerObj, field), (s32)(value) \
    }
#define PP_ENG(field, value)                                                                                   \
    {                                                                                                          \
        PP_ENGINE, PP_SIZE(struct EngineObj, field), __builtin_offsetof(struct EngineObj, field), (s32)(value) \
    }
#define PP_PAD(field, value)                                                                                              \
    {                                                                                                                     \
        PP_INPUT, PP_SIZE(struct ControllerInput, field), __builtin_offsetof(struct ControllerInput, field), (s32)(value) \
    }
#define PP_WPN(slot, field, value)                                                                                                                 \
    {                                                                                                                                              \
        PP_WEAPON, PP_SIZE(struct WeaponObj, field), (slot) * sizeof(struct WeaponObj) + __builtin_offsetof(struct WeaponObj, field), (s32)(value) \
    }
#define PP_VIS(slot, field, value)                                                                                                                 \
    {                                                                                                                                              \
        PP_VISUAL, PP_SIZE(struct VisualObj, field), (slot) * sizeof(struct VisualObj) + __builtin_offsetof(struct VisualObj, field), (s32)(value) \
    }
#define PP_MSC(slot, field, value)                                                                                                         \
    {                                                                                                                                      \
        PP_MISC, PP_SIZE(struct MiscObj, field), (slot) * sizeof(struct MiscObj) + __builtin_offsetof(struct MiscObj, field), (s32)(value) \
    }
#define PP_CALL(routine) (void (*)(void))(routine), PP_VOID, 0
#define PP_CHECK(routine) (void (*)(void))(routine), PP_RESULT, 0
#define PP_CALL_ARG(routine, arg) (void (*)(void))(routine), PP_VOID_ARG, (arg)
#define PP_CHECK_ARG(routine, arg) (void (*)(void))(routine), PP_RESULT_ARG, (arg)
#define PP_CALL_NONE(routine) (void (*)(void))(routine), PP_NONE, 0
#define PP_VALUE_ARG(routine, arg) (void (*)(void))(routine), PP_VALUE, (arg)
#define PP_HELD(keys) PP(input.buttons.held, keys)
#define PP_PRESSED(keys) PP(pressed_input, keys)

static u32 (*proto_player_extra)(u32 result);
static u32 proto_hash(u32 hash, const void* data, u32 size)
{
    const u8* bytes = data;
    while (size--)
        hash = hash * 31 + *bytes++;
    return hash;
}

static void proto_poke(const struct ProtoPoke* poke)
{
    u8* base;
    switch (poke->target) {
    case PP_PLAYER:
        base = (u8*)&g_Player;
        break;
    case PP_ENGINE:
        base = (u8*)&engine_obj;
        break;
    case PP_INPUT:
        base = (u8*)&controller_input;
        break;
    case PP_WEAPON:
        base = (u8*)weapon_objects;
        break;
    case PP_VISUAL:
        base = (u8*)visual_objects;
        break;
    case PP_MISC:
        base = (u8*)misc_objects;
        break;
    default:
        return;
    }
    base += poke->offset;
    if (poke->size == 1)
        *base = (u8)poke->value;
    else if (poke->size == 2)
        *(u16*)base = (u16)poke->value;
    else
        *(u32*)base = (u32)poke->value;
}

static u32 proto_map[192], proto_tiles[34 * 128], proto_attributes[962];
static void proto_ladder(u32 terrain)
{
    u8* map = (u8*)proto_map;
    u16* tiles = (u16*)proto_tiles;
    u32 top = terrain == PP_LADDER_TOP, tile = top ? 957 : 961, row;
    layout_width = 28;
    layout_height = 9;
    layout_size = 252;
    c_test_zero_words(proto_map, COUNT(proto_map));
    c_test_zero_words(proto_tiles, COUNT(proto_tiles));
    c_test_zero_words(proto_attributes, COUNT(proto_attributes));
    map[50] = 33;
    if (terrain != PP_LADDER_NONE) {
        for (row = 0; row < 16; row++)
            tiles[33 * 256 + row * 16 + 6] = tile;
        proto_attributes[tile] = TEST_DISC32(top ? 0x03720021 : 0x03760020);
    }
    SP_BG_TILEMAP = map;
    TEST_BG_TILE_PIXELS = (u8*)tiles;
    TEST_BG_TILE_ATTRS = (u8*)proto_attributes;
    g_Player.x_pos.val = 5731 << 16;
    g_Player.y_pos.val = 481 << 16;
}

static u32 proto_player_case(u32 group, u32 row, const struct ProtoPlayerRow* rows, const u32 (*expected)[8],
    void (*setup)(u32 row))
{
    const struct ProtoPlayerRow* r = &rows[row];
    u32 i, seen[8], result = 0;
    const u8* player = (const u8*)&g_Player;
    player_set_collision_bounds(&g_Player);
    if (r->terrain)
        proto_ladder(r->terrain);
    if (r->pools & PP_FULL_WEAPONS)
        FILL_ACTIVE(weapon_objects, COUNT(weapon_objects), 1);
    if (r->pools & PP_FULL_VISUALS)
        FILL_ACTIVE(visual_objects, COUNT(visual_objects), 1);
    for (i = 0; i < COUNT(r->pokes) && r->pokes[i].size; i++)
        proto_poke(&r->pokes[i]);
    if (g_Player.unk2 != 0)
        g_Player.animation_table = (u32**)D_8011AFF0;
    if (setup)
        setup(row);
    switch (r->kind) {
    case PP_VOID:
        ((void (*)(struct PlayerObj*))r->routine)(&g_Player);
        break;
    case PP_RESULT:
        result = (u32)((s32(*)(struct PlayerObj*))r->routine)(&g_Player);
        break;
    case PP_VOID_ARG:
        ((void (*)(struct PlayerObj*, s32))r->routine)(&g_Player, r->arg);
        break;
    case PP_RESULT_ARG:
        result = (u32)((s32(*)(struct PlayerObj*, s32))r->routine)(&g_Player, r->arg);
        break;
    case PP_VALUE:
        result = ((u16(*)(s32))r->routine)(r->arg);
        break;
    default:
        ((void (*)(void))r->routine)();
        break;
    }
    seen[0] = proto_hash(0, player, 0x30);
    seen[1] = proto_hash(0, player + 0x30, 0x30);
    seen[2] = proto_hash(0, player + 0x60, 0x30);
    seen[3] = proto_hash(0, player + 0x90, 0x30);
    seen[4] = proto_hash(0, player + 0xC0, sizeof(g_Player) - 0xC0);
    seen[5] = proto_player_extra ? proto_player_extra(result) : result;
    seen[6] = proto_hash(0, weapon_objects, sizeof(weapon_objects));
    seen[7] = proto_hash(proto_hash(proto_hash(proto_hash(0, visual_objects, sizeof(visual_objects)), misc_objects,
                                        sizeof(misc_objects)),
                             shot_objects, sizeof(shot_objects)),
        &engine_obj, sizeof(engine_obj));
    return c_test_observe(group, row, seen, expected[row], 8);
}

#endif
#endif

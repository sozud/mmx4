#include "test_runtime.h"
#include "main/mains/main_12_hover_sentry.h"
#include "main/mains/main_23_slope_skier.h"
#include "main/55C4.h"
#include "main/object_motion.h"
#include "support/state_cases.h"
void slope_skier_main(struct MainObj* arg0);
void slope_skier_slide_idle(void);
void slope_skier_wait_for_player(struct MainObj* arg0);
extern struct Unk_unk68 D_800FCE9C[];
extern struct VisualSpawnOffset D_800FCE90[5];
extern struct Unk_unk68 slope_skier_terrain_box;

static struct SlopeInput {
    u8 ski, attribute, facing, on_screen, flags, timer, full;
};
enum { EMPTY,
    LOW,
    LOW_FACING,
    LOW_STEEP,
    LOW_STEEP_FACING,
    HIGH,
    HIGH_FACING,
    HIGH_STEEP,
    SPIKE_HIDDEN,
    SPIKE_VISIBLE,
    FLAT,
    OTHER,
    SKI_SPAWN,
    SKI_FULL,
    SKI_WALL,
    SKI_DROP };
static const struct SlopeInput inputs[] = {
    { 0, 0, 0, 0, 0, 0, 0 },
    { 0, 0x12, 0, 0, 0, 0, 0 },
    { 0, 0x12, 0x40, 0, 0, 0, 0 },
    { 0, 0x16, 0, 0, 0, 0, 0 },
    { 0, 0x16, 0x40, 0, 0, 0, 0 },
    { 0, 0x1A, 0, 0, 0, 0, 0 },
    { 0, 0x1A, 0x40, 0, 0, 0, 0 },
    { 0, 0x1C, 0, 0, 0, 0, 0 },
    { 0, 0x3E, 0, 0, 0, 0, 0 },
    { 0, 0x3E, 0, 1, 0, 0, 0 },
    { 0, 0x10, 0, 0, 0, 0, 0 },
    { 0, 0x20, 0, 0, 0, 0, 0 },
    { 1, 0x12, 0, 0, 0, 1, 0 },
    { 1, 0x12, 0, 0, 0, 1, 1 },
    { 1, 0x12, 0, 0, 2, 3, 0 },
    { 1, 0, 0, 0, 0, 3, 0 },
};
#define VISUAL_SLOT 9
static u8 tilemap[256];
static u16 tiles[2][16][16];
static u32 attributes[1];
static u32 steps[2];
static u32* table[0x80];
static struct Unk_unk68 box = { 0, 0, 8, 8 };
static struct MainObj skier, expected;
static struct VisualObj want_visuals[0x20];

static void zero(void* target, u32 size)
{
    u32 i;
    for (i = 0; i < size / 4; i++)
        ((u32*)target)[i] = 0;
}

static u8 slope(u8 attribute, u8 facing, u8 previous)
{
    if (attribute == 0)
        return 3;
    if (attribute > 0x10 && attribute <= 0x1E) {
        if (attribute >= 0x19)
            return attribute >= 0x1B ? (facing == 0 ? 0x82 : 2) : (facing != 0 ? 0x82 : 2);
        return attribute >= 0x15 ? (facing == 0 ? 0x81 : 1) : (facing != 0 ? 0x81 : 1);
    }
    if (attribute == 0x3E || attribute == 0x10)
        return previous;
    return 0;
}

static u32 slope_skier_steps_run(u32 mode)
{
    const struct SlopeInput* input = &inputs[mode];
    union AnimationStep value;
    u32 i, difference = 0;
    u8 next;
    memset(tilemap, 1, sizeof(tilemap));
    memset(tiles, 0, sizeof(tiles));
    attributes[0] = C_TEST_PSX_WORD(input->attribute);
    SP_BG_TILEMAP = tilemap;
    layout_width = 16;
    layout_size = 256;
    TEST_BG_TILE_PIXELS = (u8*)tiles;
    TEST_BG_TILE_ATTRS = (u8*)attributes;
    zero(visual_objects, sizeof(visual_objects));
    zero(misc_objects, sizeof(misc_objects));
    for (i = 0; i < 0x20; i++)
        visual_objects[i].active = input->full || !input->ski || i != VISUAL_SLOT;
    for (i = 0; i < 0x40; i++)
        misc_objects[i].active = 1;
    memcpy(want_visuals, visual_objects, sizeof(want_visuals));
    value.fields.duration = 4;
    value.fields.event = 0;
    value.fields.relative_step = 1;
    value.fields.frame_index = 3;
    steps[0] = value.packed;
    value.fields.duration = 8;
    steps[1] = value.packed;
    for (i = 0; i < COUNT(table); i++)
        table[i] = &steps[1];
    memset(&skier, 0, sizeof(skier));
    skier.active = 0x41;
    skier.id = 0x17;
    skier.state = 1;
    skier.unk5 = 2;
    skier.unk6 = 1;
    skier.on_screen = input->on_screen;
    skier.unk15 = input->facing;
    skier.unk16 = VISUAL_SATURN_LAYER(3);
    skier.unk40 = 0x0123;
    skier.unk42 = 0x0456;
    skier.x_pos.val = 0x00801111;
    skier.y_pos.val = 0x00602222;
    skier.x_speed = 0x10000;
    skier.collision_flags = input->flags;
    skier.unk7C = input->timer;
    skier.terrain_box = &box;
    skier.sprite_frames = (const u8*)&steps[0];
    skier.animation_table = table;
    skier.animation_cursor = &steps[0];
    skier.animation_step.packed = steps[0];
    skier.ext.main_23.unk80 = 0x55;
    expected = skier;

    if (!input->ski) {
        slope_skier_read_slope(&skier);
        expected.ext.main_23.unk81 = 0x55;
        expected.ext.main_23.unk80 = slope(input->attribute, input->facing, 0x55);
        if (mode == SPIKE_VISIBLE)
            expected.state = 2;
    } else {
        func_800562AC(&skier);
        expected.x_pos.val += expected.x_speed;
        expected.animation_step.fields.duration--;
        next = slope(input->attribute, input->facing, 0x55);
        expected.ext.main_23.unk81 = 0x55;
        expected.ext.main_23.unk80 = next;
        expected.previous_animation_index = 0xFF;
        expected.animation_cursor = &steps[1];
        expected.animation_step.packed = steps[1];
        if (next == 3 || (next & 0x80)) {
            expected.unk5 = 4;
            expected.unk6 = 0;
            expected.unk17 = (u8)(0x55 + 0xD);
        } else {
            expected.unk17 = (next & 0x7F) + 4;
        }
        if (input->flags & 2) {
            expected.unk5 = 5;
            expected.unk6 = 0;
            expected.ext.main_23.unk82 |= 1;
        }
        expected.unk7C--;
        if (expected.unk7C == 0 && !input->full) {
            struct VisualObj* visual = &want_visuals[VISUAL_SLOT];
            visual->active = 0x41;
            visual->id = 3;
            visual->unk2 = 5;
            visual->bg_offset = skier.bg_offset;
            visual->unk15 = skier.unk15;
            visual->unk40 = skier.unk40;
            visual->unk3C = (void*)skier.sprite_frames;
            visual->animation_table = (u32**)skier.animation_table;
            visual->unk42 = skier.unk42;
            visual->x_pos.i.hi = skier.x_pos.i.hi + 0x28;
            visual->y_pos.i.hi = (u16)skier.y_pos.i.hi + (s8)((u8*)D_800FCE9C)[next];
            visual->unk16 = skier.unk16;
            expected.unk7C = 5;
        }
    }
    for (i = 0; i < sizeof(skier) / 4; i++)
        difference |= ((u32*)&skier)[i] ^ ((u32*)&expected)[i];
    for (i = 0; i < sizeof(want_visuals) / 4; i++)
        difference |= ((u32*)visual_objects)[i] ^ ((u32*)want_visuals)[i];
    for (i = 0; i < 0x40; i++)
        difference |= misc_objects[i].active ^ 1;
    assert(difference == 0);
    return skier.ext.main_23.unk80 | ((u32)(u8)skier.state << 8) | ((u32)(u8)skier.unk5 << 16) | ((u32)skier.unk17 << 24);
}

static const u32 slope_skier_steps_cases_expected[] = { 0x20103u, 0x20101u, 0x20181u, 0x20181u, 0x20101u, 0x20102u, 0x20182u, 0x20182u, 0x20155u, 0x20255u, 0x20155u, 0x20100u, 0x5020101u, 0x5020101u, 0x5050101u, 0x62040103u };

static struct MainObj ski, ski_expected;
static struct VisualObj ski_visuals_expected[32];
static struct EngineObj ski_engine_expected;
static struct PlayerObj ski_player_expected;
static u8 ski_tiles[128], ski_tiles_expected[128];
static u16 ski_pixels[512], ski_pixels_expected[512];
static u32 ski_attrs[2], ski_attrs_expected[2];
static u16 ski_random_expected;
#define SKI_WORDS(object) (sizeof(object) / 4)

static void ski_start(void)
{
    u32 i;
    c_test_zero_words((u32*)&engine_obj, SKI_WORDS(engine_obj));
    c_test_zero_words((u32*)&g_Player, SKI_WORDS(g_Player));
    c_test_zero_words((u32*)visual_objects, SKI_WORDS(visual_objects));
    engine_obj.substage = 1;
    ski.active = 0x41;
    ski.id = 23;
    ski.unk2 = 2;
    ski.x_pos.i.hi = 104;
    ski.y_pos.i.hi = 132;
    SP_CUR_MAIN_OBJ = &ski;
    ski_tiles[0] = 1;
    for (i = 256; i < 512; i++)
        ski_pixels[i] = 1;
    SP_BG_TILEMAP = ski_tiles;
    TEST_BG_TILE_PIXELS = (u8*)ski_pixels;
    TEST_BG_TILE_ATTRS = (u8*)ski_attrs;
    layout_size = 128;
    layout_width = 16;
    for (i = 0; i < 32; i++)
        visual_objects[i].active = 0x41;
    func_800564B4(&ski);
    assert(ski.unk15 == PLAYER_FACING_RIGHT);
    assert(ski.terrain_box != NULL);
    assert(ski.unk5 == 1);
    ski_attrs[1] = C_TEST_PSX_WORD(16);
    ski.unk6 = 1;
    ski.x_speed = FIXED(4.5);
    ski.collision_flags = 9;
    func_800562AC(&ski);
    assert(ski.unk5 == 5 && ski.unk6 == 0);
    assert((ski.ext.main_23.unk82 & 1) != 0);
}

static void ski_snapshot(void)
{
    ski_expected = ski;
    c_test_copy_words((u32*)ski_visuals_expected, (const u32*)visual_objects, SKI_WORDS(visual_objects));
    c_test_copy_words((u32*)ski_tiles_expected, (const u32*)ski_tiles, SKI_WORDS(ski_tiles));
    c_test_copy_words((u32*)ski_pixels_expected, (const u32*)ski_pixels, SKI_WORDS(ski_pixels));
    c_test_copy_words(ski_attrs_expected, ski_attrs, SKI_WORDS(ski_attrs));
    ski_engine_expected = engine_obj;
    ski_player_expected = g_Player;
    ski_random_expected = cur_random;
}

static void ski_check(void)
{
    assert(c_test_word_difference((const u32*)&ski, (const u32*)&ski_expected, SKI_WORDS(ski)) == 0);
    assert(c_test_word_difference((const u32*)visual_objects, (const u32*)ski_visuals_expected, SKI_WORDS(visual_objects)) == 0);
    assert(c_test_word_difference((const u32*)ski_tiles, (const u32*)ski_tiles_expected, SKI_WORDS(ski_tiles)) == 0);
    assert(c_test_word_difference((const u32*)ski_pixels, (const u32*)ski_pixels_expected, SKI_WORDS(ski_pixels)) == 0);
    assert(c_test_word_difference(ski_attrs, ski_attrs_expected, SKI_WORDS(ski_attrs)) == 0);
    assert(c_test_word_difference((const u32*)&engine_obj, (const u32*)&ski_engine_expected, SKI_WORDS(engine_obj)) == 0);
    assert(c_test_word_difference((const u32*)&g_Player, (const u32*)&ski_player_expected, SKI_WORDS(g_Player)) == 0);
    assert(SP_CUR_MAIN_OBJ == &ski);
    assert(SP_BG_TILEMAP == ski_tiles);
    assert(TEST_BG_TILE_PIXELS == (u8*)ski_pixels);
    assert(TEST_BG_TILE_ATTRS == (u8*)ski_attrs);
    assert(layout_size == 128 && layout_width == 16);
    assert(cur_random == ski_random_expected);
}
static const u32 func_80056054_1_expected[] = { 0x18010003u };
static u32 test_func_80056054_1(u32 row)
{
    struct VisualObj* trail;
    u32 observed, i;
    ski_start();
    for (i = 0; i < 6; i++)
        func_80056054(&ski);
    for (i = 0; i < 5; i++)
        visual_objects[i].active = 0;
    ski_snapshot();
    animate_object(ANIMATED_OBJECT(&ski_expected));
    move_object(MOVING_OBJECT(&ski_expected));
    assert(ski_expected.animation_step.fields.event == 2);
    ski_expected.animation_step.fields.event = 0;
    for (i = 0; i < 5; i++) {
        trail = &ski_visuals_expected[i];
        trail->active = 0x41;
        trail->id = 3;
        trail->unk2 = 5;
        trail->bg_offset = ski.bg_offset;
        trail->unk15 = ski.unk15 ^ PLAYER_FACING_RIGHT;
        trail->unk40 = ski.unk40;
        trail->unk3C = (void*)ski.sprite_frames;
        trail->animation_table = (u32**)ski.animation_table;
        trail->unk42 = ski.unk42;
        trail->x_pos.i.hi = ski_expected.x_pos.i.hi - D_800FCE90[i].x;
        trail->y_pos.i.hi = (u16)ski_expected.y_pos.i.hi + D_800FCE90[i].y;
        trail->unk16 = ski.unk16;
    }
    func_80056054(&ski);
    ski_check();
    observed = C_TEST_STEP(ski.animation_step.packed);
    return c_test_observe(0, row, &observed, func_80056054_1_expected, 1);
}

static const u32 func_80056054_2_expected[] = { 1u };
static u32 test_func_80056054_2(u32 row)
{
    u32 observed, i;
    ski_start();
    for (i = 0; i < 60; i++)
        func_80056054(&ski);
    ski_snapshot();
    animate_object(ANIMATED_OBJECT(&ski_expected));
    move_object(MOVING_OBJECT(&ski_expected));
    assert(ski_expected.animation_step.fields.event == 1);
    ski_expected.unk5 = 1;
    ski_expected.unk6 = 0;
    ski_expected.ext.main_23.unk82 &= 0xFE;
    ski_expected.unk15 ^= PLAYER_FACING_RIGHT;
    func_80056054(&ski);
    ski_check();
    observed = ski.unk5;
    return c_test_observe(0, row, &observed, func_80056054_2_expected, 1);
}

#include "support/signed_init_defaults.h"
DEFAULTS_CASE(0, 1)
DEFAULTS_CASE(1, 1)
DEFAULTS_CASE(2, 1)
static const CTestCase slope_skier_signed_init_defaults_cases[] = { DEFAULTS_ENTRY(0, 1) DEFAULTS_ENTRY(1, 1) DEFAULTS_ENTRY(2, 1) };

static const u32 slope_skier_signed_init_defaults_cases_expected[] = { 0x3012001u, 0x3012001u, 0x3012001u };
#define SK(step, sub) (state_reset(step, sub, 0), so.state = 1, so.x_pos.i.hi = 0x80, so.y_pos.i.hi = 0x60, so.terrain_box = &state_hit_box)
static void sk_wait(void)
{
    SK(5, 0);
    g_Player.x_pos.i.hi = 0x100;
    slope_skier_wait_for_player(&so);
}
static void sk_wait_near(void)
{
    SK(5, 0);
    g_Player.x_pos.i.hi = 0x180;
    slope_skier_wait_for_player(&so);
}
static void sk_main_airborne(void)
{
    SK(1, 0);
    state_terrain(0);
    so.air_state = 1;
    so.collision_flags = 8;
    slope_skier_main(&so);
}
static void sk_main_ground_lost(void)
{
    SK(1, 0);
    slope_skier_main(&so);
}
static void sk_main_away(void)
{
    SK(1, 0);
    state_terrain(0);
    so.air_state = 1;
    so.x_pos.i.hi = 0x1000;
    slope_skier_main(&so);
}
static void sk_turn_start(void)
{
    SK(6, 0);
    so.ext.main_23.unk80 = 1;
    func_80056054(&so);
}
static void sk_turn_done(void)
{
    SK(6, 2);
    func_80056054(&so);
}
static void sk_turn_flip(void)
{
    SK(6, 1);
    so.animation_step.fields.event = 1;
    so.ext.main_23.unk82 = 3;
    func_80056054(&so);
    state_extra = so.ext.main_23.unk82;
}
static void sk_turn_hold(void)
{
    SK(6, 1);
    so.animation_step.fields.event = 1;
    func_80056054(&so);
}
static void sk_turn_spray(void)
{
    SK(6, 1);
    so.animation_step.fields.event = 2;
    func_80056054(&so);
    state_extra = visual_objects[0].x_pos.i.hi | (u32)visual_objects[1].y_pos.i.hi << 16;
}
static void sk_turn_spray_right(void)
{
    SK(6, 1);
    so.unk15 = PLAYER_FACING_RIGHT;
    so.animation_step.fields.event = 2;
    func_80056054(&so);
    state_extra = visual_objects[0].x_pos.i.hi;
}
static void sk_idle(void)
{
    SK(7, 0);
    slope_skier_slide_idle();
}

void slope_skier_read_slope(struct MainObj*);
void slope_skier_land(struct MainObj*);
void slope_skier_fall(struct MainObj*);
void func_80055F1C(struct MainObj*);
void slope_skier_jump_rise(struct MainObj*);
void slope_skier_slide_start(struct MainObj*);
void func_800562AC(struct MainObj*);
void func_800564B4(struct MainObj*);
#define SKX() (state_extra = so.ext.main_23.unk80 | (u32)so.ext.main_23.unk81 << 8 | (u32)so.ext.main_23.unk82 << 16 | (u32)so.unk17 << 24)
static void sk_floor(u8 attr)
{
    u32 i;
    state_terrain(0);
    for (i = 256 + 8 * 16; i < 512; i++)
        state_tile_pixels[i] = 1;
    state_tile_attrs[1] = C_TEST_PSX_WORD(attr);
}
static void sk_read_steep_right(void) { SK(1, 0), state_terrain(0x1B), so.unk15 = PLAYER_FACING_RIGHT, slope_skier_read_slope(&so), SKX(); }
static void sk_land_flip(void) { SK(3, 0), state_terrain(0x1B), slope_skier_land(&so), SKX(); }
static void sk_land_straight(void) { SK(3, 0), state_terrain(0x11), slope_skier_land(&so), SKX(); }
static void sk_land_event(void) { SK(3, 1), so.animation_step.fields.event = 1, slope_skier_land(&so); }
static void sk_land_wait(void) { SK(3, 1), slope_skier_land(&so); }
static void sk_fall_landed(void) { SK(2, 1), so.collision_flags = 8, slope_skier_fall(&so); }
static void sk_jump_flipped_right(void) { SK(4, 0), so.ext.main_23.unk80 = 0x81, so.unk15 = PLAYER_FACING_RIGHT, func_80055F1C(&so); }
static void sk_jump_flipped_left(void) { SK(4, 0), so.ext.main_23.unk80 = 0x81, func_80055F1C(&so); }
static void sk_jump_left(void) { SK(4, 0), func_80055F1C(&so); }
static void sk_jump_right_wait(void) { SK(4, 0), so.unk15 = PLAYER_FACING_RIGHT, so.animation_step.fields.relative_step = 1, func_80055F1C(&so); }
static void sk_jump_rise_peak(void) { SK(4, 1), so.y_speed = 0x100, so.gravity = 0x4200, slope_skier_jump_rise(&so); }
static void sk_jump_rise(void) { SK(4, 1), so.y_speed = 0x10000, slope_skier_jump_rise(&so); }
static void sk_slide_start_right(void) { SK(7, 0), state_terrain(0x11), so.unk15 = PLAYER_FACING_RIGHT, slope_skier_slide_start(&so), SKX(); }
#ifdef MMX4_SATURN
#define SK_SPRAY_81 0x0B
#else
#define SK_SPRAY_81 0x00
#endif
static void sk_slide_turn_right(void)
{
    SK(7, 1), sk_floor(0x12), so.unk15 = PLAYER_FACING_RIGHT, so.unk7C = 1, func_800562AC(&so), SKX(), state_extra ^= (u32)(u16)visual_objects[0].x_pos.i.hi << 4 ^ (u32)(u16)(visual_objects[0].y_pos.i.hi - SK_SPRAY_81) << 16;
}
#define SKI(kind, px) (SK(0, 0), so.state = 0, so.unk2 = kind, g_Player.x_pos.i.hi = px, func_800564B4(&so))
static void sk_init_toward_player(void)
{
    SKI(0, 0x100);
}
static void sk_init_toward_player_left(void) { SKI(0, 0x40); }
static void sk_init_left(void) { SKI(1, 0x100); }
static void sk_main_grounded(void) { SK(5, 0), state_terrain(0), so.collision_flags = 8, slope_skier_main(&so); }
static void sk_main_defeated(void) { SK(5, 0), state_terrain(0), so.hp = 1, state_hit(&so, 0, 0, 1), cur_random = 1, slope_skier_main(&so); }
static void (*const slope_skier_states_cases[])(void) = {
    sk_wait,
    sk_wait_near,
    sk_main_airborne,
    sk_main_ground_lost,
    sk_main_away,
    sk_turn_start,
    sk_turn_done,
    sk_turn_flip,
    sk_turn_hold,
    sk_turn_spray,
    sk_turn_spray_right,
    sk_idle,
    sk_read_steep_right,
    sk_land_flip,
    sk_land_straight,
    sk_land_event,
    sk_land_wait,
    sk_fall_landed,
    sk_jump_flipped_right,
    sk_jump_flipped_left,
    sk_jump_right_wait,
    sk_jump_rise_peak,
    sk_jump_rise,
    sk_slide_start_right,
    sk_slide_turn_right,
    sk_init_toward_player,
    sk_init_toward_player_left,
    sk_init_left,
    sk_main_grounded,
    sk_main_defeated,
    sk_jump_left,
};
static const u32 slope_skier_states_expected[] = {
    5u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    1u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x1000101u,
    0u,
    0x800000u,
    0xFFFB8000u,
    0u,
    0u,
    7u,
    0u,
    0u,
    0u,
    0xFF000102u,
    0u,
    0x800000u,
    0u,
    0xFFFFBE00u,
    0x420000u,
    0u,
    0u,
    0u,
    0u,
    0x1000101u,
    0u,
    0x10000000u,
    0xFFFB8000u,
    0u,
    0u,
    7u,
    0u,
    0u,
    0u,
    0x106u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0xBu,
    0u,
    0u,
    0u,
    0x206u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    1u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0x4000u,
    0u,
    2u,
    0u,
    0x106u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x106u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x620069u,
    0x4100u,
    0x106u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0x4000u,
    0u,
    0x97u,
    0x4100u,
    7u,
    0u,
    0x800000u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x1u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4000u,
    0x0u,
    0x2u,
    0x0u,
    0x103u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4014u,
    0x0u,
    0x14000082u,
    0x0u,
    0x103u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x13u,
    0x0u,
    0x13000001u,
    0x0u,
    0x1u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x103u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x3u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x1000104u,
    0x0u,
    0x830000u,
    0x30000u,
    0x3BE00u,
    0x420000u,
    0x4011u,
    0x0u,
    0x0u,
    0x0u,
    0x1000104u,
    0x0u,
    0x7D0000u,
    0xFFFD0000u,
    0x3BE00u,
    0x420000u,
    0x11u,
    0x0u,
    0x0u,
    0x0u,
    0x1000004u,
    0x0u,
    0x848000u,
    0x48000u,
    0x33E00u,
    0x420000u,
    0x4000u,
    0x0u,
    0x0u,
    0x0u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0xFFFFBF00u,
    0x420000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x104u,
    0x0u,
    0x800000u,
    0x0u,
    0x10000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x107u,
    0x0u,
    0x800000u,
    0x48000u,
    0x0u,
    0x0u,
    0x4005u,
    0x0u,
    0x5000081u,
    0x0u,
    0x4u,
    0x5u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x400Du,
    0x0u,
    0xD600501u,
    0x4100u,
    0x1u,
    0xAu,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4004u,
    0x30003u,
    0x0u,
    0x0u,
    0x1u,
    0xAu,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4u,
    0x30003u,
    0x0u,
    0x0u,
    0x1u,
    0xAu,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x4u,
    0x30003u,
    0x0u,
    0x0u,
    0x105u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0xAu,
    0x0u,
    0x0u,
    0x0u,
    0x2u,
    0x0u,
    0x800000u,
    0x0u,
    0x0u,
    0x0u,
    0x80000000u,
    0x1u,
    0x0u,
    0x2100u,
    0x1000104u,
    0x0u,
    0x7B8000u,
    0xFFFB8000u,
    0x33E00u,
    0x420000u,
    0x11u,
    0x0u,
    0x0u,
    0x0u,
};

static u32 test_slope_skier_states(u32 row)
{
    return state_run(slope_skier_states_cases[row], row, &slope_skier_states_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_800564B4(struct MainObj*);
#define SK_INIT(dx) (void (*)(void))(func_800564B4), PP_VOID, (dx)
static const struct ProtoPoke proto_skier_base[] = { PO(id, 23) };
static const struct ProtoObjectRow proto_skier_rows[] = {
    { SK_INIT(0x20), { PO(unk2, 0), PO(unk15, PLAYER_FACING_RIGHT) } },
    { SK_INIT(-0x20), { PO(unk2, 0), PO(unk15, 0) } },
    { SK_INIT(0), { PO(unk2, 1), PO(unk15, PLAYER_FACING_RIGHT) } },
    { SK_INIT(0), { PO(unk2, 3), PO(unk15, PLAYER_FACING_RIGHT) } },
};
#undef SK_INIT
static const u32 proto_skier_expected[][8] = {
#include "main_23_slope_skier_init_proto_expected.inc"
};
static void proto_skier_setup(struct MainObj* self, u32 row)
{
    self->x_pos.val = g_Player.x_pos.val + proto_skier_rows[row].arg * 0x10000;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_skier(u32 row)
{
    return proto_object_case(1, row, proto_skier_rows, proto_skier_expected, proto_skier_base,
        COUNT(proto_skier_base), NULL, proto_skier_setup);
}
#define PROTO_SKIER_CASES COUNT(proto_skier_rows)

void slope_skier_jump(struct MainObj*);
void slope_skier_update(struct MainObj*);
static const struct ProtoObjectRow proto_skier_exec_rows[] = {
    { PP_CALL(slope_skier_jump), { PO(unk5, 4), PO(unk6, 0), PO(unk15, PLAYER_FACING_RIGHT), PO(ext.main_23.unk80, 0) } },
    { PP_CALL(slope_skier_update), { PO(state, 2) } },
};
static const u32 proto_skier_exec_expected[][8] = {
#include "main_23_slope_skier_exec_proto_expected.inc"
};
static void proto_skier_exec_setup(struct MainObj* self, u32 row)
{
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
}
static u32 proto_skier_exec(u32 row)
{
    return proto_object_case(2, row, proto_skier_exec_rows, proto_skier_exec_expected, proto_skier_base,
        COUNT(proto_skier_base), func_800564B4, proto_skier_exec_setup);
}
#define PROTO_SKIER_EXEC_CASES COUNT(proto_skier_exec_rows)
#else
#define PROTO_SKIER_CASES 0
#define PROTO_SKIER_EXEC_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_slope_skier_init", 0, 0, PROTO_SKIER_CASES, proto_skier },
    { "proto_slope_skier_exec", 0, 0, PROTO_SKIER_EXEC_CASES, proto_skier_exec },
#endif
    { "slope_skier_states", 0, 0, COUNT(slope_skier_states_cases), test_slope_skier_states },
    { "slope_skier_steps", NULL, slope_skier_steps_cases_expected, COUNT(slope_skier_steps_cases_expected), slope_skier_steps_run },
    { "func_80056054_1", 0, 0, 1, test_func_80056054_1 },
    { "func_80056054_2", 0, 0, 1, test_func_80056054_2 },
    { "slope_skier_signed_init_defaults", slope_skier_signed_init_defaults_cases, slope_skier_signed_init_defaults_cases_expected, COUNT(slope_skier_signed_init_defaults_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SKIER_CASES + PROTO_SKIER_EXEC_CASES + COUNT(slope_skier_states_cases) + COUNT(slope_skier_steps_cases_expected) + 1 + 1 + COUNT(slope_skier_signed_init_defaults_cases);

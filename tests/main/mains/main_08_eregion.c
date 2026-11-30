#include "test_runtime.h"
#include "main/mains/main_08_eregion.h"
#include "main/55C4.h"
#include "weapon_resources.h"
void eregion_pounce_jump(struct MainObj*);
void eregion_death(struct MainObj* arg0);
void eregion_pounce(struct MainObj* arg0);
void eregion_stomp_land(struct MainObj*);
extern union AnimationStep* D_800FAD68[];
extern u32 D_800FA724, D_800FA728, D_800FA72C;
extern struct Unk_unk68 D_801066F0[];
extern union AnimationStep D_800FA87C[6];
extern u32* D_80137E08;
extern u8* D_80141EE8[6];

static struct EregionInput {
    s16 x, player_x;
    s8 hp;
    u8 facing;
    u16 seed;
};
static const struct EregionInput inputs[] = {
    { 4700, 4701, 25, 0x40, 0 },
    { 4800, 4801, 25, 0, 0 },
    { 4800, 4801, 24, 0x40, 6 },
    { 4800, 5000, 24, 0x40, 7 },
};
static u32 eregion_case(u32 mode, u32 observation)
{
    struct MainObj obj, before;
    struct PlayerObj player_before;
    const struct EregionInput* input = &inputs[mode];
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 1;
    obj.unk5 = 0x27;
    obj.x_pos.val = input->x * 65536 + 0x1234;
    obj.hp = input->hp;
    obj.unk15 = input->facing;
    g_Player.x_pos.val = input->player_x * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)D_800FAD68;
    set_animation(&obj, 0);
    obj.animation_step.fields.duration = 1;
    cur_random = input->seed;
    before = obj;
    player_before = g_Player;
    func_800480D0(&obj);
    before.unk5 = obj.unk5;
    before.ext.main_8.unk8A = 1;
    before.animation_cursor = (const u8*)&D_800FAD68[0][1];
    before.animation_step = D_800FAD68[0][1];
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    if (observation == 0)
        return (u8)obj.unk5 | ((u32)obj.ext.main_8.unk8A << 8)
            | ((u32)(u16)obj.unk7C << 16);
    if (observation == 1)
        return cur_random;
    return obj.animation_step.packed;
}
static const u32 eregion_choice_context_cases_expected[] = { 0x104u, 0x0u, C_TEST_STEP(0x1010010u), 0x104u, 0x0u, C_TEST_STEP(0x1010010u), 0x105u, 0x6u, C_TEST_STEP(0x1010010u), 0x106u, 0x7u, C_TEST_STEP(0x1010010u) };
static u32 eregion_choice_context_cases_row(u32 row)
{
    return eregion_case(row / 3, row % 3);
}

static u32 graphics_header[4] = { 0x1800, 0x12345678, 0x87654321, 0x55555555 };
static u32 intro_case(u32 mode)
{
    struct MainObj obj, expected;
    struct VisualObj pool_expected[32];
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_expected;
    u32 i, actual;
    memset(&obj, 0, sizeof(obj));
    memset(&obj.ext, 0xA5, sizeof(obj.ext));
    memset(visual_objects, 0, sizeof(visual_objects));
    for (i = 0; i < 32; i++) {
        visual_objects[i].active = 1;
        visual_objects[i].id = 39;
        visual_objects[i].unk2 = 9;
        visual_objects[i].state = 40;
        visual_objects[i].unk5 = 3;
        visual_objects[i].unk6 = 4;
        visual_objects[i].unk7 = 5;
        visual_objects[i].unk50 = &g_Player;
        visual_objects[i].x_pos.val = 50 * 65536 + 0xBEEF;
        visual_objects[i].y_pos.val = 60 * 65536 + 0xCAFE;
        visual_objects[i].unk42 = 0x7777;
        visual_objects[i].bg_offset = 2;
    }
    if (mode >= 1)
        visual_objects[29].active = 0;
    if (mode == 2)
        visual_objects[31].active = 0;
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 0;
    obj.unk5 = 1;
    obj.unk6 = 9;
    obj.unk7 = 7;
    obj.on_screen = 3;
    obj.unk15 = PLAYER_FACING_RIGHT;
    obj.bg_offset = -1;
    obj.hp = 127;
    obj.contact_damage = 7;
    obj.invincibility_timer = 3;
    obj.air_state = 7;
    obj.unk16 = VISUAL_SATURN_LAYER(12);
    obj.unk40 = 0x1234;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 100 * 65536 + 0x5678;
    obj.x_speed = 12345;
    obj.y_speed = -12345;
    obj.x_accel = 123;
    obj.gravity = -321;
    obj.animation_step.packed = C_TEST_STEP(0x12345678);
    obj.unk17 = 13;
    obj.previous_animation_index = 14;
    D_801406A8 = graphics_header;
    expected = obj;
    engine_expected = engine_obj;
    memcpy(pool_expected, visual_objects, sizeof(pool_expected));
    expected.ext.main_8.queued_sound = 0xFF;
    expected.ext.main_8.unk8B = expected.ext.main_8.unk8C = 0;
    expected.on_screen = 1;
    expected.unk15 = 0;
    expected.bg_offset = 0;
    expected.air_state = 1;
    expected.hp = 0;
    expected.contact_damage = 3;
    expected.invincibility_timer = 0;
    expected.unk16 = VISUAL_SATURN_LAYER(6);
    expected.animation_table = (const u8* const*)D_800FAD68;
    expected.terrain_box = (struct Unk_unk68*)&D_800FA724;
    expected.collision_data = (const u16*)D_801066F0;
    expected.hurt_box = (const u8*)&D_800FA728;
    expected.attack_box = (const u8*)&D_800FA72C;
    expected.ext.main_8.unk84 = &D_800FA72C;
    expected.ext.main_8.unk88 = 1;
    expected.ext.main_8.unk80 = NULL;
    expected.unk40 = (u16)(OBJECT_STAGE_TEXTURE(0) + OBJECT_TEXTURE_OFFSET(0xB0));
    expected.animation_cursor = (const u8*)D_800FAD68[0];
    expected.animation_step = *D_800FAD68[0];
    expected.unk17 = 0;
    expected.previous_animation_index = 0xFF;
    expected.unk5 = 9;
    expected.state = 1;
    expected.x_pos.val = 0xF60 * 65536;
    expected.y_pos.val = 0x170 * 65536;
    engine_expected.unk25 = 2;
    engine_expected.boss_ptr = &obj;
    if (mode >= 1) {
        pool_expected[29].active = 0x41;
        pool_expected[29].id = 6;
        pool_expected[29].unk50 = (struct PlayerObj*)&obj;
        pool_expected[29].unk2 = 0;
    }
    if (mode == 2) {
        pool_expected[31].active = 0x41;
        pool_expected[31].id = 6;
        pool_expected[31].unk50 = (struct PlayerObj*)&obj;
        pool_expected[31].unk2 = 5;
    }
    func_80047D04(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(pool_expected) / 4; i++)
        assert(((u32*)visual_objects)[i] == ((u32*)pool_expected)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    for (i = 0; i < sizeof(engine_obj) / 4; i++)
        assert(((u32*)&engine_obj)[i] == ((u32*)&engine_expected)[i]);
    assert(D_801406A8 == graphics_header && graphics_header[0] == 0x1800);
    assert(graphics_header[1] == 0x12345678 && graphics_header[2] == 0x87654321 && graphics_header[3] == 0x55555555);
    actual = (u8)obj.unk5 | ((u32)visual_objects[29].active << 8) | ((u32)visual_objects[31].active << 16);
    return actual;
}
static const u32 eregion_intro_two_visual_pool_cases_expected[] = { 0x10109u, 0x14109u, 0x414109u };

static u32 leap_case(u32 mode)
{
    struct MainObj obj, expected;
    struct EffectObj effect, effect_before;
    struct VisualObj pool_before[32];
    struct BackgroundObj backgrounds_before[3];
    struct PlayerObj player_before = g_Player;
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(&effect, 0, sizeof(effect));
    memset(visual_objects, 0, sizeof(visual_objects));
    for (i = 0; i < 32; i++) {
        visual_objects[i].active = 1;
        visual_objects[i].id = 0x27;
        visual_objects[i].state = 0x28;
    }
    if (mode >= 2)
        visual_objects[31].active = 0;
    if (mode >= 3)
        visual_objects[30].active = 0;
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 1;
    obj.unk6 = 1;
    obj.unk15 = mode == 4 ? PLAYER_FACING_RIGHT : 0;
    obj.x_speed = 123;
    obj.y_speed = 456;
    obj.x_accel = 789;
    obj.gravity = 987;
    obj.ext.main_9.effect = &effect;
    obj.unk7E = 7;
    obj.animation_table = (const u8* const*)D_800FAD68;
    set_animation(&obj, 0);
    effect.active = mode == 0 ? 1 : 0;
    effect.id = 0x27;
    expected = obj;
    effect_before = effect;
    memcpy(pool_before, visual_objects, sizeof(pool_before));
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    if (mode != 0) {
        expected.unk6 = 2;
        expected.x_speed = mode == 4 ? 0x88000 : -0x88000;
        expected.y_speed = -6 * 65536;
        expected.x_accel = 0;
        expected.gravity = -0x1800;
        expected.unk17 = 4;
        expected.previous_animation_index = 0xFF;
        expected.animation_cursor = (const u8*)D_800FAD68[4];
        expected.animation_step = *D_800FAD68[4];
        expected.unk7E = 20;
        backgrounds_before[0].unk37 = -1;
        backgrounds_before[0].unk46 = 4;
        backgrounds_before[0].unk3E.bytes[1] = 4;
        backgrounds_before[0].unk3D = 2;
        backgrounds_before[0].unk3B = 2;
        backgrounds_before[0].unk34 |= 1;
        if (mode >= 2) {
            u32 first = mode == 2 ? 31 : 30;
            pool_before[first].active = 0x41;
            pool_before[first].id = 6;
            pool_before[first].unk50 = PLAYER_OBJECT(&obj);
            pool_before[first].unk2 = 3;
            if (mode >= 3) {
                pool_before[31].active = 0x41;
                pool_before[31].id = 6;
                pool_before[31].unk50 = PLAYER_OBJECT(&obj);
                pool_before[31].unk2 = 4;
            }
        }
    }
    eregion_intro_leap(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(effect) / 4; i++)
        assert(((u32*)&effect)[i] == ((u32*)&effect_before)[i]);
    for (i = 0; i < sizeof(pool_before) / 4; i++)
        assert(((u32*)visual_objects)[i] == ((u32*)pool_before)[i]);
    for (i = 0; i < sizeof(backgrounds_before) / 4; i++)
        assert(((u32*)background_objects)[i] == ((u32*)backgrounds_before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return (u8)obj.unk6 | ((u32)obj.unk17 << 8) | ((u32)(u8)visual_objects[30].unk2 << 16) | ((u32)(u8)visual_objects[31].unk2 << 24);
}
static const u32 eregion_intro_visual_pool_cases_expected[] = { 0x1u, 0x402u, 0x3000402u, 0x4030402u, 0x4030402u };

static u32 recoil_case(u32 mode, u32 observation)
{
    struct MainObj obj, before;
    union AnimationStep animation_before[6];
    u32 i, actual;
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 1;
    obj.unk6 = 0x27;
    obj.unk15 = mode == 0 ? PLAYER_FACING_RIGHT : 0;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)D_800FAD68;
    set_animation(&obj, 0);
    assert(D_800FAD68[10] == D_800FA87C);
    memcpy(animation_before, D_800FA87C, sizeof(animation_before));
    assert(D_800FA87C[0].fields.frame_index == 0x1C);
    if (mode != 0)
        D_800FA87C[0].fields.frame_index = mode == 1 ? 0x1D : 0x0C;
    before = obj;
    eregion_recoil_start(&obj);
    before.unk6++;
    before.unk17 = 10;
    before.previous_animation_index = 0xFF;
    before.animation_cursor = (const u8*)D_800FA87C;
    before.animation_step = D_800FA87C[0];
    before.x_speed = 100;
    if (mode != 2)
        before.x_pos.i.hi = mode == 0 ? 78 : 122;
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    assert(D_800FA87C[0].packed == before.animation_step.packed);
    for (i = 1; i < 6; i++)
        assert(D_800FA87C[i].packed == animation_before[i].packed);
    actual = observation == 0 ? (u16)obj.x_pos.i.hi | ((u32)(u8)obj.unk6 << 16) : obj.animation_step.packed;
    return actual;
}
static const u32 eregion_recoil_frames_cases_expected[] = { 0x28004Eu, C_TEST_STEP(0x1C010003u), 0x28007Au, C_TEST_STEP(0x1D010003u), 0x280064u, C_TEST_STEP(0xC010003u) };
static u32 eregion_recoil_frames_cases_row(u32 row)
{
    return recoil_case(row / 2, row % 2);
}

static const u8 words[6] = { 0, 1, 3, 3, 4, 0 };
static u32 recovery_case(u32 mode)
{
    struct MainObj obj, expected;
    struct PlayerObj player_before = g_Player;
    u32 i, animation = mode == 5 ? 0 : 10;
    memset(&obj, 0, sizeof(obj));
    memset(&obj.ext, 0xA5, sizeof(obj.ext));
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 3;
    obj.unk5 = 4;
    obj.unk6 = 5;
    obj.unk7 = 6;
    obj.unk15 = mode & 1 ? 0 : PLAYER_FACING_RIGHT;
    obj.x_speed = 300;
    obj.unk7C = mode & 1 ? 7 : 0;
    obj.x_pos.val = 50 * 65536 + 0xBEEF;
    obj.y_pos.val = 60 * 65536 + 0xCAFE;
    obj.unk42 = 0x9234;
    obj.animation_table = (const u8* const*)D_800FAD68;
    obj.animation_cursor = (const u8*)&D_800FAD68[animation][words[mode]];
    obj.animation_step = D_800FAD68[animation][words[mode]];
    obj.unk17 = animation;
    obj.previous_animation_index = 9;
    if (mode == 2 || mode == 3)
        obj.animation_step.fields.duration = 1;
    expected = obj;
    expected.x_pos.i.hi = 300;
    if (mode < 4)
        expected.x_pos.i.hi += obj.unk15 ? -22 : 22;
    expected.unk42 = 0x1234;
    if (--expected.animation_step.fields.duration == 0) {
        expected.animation_cursor = (const u8*)&D_800FAD68[animation][words[mode] + 1];
        expected.animation_step = D_800FAD68[animation][words[mode] + 1];
    }
    if (mode >= 2 && mode <= 4) {
        expected.state = 1;
        expected.unk6 = 0;
        expected.x_pos.i.hi = 300;
        expected.animation_cursor = (const u8*)D_800FAD68[0];
        expected.animation_step = *D_800FAD68[0];
        expected.unk17 = 0;
        expected.previous_animation_index = 0xFF;
        expected.unk5 = mode == 3 ? 1 : 5;
        expected.unk7C = mode == 3 ? 1 : 43;
    }
    func_8004932C(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    assert(D_800FAD68[10][0].packed == C_TEST_STEP(0x1C010003));
    assert(D_800FAD68[10][3].packed == C_TEST_STEP(0x1D010003));
    assert(D_800FAD68[10][4].packed == C_TEST_STEP(0x0C010105));
    return (u8)obj.state | ((u32)(u8)obj.unk5 << 8) | ((u32)(u16)obj.unk7C << 16);
}
static const u32 eregion_recovery_animation_cases_expected[] = { 0x403u, 0x70403u, 0x2B0501u, 0x10101u, 0x2B0501u, 0x70403u };

static u32 wing_case(u32 mode)
{
    struct MainObj obj, expected;
    struct ShotObj shots[32];
    struct VisualObj visuals[32];
    struct PlayerObj player_before = g_Player;
    struct Unk_unk68 box = { -2, -2, 4, 4 };
    u32 i;
    memset(&obj, 0, sizeof(obj));
    memset(shot_objects, 0, sizeof(shot_objects));
    memset(visual_objects, 0, sizeof(visual_objects));
    for (i = 0; i < 32; i++) {
        struct ShotObj* s = &shot_objects[i];
        s->active = 1;
        s->id = 39;
        s->state = 40;
        s->unk2 = 9;
        s->unk5 = 3;
        s->unk6 = 4;
        s->unk7 = 5;
        s->x_pos.val = 50 * 65536 + 0xBEEF;
        s->y_pos.val = 60 * 65536 + 0xCAFE;
        s->unk50.data = (const u8*)&box;
        s->unk54 = (const u8*)&box;
        s->unk68 = &box;
        s->unk98 = s->unk61 = s->unk64 = s->unk65 = s->unk66 = 7;
        s->unk72 = s->unk73 = s->unk76 = s->unk77 = 7;
        OBJ_UNK78_SET(*s, 7);
        OBJ_UNK74_SET(*s, 7);
        s->unk62 = s->unk63 = s->unk7A = s->unk75 = 7;
        visual_objects[i].active = 1;
        visual_objects[i].id = 39;
        visual_objects[i].state = 40;
        visual_objects[i].unk2 = 9;
        visual_objects[i].unk5 = 3;
        visual_objects[i].unk6 = 4;
        visual_objects[i].x_pos.val = s->x_pos.val;
        visual_objects[i].y_pos.val = s->y_pos.val;
    }
    if (mode & 1)
        shot_objects[31].active = 0;
    if (mode & 2)
        visual_objects[31].active = 0;
    obj.active = 0x41;
    obj.id = 8;
    obj.state = 1;
    obj.unk5 = 6;
    obj.unk6 = 0;
    obj.x_pos.val = 4800 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.x_speed = 123;
    obj.y_speed = 456;
    obj.x_accel = 789;
    obj.gravity = 987;
    obj.animation_table = (const u8* const*)D_800FAD68;
    set_animation(&obj, 0);
    expected = obj;
    memcpy(shots, shot_objects, sizeof(shots));
    memcpy(visuals, visual_objects, sizeof(visuals));
    expected.unk6 = 1;
    expected.x_speed = 4800;
    expected.unk17 = 8;
    expected.previous_animation_index = 0xFF;
    expected.animation_cursor = (const u8*)D_800FAD68[8];
    expected.animation_step = D_800FAD68[8][0];
    if (mode & 1) {
        struct ShotObj* s = &shots[31];
        s->active = 0x41;
        s->id = 4;
        s->unk7C = WEAPON_OBJECT(&obj);
        s->state = s->unk5 = s->unk6 = 0;
        s->unk50.data = NULL;
        s->unk54 = NULL;
        s->unk68 = NULL;
        s->unk98 = s->unk61 = s->unk64 = s->unk65 = s->unk66 = 0;
        s->unk72 = s->unk73 = s->unk76 = s->unk77 = 0;
        OBJ_UNK78_SET(*s, 0);
        OBJ_UNK74_SET(*s, 0);
        s->unk62 = s->unk63 = s->unk7A = s->unk75 = 0;
    }
    if (mode & 2) {
        visuals[31].active = 0x41;
        visuals[31].id = 6;
        visuals[31].state = visuals[31].unk5 = visuals[31].unk6 = 0;
        visuals[31].unk50 = PLAYER_OBJECT(&obj);
        visuals[31].unk2 = 1;
    }
    eregion_wing_slash_start(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(shots) / 4; i++)
        assert(((u32*)shot_objects)[i] == ((u32*)shots)[i]);
    for (i = 0; i < sizeof(visuals) / 4; i++)
        assert(((u32*)visual_objects)[i] == ((u32*)visuals)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return obj.unk17 | ((u32)(u8)shot_objects[31].active << 8) | ((u32)(u8)visual_objects[31].active << 16);
}
static const u32 eregion_wing_slash_pools_cases_expected[] = { 0x10108u, 0x14108u, 0x410108u, 0x414108u };

static const u32 eregion_fireball_fire_expected[] = { 2u, 2u, 0u, 1u, 0u, 0u };
static u32 test_eregion_fireball_fire(u32 row)
{
    u32 observed_values[6];
    struct MainObj obj;
    u8 pool_0_full;
    memset(&obj, 0, sizeof(obj));
    memset(&shot_objects, 0, sizeof(shot_objects));
    memset(&D_80137E08, 0, sizeof(D_80137E08));
    memset(&D_80139234, 0, sizeof(D_80139234));
    memset(&D_8013924C, 0, sizeof(D_8013924C));
    memset(&D_8013E198, 0, sizeof(D_8013E198));
    memset(&D_80141EE8, 0, sizeof(D_80141EE8));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    memset(&background_objects, 0, sizeof(background_objects));
    obj.animation_step.fields.event = 2;
    pool_0_full = 255;
    obj.animation_step.fields.relative_step = -128;
    {
        u32 slot;
        for (slot = 0; slot < 32; ++slot)
            shot_objects[slot].active = pool_0_full ? 1 : 0;
    }
    eregion_fireball_fire(&obj);
    observed_values[0] = (u32)obj.animation_step.fields.event;
    observed_values[1] = (u32)obj.unk5;
    observed_values[2] = (u32)obj.unk6;
    observed_values[3] = (u32)shot_objects[0].active;
    observed_values[4] = (u32)shot_objects[0].id;
    observed_values[5] = (u32)shot_objects[0].unk2;
    return c_test_observe(0, row, observed_values, eregion_fireball_fire_expected, 6);
}

static const u32 eregion_intro_rise_expected[] = { 0u, 0u, 1u, 0x78u, 0u, 0x1240u, 0u, 0xFFFD8000u };
static u32 test_eregion_intro_rise(u32 row)
{
    u32 observed_values[8];
    struct MainObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&background_objects, 0, sizeof(background_objects));
    obj.unk7E = 255;
    obj.animation_step.fields.event = -1;
    eregion_intro_rise(&obj);
    observed_values[0] = (u32)obj.gravity;
    observed_values[1] = (u32)obj.unk15;
    observed_values[2] = (u32)obj.unk6;
    observed_values[3] = (u32)obj.unk7E;
    observed_values[4] = (u32)obj.x_accel;
    observed_values[5] = (u32)obj.x_pos.i.hi;
    observed_values[6] = (u32)obj.x_speed;
    observed_values[7] = (u32)obj.y_speed;
    return c_test_observe(0, row, observed_values, eregion_intro_rise_expected, 8);
}

struct eregion_recoil_case {
    u32 invincibility_timer;
    u32 expected[2];
};
static const struct eregion_recoil_case eregion_recoil_cases[] = {
    { 0, { 0u, 0u } },
    { 1, { 0u, 0u } },
};
static u32 test_eregion_recoil(u32 row)
{
    const struct eregion_recoil_case* c = &eregion_recoil_cases[row];
    u32 observed_values[2];
    struct MainObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&background_objects, 0, sizeof(background_objects));
    memset(&qux_object, 0, sizeof(qux_object));
    obj.unk6 = 1;
    obj.invincibility_timer = c->invincibility_timer;
    eregion_recoil(&obj);
    observed_values[0] = (u32)obj.invincibility_timer;
    observed_values[1] = (u32)obj.unk42;
    return c_test_observe(0, row, observed_values, c->expected, 2);
}

static const u32 eregion_spread_fire_expected[] = { 0x40u, 2u, 0u, 1u, 0u, 0u };
static u32 test_eregion_spread_fire(u32 row)
{
    u32 observed_values[6];
    struct MainObj obj;
    u8 pool_0_full;
    memset(&obj, 0, sizeof(obj));
    memset(&shot_objects, 0, sizeof(shot_objects));
    memset(&D_80137E08, 0, sizeof(D_80137E08));
    memset(&D_80139234, 0, sizeof(D_80139234));
    memset(&D_8013924C, 0, sizeof(D_8013924C));
    memset(&D_8013E198, 0, sizeof(D_8013E198));
    memset(&D_80141EE8, 0, sizeof(D_80141EE8));
    memset(&D_80141F50, 0, sizeof(D_80141F50));
    memset(&background_objects, 0, sizeof(background_objects));
    obj.animation_step.fields.event = 64;
    pool_0_full = 255;
    obj.animation_step.fields.relative_step = -128;
    {
        u32 slot;
        for (slot = 0; slot < 32; ++slot)
            shot_objects[slot].active = pool_0_full ? 1 : 0;
    }
    eregion_spread_fire(&obj);
    observed_values[0] = (u32)obj.animation_step.fields.event;
    observed_values[1] = (u32)obj.unk5;
    observed_values[2] = (u32)obj.unk6;
    observed_values[3] = (u32)shot_objects[0].active;
    observed_values[4] = (u32)shot_objects[0].id;
    observed_values[5] = (u32)shot_objects[0].unk2;
    return c_test_observe(0, row, observed_values, eregion_spread_fire_expected, 6);
}

#include "support/pool_full.h"
static u32 pool_full_eregion_intro_warning(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    eregion_intro_warning(&pf_self);
    pf_expected.unk15 = PLAYER_FACING_RIGHT;
    pf_expected.unk6++;
    pf_script(0x15, 0);
    actual = pf_finish(0);
    return actual;
}
static u32 pool_full_eregion_fireball_open(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    eregion_fireball_open(&pf_self);
    pf_expected.unk6++;
    pf_animation(0xC);
    actual = pf_finish(0);
    return actual;
}
static u32 pool_full_eregion_spread_open(void)
{
    u32 actual;
    pf_prepare();
    pf_snapshot();
    eregion_spread_open(&pf_self);
    pf_expected.unk6++;
    pf_animation(0x12);
    actual = pf_finish(0);
    return actual;
}
static u32 pool_full_eregion_death_blink(void)
{
    u32 actual;
    pf_prepare();
    pf_self.unk7C = 1;
    pf_self.unk7E = 1;
    pf_snapshot();
    pf_expected.unk7C = 0;
    pf_expected.unk7E = 0;
    pf_expected.on_screen = 1;
    eregion_death_blink(&pf_self);
    pf_expected.unk6++;
    actual = pf_finish(0);
    return actual;
}
static const CTestCase pool_full_cases[] = {
    pool_full_eregion_intro_warning,
    pool_full_eregion_fireball_open,
    pool_full_eregion_spread_open,
    pool_full_eregion_death_blink,
};

static const u32 pool_full_cases_expected[] = { 0x50100u, 0x50100u, 0x50100u, 0x100u };
#include "support/state_cases.h"

static s8 eregion_blast[8];
static struct Unk_unk68 eregion_feet = { 0, 16, 16, 8 };
#define ER(step, phase) (state_reset(step, phase, 0), so.x_pos.i.hi = 0x1200, so.y_pos.i.hi = 0x100)
#define BLAST(alive, done) (eregion_blast[0] = alive, eregion_blast[7] = done, so.ext.main_9.effect = (void*)eregion_blast)
static void ee_death_start(void)
{
    ER(2, 0);
    g_Player.unk15 = PLAYER_FACING_RIGHT;
    eregion_death(&so);
}
static void ee_death_blink_spawn(void)
{
    ER(2, 1);
    so.unk7C = 1;
    so.unk7E = 3;
    eregion_death(&so);
}
static void ee_death_blink(void)
{
    ER(2, 1);
    so.unk7C = 3;
    so.ext.main_9.object_id = 0x19;
    eregion_death(&so);
    state_extra = so.ext.main_9.object_id;
}
static void ee_death_blink_last(void)
{
    ER(2, 1);
    so.unk7C = 3;
    so.ext.main_9.object_id = 7;
    eregion_death(&so);
    state_extra = so.ext.main_9.object_id;
}
static void ee_wait_blink(void)
{
    ER(2, 2);
    BLAST(1, 0);
    eregion_death(&so);
}
static void ee_wait_count(void)
{
    ER(2, 2);
    BLAST(1, 0);
    so.unk7E = 3;
    eregion_death(&so);
}
static void ee_wait_boom(void)
{
    ER(2, 2);
    BLAST(1, 1);
    eregion_death(&so);
}
static void ee_wait_done(void)
{
    ER(2, 2);
    BLAST(0, 0);
    so.active = 1;
    eregion_death(&so);
}
static void ee_crouch_left(void)
{
    ER(3, 0);
    eregion_pounce(&so);
}
static void ee_crouch_right(void)
{
    ER(3, 0);
    so.unk15 = PLAYER_FACING_RIGHT;
    eregion_pounce(&so);
}
static void ee_rise_wait(void)
{
    ER(3, 1);
    so.unk7E = 2;
    so.animation_step.fields.event = 1;
    eregion_pounce(&so);
}
static void ee_rise_top_left(void)
{
    ER(3, 1);
    so.y_pos.i.hi = 0x80;
    eregion_pounce(&so);
}
static void ee_rise_top_right(void)
{
    ER(3, 1);
    so.y_pos.i.hi = 0x80;
    so.unk15 = PLAYER_FACING_RIGHT;
    eregion_pounce(&so);
}
static void ee_jump_left(void)
{
    ER(3, 2);
    so.animation_step.fields.event = 1;
    eregion_pounce(&so);
}
static void ee_jump_right(void)
{
    ER(3, 2);
    so.animation_step.fields.event = 1;
    so.unk15 = PLAYER_FACING_RIGHT;
    eregion_pounce(&so);
}
static void ee_jump_roar(void)
{
    ER(3, 2);
    so.animation_step.fields.event = 3;
    so.x_speed = 0x10000;
    eregion_pounce(&so);
}
static void ee_stomp_shake(void)
{
    ER(5, 0);
    so.terrain_box = &eregion_feet;
    so.animation_step.fields.event = 1;
    eregion_stomp_land(&so);
}
static void ee_stomp_right_behind(void)
{
    ER(5, 0);
    so.terrain_box = &eregion_feet;
    so.collision_flags = 8;
    so.unk15 = PLAYER_FACING_RIGHT;
    g_Player.x_pos.i.hi = 0x1000;
    eregion_stomp_land(&so);
}
static void ee_stomp_right_ahead(void)
{
    ER(5, 0);
    so.terrain_box = &eregion_feet;
    so.collision_flags = 8;
    so.unk15 = PLAYER_FACING_RIGHT;
    g_Player.x_pos.i.hi = 0x1300;
    eregion_stomp_land(&so);
}
static void ee_stomp_left_behind(void)
{
    ER(5, 0);
    so.terrain_box = &eregion_feet;
    so.collision_flags = 8;
    g_Player.x_pos.i.hi = 0x1000;
    eregion_stomp_land(&so);
}
static void ee_stomp_left_ahead(void)
{
    ER(5, 0);
    so.terrain_box = &eregion_feet;
    so.collision_flags = 8;
    g_Player.x_pos.i.hi = 0x1300;
    eregion_stomp_land(&so);
}
static void ee_swipe_left(void)
{
    ER(6, 0);
    so.x_speed = 0x1234;
    func_80048B04(&so);
}
static void ee_swipe_right(void)
{
    ER(6, 0);
    so.x_speed = 0x1234;
    so.unk15 = PLAYER_FACING_RIGHT;
    so.animation_step.fields.event = 2;
    func_80048B04(&so);
}
static void ee_swipe_end(void)
{
    ER(6, 0);
    so.x_speed = 0x1234;
    so.animation_step.fields.frame_index = 0xC;
    so.animation_step.fields.event = 1;
    func_80048B04(&so);
}
static void ee_pick_wait(void)
{
    ER(1, 0);
    so.unk7C = 2;
    func_800480D0(&so);
}
static void ee_pick_tired(void)
{
    ER(1, 0);
    so.ext.main_8.unk8A = 2;
    so.hp = 0x10;
    func_800480D0(&so);
}
static void ee_pick_tired_strong(void)
{
    ER(1, 0);
    so.ext.main_8.unk8A = 2;
    so.hp = 0x20;
    func_800480D0(&so);
}
static void ee_pick_near_right(void)
{
    ER(1, 0);
    so.hp = 0x20;
    so.unk15 = PLAYER_FACING_RIGHT;
    so.x_pos.i.hi = 0x1250;
    g_Player.x_pos.i.hi = 0x1280;
    func_800480D0(&so);
}
static void ee_pick_near_right_edge(void)
{
    ER(1, 0);
    so.hp = 0x20;
    so.unk15 = PLAYER_FACING_RIGHT;
    so.x_pos.i.hi = 0x11B0;
    g_Player.x_pos.i.hi = 0x11D0;
    func_800480D0(&so);
}
static void ee_pick_near_left(void)
{
    ER(1, 0);
    so.hp = 0x20;
    so.x_pos.i.hi = 0x11C0;
    g_Player.x_pos.i.hi = 0x1180;
    func_800480D0(&so);
}
static void ee_pick_near_left_edge(void)
{
    ER(1, 0);
    so.hp = 0x20;
    so.x_pos.i.hi = 0x1290;
    g_Player.x_pos.i.hi = 0x1250;
    func_800480D0(&so);
}
static void ee_pick_far_a(void)
{
    ER(1, 0);
    so.hp = 0x20;
    g_Player.x_pos.i.hi = 0x1000;
    cur_random = 1;
    func_800480D0(&so);
}
static void ee_pick_far_b(void)
{
    ER(1, 0);
    so.hp = 0x20;
    g_Player.x_pos.i.hi = 0x1000;
    cur_random = 5;
    func_800480D0(&so);
}
static void ee_pick_weak_near_a(void)
{
    ER(1, 0);
    so.hp = 0x10;
    g_Player.x_pos.i.hi = 0x1180;
    cur_random = 1;
    func_800480D0(&so);
}
static void ee_pick_weak_near_b(void)
{
    ER(1, 0);
    so.hp = 0x10;
    g_Player.x_pos.i.hi = 0x1180;
    cur_random = 7;
    func_800480D0(&so);
}
static void ee_pick_weak_far_a(void)
{
    ER(1, 0);
    so.hp = 0x10;
    g_Player.x_pos.i.hi = 0x1000;
    cur_random = 2;
    func_800480D0(&so);
}
static void ee_pick_weak_far_b(void)
{
    ER(1, 0);
    so.hp = 0x10;
    g_Player.x_pos.i.hi = 0x1000;
    cur_random = 9;
    func_800480D0(&so);
}

void eregion_roar(struct MainObj*);
void eregion_roar_wait(struct MainObj*);
void eregion_stomp(struct MainObj*);
void eregion_stomp_step(struct MainObj*);
void eregion_stomp_follow(struct MainObj*);
void eregion_stomp_advance(struct MainObj*);
void eregion_stomp_drop(struct MainObj*);
void eregion_leap(struct MainObj*);
void eregion_leap_jump(struct MainObj*);
void eregion_leap_rise(struct MainObj*);
void eregion_fall(struct MainObj*);
void eregion_land(struct MainObj*);
void eregion_wing_slash(struct MainObj*);
void eregion_fireball(struct MainObj*);
void eregion_spread(struct MainObj*);
void eregion_intro(struct MainObj*);
void func_8004970C(struct MainObj*);
static void ee_update(u8 sound) { ER(2, 2), BLAST(1, 0), so.unk7E = 3, so.state = 2, so.ext.main_8.queued_sound = sound, eregion_update(&so), state_extra = so.ext.main_8.queued_sound; }
static void ee_update_quiet(void) { ee_update(0xFF); }
static void ee_update_sound(void) { ee_update(5); }
#define RUN(step, sub) (ER(step, sub), so.state = 1, so.hp = 0x20, so.unk7C = 5, memset(weapon_objects, 0, sizeof(weapon_objects)), SPIKE_IMMUNE_SET(g_Player, 1), engine_obj.cur_character = 0)
#define RUNX() (state_extra = (u8)so.unk7C | (u8)SPIKE_IMMUNE(g_Player) << 8 | (u8)so.invincibility_timer << 16 | (u32)(u8)so.hp << 24)
static void ee_run_frame(u8 frame)
{
    RUN(1, 0), so.animation_step.fields.frame_index = frame, func_80047E58(&so), RUNX();
}
static void ee_run_crouch_frame(void) { ee_run_frame(0x16); }
static void ee_run_crouch_frame_2(void) { ee_run_frame(0x17); }
static void ee_run_wing_frame_2(void) { ee_run_frame(0x20); }
static void ee_run_zero_wing_frame_blink(void)
{
    RUN(1, 0);
    engine_obj.cur_character = 1;
    so.animation_step.fields.frame_index = 0x1F;
    so.invincibility_timer = 3;
    so.ext.main_8.unk88 = 1;
    so.ext.main_8.unk80 = &state_hit_box;
    so.ext.main_8.unk84 = &state_hit_box;
    func_80047E58(&so);
    RUNX();
}
static void ee_run_blink_end(void) { RUN(1, 0), so.animation_step.fields.frame_index = 5, so.invincibility_timer = 1, so.unk42 = 0x8000, func_80047E58(&so), RUNX(); }
static void ee_run_hit_recoil(void) { RUN(1, 0), state_hit(&so, 0, 0, 1), func_80047E58(&so), RUNX(); }
static void ee_run_hit_roaring(void) { RUN(2, 0), so.unk7C = 0, state_hit(&so, 0, 0, 1), func_80047E58(&so), RUNX(); }
static void ee_run_defeated(void) { RUN(1, 0), so.hp = 1, SPIKE_IMMUNE_SET(g_Player, 0), state_hit(&so, 0, 0, 1), func_80047E58(&so), RUNX(); }
static void ee_roar_sound(void) { ER(2, 1), so.animation_step.fields.event = 2, eregion_roar_wait(&so); }
static void ee_roar_done(void) { ER(2, 1), so.animation_step.fields.event = 1, eregion_roar_wait(&so); }
static void ee_stomp_lift_right(void) { ER(3, 0), so.unk15 = PLAYER_FACING_RIGHT, eregion_stomp(&so); }
static void ee_stomp_lift_left(void) { ER(3, 0), eregion_stomp(&so); }
#define STEP(ev, face, vx) (ER(3, 1), so.ext.main_8.unk88 = 1, so.animation_step.fields.event = ev, so.unk15 = face, so.x_speed = vx, so.y_speed = ev ? 0x18000 : 0, eregion_stomp_step(&so), state_extra = so.ext.main_8.unk88)
static void ee_stomp_step_wait(void)
{
    STEP(0, 0, 0);
}
static void ee_stomp_step_right(void) { STEP(1, PLAYER_FACING_RIGHT, 0x8000); }
static void ee_stomp_step_left(void) { STEP(1, 0, -0x8000); }
static void ee_stomp_follow_end(void) { ER(3, 2), so.animation_step.fields.event = 1, so.animation_step.fields.relative_step = -1, so.x_speed = 0x10000, eregion_stomp_follow(&so); }
static void ee_stomp_follow_wait(void) { ER(3, 2), eregion_stomp_follow(&so); }
static void ee_stomp_advance_end(void) { ER(3, 3), so.animation_step.fields.relative_step = -1, eregion_stomp_advance(&so); }
static void ee_stomp_advance_wait(void) { ER(3, 3), eregion_stomp_advance(&so); }
static void ee_stomp_drop_right(void) { ER(3, 4), so.animation_step.fields.event = 1, so.unk15 = PLAYER_FACING_RIGHT, eregion_stomp_drop(&so); }
static void ee_stomp_drop_left(void) { ER(3, 4), so.animation_step.fields.event = 1, eregion_stomp_drop(&so); }
static void ee_stomp_drop_wait(void) { ER(3, 4), eregion_stomp_drop(&so); }
static void ee_leap_crouch(void) { ER(4, 0), eregion_leap(&so); }
static void ee_leap_jump_wait(void) { ER(4, 1), eregion_leap_jump(&so); }
static void ee_leap_jump(void) { ER(4, 1), so.animation_step.fields.event = 1, so.y_speed = 0xC000, so.x_accel = 0x1000, eregion_leap_jump(&so); }
static void ee_leap_rise(void) { ER(4, 2), eregion_leap_rise(&so), state_extra = so.unk7E; }
static void ee_leap_top_right(void) { ER(4, 2), so.y_pos.i.hi = 0x80, so.unk15 = PLAYER_FACING_RIGHT, eregion_leap_rise(&so), state_extra = so.unk7E; }
static void ee_leap_top_left(void) { ER(4, 2), so.y_pos.i.hi = 0x80, eregion_leap_rise(&so), state_extra = so.unk7E; }
static void ee_fall_hover(void) { ER(4, 3), so.unk7E = 2, eregion_fall(&so), state_extra = so.unk7E; }
static void ee_fall_landed(void) { ER(4, 3), so.collision_flags = 8, eregion_fall(&so), state_extra = so.unk7E; }
static void ee_fall(void) { ER(4, 3), eregion_fall(&so), state_extra = so.unk7E; }
static void ee_land_shake(void) { ER(4, 4), so.terrain_box = &eregion_feet, so.animation_step.fields.event = 1, eregion_land(&so); }
static void ee_land_done(void) { ER(4, 4), so.animation_step.fields.event = -1, eregion_land(&so); }
static void ee_wing_slash(void) { ER(5, 0), eregion_wing_slash(&so); }
static void ee_fireball_open(void) { ER(8, 0), eregion_fireball(&so); }
static void ee_fireball_fire(void) { ER(8, 1), so.animation_step.fields.event = 2, eregion_fireball_fire(&so); }
static void ee_spread_open(void) { ER(7, 0), eregion_spread(&so); }
static void ee_spread_fire(void) { ER(7, 1), so.animation_step.fields.event = 3, eregion_spread_fire(&so); }
static void ee_recoil_blink(void)
{
    ER(0, 1);
    so.state = 3;
    so.animation_step.fields.frame_index = 5;
    so.x_speed = 0x1200;
    so.ext.main_9.animation_timer = 1;
    so.ext.main_9.animation_1 = (const u8*)&state_hit_box;
    so.ext.main_9.animation_2 = (const u8*)&state_hit_box;
    so.invincibility_timer = 3;
    SPIKE_IMMUNE_SET(g_Player, 1);
    eregion_recoil(&so);
    state_extra = so.invincibility_timer;
}
static void ee_intro_warning(void) { ER(9, 0), eregion_intro(&so); }
static void ee_intro_rise_fall(void) { ER(9, 2), so.y_speed = 0x10000, so.gravity = -0x1800, eregion_intro_rise(&so); }
#define INTRO_LAND() (state_extra = so.unk7E | engine_obj.enable_boss << 8)
static void ee_intro_land_hover(void)
{
    ER(9, 4), so.unk7E = 2, func_8004970C(&so), INTRO_LAND();
}
static void ee_intro_land_shake(void) { ER(9, 4), so.terrain_box = &eregion_feet, so.animation_step.fields.event = 1, func_8004970C(&so), INTRO_LAND(); }
static void ee_intro_land_done(void) { ER(9, 4), so.animation_step.fields.event = -1, func_8004970C(&so), INTRO_LAND(); }
#define FILL(hp_value, count) (ER(9, 5), so.hp = hp_value, so.unk7E = count, eregion_intro(&so), state_extra = so.unk7E | (u8)so.hp << 16)
static void ee_intro_fill(void)
{
    FILL(0x10, 2);
}
static void ee_intro_fill_tick(void) { FILL(0x10, 1); }
static void ee_intro_fill_done(void) { FILL(0x30, 0); }
static void ee_pick_far_turn(void) { ER(1, 0), so.hp = 0x20, so.unk15 = PLAYER_FACING_RIGHT, g_Player.x_pos.i.hi = 0x1000, cur_random = 1, func_800480D0(&so); }
static void ee_fireball_wait(void) { ER(8, 1), eregion_fireball_fire(&so); }
static void ee_spread_wait(void) { ER(7, 1), eregion_spread_fire(&so); }
static void (*const eregion_states_cases[])(void) = {
    ee_death_start,
    ee_death_blink_spawn,
    ee_death_blink,
    ee_death_blink_last,
    ee_wait_blink,
    ee_wait_count,
    ee_wait_boom,
    ee_wait_done,
    ee_crouch_left,
    ee_crouch_right,
    ee_rise_wait,
    ee_rise_top_left,
    ee_rise_top_right,
    ee_jump_left,
    ee_jump_right,
    ee_jump_roar,
    ee_stomp_shake,
    ee_stomp_right_behind,
    ee_stomp_right_ahead,
    ee_stomp_left_behind,
    ee_stomp_left_ahead,
    ee_swipe_left,
    ee_swipe_right,
    ee_swipe_end,
    ee_pick_wait,
    ee_pick_tired,
    ee_pick_tired_strong,
    ee_pick_near_right,
    ee_pick_near_right_edge,
    ee_pick_near_left,
    ee_pick_near_left_edge,
    ee_pick_far_a,
    ee_pick_far_b,
    ee_pick_weak_near_a,
    ee_pick_weak_near_b,
    ee_pick_weak_far_a,
    ee_pick_weak_far_b,
    ee_update_quiet,
    ee_update_sound,
    ee_run_crouch_frame,
    ee_run_crouch_frame_2,
    ee_run_wing_frame_2,
    ee_run_zero_wing_frame_blink,
    ee_run_blink_end,
    ee_run_hit_recoil,
    ee_run_hit_roaring,
    ee_run_defeated,
    ee_roar_sound,
    ee_roar_done,
    ee_stomp_lift_right,
    ee_stomp_lift_left,
    ee_stomp_step_wait,
    ee_stomp_step_right,
    ee_stomp_step_left,
    ee_stomp_follow_end,
    ee_stomp_follow_wait,
    ee_stomp_advance_end,
    ee_stomp_advance_wait,
    ee_stomp_drop_right,
    ee_stomp_drop_left,
    ee_stomp_drop_wait,
    ee_leap_crouch,
    ee_leap_jump_wait,
    ee_leap_jump,
    ee_leap_rise,
    ee_leap_top_right,
    ee_leap_top_left,
    ee_fall_hover,
    ee_fall_landed,
    ee_fall,
    ee_land_shake,
    ee_land_done,
    ee_wing_slash,
    ee_fireball_open,
    ee_fireball_fire,
    ee_spread_open,
    ee_spread_fire,
    ee_recoil_blink,
    ee_intro_warning,
    ee_intro_rise_fall,
    ee_intro_land_hover,
    ee_intro_land_shake,
    ee_intro_land_done,
    ee_intro_fill,
    ee_intro_fill_tick,
    ee_intro_fill_done,
    ee_pick_far_turn,
    ee_fireball_wait,
    ee_spread_wait,
};
static const u32 eregion_states_expected[] = {
    0x1010200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x20200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    1u,
    0x10200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    0x14u,
    0u,
    0x10200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    2u,
    0u,
    0x20200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    0u,
    0u,
    0x20200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x80020200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0x41000000u,
    0x10300u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0x30000u,
    0x18000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10300u,
    0xFF400000u,
    0x12000000u,
    0x1000000u,
    0xFFFD0000u,
    0x18000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x20300u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0xFFF78000u,
    0xFFFC0000u,
    0xFFD00000u,
    0x50000u,
    0u,
    0u,
    0x10300u,
    0u,
    0x12000000u,
    0x800000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10300u,
    0x400000u,
    0x12000000u,
    0x800000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20300u,
    0x400000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20300u,
    0u,
    0x12010000u,
    0x1000000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x500u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x400u,
    0x400000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x500u,
    0x400000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x500u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x600u,
    0u,
    0x123C0000u,
    0x1000000u,
    0x1234u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x600u,
    0x400000u,
    0x122C0000u,
    0x1000000u,
    0x1234u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0x12340000u,
    0x1000000u,
    0x1234u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x100u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x600u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x400u,
    0x400000u,
    0x12500000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x500u,
    0x400000u,
    0x11B00000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x400u,
    0u,
    0x11C00000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x500u,
    0u,
    0x12900000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x800u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x700u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x500u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x700u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x700u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20202u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0xFFu,
    0u,
    0x20202u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0xFFu,
    0u,
    0x101u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x20000104u,
    0u,
    0x101u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x20000104u,
    0u,
    0x101u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x20000104u,
    0u,
    0x101u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x48000u,
    0x20020104u,
    0u,
    0x101u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x20000104u,
    0u,
    0x103u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    0x1F1D012Bu,
    0x2100u,
    0x10201u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    0x1F1D0100u,
    0x2100u,
    2u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x58000u,
    0x105u,
    0x2100u,
    0x10200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10300u,
    0xFF400000u,
    0x12000000u,
    0x1000000u,
    0x8000u,
    0x18000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10300u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0xFFFF8000u,
    0x18000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    1u,
    0u,
    0x20300u,
    0xFF400000u,
    0x12008000u,
    0xFE8000u,
    0x18000u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x20300u,
    0xFF000000u,
    0x11FF8000u,
    0xFE8000u,
    0xFFFE8000u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x30300u,
    0u,
    0x12010000u,
    0x1000000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x40300u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x30300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x50300u,
    0xFF400000u,
    0x12000000u,
    0x1000000u,
    0xC000u,
    0xFFFE8000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x50300u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0xFFFF4000u,
    0xFFFE8000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x40300u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10400u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0xC000u,
    0x1000u,
    0x50000u,
    0u,
    0u,
    0x10400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x20400u,
    0xFF000000u,
    0x12000000u,
    0xFF4000u,
    0xFFFFF000u,
    0x30000u,
    0x1000u,
    0x50000u,
    0u,
    0u,
    0x20400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x30400u,
    0u,
    0x12B00000u,
    0x800000u,
    0u,
    0xFFFD8000u,
    0u,
    0x40000u,
    0x3Cu,
    0u,
    0x30400u,
    0x400000u,
    0x11A00000u,
    0x800000u,
    0u,
    0xFFFD8000u,
    0u,
    0x40000u,
    0x3Cu,
    0u,
    0x30400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    1u,
    0u,
    0x40400u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x30400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x40400u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10500u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0x1200u,
    0u,
    0u,
    0x50000u,
    0u,
    0x414100u,
    0x10800u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0x4100u,
    0x10800u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x410000u,
    0x10700u,
    0xFF000000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0x4100u,
    0x10700u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x410000u,
    0x10003u,
    0u,
    0x12000000u,
    0x1000000u,
    0x1200u,
    0u,
    0u,
    0x48000u,
    2u,
    0u,
    0x10900u,
    0x400000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    1u,
    0x20900u,
    0u,
    0x12000000u,
    0xFF0000u,
    0u,
    0x11800u,
    0xFFE80000u,
    0x50000u,
    0u,
    0u,
    0x40900u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    1u,
    0u,
    0x40900u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0x2100u,
    0x50900u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x103u,
    0u,
    0x50900u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0x110001u,
    0u,
    0x50900u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0x110003u,
    0u,
    0x200u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x50000u,
    0x300000u,
    0u,
    0x400u,
    0x400000u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10800u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10700u,
    0u,
    0x12000000u,
    0x1000000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
};

static u32 test_eregion_states(u32 row)
{
    return object_run(eregion_states_cases[row], row, &eregion_states_expected[row * 10]);
}

#define ER_SUB(sub) (state_reset(4, sub, 0), so.x_pos.i.hi = 0x1200, so.y_pos.i.hi = 0x100)
static void er_rise_hold(void)
{
    ER_SUB(2);
    so.unk7E = 2;
    eregion_pounce_rise(&so);
}
static void er_rise(void)
{
    ER_SUB(2);
    so.y_speed = 0x20000;
    so.animation_step.fields.event = 1;
    eregion_pounce_rise(&so);
}
static void er_rise_top_left(void)
{
    ER_SUB(2);
    so.y_pos.i.hi = 0x80;
    eregion_pounce_rise(&so);
    state_extra = so.ext.main_8.unk88;
}
static void er_rise_top_right(void)
{
    ER_SUB(2);
    so.y_pos.i.hi = 0x80;
    so.unk15 = PLAYER_FACING_RIGHT;
    eregion_pounce_rise(&so);
}
static void er_jump_wait(void)
{
    ER_SUB(1);
    eregion_pounce_jump(&so);
}
static void er_jump_rumble(void)
{
    ER_SUB(1);
    so.animation_step.fields.event = 3;
    eregion_pounce_jump(&so);
}
static void er_jump_left(void)
{
    ER_SUB(1);
    so.animation_step.fields.event = 1;
    eregion_pounce_jump(&so);
}
static void er_jump_right(void)
{
    ER_SUB(1);
    so.animation_step.fields.event = 1;
    so.unk15 = PLAYER_FACING_RIGHT;
    eregion_pounce_jump(&so);
}

static void (*const eregion_pounce_cases[])(void) = {
    er_rise_hold,
    er_rise,
    er_rise_top_left,
    er_rise_top_right,
    er_jump_wait,
    er_jump_rumble,
    er_jump_left,
    er_jump_right,
};
static const u32 eregion_pounce_expected[] = { 0x204u, 0x10000u, 0x12000000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x204u, 0u, 0x12000000u, 0u, 0x20000u, 0u, 0u, 0u, 0u, 0u, 0x304u, 0u, 0x11A00000u, 0u, 0xFFFD8000u, 0u, 0x4000u, 2u, 1u, 0u, 0x304u, 0u, 0x12B00000u, 0u, 0xFFFD8000u, 0u, 0u, 2u, 0u, 0u, 0x104u, 0u, 0x12000000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x104u, 0u, 0x12000000u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0x204u, 0x140000u, 0x12000000u, 0xFFF78000u, 0xFFFC0000u, 0xFFD00000u, 4u, 2u, 0u, 0u, 0x204u, 0x140000u, 0x12000000u, 0x88000u, 0xFFFC0000u, 0xFFD00000u, 0x4004u, 2u, 0u, 0u };

static u32 test_eregion_pounce(u32 row)
{
    return state_run(eregion_pounce_cases[row], row, &eregion_pounce_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_80047D04(struct MainObj* arg0);
void func_80047E58(struct MainObj* arg0);
static const struct ProtoPoke proto_eregion_base[] = { PO(id, 8) };
static const struct ProtoObjectRow proto_eregion_run_rows[] = {
    { PP_CALL(func_80047E58), { PO(unk5, 0), PO(hp, 0x20), PO(ext.main_8.unk88, 0), PP_ENG(cur_character, 0) } },
    { PP_CALL(func_80047E58), { PO(unk5, 0), PO(hp, 0x20), PO(ext.main_8.unk88, 1), PP_ENG(cur_character, 1) } },
};
static const u32 proto_eregion_run_expected[][8] = {
#include "main_08_eregion_run_proto_expected.inc"
};
static void proto_eregion_run_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    (void)row;
    self->ext.main_8.unk80 = self->attack_box;
    self->ext.main_8.unk84 = NULL;
}
static u32 proto_eregion_run(u32 row)
{
    return proto_object_case_at(1, row, proto_eregion_run_rows, proto_eregion_run_expected, proto_eregion_base,
        COUNT(proto_eregion_base), (void (*)(void*))func_80047D04, proto_eregion_run_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
void eregion_death_wait_explosion(struct MainObj* self);
static const struct ProtoObjectRow proto_eregion_death_rows[] = {
    { PP_CALL(eregion_death_wait_explosion), { PO(state, 2), PP_ENG(unkF, 0) } },
};
static const u32 proto_eregion_death_expected[][8] = {
#include "main_08_eregion_death_proto_expected.inc"
};
static void proto_eregion_death_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    struct EffectObj* effect = &effect_objects[COUNT(effect_objects) - 1];
    (void)row;
    memset(effect, 0, sizeof(*effect));
    self->ext.main_9.effect = (void*)effect;
}
static u32 proto_eregion_death(u32 row)
{
    return proto_object_case_at(2, row, proto_eregion_death_rows, proto_eregion_death_expected, proto_eregion_base,
        COUNT(proto_eregion_base), (void (*)(void*))func_80047D04, proto_eregion_death_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
#define PROTO_EREGION_RUN_CASES (COUNT(proto_eregion_run_rows) + COUNT(proto_eregion_death_rows))
#else
#define PROTO_EREGION_RUN_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_eregion_run", 0, 0, COUNT(proto_eregion_run_rows), proto_eregion_run },
    { "proto_eregion_death", 0, 0, COUNT(proto_eregion_death_rows), proto_eregion_death },
#endif
    { "eregion_pounce", 0, 0, COUNT(eregion_pounce_cases), test_eregion_pounce },
    { "eregion_states", 0, 0, COUNT(eregion_states_cases), test_eregion_states },
    { "eregion_choice_context", NULL, eregion_choice_context_cases_expected, COUNT(eregion_choice_context_cases_expected), eregion_choice_context_cases_row },
    { "eregion_intro_two_visual_pool", NULL, eregion_intro_two_visual_pool_cases_expected, COUNT(eregion_intro_two_visual_pool_cases_expected), intro_case },
    { "eregion_intro_visual_pool", NULL, eregion_intro_visual_pool_cases_expected, COUNT(eregion_intro_visual_pool_cases_expected), leap_case },
    { "eregion_recoil_frames", NULL, eregion_recoil_frames_cases_expected, COUNT(eregion_recoil_frames_cases_expected), eregion_recoil_frames_cases_row },
    { "eregion_recovery_animation", NULL, eregion_recovery_animation_cases_expected, COUNT(eregion_recovery_animation_cases_expected), recovery_case },
    { "eregion_wing_slash_pools", NULL, eregion_wing_slash_pools_cases_expected, COUNT(eregion_wing_slash_pools_cases_expected), wing_case },
    { "eregion_fireball_fire", 0, 0, 1, test_eregion_fireball_fire },
    { "eregion_intro_rise", 0, 0, 1, test_eregion_intro_rise },
    { "eregion_recoil", 0, 0, 2, test_eregion_recoil },
    { "eregion_spread_fire", 0, 0, 1, test_eregion_spread_fire },
    { "pool_full", pool_full_cases, pool_full_cases_expected, COUNT(pool_full_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_EREGION_RUN_CASES + COUNT(eregion_pounce_cases) + COUNT(eregion_states_cases) + COUNT(eregion_choice_context_cases_expected) + COUNT(eregion_intro_two_visual_pool_cases_expected) + COUNT(eregion_intro_visual_pool_cases_expected) + COUNT(eregion_recoil_frames_cases_expected) + COUNT(eregion_recovery_animation_cases_expected) + COUNT(eregion_wing_slash_pools_cases_expected) + 1 + 1 + 2 + 1 + COUNT(pool_full_cases);

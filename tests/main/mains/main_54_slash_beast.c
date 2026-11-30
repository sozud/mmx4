#include "test_runtime.h"
#include "main/mains/main_54_slash_beast.h"
#include "support/slash_beast_fixture.h"

void func_8006C378(struct MainObj*);
void func_8006CDD4(struct MainObj*);
void slash_beast_dash_turn(struct MainObj*);
#ifdef VERSION_DEMO
#define SLASH_BEAST_MORE 1
#else
#define SLASH_BEAST_MORE 4
#endif
static u32 test_slash_beast_more(u32 row)
{
#ifdef VERSION_DEMO
    row = 3;
#else
    u32 i;
#endif
    switch (row) {
#ifndef VERSION_DEMO
    case 0:
        BEAST(4, 1), so.animation_step.fields.event = 2;
        for (i = 0; i < COUNT(shot_objects); i++)
            shot_objects[i].active = 1, shot_objects[i].id = 0;
        func_8006C378(&so);
        assert(so.attack_box == (const u8*)D_80100230 && so.hurt_box == (const u8*)D_80100234);
        for (i = 0; i < COUNT(shot_objects); i++)
            assert(shot_objects[i].id == 0);
        memset(shot_objects, 0, sizeof(shot_objects));
        break;
    case 1:
        BEAST(4, 1), memset(shot_objects, 0, sizeof(shot_objects)), so.animation_step.fields.event = 3, so.ext.main_54.powered_up = 1;
        func_8006C378(&so);
        assert(so.attack_box == (const u8*)D_80100238 && so.hurt_box == (const u8*)&D_80100240);
        assert(shot_objects[0].active == 0x41 && shot_objects[0].id == 0x1F && shot_objects[0].unk2 == 1 && shot_objects[0].unk7C == (struct WeaponObj*)&so);
        memset(shot_objects, 0, sizeof(shot_objects));
        break;
    case 2:
        BEAST(5, 0), so.ext.main_54.was_hit = 1, so.unk7C = 5, so.x_pos.i.hi = 0x80, g_Player.x_pos.i.hi = 0x40;
        func_8006CDD4(&so);
        assert(so.unk5 == 2 && so.unk6 == 0 && so.unk7C == 5);
        break;
#endif
    default:
        BEAST(6, 2), so.x_speed = 0x30000, so.contact_damage = 3;
        slash_beast_dash_turn(&so);
        assert(so.unk6 == 2 && so.x_speed == 0x30000 && so.contact_damage == 3 && so.ext.main_54.claw_hitbox == 0);
        break;
    }
    return 1;
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_80075BE0_demo(struct MainObj* self);
void func_8006C6AC(struct MainObj* self);
void func_8006CB50(struct MainObj* self);
void func_8006CFB8(struct MainObj* self);
void func_8006D3DC(struct MainObj* self);
void func_8006D888(struct MainObj* self);
void func_8006DD44(struct MainObj* self);
void func_8006E450(struct MainObj* self);
void func_8006E920(struct MainObj* self, u32 value);
void slash_beast_pick_pattern(struct MainObj* self);
void slash_beast_crouch(struct MainObj* self);
void slash_beast_crescent_jump(struct MainObj* self);
void slash_beast_dash_windup(struct MainObj* self);
void slash_beast_dash_start(struct MainObj* self);
void slash_beast_grab_check(struct MainObj* self);
void slash_beast_grab_windup(struct MainObj* self);
void slash_beast_intro_wait_player(struct MainObj* self);
void slash_beast_intro_land(struct MainObj* self);
void slash_beast_intro_pose(struct MainObj* self);
void slash_beast_intro_wait_dialogue(struct MainObj* self);
void slash_beast_intro_fill_health(struct MainObj* self);
void slash_beast_high_leap_recover(struct MainObj* self);
void slash_beast_high_leap_land(struct MainObj* self);
void slash_beast_high_leap_fall(struct MainObj* self);
void slash_beast_stagger_recover(struct MainObj* self);
void slash_beast_stagger(struct MainObj* self);
void slash_beast_crescent_land(struct MainObj* self);
extern struct Unk_unk68 D_8010024C;
#define RIGHT PO(unk15, PLAYER_FACING_RIGHT)
#define LEFT PO(unk15, 0)
#define POWER(on) PO(ext.main_54.powered_up, on)
#define AFTER(timer) PO(ext.main_54.afterimage_timer, timer)
#define TRAIL(slot) PP_MSC(slot, unk2, 1)
#define STEP(value) PO(unk7E, 0x100 + (value))
static const struct ProtoPoke slash_beast_base[] = {
    PO(id, 54),
    PO(x_pos.i.hi, 0x100),
    PO(y_pos.i.hi, 0x80),
    PP(x_pos.i.hi, 0x180),
};
static const struct ProtoObjectRow proto_beast_rows[] = {
    { PP_CALL(func_8006CFB8), { AFTER(1), POWER(1), PO(x_speed, 0x80000), LEFT, PO(collision_flags, 2), PO_STEP(2, 0, 1) } },
    { PP_CALL(func_8006CFB8), { AFTER(1), POWER(0), PO(x_speed, -0x70000), LEFT, PO(collision_flags, 0), PO_STEP(2, 0, 1) } },
    { PP_CALL(func_8006CFB8), { AFTER(1), POWER(1), PO(x_speed, -0x10000), RIGHT, PO(collision_flags, 1), PO_STEP(2, 0, 1) }, PO_FULL_MISC },
    { PP_CALL(func_8006CFB8), { AFTER(2), POWER(0), PO(x_speed, 0x10000), RIGHT, PO(collision_flags, 0), PO_STEP(2, 0, 1) } },
    { PP_CALL(func_8006C6AC), { PO_SEED(0), PP(x_pos.i.hi, 0x200), PO(hp, 8), STEP(0) } },
    { PP_CALL(func_8006C6AC), { PO_SEED(1), PP(x_pos.i.hi, 0x200), STEP(0) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(0xFF) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(1), POWER(1) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x190), STEP(1) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(2), POWER(1) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x190), STEP(2) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(3) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(4) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(5) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(7) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0x120), STEP(8) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 1, 1), PO(x_speed, 0) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 2, 1), PO(x_speed, 0x10000) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 3, 1), POWER(1) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 4, 1) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 5, 1) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 6, 1) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 7, 1) } },
    { PP_CALL(func_8006C378), { PO_STEP(2, 0, 1) } },
    { PP_CALL(func_8006CB50), { PO_STEP(2, 1, 1), PO(ext.main_54.high_jump, 0), LEFT } },
    { PP_CALL(func_8006CB50), { PO_STEP(2, 1, 1), PO(ext.main_54.high_jump, 0), RIGHT } },
    { PP_CALL(func_8006CB50), { PO_STEP(2, 1, 1), PO(ext.main_54.high_jump, 1), LEFT } },
    { PP_CALL(func_8006CB50), { PO_STEP(2, 1, 1), PO(ext.main_54.high_jump, 1), RIGHT } },
    { PP_CALL(func_8006D3DC), { PP(x_pos.i.hi, 0x120) } },
    { PP_CALL(func_8006D3DC), { PP(x_pos.i.hi, 0x200), PO_STEP(2, 1, 1), PO(ext.main_54.grab, 0), RIGHT } },
    { PP_CALL(func_8006D3DC), { PP(x_pos.i.hi, 0x40), PO_STEP(2, 1, 1), PO(ext.main_54.grab, 1), LEFT } },
    { PP_CALL(func_8006D3DC), { PP(x_pos.i.hi, 0x200), PO_STEP(2, 0, 1) } },
    { PP_CALL(slash_beast_dash_windup), { PO(unk7C, 1), TRAIL(3), PP_MSC(4, active, 1), PO_STEP(2, 0, 1) } },
    { PP_CALL(slash_beast_grab_windup), { PO(unk7C, 1), TRAIL(9), PP_MSC(2, active, 1) } },
    { PP_CALL(slash_beast_dash_start), { PO_STEP(2, 1, 1), RIGHT } },
    { PP_CALL(slash_beast_grab_check), { PO(unk7C, 1), PP(stun_timer, 0) } },
    { PP_CALL(slash_beast_grab_check), { PO(unk7C, 5), PP(stun_timer, 1), PO(x_pos.i.hi, 0x1F0) } },
    { PP_CALL(slash_beast_grab_check), { PO(unk7C, 5), PP(stun_timer, 1), PO(x_pos.i.hi, 0x20) } },
    { PP_CALL(func_8006D888), { AFTER(1), POWER(1), LEFT } },
    { PP_CALL(slash_beast_intro_wait_player), { PP(x_pos.i.hi, 0x2500) } },
    { PP_CALL(func_8006DD44), { PO(unk7E, 1), PO(unk7C, 3) } },
    { PP_CALL(func_8006DD44), { PO(unk7E, 1), PO(unk7C, 1) } },
    { PP_CALL(slash_beast_intro_land), { PO(x_pos.i.hi, 0x1F0), PO(y_speed, 0) } },
    { PP_CALL(slash_beast_intro_land), { PO(y_speed, 0x10000), PO(unk7E, 2), PO(collision_flags, 8) } },
    { PP_CALL(slash_beast_intro_pose), { PO_STEP(2, 1, 1) } },
    { PP_CALL(slash_beast_intro_pose), { PO_STEP(2, 0, 1) } },
    { PP_CALL(slash_beast_intro_fill_health), { PO(unk7E, 1), PO(hp, 0x2F) } },
    { PP_CALL(slash_beast_intro_fill_health), { PO(unk7E, 2), PO(hp, 0x10) } },
    { PP_CALL(slash_beast_crouch), { PO_STEP(2, 2, 1), PO(unk7C, 1) } },
    { PP_CALL(slash_beast_crescent_jump), { PO_STEP(2, 2, 1) } },
    { PP_CALL(slash_beast_crescent_jump), { PO_STEP(2, 1, 1), LEFT } },
    { PP_CALL(slash_beast_crescent_jump), { PO_STEP(2, 1, 1), RIGHT } },
    { PP_CALL(slash_beast_high_leap_recover), { PO(collision_flags, 8), PO_STEP(2, 1, 1) } },
    { PP_CALL(func_8006E450), { PO(ext.main_54.power_hits, 1) } },
    { PP_CALL(func_8006E450), { PO(ext.main_54.power_hits, 1), LEFT } },
    { PP_CALL(slash_beast_stagger), { PO(unk6, 0), PO(ext.main_54.power_hits, 2) } },
};
static const u32 proto_beast_expected[][8] = {
#include "main_54_slash_beast_proto_expected.inc"
};
static void proto_beast_setup(struct MainObj* self, u32 row)
{
    u8* steps = (u8*)&main_objects[PO_SLOT - 1];
    (void)row;
    self->terrain_box = &D_8010024C;
    if (self->unk7E >= 0x100) {
        steps[0] = self->unk7E == 0x1FF ? 0xFF : 0;
        steps[1] = (u8)self->unk7E;
        self->ext.main_54.pattern = steps;
        self->unk7E = 0;
    }
}
static u32 proto_beast(u32 row)
{
    return proto_object_case(1, row, proto_beast_rows, proto_beast_expected, slash_beast_base, COUNT(slash_beast_base),
        func_80075BE0_demo, proto_beast_setup);
}
void func_80075CFC_demo(struct MainObj* self);
#define BEAST_MAIN PP_CALL(func_80075CFC_demo)
#define EXT(field, value) PO(ext.main_54.field, value)
#define ACTIVE EXT(active, 1)
#define BM_LAST_COUNT 0x200
#define BM_TABLE 0x400
#define BEAST_MAIN_ARG(arg) (void (*)(void))(func_80075CFC_demo), PP_VOID, (arg)
static const struct ProtoObjectRow proto_beast_main_rows[] = {
    { BEAST_MAIN, { EXT(crash_timer, 1), EXT(pattern_set, 1), EXT(fight_started, 1), EXT(pad8B, 0xEE) } },
    { BEAST_MAIN_ARG(BM_LAST_COUNT), { EXT(unk94, 1), EXT(pad8B, 0xEE) } },
    { BEAST_MAIN, { ACTIVE, EXT(grab, 0x80), EXT(claw_hitbox, 1), PO(animation_step.fields.frame_index, 0x25) } },
    { BEAST_MAIN, { ACTIVE, EXT(flash_timer, 3), PO(hp, 0x20) } },
    { BEAST_MAIN, { ACTIVE, EXT(flash_timer, 2), PO(hp, 0x21) } },
    { BEAST_MAIN, { ACTIVE, EXT(flash_timer, 1), PO(hp, 0x10) } },
    { BEAST_MAIN_ARG(0xE | BM_TABLE), { ACTIVE, PO(hp, 0x30) }, PO_HIT },
    { BEAST_MAIN_ARG(0x19), { ACTIVE, PO(hp, 0x30) }, PO_HIT },
    { BEAST_MAIN_ARG(0), { ACTIVE, PO(hp, 1) }, PO_HIT },
};
#undef EXT
#undef ACTIVE
static const u32 proto_beast_main_expected[][8] = {
#include "main_54_slash_beast_main_proto_expected.inc"
};
static void proto_beast_main_setup(struct MainObj* self, u32 row)
{
    u32 arg = (u32)proto_beast_main_rows[row].arg;
    self->terrain_box = &D_8010024C;
    background_objects[1].unk4E = arg & BM_LAST_COUNT ? 0x1C : 0;
}
static void proto_beast_main_before(void* object, u32 row)
{
    struct MainObj* self = object;
    u32 arg = (u32)proto_beast_main_rows[row].arg;
    u8* table = (u8*)&misc_objects[COUNT(misc_objects) - 3];
    u32 i;
    if (!(proto_beast_main_rows[row].pools & PO_HIT))
        return;
    weapon_objects[0].id = (u8)arg;
    if (arg & BM_TABLE) {
        for (i = 0; i < 0x40; i += 2)
            table[i] = 0, table[i + 1] = 1;
        self->collision_data = (const void*)table;
    }
}
static u32 proto_beast_main_extra(u32 result)
{
    return proto_hash(result, &background_objects[1].unk4D, 2);
}
static u32 proto_beast_main(u32 row)
{
    u32 result;
    proto_object_before = proto_beast_main_before;
    proto_object_extra = proto_beast_main_extra;
    result = proto_object_case(2, row, proto_beast_main_rows, proto_beast_main_expected, slash_beast_base,
        COUNT(slash_beast_base), func_80075BE0_demo, proto_beast_main_setup);
    proto_object_before = NULL;
    proto_object_extra = NULL;
    return result;
}
#define PROTO_BEAST_MAIN_CASES COUNT(proto_beast_main_rows)
#define PROTO_BEAST_CASES COUNT(proto_beast_rows)
#else
#define PROTO_BEAST_CASES 0
#define PROTO_BEAST_MAIN_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
static const struct ProtoObjectRow proto_beast_land_rows[] = {
    { PP_CALL(slash_beast_intro_land), { PO(y_speed, -0x10000), PO(unk7E, 2) } },
};
static const u32 proto_beast_land_expected[][8] = {
#include "main_54_slash_beast_land_proto_expected.inc"
};
static void proto_beast_land_setup(void* object, u32 row)
{
    (void)row;
    ((struct MainObj*)object)->terrain_box = &D_8010024C;
}
static u32 proto_beast_land(u32 row)
{
    return proto_object_case_at(3, row, proto_beast_land_rows, proto_beast_land_expected, slash_beast_base,
        COUNT(slash_beast_base), (void (*)(void*))func_80075BE0_demo, proto_beast_land_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
#define PROTO_BEAST_LAND_CASES COUNT(proto_beast_land_rows)

static const struct ProtoObjectRow proto_beast_pick_rows[] = {
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0xE0), STEP(1), POWER(0) } },
    { PP_CALL(func_8006C6AC), { PP(x_pos.i.hi, 0xE0), STEP(2), POWER(0) } },
};
static const u32 proto_beast_pick_expected[][8] = {
#include "main_54_slash_beast_pick_proto_expected.inc"
};
static u32 proto_beast_pick(u32 row)
{
    return proto_object_case_at(4, row, proto_beast_pick_rows, proto_beast_pick_expected, slash_beast_base,
        COUNT(slash_beast_base), (void (*)(void*))func_80075BE0_demo,
        (void (*)(void*, u32))proto_beast_setup, &main_objects[PO_SLOT],
        sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
#define PROTO_BEAST_PICK_CASES COUNT(proto_beast_pick_rows)

void slash_beast_high_leap_fall(struct MainObj* self);
#define BS_STILL PO(x_speed, 0), PO(y_speed, 0), PO(gravity, 0)
static const struct ProtoObjectRow proto_beast_steps_rows[] = {
    { PP_CALL(slash_beast_crescent_land), { BS_STILL, PO(collision_flags, 8) } },
    { PP_CALL(slash_beast_intro_wait_dialogue), { PO(unk7E, 0) } },
    { PP_CALL(slash_beast_stagger_recover), { PO_STEP(2, 1, 1), LEFT } },
    { PP_CALL(slash_beast_high_leap_fall), { BS_STILL, PO(x_speed, 0x10000) } },
};
#undef BS_STILL
static const u32 proto_beast_steps_expected[][8] = {
#include "main_54_slash_beast_steps_proto_expected.inc"
};
static void proto_beast_steps_setup(void* object, u32 row)
{
    (void)row;
    ((struct MainObj*)object)->terrain_box = &D_8010024C;
    abc_object.unkC = 0;
}
static u32 proto_beast_steps_dialogue(u32 result)
{
    return proto_hash(result, &abc_object, sizeof(abc_object));
}
static u32 proto_beast_steps(u32 row)
{
    u32 seen;
    proto_object_extra = proto_beast_steps_dialogue;
    seen = proto_object_case_at(5, row, proto_beast_steps_rows, proto_beast_steps_expected, slash_beast_base,
        COUNT(slash_beast_base), (void (*)(void*))func_80075BE0_demo, proto_beast_steps_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_BEAST_STEPS_CASES COUNT(proto_beast_steps_rows)

void func_800CC7F8(struct MiscObj*);
#define BA(field, value) PS(struct MiscObj, field, value)
static const struct ProtoPoke proto_beast_afterimage_base[] = {
    BA(id, 26),
    BA(on_screen, 1),
    BA(ext.misc_26.timer, 5),
    PO_OWN(active, 1),
    PO_OWN(id, 54),
    PO_OWN(state, 1),
    PO_OWN(unk15, PLAYER_FACING_RIGHT),
    PO_OWN(unk42, 0x1234),
    PO_OWN(animation_step.fields.frame_index, 3),
    PO_OWN(ext.main_54.powered_up, 1),
};
static const struct ProtoObjectRow proto_beast_afterimage_rows[] = {
    { PP_CALL(func_800CC7F8), { PO_OWN(ext.main_54.powered_up, 0) } },
    { PP_CALL(func_800CC7F8) },
    { PP_CALL(func_800CC7F8), { BA(unk2, 1), BA(ext.misc_26.timer, 1) } },
    { PP_CALL(func_800CC7F8), { BA(unk2, 1) } },
    { PP_CALL(func_800CC7F8), { BA(unk2, 1), BA(ext.misc_26.timer, 6) } },
};
#undef BA
static const u32 proto_beast_afterimage_expected[][8] = {
#include "main_54_slash_beast_afterimage_proto_expected.inc"
};
static void proto_beast_afterimage_setup(void* object, u32 row)
{
    struct MiscObj* self = object;
    (void)row;
    self->x_pos = main_objects[PO_SLOT].x_pos = g_Player.x_pos;
    self->y_pos = main_objects[PO_SLOT].y_pos = g_Player.y_pos;
    self->ext.misc_26.owner = &main_objects[PO_SLOT];
}
static u32 proto_beast_afterimage(u32 row)
{
    return proto_object_case_at(6, row, proto_beast_afterimage_rows, proto_beast_afterimage_expected,
        proto_beast_afterimage_base, COUNT(proto_beast_afterimage_base), NULL,
        proto_beast_afterimage_setup, &misc_objects[COUNT(misc_objects) - 1],
        sizeof(struct MiscObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_BEAST_AFTERIMAGE_CASES COUNT(proto_beast_afterimage_rows)

void slash_beast_jump_recover(struct MainObj* self);
void slash_beast_intro_leap(struct MainObj* self);
void slash_beast_stagger_land(struct MainObj* self);
void slash_beast_high_leap_jump(struct MainObj* self);
static const struct ProtoObjectRow proto_beast_jump_rows[] = {
    { PP_CALL(func_8006CB50), { PO_STEP(2, 0, 1) } },
    { PP_CALL(slash_beast_jump_recover), { PO_STEP(2, 1, 1), RIGHT } },
    { PP_CALL(slash_beast_dash_turn), { PO_STEP(2, 1, 1), PO(x_speed, 0x40000) } },
    { PP_CALL(slash_beast_intro_leap), { PO(unk7C, 1), PO(x_speed, 0), PO(y_speed, 0), PO(gravity, 0) } },
    { PP_CALL(slash_beast_stagger_land), { PO(collision_flags, 8), PO(y_speed, -0x10000), PO(gravity, 0x8000) } },
    { PP_CALL(slash_beast_high_leap_jump), { PO_STEP(2, 1, 1), LEFT } },
};
static const u32 proto_beast_jump_expected[][8] = {
#include "main_54_slash_beast_jump_proto_expected.inc"
};
static void proto_beast_jump_setup(void* object, u32 row)
{
    (void)row;
    ((struct MainObj*)object)->terrain_box = &D_8010024C;
}
static u32 proto_beast_jump(u32 row)
{
    return proto_object_case_at(7, row, proto_beast_jump_rows, proto_beast_jump_expected, slash_beast_base,
        COUNT(slash_beast_base), (void (*)(void*))func_80075BE0_demo, proto_beast_jump_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
#define PROTO_BEAST_JUMP_CASES COUNT(proto_beast_jump_rows)

void slash_beast_high_leap_land(struct MainObj* self);
#include "support/proto_terrain.h"
struct ProtoBeastTerrain {
    s16 x, y;
    u16 shape;
};
static const struct ProtoBeastTerrain proto_beast_terrain[] = {
    { 0x1F0, 0x80, SHAPED_COLUMNS_BELOW(13) },
    { 0x110, 0x80, SHAPED_COLUMNS_FROM(4) },
    { 0x100, 0x12D, SHAPED_ROWS_FROM(8) },
    { 0x100, 0x15E, SHAPED_ROWS_FROM(8) },
};
#define BF_STILL PO(x_speed, 0), PO(y_speed, 0), PO(x_accel, 0), PO(gravity, 0)
#define BF_FALL PO(x_speed, 0), PO(y_speed, -0x10000), PO(x_accel, 0), PO(gravity, 0), PO(unk7E, 0), PO(collision_flags, 0)
static const struct ProtoObjectRow proto_beast_floor_rows[] = {
    { PP_CALL(func_8006D888), { BF_STILL, AFTER(2), LEFT } },
    { PP_CALL(func_8006D888), { BF_STILL, AFTER(2), RIGHT } },
    { PP_CALL(slash_beast_intro_land), { BF_FALL, PP_ENG(stage, 8), PP_ENG(substage, 0) } },
    { PP_CALL(slash_beast_high_leap_land), { BF_STILL } },
};
#undef BF_STILL
#undef BF_FALL
static const u32 proto_beast_floor_expected[][8] = {
#include "main_54_slash_beast_floor_proto_expected.inc"
};
static void proto_beast_floor_setup(void* object, u32 row)
{
    struct MainObj* self = object;
    proto_terrain(0x38, proto_beast_terrain[row].shape);
    self->terrain_box = &D_8010024C;
    self->bg_offset = 0;
    self->x_pos.val = (s32)proto_beast_terrain[row].x << 16;
    self->y_pos.val = (s32)proto_beast_terrain[row].y << 16;
}
static u32 proto_beast_floor_tiles(u32 result)
{
    return proto_hash(result, shaped_tiles, sizeof(shaped_tiles));
}
static u32 proto_beast_floor(u32 row)
{
    u32 seen;
    proto_object_extra = proto_beast_floor_tiles;
    seen = proto_object_case_at(8, row, proto_beast_floor_rows, proto_beast_floor_expected, slash_beast_base,
        COUNT(slash_beast_base), (void (*)(void*))func_80075BE0_demo, proto_beast_floor_setup,
        &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_BEAST_FLOOR_CASES COUNT(proto_beast_floor_rows)
#else
#define PROTO_BEAST_FLOOR_CASES 0
#define PROTO_BEAST_JUMP_CASES 0
#define PROTO_BEAST_LAND_CASES 0
#define PROTO_BEAST_PICK_CASES 0
#define PROTO_BEAST_STEPS_CASES 0
#define PROTO_BEAST_AFTERIMAGE_CASES 0
#endif
const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_slash_beast", 0, 0, PROTO_BEAST_CASES, proto_beast },
    { "proto_slash_beast_main", 0, 0, PROTO_BEAST_MAIN_CASES, proto_beast_main },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_slash_beast_land", 0, 0, PROTO_BEAST_LAND_CASES, proto_beast_land },
    { "proto_slash_beast_pick", 0, 0, PROTO_BEAST_PICK_CASES, proto_beast_pick },
    { "proto_slash_beast_steps", 0, 0, PROTO_BEAST_STEPS_CASES, proto_beast_steps },
    { "proto_slash_beast_afterimage", 0, 0, PROTO_BEAST_AFTERIMAGE_CASES, proto_beast_afterimage },
    { "proto_slash_beast_jump", 0, 0, PROTO_BEAST_JUMP_CASES, proto_beast_jump },
    { "proto_slash_beast_floor", 0, 0, PROTO_BEAST_FLOOR_CASES, proto_beast_floor },
#endif
    { "slash_beast_grab_trails", 0, 0, 72, test_slash_beast_grab_trails },
    { "slash_beast_afterimages", 0, 0, 21, test_slash_beast_afterimages },
    { "slash_beast_high_leap_landing", 0, 0, 12, test_slash_beast_high_leap_landing },
#ifndef MMX4_SATURN
    { "slash_beast_fill_health", 0, 0, 20, test_slash_beast_fill_health },
#endif
    { "slash_beast_intro_dialogue", 0, 0, 8, test_slash_beast_intro_dialogue },
    { "slash_beast_intro_leap", 0, 0, 4, test_slash_beast_intro_leap },
    { "slash_beast_stagger_start", 0, 0, 48, test_slash_beast_stagger_start },
    { "slash_beast_air_recovery", 0, 0, 78, test_slash_beast_air_recovery },
    { "slash_beast_dash_transitions", 0, 0, 20, test_slash_beast_dash_transitions },
    { "slash_beast_jump_edges", 0, 0, 20, test_slash_beast_jump_edges },
    { "slash_beast_crouch", 0, 0, 8, test_slash_beast_crouch },
    { "slash_beast_pick_patterns", 0, 0, 96, test_slash_beast_pick_patterns },
    { "slash_beast_decisions", 0, 0, COUNT(beast_decisions) * 4, test_slash_beast_decisions },
    { "slash_beast_crescent", 0, 0, 60, test_slash_beast_crescent },
    { "slash_beast_dash_run", 0, 0, 36, test_slash_beast_dash_run },
    { "slash_beast_tile_masks", 0, 0, 8, test_slash_beast_tile_masks },
    { "slash_beast_run", 0, 0, COUNT(beast_scenes) * 4, test_slash_beast_run },
    { "slash_beast_patterns", 0, 0, COUNT(slash_beast_patterns_cases), test_slash_beast_patterns },
    { "slash_beast_states", 0, 0, COUNT(slash_beast_states_cases), test_slash_beast_states },
    { "slash_beast_death_blink", 0, 0, 1, test_slash_beast_death_blink },
    { "slash_beast_death_flash", slash_beast_death_flash_cases, slash_beast_death_flash_cases_expected, COUNT(slash_beast_death_flash_cases), 0 },
    { "slash_beast_stance", 0, 0, 20, test_slash_beast_stance },
    { "slash_beast_init_full", 0, 0, 8, test_slash_beast_init_full },
    { "slash_beast_leap_launch", 0, 0, 32, test_slash_beast_leap_launch },
    { "slash_beast_death_full", 0, 0, 18, test_slash_beast_death_full },
    { "slash_beast_intro_crates", 0, 0, 12, test_slash_beast_intro_crates },
#ifndef MMX4_SATURN
    { "boss_music_selection", 0, 0, 36, test_boss_music_selection },
    { "slash_beast_intro_pose", 0, 0, COUNT(beast_poses), test_slash_beast_intro_pose },
#endif
    { "slash_beast_intro_landing", 0, 0, 45, test_slash_beast_intro_landing },
    { "slash_beast_intro_wait", 0, 0, 112, test_slash_beast_intro_wait },
    { "slash_beast_more", 0, 0, SLASH_BEAST_MORE, test_slash_beast_more },
};
const u32 c_test_group_count = COUNT(c_test_groups);
#ifndef MMX4_SATURN
#define PSX_MUSIC_AND_POSE_CASES (20 + 36 + COUNT(beast_poses))
#else
#define PSX_MUSIC_AND_POSE_CASES 0
#endif
const u32 c_test_count = PROTO_BEAST_FLOOR_CASES + PROTO_BEAST_JUMP_CASES + PROTO_BEAST_AFTERIMAGE_CASES + PROTO_BEAST_CASES + PROTO_BEAST_MAIN_CASES + PROTO_BEAST_LAND_CASES + PROTO_BEAST_PICK_CASES + PROTO_BEAST_STEPS_CASES + 72 + 21 + 12 + 8 + 4 + 48 + 78 + 20 + 20 + 8 + 96 + COUNT(beast_decisions) * 4 + 60 + 36 + 8 + COUNT(beast_scenes) * 4 + COUNT(slash_beast_patterns_cases) + COUNT(slash_beast_states_cases) + 1 + COUNT(slash_beast_death_flash_cases) + 20 + 8 + 32 + 18 + 12 + PSX_MUSIC_AND_POSE_CASES + 45 + 112 + SLASH_BEAST_MORE;

// ItemObj, item_object_update_funcs[20]
// 800C4CE4..800C52CC
#include "common.h"
#include "main/items/item_20_gravity_switch.h"
#include "main/55C4.h"
#include "main/objects.h"

// gravity_switch_state_funcs
extern void (*gravity_switch_state_funcs[])(struct ItemObj*);
void func_800C4D20(struct ItemObj*);
void gravity_switch_main(struct ItemObj*);
void gravity_switch_despawn(struct ItemObj*);

// gravity_switch_step_funcs
extern void (*gravity_switch_step_funcs[])(struct ItemObj*);
void gravity_switch_wait_touch(struct ItemObj*);
void gravity_switch_activate(struct ItemObj*);
#include "weapon_resources.h"

struct Item20BackgroundConfig {
    u16 first;
    u16 second;
};

#ifdef MMX4_SATURN
#include "saturn/game_low.h"
#endif

void func_800C5210(struct ItemObj* self);
void gravity_switch_flip_objects(void);

u8 gravity_switch_terrain_box[4] = { 0, 0, 8, 8 };
u8 gravity_switch_hit_box[4] = { 0xF8, 0xF8, 0x10, 0x10 };

#ifndef VERSION_DEMO
struct Item20BackgroundConfig gravity_switch_camera_bounds[8] = {
    { 0x0400, 0x0400 },
    { 0x0300, 0x0300 },
    { 0x0400, 0x0400 },
    { 0x0400, 0x0700 },
    { 0x0400, 0x0700 },
    { 0x0100, 0x0300 },
    { 0x0100, 0x0300 },
    { 0x0100, 0x0300 },
};
#endif

void gravity_switch_update(struct ItemObj* arg0)
{
    gravity_switch_state_funcs[arg0->state](arg0);
}

// gravity_switch_init
void func_800C4D20(struct ItemObj* self)
{
    self->active = 0x41;
    self->unk16 = VISUAL_SATURN_LAYER(6);
    self->unk40 = OBJECT_STAGE_TEXTURE(func_8002938C(0x9C));

    self->sprite_frames = (const u8*)SP_ARCHIVE_ENTRY(SP_MENU_FRAMES, func_8002938C(0x9C));

    self->unk42 = VISUAL_STAGE_PALETTE(func_8002938C(0x9C));

    self->animation_step.fields.frame_index = self->unk2 & DEMO_ALT(7, 0xF);
    if (DEMO_ALT(self->unk2 & 8, (s8)self->unk2 & 0xF0)) {
        self->unk15 = PLAYER_FACING_RIGHT;
    } else {
        self->unk15 = 0;
    }

    self->unk68 = (struct Unk_unk68*)gravity_switch_terrain_box;
    self->unk54 = gravity_switch_hit_box;
    self->unk50 = gravity_switch_hit_box;
    self->unk58 = NULL;
    self->bg_offset = g_Player.bg_offset;
    self->unk61 = 0;
    self->unk75 = 0;
    self->unk67 = 0;
    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
    self->state = 1;
    self->unk5 = 0;
}

void gravity_switch_main(struct ItemObj* arg0)
{
    gravity_switch_step_funcs[arg0->unk5](arg0);
    is_on_screen(BASE_OBJECT(arg0));
}

void gravity_switch_wait_touch(struct ItemObj* arg0)
{
    if (func_8002BB80(arg0, &g_Player) != 0) {
        arg0->unk5 = 1;
    }
}

#ifdef VERSION_DEMO
void func_800A7BD8_demo(struct ItemObj* self)
{
    self->unk5 = 2;
}
#endif

#ifndef VERSION_DEMO
void gravity_switch_activate(struct ItemObj* arg0)
{
    func_8001540C(2, SATURN_SOUND(0xEC, 0xAD), arg0);
    arg0->unk5 = 2;
}
#endif

// gravity_switch_flip

#if defined(MMX4_PC) || defined(MMX4_SATURN)
void func_800C4F40(struct ItemObj* self);
void func_800C5210(struct ItemObj* self);
void gravity_switch_flip_objects(void);
void func_800C5210(struct ItemObj*);
#endif

#ifdef VERSION_DEMO
void func_800C4F40(struct ItemObj* self)
{
    s32 bg_y = background_objects[0].y_pos.val;

#ifndef MMX4_SATURN
    background_objects[0].unk4C = 1;
    background_objects[1].unk4C = 1;
    background_objects[2].unk4C = 1;
#endif
    g_Player.y_pos.val = 0x8000000 - g_Player.y_pos.val;
    background_objects[0].y_pos.val = 0x7000000 - bg_y;
    background_objects[0].unk18.val = 0x7000000 - background_objects[0].unk18.val;
    background_objects[1].y_pos.val = 0x9000000 - background_objects[1].y_pos.val;
    background_objects[1].unk18.val = 0x9000000 - background_objects[1].unk18.val;
    background_objects[2].y_pos.val = 0x9000000 - background_objects[2].y_pos.val;
    background_objects[2].unk18.val = 0x9000000 - background_objects[2].unk18.val;
#ifdef MMX4_SATURN
    saturn_background_refresh();
#endif
    gravity_switch_flip_objects();
    engine_obj.character_state.bytes[0] = 1 - (u8)engine_obj.character_state.bytes[0];
    if (engine_obj.character_state.bytes[0] != 0) {
        background_objects[1].unk42 += 0x80;
        background_objects[2].unk42 += 0xC0;
        background_objects[0].unk20 = 0x700;
        background_objects[0].unk22 = 0x400;
        background_objects[0].unk2A = 0x400;
        background_objects[0].unk28 = 0x700;
    } else {
        background_objects[0].unk20 = 0x300;
        background_objects[0].unk28 = 0x300;
        background_objects[0].unk22 = 0;
        background_objects[0].unk2A = 0;
        background_objects[1].unk42 -= 0x80;
        background_objects[2].unk42 -= 0xC0;
    }
    self->unk5 = 0;
}
#else
void func_800C4F40(struct ItemObj* self)
{
    s32 bg_y;

    bg_y = background_objects[0].y_pos.val;
#ifndef MMX4_SATURN
    background_objects[0].unk4C = 1;
    background_objects[1].unk4C = 1;
    background_objects[2].unk4C = 1;
#endif
    g_Player.y_pos.val = 0x8000000 - g_Player.y_pos.val;
    g_Player.unk1C.val = 0x8000000 - g_Player.unk1C.val;
    background_objects[0].y_pos.val = 0x7000000 - bg_y;
    background_objects[0].unk18.val = 0x7000000 - background_objects[0].unk18.val;
    background_objects[1].y_pos.val = 0x9000000 - background_objects[1].y_pos.val;
    background_objects[1].unk18.val = 0x9000000 - background_objects[1].unk18.val;
    background_objects[2].y_pos.val = 0x9000000 - background_objects[2].y_pos.val;
    background_objects[2].unk18.val = 0x9000000 - background_objects[2].unk18.val;
#ifdef MMX4_SATURN
    saturn_background_refresh();
#endif
    gravity_switch_flip_objects();
    engine_obj.character_state.bytes[0] = 1 - (u8)engine_obj.character_state.bytes[0];
    func_800C5210(self);
    self->unk5 = 0;
}
#endif

void gravity_switch_despawn(struct ItemObj* arg0)
{
    despawn_object(OBJECT_HEADER(arg0));
}

#ifdef VERSION_DEMO
#define GRAVITY_FLIP_PREVIOUS(p)
#else
#define GRAVITY_FLIP_PREVIOUS(p) (p)->unk1C.val = FIXED(0x800) - (p)->unk1C.val
#endif

void gravity_switch_flip_objects(void)
{
    struct MainObj* p1;
    struct MiscObj* p2;
    struct WeaponObj* p3;
    struct ShotObj* p4;
    struct VisualObj* p5;
    u32 i;

    p1 = main_objects;
    for (i = 0; i < COUNT(main_objects); p1++, i++) {
        if (p1->active != 0) {
            p1->y_pos.val = FIXED(0x800) - p1->y_pos.val;
            GRAVITY_FLIP_PREVIOUS(p1);
        }
    }
    p2 = misc_objects;
    for (i = 0; i < COUNT(misc_objects); p2++, i++) {
        if (p2->active != 0) {
            p2->y_pos.val = FIXED(0x800) - p2->y_pos.val;
            GRAVITY_FLIP_PREVIOUS(p2);
        }
    }
    p3 = weapon_objects;
    for (i = 0; i < COUNT(weapon_objects); p3++, i++) {
        if (p3->active != 0) {
            p3->y_pos.val = FIXED(0x800) - p3->y_pos.val;
            GRAVITY_FLIP_PREVIOUS(p3);
        }
    }
    p4 = shot_objects;
    for (i = 0; i < COUNT(shot_objects); p4++, i++) {
        if (p4->active != 0) {
            p4->y_pos.val = FIXED(0x800) - p4->y_pos.val;
            GRAVITY_FLIP_PREVIOUS(p4);
        }
    }
    p5 = visual_objects;
    for (i = 0; i < COUNT(visual_objects); p5++, i++) {
        if (p5->active != 0) {
            p5->y_pos.val = FIXED(0x800) - p5->y_pos.val;
            GRAVITY_FLIP_PREVIOUS(p5);
        }
    }
}

#ifdef VERSION_DEMO
extern u8 hopper_switch_box[4];

void func_800A7F08_demo(struct ItemObj* self)
{
    self->unk68 = (struct Unk_unk68*)hopper_switch_box;
    self->state = 1;
}
#endif

// gravity_switch_flip_camera
#ifndef VERSION_DEMO
void func_800C5210(struct ItemObj* self)
{
    u8 index = (u8)self->unk2 >> 4;

    background_objects[0].unk22 = gravity_switch_camera_bounds[index].first;
    background_objects[0].unk2A = gravity_switch_camera_bounds[index].first;
    background_objects[0].unk20 = gravity_switch_camera_bounds[index].second;
    background_objects[0].unk28 = gravity_switch_camera_bounds[index].second;
    if (engine_obj.character_state.bytes[0] != 0) {
        background_objects[1].unk42 += 0x80;
        background_objects[2].unk42 += 0xC0;
    } else {
        background_objects[1].unk42 -= 0x80;
        background_objects[2].unk42 -= 0xC0;
    }
}
#endif

void (*gravity_switch_state_funcs[])(struct ItemObj*) = {
    func_800C4D20,
    gravity_switch_main,
    gravity_switch_despawn,
};

void (*gravity_switch_step_funcs[3])(struct ItemObj*) = {
    gravity_switch_wait_touch,
    DEMO_ALT(gravity_switch_activate, func_800A7BD8_demo),
    func_800C4F40,
};

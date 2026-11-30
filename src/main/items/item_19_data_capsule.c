// ItemObj, item_object_update_funcs[19]
// 800C470C..800C4CE4
#include "common.h"
#include "main/items/item_19_data_capsule.h"
#include "main/55C4.h"
#include "main/objects.h"
#include "main/mains/main_41_data_hopper.h"

// data_capsule_state_funcs
extern void (*data_capsule_state_funcs[])(struct ItemObj*);

void data_capsule_idle(struct ItemObj*);

// data_capsule_attached_funcs
extern void (*data_capsule_attached_funcs[])(struct ItemObj*);
void data_capsule_attached_init(struct ItemObj*);
void data_capsule_attached_follow(struct ItemObj*);
void data_capsule_idle(struct ItemObj*);
#include "weapon_resources.h"

#if defined(MMX4_PC) || defined(MMX4_SATURN)
#include "main/mains/main_41_data_hopper.h"
#endif

u16 data_capsule_positions[8] = {
    0x07B0,
    DEMO_ALT(0x022C, 0x0228),
    0x07B0,
    DEMO_ALT(0x03A0, 0x03C0),
    0x07B0,
    DEMO_ALT(0x0458, 0x0448),
    0x07B0,
    DEMO_ALT(0x05D8, 0x05D0),
};

u8 data_capsule_box_0[4] = { 0, 0xFE, 0x29, 8 };
u8 data_capsule_box_1[4] = { 0, 4, 0x29, 0x0B };
u8 data_capsule_box_2[4] = { 0, 4, 0x29, 0x0B };

void (*data_capsule_state_funcs[])(struct ItemObj*) = {
    func_800C4778,
    func_800C49BC,
    data_capsule_idle,
};

void (*data_capsule_attached_funcs[])(struct ItemObj*) = {
    data_capsule_attached_init,
    data_capsule_attached_follow,
    data_capsule_idle,
};

void data_capsule_update(struct ItemObj* arg0)
{
    if (arg0->unk2 >= 0) {
        data_capsule_state_funcs[arg0->state](arg0);
    } else {
        data_capsule_attached_funcs[arg0->state](arg0);
    }
}

// data_capsule_init
#if defined(MMX4_PC) || defined(MMX4_SATURN)
s32 func_8001540C(s32 arg0, s32 arg1, void* arg2);
#endif

void func_800C4778(struct ItemObj* self);
void func_800C49BC(struct ItemObj* self);
void collide_with_players(struct PlayerObj*);
extern ret_u8 func_8002938C(s32);

#define DATA_CAPSULE_KINDS DEMO_ALT(4, 3)

void func_800C4778(struct ItemObj* self)
{
    u32 i;
    struct ItemObj* child;
    u8 index;
    s32 j;

    if (self->unk2 < DATA_CAPSULE_KINDS) {
#ifndef VERSION_DEMO
        self->active |= 0x40;
#endif
        self->state = 1;
        self->unk5 = 0;
        self->unk6 = 0;
        self->unk7 = 0;
        self->on_screen = 1;
        self->unk18 = self->x_pos;
        self->unk1C = self->y_pos;
        index = func_8002938C(0x29);
#ifndef VERSION_DEMO
        self->animation_table = (const u8* const*)data_hopper_animations;
#endif
        self->sprite_frames = (const u8*)SP_ARCHIVE_ENTRY(SP_MENU_FRAMES, index);
        self->unk40 = OBJECT_STAGE_TEXTURE(index);
        self->unk42 = OBJECT_CLUT(CLUT_FROM_XY(index, index));
        self->unk54 = NULL;
        self->unk50 = NULL;
        if (self->unk2 == 0) {
            self->unk68 = (struct Unk_unk68*)data_capsule_box_0;
        } else {
            self->unk68 = (struct Unk_unk68*)data_capsule_box_1;
        }
        self->unk67 = 0;
        self->unk76 = -1;
        self->unk75 = 1;
        self->x_vel.val = 0;
        self->y_vel.val = 0;
        self->unk28 = 0;
        self->unk2C = 0;
#ifdef VERSION_DEMO
        self->unk16 = VISUAL_SATURN_LAYER(5);
        self->unk7C.timer16 = 0xA;
        self->unk7 = engine_obj.character_state.fields.active;
        if (self->unk2 != 2) {
            self->animation_step.fields.frame_index = 0x3F - self->unk2;
        } else {
            self->animation_step.fields.frame_index = 0x3F;
            self->unk68 = (struct Unk_unk68*)data_capsule_box_2;
        }
#else
        self->unk16 = VISUAL_SATURN_LAYER(6);
        self->unk7C.timer16 = 0xA;
        ((u16*)&self->unk7C)[1] = 0;
        self->unk7 = engine_obj.character_state.fields.active;
        if (self->unk2 >= 2) {
            self->unk68 = (struct Unk_unk68*)data_capsule_box_2;
            set_animation(self, self->unk2 + 0xF);
        } else {
            set_animation(self, self->unk2 + 0xF);
        }
#endif
    } else {
        self->state = 2;
        self->unk5 = 0;
        self->unk6 = 0;
        self->unk7 = 0;
        self->on_screen = 0;
        for (i = 0; i < 2; i++) {
            child = find_free_item_obj();
            if (child != NULL) {
                child->active = 1;
                child->id = 0x13;
                child->unk2 = i;
                j = (self->unk2 - DATA_CAPSULE_KINDS) * 4 + i * 2;
                child->x_pos.i.hi = data_capsule_positions[j];
                child->y_pos.i.hi = data_capsule_positions[j + 1];
            }
        }
        despawn_object_permanently(OBJECT_HEADER(self));
    }
}

// data_capsule_main
#ifdef VERSION_DEMO
void func_800C49BC(struct ItemObj* self)
{
    struct MainObj* spawned;
    s32 index;
    s16 right_edge;

    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
    if (engine_obj.character_state.fields.active != self->unk7)
        self->unk7C.timer16 = 0x1E;

    if (self->unk2 == 0) {
        if (self->unk7C.timer16 == 0) {
            right_edge = (s16)(background_objects[self->bg_offset].y_pos.i.hi + 0xF0);
            if (right_edge > self->y_pos.i.hi) {
                self->unk7C.timer16 = 0x1E;
                spawned = find_free_main_obj();
                if (spawned != NULL) {
                    spawned->active = 0x41;
                    spawned->id = 0x29;
                    spawned->unk2 = 1;
                    index = (u8)func_8002938C(0x29);
                    spawned->sprite_frames = (const u8*)SP_ARCHIVE_ENTRY(SP_MENU_FRAMES, index);
                    spawned->unk40 = OBJECT_STAGE_TEXTURE(index);
                    spawned->unk42 = OBJECT_CLUT(((index * 4 + 0x18) % 16) | (((index * 4 + 0x18) / 16 + 0x1E0) << 6));
                    spawned->x_pos = self->x_pos;
                    spawned->y_pos.val = self->y_pos.val + 0x200000;
                    spawned->unk15 = 0;
                }
            }
        } else {
            self->unk7C.timer16--;
        }
    }
    self->unk7 = engine_obj.character_state.fields.active;
    collide_with_players(self);
    is_on_screen(BASE_OBJECT(self));
}
#else
void func_800C49BC(struct ItemObj* self)
{
    struct MainObj* spawned;
    s32 index;
    s16 right_edge;

    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
    if (engine_obj.character_state.fields.active != self->unk7)
        self->unk7C.timer16 = 0x1E;

    if (self->unk2 == 0) {
        if (self->unk7C.timer16 == 0) {
            if (self->animation_step.fields.relative_step == 0) {
                right_edge = (s16)(background_objects[self->bg_offset].y_pos.i.hi + 0xF0);
                if (right_edge > self->y_pos.i.hi) {
                    self->unk7C.timer16 = 0x1E;
                    spawned = find_free_main_obj();
                    if (spawned != NULL) {
                        spawned->active = 0x41;
                        spawned->id = 0x29;
                        spawned->unk2 = 1;
                        index = (u8)func_8002938C(0x29);
                        spawned->sprite_frames = (const u8*)SP_ARCHIVE_ENTRY(SP_MENU_FRAMES, index);
                        spawned->unk40 = OBJECT_STAGE_TEXTURE(index);
                        spawned->unk42 = OBJECT_CLUT(((index * 4 + 0x18) % 16) | (((index * 4 + 0x18) / 16 + 0x1E0) << 6));
                        spawned->x_pos = self->x_pos;
                        spawned->y_pos.val = self->y_pos.val + 0x280000;
                        spawned->unk15 = 0;
                        if (self->unk2 < 2)
                            set_animation(self, self->unk2 + 0xF);
                        else
                            set_animation(self, self->unk2 + 0xF);
                        if (self->on_screen)
                            func_8001540C(2, 0xEA, spawned);
                    }
                }
            } else {
                animate_object(ANIMATED_OBJECT(self));
            }
        } else {
            self->unk7C.timer16--;
        }
    } else if (self->unk7C.saved_pos.y != 0) {
        if (self->animation_step.fields.relative_step == 0) {
            self->unk7C.saved_pos.y = 0;
            if (self->unk2 < 2)
                set_animation(self, self->unk2 + 0xF);
            else
                set_animation(self, self->unk2 + 0xF);
        } else {
            animate_object(ANIMATED_OBJECT(self));
        }
    }
    self->unk7 = engine_obj.character_state.fields.active;
    collide_with_players(self);
    is_on_screen(BASE_OBJECT(self));
}
#endif

void data_capsule_idle(struct ItemObj* arg0)
{
}

void data_capsule_attached_init(struct ItemObj* arg0)
{
    arg0->state = 1;
    arg0->unk5 = 0;
    arg0->unk6 = 0;
    arg0->unk7 = 0;
    arg0->on_screen = 1;
    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    arg0->unk54 = 0;
    arg0->unk50 = 0;
    arg0->unk68 = NULL;
    arg0->unk67 = 0;
    arg0->unk76 = 0;
    arg0->unk75 = 0;
    arg0->x_vel.val = 0;
    arg0->y_vel.val = 0;
    arg0->unk28 = 0;
    arg0->unk2C = 0;
    arg0->unk16 = VISUAL_SATURN_LAYER(4);
    set_animation(arg0, 1);
}

void data_capsule_attached_follow(struct ItemObj* arg0)
{
    struct MainObj* owner;

    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    owner = arg0->ext.owner;
    arg0->x_pos.val = owner->x_pos.val;
    arg0->y_pos.val = owner->y_pos.val;
    if (owner->unk5 == 5) {
        animate_object(ANIMATED_OBJECT(arg0));
        is_on_screen(BASE_OBJECT(arg0));
        return;
    }
    ZeroObjectState(OBJECT_HEADER(arg0));
}

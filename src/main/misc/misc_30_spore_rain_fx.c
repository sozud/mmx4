// MiscObj, misc_object_update_funcs[30]
// 800CDCC0..800CDE44
#include "common.h"
#include "main/misc/misc_30_spore_rain_fx.h"
#include "main/55C4.h"
#include "main/objects.h"

// spore_rain_fx_state_funcs
extern void (*spore_rain_fx_state_funcs[])(struct MiscObj*);

void spore_rain_fx_despawn(struct MiscObj*);

void spore_rain_fx_update(struct MiscObj* self)
{
    spore_rain_fx_state_funcs[self->state](self);
}

void spore_rain_fx_animate(struct MiscObj* self)
{
    struct MainObj* owner = self->ext.misc_30.owner;

    if (owner->state >= 2) {
        self->on_screen = 0;
#ifdef VERSION_DEMO
        despawn_object(OBJECT_HEADER(self));
#else
        ZeroObjectState(OBJECT_HEADER(self));
#endif
        return;
    }
    if (self->unk2 == 0) {
        if (--self->ext.misc_30.unk56 == 0) {
            self->state = 1;
        } else {
            if (self->ext.misc_30.unk54 == 0) {
                self->x_pos.i.hi += 0x20;
            } else {
                self->x_pos.i.hi -= 0x20;
            }
            self->y_pos.i.hi++;
            self->ext.misc_30.unk54 ^= 0x20;
            animate_object(ANIMATED_OBJECT(self));
        }
    } else {
        if (--self->ext.misc_30.unk54 == 0) {
            self->state = 1;
        }
        self->x_pos.val = self->ext.misc_30.owner->x_pos.val;
        self->y_pos.val = self->ext.misc_30.owner->y_pos.val;
        animate_object(ANIMATED_OBJECT(self));
    }
    update_on_screen(BASE_OBJECT(self), 0x20, 0x20);
}

void spore_rain_fx_despawn(struct MiscObj* self)
{
#ifdef VERSION_DEMO
    despawn_object(OBJECT_HEADER(self));
#else
    ZeroObjectState(OBJECT_HEADER(self));
#endif
}

#ifdef VERSION_DEMO
extern union AnimationStep D_800DD354_demo[3];
extern union AnimationStep* D_800DD360_demo[1];
#ifdef MMX4_SATURN
extern u8 saturn_sound_output;
#define DEMO_SOUND_MODE saturn_sound_output
#else
extern s32 D_8013A4F4_demo;
#define DEMO_SOUND_MODE D_8013A4F4_demo
#endif

#ifdef VERSION_SATURN_PROTO
extern u8 saturn_stage_background_work[];
#endif

void func_800AE688_demo(struct MiscObj* self)
{
#ifdef VERSION_SATURN_PROTO
    self->unk40 = 0x4000;
#else
    self->unk40 = 0x600;
#endif
    self->animation_table = (u32**)D_800DD360_demo;
#ifdef VERSION_SATURN_PROTO
    self->unk3C = saturn_stage_background_work;
#else
    self->unk3C = SP_TITLE_FRAMES;
#endif
    D_800DD354_demo[0].fields.frame_index = self->unk2;
    self->bg_offset = -1;
    self->unk15 = 0;
#ifdef VERSION_SATURN_PROTO
    self->unk42 = 4;
#else
    self->unk42 = 0x7804;
#endif
    self->x_pos.i.hi = 0xA0;
    self->unk16 = 0;
    if ((u8)self->unk2 == 0x56 || (u8)self->unk2 == 0x57) {
        self->state += 2;
        self->ext.misc_30.unk54 = DEMO_SOUND_MODE;
        if (DEMO_SOUND_MODE != 0) {
            set_animation_frame(ANIMATED_OBJECT(self), 1, 2);
        } else {
            set_animation_frame(ANIMATED_OBJECT(self), 1, 1);
        }
    } else {
        self->state++;
        set_animation_frame(ANIMATED_OBJECT(self), 1, 0);
    }
    is_on_screen(BASE_OBJECT(self));
}
#endif

void (*spore_rain_fx_state_funcs[2])(struct MiscObj*) = {
    spore_rain_fx_animate,
    spore_rain_fx_despawn,
};

#ifdef VERSION_DEMO
union AnimationStep D_800DD354_demo[3] = {
    { 1, 0, 0, 0x00 },
    { 1, 0, 0, 0x56 },
    { 1, 0, 0, 0x57 },
};

union AnimationStep* D_800DD360_demo[1] = { D_800DD354_demo };
#endif

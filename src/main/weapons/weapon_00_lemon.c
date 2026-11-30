// WeaponObj, weapon_object_update_funcs[0, 12, 23, 37, 38, 39, 40, 41, 42, 43, 44, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55]
// 800922D8..80092648
#include "common.h"
#include "main/weapons/weapon_00_lemon.h"
#include "main/weapons/weapon_20_plasma_shot.h"
#include "main/object_motion.h"
#include "main/55C4.h"
#include "main/objects.h"
#include "main/sprite_animations.h"

void lemon_deflect(struct WeaponObj*);

// lemon_state_funcs
extern void (*lemon_state_funcs[])(struct WeaponObj*);
void lemon_init(struct WeaponObj*);
void lemon_main(struct WeaponObj*);
void lemon_deflected(struct WeaponObj*);
#include "weapon_resources.h"

#ifndef VERSION_DEMO
struct Unk_unk68 lemon_hit_box[] = {
    { -10, -6, 0x12, 0xB },
};

struct Unk_unk68 D_80108708[] = {
    { -13, -7, 0x1D, 0xD },
    { -34, -19, 0x40, 0x24 },
    { -24, -17, 0x2C, 0x20 },
    { -34, -19, 0x40, 0x24 },
};

struct Unk_unk68 stock_shot_hit_box[] = {
    { -24, -16, 0x30, 0x20 },
};

struct Unk_unk68 D_8010871C[] = {
    { -36, -32, 0x4E, 0x40 },
#ifndef MMX4_WIN32
};

struct Unk_unk68 D_80108720[] = {
#endif
    { -28, -28, 0x36, 0x36 },
};

struct Unk_unk68 nova_strike_hit_box[] = {
    { -52, -34, 0x7C, 0x42 },
};
#endif

#ifdef VERSION_DEMO
static inline void buster_shot_hide(struct WeaponObj* arg0)
{
    arg0->on_screen = 0;
    arg0->state = 3;
}
#endif

void lemon_update(struct WeaponObj* arg0)
{
    lemon_state_funcs[arg0->state](arg0);
}

void lemon_init(struct WeaponObj* arg0)
{
    struct PlayerObj* owner;

    arg0->active = 0x21;
    arg0->on_screen = 1;
    arg0->unk50 = (const u8*)lemon_hit_box;
#ifdef VERSION_DEMO
    arg0->unk38 = NULL;
#endif
    arg0->unk3C = SP_ARCHIVE_ENTRY(SP_SPRITE_FRAMES, 1);
    arg0->animation_table = D_8011BF40;
    arg0->unk40 = WEAPON_TEXTURE_BASE;
    arg0->unk16 = 0;
    arg0->unk42 = WEAPON_PALETTE_2;
    owner = arg0->owner;
    arg0->unk15 = owner->unk15;
    arg0->unk84.word = 0;
    buster_shot_follow_muzzle(WEAPON_OBJECT(arg0));
    arg0->x_pos.i.lo = 0;
    arg0->y_pos.i.lo = 0;
    if (arg0->unk15 != 0) {
        arg0->x_vel.val = FIXED(6.75);
    } else {
        arg0->x_vel.val = FIXED(-6.75);
    }
    arg0->unk28.val = 0;
    arg0->y_vel.val = 0;
    arg0->unk2C = 0;
#ifdef VERSION_SATURN_PROTO
    set_animation(arg0, 8);
#else
    set_animation(arg0, 0x15);
#endif
    func_8001540C(1, 8, arg0);
    arg0->state++;
    update_on_screen(BASE_OBJECT(arg0), 0xC, 8);
}

void lemon_main(struct WeaponObj* arg0)
{
    if (func_8002B1E8(BASE_OBJECT(arg0), 0xC, 8) == 0) {
        animate_object(ANIMATED_OBJECT(arg0));
        if (arg0->unk98 == 0) {
            buster_shot_launch(ANIMATED_OBJECT(arg0));
#ifndef VERSION_DEMO
            update_on_screen(BASE_OBJECT(arg0), 0xC, 8);
#endif
            return;
        }
        lemon_deflect(arg0);
        return;
    }
    buster_shot_hide(arg0);
}

void buster_shot_launch(struct AnimatedObj* arg0)
{
    if (arg0->unk5 == 0) {
        buster_shot_follow_muzzle(WEAPON_OBJECT(arg0));
        if (arg0->animation_step.fields.event != 0) {
            arg0->animation_step.fields.event = 0;
            arg0->unk5++;
        }
    } else {
        move_object(MOVING_OBJECT(arg0));
    }
#ifdef VERSION_DEMO
    update_on_screen(BASE_OBJECT(arg0), 0xC, 8);
#endif
}
void lemon_deflect(struct WeaponObj* arg0)
{
    arg0->unk50 = 0;
    if (arg0->unk98 > 0) {
        buster_shot_hide(arg0);
        return;
    }
    arg0->x_vel.val = -arg0->x_vel.val;
    if (get_random() & 1) {
        arg0->y_vel.val = FIXED(4.05) - 1;
    } else {
        arg0->y_vel.val = -(FIXED(4.05) - 1);
    }

    arg0->unk15 ^= PLAYER_FACING_RIGHT;
    arg0->state = 2;
    arg0->unk5 = 0;
    update_on_screen(BASE_OBJECT(arg0), 0xC, 8);
}

void lemon_deflected(struct WeaponObj* arg0)
{
    if (func_8002B1E8(BASE_OBJECT(arg0), 0xC, 8) == 0) {
        animate_object(ANIMATED_OBJECT(arg0));
        move_object(MOVING_OBJECT(arg0));
        update_on_screen(BASE_OBJECT(arg0), 0xC, 8);
        return;
    }
    buster_shot_hide(arg0);
}

#ifndef VERSION_DEMO
void buster_shot_hide(struct WeaponObj* arg0)
{
    arg0->on_screen = 0;
    arg0->state = 3;
    arg0->unk50 = 0;
}
#endif

void buster_shot_despawn(struct WeaponObj* arg0)
{
    struct PlayerObj* owner;

    owner = arg0->owner;
    arg0->unk50 = 0;
    owner->shot_count--;
    ZeroObjectState(OBJECT_HEADER(arg0));
}

#ifdef VERSION_DEMO
// buster_shot_place_at_muzzle
void buster_shot_follow_muzzle(struct WeaponObj* arg0)
{
    struct PlayerObj* owner;
    s32 offset;

    if (arg0->unk84.word == 0) {
        owner = arg0->owner;
        if (owner->attacking == 0) {
            arg0->unk84.word = 1;
        }
        if (owner->unk15 != arg0->unk15) {
            arg0->unk84.word = 1;
        }
        if (arg0->unk84.word == 0) {
            offset = owner->animation_step.fields.frame_index * 2;
            if (arg0->unk15 != 0) {
                arg0->x_pos.i.hi = owner->x_pos.i.hi - D_8011B230.components[offset];
            } else {
                arg0->x_pos.i.hi = owner->x_pos.i.hi + D_8011B230.components[offset];
            }
            arg0->y_pos.i.hi = owner->y_pos.i.hi + D_8011B230.components[offset + 1];
        }
    }
}
#endif

void (*lemon_state_funcs[])(struct WeaponObj*) = {
    lemon_init,
    lemon_main,
    lemon_deflected,
    buster_shot_despawn,
};

#ifdef VERSION_DEMO
struct Unk_unk68 lemon_hit_box[] = {
    { -10, -6, 0x12, 0xB },
};
#endif

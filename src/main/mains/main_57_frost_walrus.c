// MainObj, main_object_update_funcs[57]
// 80072194..800743FC
#include "common.h"
#include "weapon_resources.h"
#include "main/mains/main_57_frost_walrus.h"
#include "main/objects.h"
#include "main/object_motion.h"
#include "main/player_common.h"
#include "main/128C4.h"
#include "main/55C4.h"
#include "main/collision.h"
#include "main/collision_bounds.h"
#include "main/stage_objects.h"
#include "main/1E1BC.h"

#if defined(MMX4_PC) || defined(MMX4_SATURN)
#include "main/1E1BC.h"
#endif

extern u8 frost_walrus_script_recover_high[4];
extern u8 frost_walrus_script_recover_low[4];

extern s16 frost_walrus_burst_offsets[20][2];
extern u8 frost_walrus_burst_subtypes[20];

extern struct Unk_unk68 frost_walrus_breath_debris[3];

// frost_walrus_state_funcs
extern void (*frost_walrus_state_funcs[])(struct MainObj*);
void frost_walrus_start(struct MainObj* arg0);

void frost_walrus_death(struct BarObj* arg0);

// frost_walrus_start_funcs
extern void (*frost_walrus_start_funcs[])(struct MainObj*);

// frost_walrus_step_funcs
void frost_walrus_reset(struct MainObj* arg0);
void frost_walrus_intro(struct MainObj* arg0);
void frost_walrus_think(struct MainObj* arg0);
void frost_walrus_charge(struct MainObj* arg0);
void frost_walrus_leap(struct MainObj* arg0);
void frost_walrus_walk(struct MainObj* arg0);
void frost_walrus_shards(struct MainObj* arg0);
void frost_walrus_breath(struct MainObj* arg0);
void frost_walrus_blizzard(struct MainObj* arg0);
void frost_walrus_stagger(struct MainObj* arg0);
void frost_walrus_regrow(struct MainObj* arg0);

// frost_walrus_death_funcs
extern void (*frost_walrus_death_funcs[])(struct BarObj*);
void func_80072628(struct MainObj*);

void frost_walrus_death_finish(struct MainObj* arg0);

// frost_walrus_intro_funcs
extern void (*frost_walrus_intro_funcs[])(struct MainObj*);
void frost_walrus_intro_walk(struct MainObj*);

void frost_walrus_intro_roar(struct MainObj*);

void frost_walrus_intro_start_health_bar(struct MainObj*);
void frost_walrus_intro_fill_health(struct MainObj*);

// frost_walrus_think_funcs
extern void (*frost_walrus_think_funcs[])(struct MainObj*);
void frost_walrus_think_next(struct MainObj*);
void frost_walrus_think_pause(struct MainObj*);

// frost_walrus_charge_funcs
extern void (*frost_walrus_charge_funcs[])(struct MainObj*);

void frost_walrus_charge_windup(struct MainObj*);
void frost_walrus_charge_run(struct MainObj*);
void frost_walrus_charge_slide(struct MainObj*);
void frost_walrus_charge_recover(struct MainObj*);
void frost_walrus_charge_finish(struct MainObj*);

// frost_walrus_leap_funcs
extern void (*frost_walrus_leap_funcs[])(struct MainObj*);
void frost_walrus_leap_start(struct MainObj*);
void frost_walrus_leap_windup(struct MainObj*);
void frost_walrus_leap_jump(struct MainObj*);
void frost_walrus_leap_air(struct MainObj*);
void frost_walrus_leap_recover(struct MainObj*);
void frost_walrus_leap_finish(struct MainObj*);

// frost_walrus_walk_funcs
extern void (*frost_walrus_walk_funcs[])(struct MainObj*);
void frost_walrus_walk_start(struct MainObj*);
void frost_walrus_walk_stomp(struct MainObj*);

// frost_walrus_shards_funcs
extern void (*frost_walrus_shards_funcs[])(struct MainObj*);
void frost_walrus_shards_start(struct MainObj*);

void frost_walrus_shards_repeat(struct MainObj*);
void frost_walrus_shards_finish(struct MainObj*);
void frost_walrus_shards_wait(struct MainObj*);

// frost_walrus_breath_funcs
extern void (*frost_walrus_breath_funcs[])(struct MainObj*);
void frost_walrus_breath_start(struct MainObj*);

void frost_walrus_breath_wait(struct MainObj*);
void frost_walrus_breath_launch(struct MainObj*);
void frost_walrus_breath_finish(struct MainObj* arg0);

// frost_walrus_blizzard_funcs
extern void (*frost_walrus_blizzard_funcs[])(struct MainObj*);
void frost_walrus_blizzard_start(struct MainObj*);

void frost_walrus_blizzard_wait(struct MainObj*);
void frost_walrus_blizzard_finish(struct MainObj*);
void frost_walrus_blizzard_idle(struct MainObj*);

// frost_walrus_stagger_funcs
extern void (*frost_walrus_stagger_funcs[])(struct MainObj*);

void frost_walrus_stagger_fall(struct MainObj*);
void frost_walrus_stagger_slide(struct MainObj*);
void frost_walrus_stagger_recover(struct MainObj*);

// frost_walrus_regrow_funcs
extern void (*frost_walrus_regrow_funcs[])(struct MainObj*);

void frost_walrus_regrow_finish(struct MainObj*);
void frost_walrus_face_player(struct MainObj* arg0);

extern u8** frost_walrus_scripts[];
extern u8 frost_walrus_script_weights[][4];

void frost_walrus_choose_script(struct MainObj* arg0);

void frost_walrus_update(struct MainObj* self)
{
    frost_walrus_state_funcs[self->state](self);
    CollisionRelated(PLAYER_OBJECT(self));
#ifndef VERSION_DEMO
    if (!HP_VALUE(g_Player.hp)) {
        frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x38));
    }
#endif
}

void frost_walrus_start(struct MainObj* self)
{
    frost_walrus_start_funcs[self->unk5](self);
}

void frost_walrus_start_warning(struct MainObj* self)
{
    struct EffectObj* effect = find_free_effect_obj();

    if (effect != NULL) {
        effect->active = 1;
        effect->id = 0x18;
        self->ext.main_57.effect = effect;
        player_start_script_action(0x14, PLAYER_FACING_RIGHT);
        self->unk5++;
    }
}

// frost_walrus_start_init
#if defined(MMX4_PC) || defined(MMX4_SATURN)
ret_s8 func_8002DD04(struct MainObj* object);
#endif

extern struct Unk_unk68 frost_walrus_terrain_box;
extern void* frost_walrus_animations[39];
#if defined(MMX4_PC) || defined(MMX4_SATURN)
void func_800722A0(struct MainObj* arg0);
void func_80072418(struct MainObj* arg0);
void func_80073E80(struct MainObj* arg0);
#endif
extern void (*frost_walrus_step_funcs[12])();

void func_800722A0(struct MainObj* arg0)
{
    if (((struct BaseObj*)arg0->ext.main_57.effect)->active != 0)
        return;
    arg0->bg_offset = g_Player.bg_offset;
    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    arg0->x_speed = 0;
    arg0->y_speed = 0;
    arg0->x_accel = 0;
    arg0->gravity = 0;
    arg0->air_state = 0;
    arg0->unk15 = 0;
    arg0->unk16 = VISUAL_SATURN_LAYER(DEMO_ALT(5, 6));
    arg0->hp = 0;
    arg0->contact_damage = 6;
    arg0->invincibility_timer = 0;
    arg0->terrain_box = &frost_walrus_terrain_box;
    arg0->hurt_box = &frost_walrus_hurt_box;
    arg0->attack_box = &frost_walrus_attack_box;
    arg0->collision_data = D_80107A78;
    arg0->animation_table = (const u8* const*)frost_walrus_animations;
#ifdef VERSION_DEMO
    arg0->unk40 = (OBJECT_STAGE_TEXTURE(0)) + OBJECT_TEXTURE_OFFSET(0xB0);
#else
    if (engine_obj.stage != 0xC) {
        arg0->unk40 = (OBJECT_STAGE_TEXTURE(0)) + OBJECT_TEXTURE_OFFSET(0xB0);
    } else {
        arg0->unk40 = (OBJECT_STAGE_TEXTURE(0)) + OBJECT_TEXTURE_OFFSET(0x160);
        arg0->sprite_frames = (u8*)SP_MENU_FRAMES + SP_MENU_FRAMES[4];
        arg0->unk42 = OBJECT_CLUT(0x7888);
    }
#endif
    engine_obj.unk25 = 1;
    engine_obj.boss_ptr = arg0;
    set_animation(arg0, 0x26);
    arg0->ext.main_57.tusks_broken = 0;
    arg0->ext.main_57.flash_timer = 0;
    arg0->ext.main_57.flashing = 0;
    arg0->ext.main_57.staggered = 0;
    arg0->state = 1;
    arg0->unk5 = 2;
    arg0->unk6 = 0;
}

// frost_walrus_main
#ifdef VERSION_DEMO
void func_80072418(struct MainObj* arg0)
{
    s32 hit;

    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    frost_walrus_step_funcs[arg0->unk5](arg0);
    func_8002D9BC(arg0);
    hit = func_8002DD04(arg0);
    if (arg0->ext.main_57.flash_timer != 0) {
        if (!(arg0->ext.main_57.flash_timer & 1))
            arg0->unk42 |= 0x8000;
        else
            arg0->unk42 &= 0x7FFF;
        if (--arg0->ext.main_57.flash_timer == 0) {
            arg0->collision_data = D_80107A78;
            arg0->ext.main_57.flashing = 0;
        }
    } else if (hit < 0) {
        arg0->state = 2;
        arg0->unk5 = 0;
        arg0->unk6 = 0;
        arg0->unk42 &= 0x7FFF;
    } else if (hit != 0 && (engine_obj.cur_character == CHARACTER_X || hit == 0x1A)) {
        arg0->collision_data = D_801060F0;
        arg0->ext.main_57.flash_timer = 0x40;
        arg0->ext.main_57.flashing = 1;
    }
    update_on_screen(BASE_OBJECT(arg0), 0x60, 0x60);
}
#else
void func_80072418(struct MainObj* arg0)
{
    s32 hit;

    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    frost_walrus_step_funcs[arg0->unk5](arg0);
    hit = func_8002DD04(arg0);
    if (arg0->ext.main_57.flash_timer != 0) {
        if (!(arg0->ext.main_57.flash_timer & 1))
            arg0->unk42 |= 0x8000;
        else
            arg0->unk42 &= 0x7FFF;
        if (--arg0->ext.main_57.flash_timer == 0) {
            arg0->collision_data = D_80107A78;
            arg0->ext.main_57.flashing = 0;
        }
    } else {
        if (hit < 0) {
            arg0->state = 2;
            arg0->unk5 = 0;
            arg0->unk6 = 0;
            arg0->unk42 &= 0x7FFF;
            SPIKE_IMMUNE_SET(g_Player, 1);
            update_on_screen(BASE_OBJECT(arg0), 0x60, 0x60);
            return;
        }
        if (hit != 0) {
            if (engine_obj.cur_character == CHARACTER_X) {
                if ((hit == 5 || hit == 0xE) && arg0->ext.main_57.staggered == 0)
                    goto stagger;
                goto flash;
            }
            if (hit == 0x23)
                goto flash;
            if (hit <= 0x23)
                goto flash;
            if (hit == 0x24)
                goto check_staggered;
            if (hit != 0x7F)
                goto flash;
            goto update;
        }
    }
    goto update;

check_staggered:
    if (arg0->ext.main_57.staggered != 0)
        goto flash;
stagger:
    arg0->unk5 = 0xA;
    arg0->unk6 = 0;
    return;

flash:
    arg0->collision_data = D_801060F0;
    arg0->ext.main_57.flash_timer = 0x40;
    arg0->ext.main_57.flashing = 1;

update:
    func_8002D9BC(arg0);
    update_on_screen(BASE_OBJECT(arg0), 0x60, 0x60);
}
#endif

void frost_walrus_reset(struct MainObj* self)
{
    self->unk5 = 3;
    self->unk6 = 0;
}

void frost_walrus_death(struct BarObj* self)
{
    frost_walrus_death_funcs[self->unk5](self);
}

// frost_walrus_death_start
void func_80072628(struct MainObj* self)
{
    g_Player.stun_timer = 0;
    player_start_script_action(0x14, g_Player.unk15);

    self->unk5 = 1;
    self->unk42 = self->unk42 & 0x7FFF;

    if (self->ext.main_57.tusks_broken) {
        set_animation(self, 0x1C);
    } else {
        set_animation(self, 0x1B);
    }

    self->unk7C = 0x7F;
    self->unk7E = 0x19;
    self->invincibility_timer = 0x19;

#ifndef VERSION_DEMO
    frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x38));
#endif
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
}

void frost_walrus_death_explode(struct MainObj* self)
{
    struct EffectObj* effect;

    if (--self->unk7C == 0) {
        self->unk5 = 2;
        effect = find_free_effect_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x1A;
            effect->x_pos.i.hi = self->x_pos.i.hi;
            effect->y_pos.i.hi = self->y_pos.i.hi;
            self->ext.main_57.effect = effect;
        }
    }
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
    if (self->unk7E-- == 0) {
        self->unk42 ^= 0x8000;
        if ((self->invincibility_timer -= 5) > 0x19) {
            self->invincibility_timer = 0;
        }
        self->unk7E = self->invincibility_timer > 5 ? self->invincibility_timer : 5;
    }
}

void frost_walrus_death_finish(struct MainObj* self)
{
    struct EffectObj* effect;

    self->on_screen = 0;
    effect = self->ext.main_57.effect;
    if (effect->active != 0) {
        if (effect->unk7 == 0) {
            if (self->unk7E-- == 0) {
                self->unk42 ^= 0x8000;
                self->unk7E = 5;
            }
            update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
        }
    } else {
        self->ext.raw[0] = 0;
        self->ext.raw[1] = 0;
        self->ext.raw[2] = 0;
        self->ext.raw[3] = 0;
        self->ext.raw[4] = 0;
        self->ext.raw[5] = 0;
        engine_obj.enable_boss = 0;
        engine_obj.boss_ptr = NULL;
        if (DEMO_ALT(engine_obj.stage != 0xC, 1)) {
            engine_obj.unkF = 0x10;
        } else {
            engine_obj.unkF = -0x80;
            engine_obj.character_state.bytes[engine_obj.checkpoint + 6] = 1;
            engine_obj.checkpoint += 9;
        }
        ZeroObjectState(OBJECT_HEADER(self));
    }
}

void frost_walrus_intro(struct MainObj* self)
{
    frost_walrus_intro_funcs[self->unk6](self);
}

void frost_walrus_intro_walk(struct MainObj* self)
{
    self->unk6++;
    self->x_speed = (self->unk15 != 0) ? FIXED(0.75) : FIXED(-0.75);
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    engine_obj.enable_boss = 1;
    set_animation(self, 0x26);
}

void frost_walrus_intro_approach(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    move_object(MOVING_OBJECT(self));
    if (self->animation_step.fields.event == 1) {
        start_screen_shake_y(0x18, 2, 1);
        func_8001540C(2, SATURN_SOUND(0x91, 0x61), self);
    }

    if (ABS(self->x_pos.i.hi, g_Player.x_pos.i.hi) <= 0xC0) {
        self->x_speed = 0;
        set_animation(self, 1);
        self->unk6++;
    }
}

void frost_walrus_intro_roar(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 3) {
        func_8001540C(2, SATURN_SOUND(0x92, 0x62), self);
    }
    if (self->animation_step.fields.relative_step == 0) {
        set_animation(self, 0x4);
        self->unk7C = 0x50;
        self->unk6++;
    }
}

void frost_walrus_intro_burst(struct MainObj* self)
{
    struct VisualObj* visual;
    u8 i;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 1) {
        for (i = 0; i < 20; i++) {
            visual = find_free_visual_obj();
            if (visual != NULL) {
                visual->active = 0x41;
                visual->id = 0x18;
                visual->unk2 = frost_walrus_burst_subtypes[i];
                visual->x_pos.i.hi = self->x_pos.i.hi + frost_walrus_burst_offsets[i][0];
                visual->y_pos.i.hi = self->y_pos.i.hi + frost_walrus_burst_offsets[i][1];
                visual->unk50 = PLAYER_OBJECT(self);
            }
        }
        func_8001540C(2, SATURN_SOUND(0x94, 0x64), self);
    }
    if (--self->unk7C == 0) {
        set_animation(self, 0x1A);
#ifdef VERSION_DEMO
        DEMO_START_DIALOGUE(9, 0xFF);
#else
        if (engine_obj.stage == 2) {
            func_8002217C(9, 0xFF, (u8)engine_obj.character_state.bytes[8]);
            engine_obj.character_state.bytes[8] = 1;
        }
#endif
        self->unk6++;
    }
}

void frost_walrus_intro_start_health_bar(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (abc_object.unkC == 0) {
        self->unk7E = 3;
        self->unk6++;
#ifndef VERSION_DEMO
        play_boss_voice(1);
#endif
    }
}

void frost_walrus_intro_fill_health(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
#ifndef VERSION_DEMO
    if (update_boss_music_delay() != 0) {
        return;
    }
#endif
    if (--self->unk7E == 0) {
        func_8001540C(0, DEMO_ALT(SATURN_SOUND(0xE, 0x14), SATURN_SOUND(0xF, 0x14)), NULL);
        self->unk7E = 3;
    }
    if (++self->hp == 0x30) {
        frost_walrus_choose_script(self);
        self->unk5 = 3;
        self->unk6 = 0;
        self->unk7E = 0;
        player_end_script_action();
    }
}

void frost_walrus_think(struct MainObj* self)
{
    frost_walrus_think_funcs[self->unk6](self);
    frost_walrus_face_player(self);
}

void frost_walrus_think_next(struct MainObj* self)
{
    u8 value;

    if (*self->ext.main_57.script == 0xFF) {
        frost_walrus_choose_script(self);
    }

    value = *self->ext.main_57.script;
    if ((value & 0xFF) == 3) {
        set_animation(self, 0x1A);
        self->unk6++;
        self->unk7C = 0x1E;
    } else {
        self->unk5 = value;
        self->unk6 = 0;
    }

    self->ext.main_57.script++;
}

void frost_walrus_think_pause(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C <= 0) {
        self->unk6 = 0;
    }
}

void frost_walrus_charge(struct MainObj* self)
{
    frost_walrus_charge_funcs[self->unk6](self);
}

void frost_walrus_charge_start(struct MainObj* self)
{
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    self->unk6++;
    if (self->ext.main_57.tusks_broken != 0) {
        set_animation(self, 0x17);
        self->x_speed = self->unk15 != 0 ? 0x18000 : -0x18000;
        self->hurt_box = (u8*)&frost_walrus_charge_hurt_box;
        self->attack_box = (u8*)&frost_walrus_charge_attack_box;
        func_8001540C(2, SATURN_SOUND(0x93, 0x63), self);
        self->unk6 = 3;
        return;
    }
    self->hurt_box = (u8*)&frost_walrus_hurt_box;
    self->attack_box = (u8*)&frost_walrus_attack_box;
    set_animation(self, 1);
}

void frost_walrus_charge_windup(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 3) {
        func_8001540C(2, SATURN_SOUND(0x92, 0x62), self);
    }
    if (self->animation_step.fields.event == 2) {
        set_animation(self, 2);
        self->unk6++;
    }
}

void frost_walrus_charge_run(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 1) {
        self->x_speed = self->unk15 != 0 ? FIXED(3) : FIXED(-3);
        self->hurt_box = (const u8*)&frost_walrus_charge_hurt_box;
        self->attack_box = (const u8*)&frost_walrus_charge_attack_box;
        func_8001540C(2, SATURN_SOUND(0x93, 0x63), self);
        self->unk6++;
    }
}

void frost_walrus_charge_slide(struct MainObj* self)
{
    u8 mask;
    animate_object(ANIMATED_OBJECT(self));
    move_object(MOVING_OBJECT(self));
    mask = self->unk15 != 0 ? 1 : 2;
    if (self->collision_flags & mask) {
        frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x39));
        start_screen_shake_x(0x1E, 4, 1);
        func_8001540C(2, SATURN_SOUND(0x90, 0x60), self);
        self->unk7C = 0x28;
        self->unk6++;
    }
}

void frost_walrus_charge_recover(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C <= 0) {
        self->hurt_box = (const u8*)&frost_walrus_hurt_box;
        self->attack_box = (const u8*)&frost_walrus_attack_box;
        frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x38));
        set_animation(self, 3);
        self->unk6++;
    }
}

void frost_walrus_charge_finish(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        if (self->ext.main_57.tusks_broken == 0) {
            set_animation(self, 0);
        }
        frost_walrus_face_player(self);
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_leap(struct MainObj* self)
{
    frost_walrus_leap_funcs[self->unk6](self);
}

void frost_walrus_leap_start(struct MainObj* self)
{
    s32 x_vel = FIXED(-3);

    if (self->unk15 != 0) {
        x_vel = FIXED(3);
    }
    self->x_speed = x_vel;
    self->y_speed = FIXED(6.5);
    self->x_accel = 0;
    self->gravity = FIXED(0.2578125);
    self->hurt_box = (const u8*)&frost_walrus_hurt_box;
    self->attack_box = (const u8*)&frost_walrus_attack_box;
    set_animation(self, 1);
    self->ext.main_57.leap_grounded = 0;
    self->unk6++;
}

void frost_walrus_leap_windup(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 3) {
        func_8001540C(2, SATURN_SOUND(0x92, 0x62), self);
    }
    if (self->animation_step.fields.relative_step == 0) {
        set_animation(self, 2);
        self->unk6++;
    }
}

void frost_walrus_leap_jump(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 2) {
        self->hurt_box = (const u8*)&frost_walrus_charge_hurt_box;
        self->attack_box = (const u8*)&frost_walrus_charge_attack_box;
        if (self->collision_flags & 8) {
            self->ext.main_57.leap_grounded = 1;
            self->air_state = 1;
        }
        self->unk6++;
    }
}

void frost_walrus_leap_air(struct MainObj* self)
{
    u8 side_mask;

    animate_object(ANIMATED_OBJECT(self));
    move_with_gravity(ANIMATED_OBJECT(self));
    if (self->air_state == 1) {
        if (self->y_speed < 0) {
            self->air_state = -1;
        }
    }
    if (self->air_state == -1) {
        if (self->collision_flags & 8) {
            func_8001540C(2, SATURN_SOUND(0x90, 0x60), self);
            func_8001540C(2, SATURN_SOUND(0x93, 0x63), self);
            start_screen_shake_y(0x18, 3, 1);
            self->air_state = 0;
        }
    }
    if (self->air_state == 0) {
        side_mask = self->unk15 != 0 ? 1 : 2;
        if (self->collision_flags & side_mask) {
            frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x39));
            func_8001540C(2, SATURN_SOUND(0x90, 0x60), self);
            start_screen_shake_x(0x1E, 4, 1);
            self->unk7C = 0x28;
            self->unk6++;
        }
    }
}

void frost_walrus_leap_recover(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C <= 0) {
        self->hurt_box = (const u8*)&frost_walrus_hurt_box;
        self->attack_box = (const u8*)&frost_walrus_attack_box;
        frost_walrus_set_floor_tiles(TILE_ATTR_VALUE(0x38));
        set_animation(self, 3);
        self->unk6++;
    }
}

void frost_walrus_leap_finish(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        set_animation(self, 0);
        frost_walrus_face_player(self);
        self->unk5 = 3;
        self->unk6 = 0;
        self->ext.main_57.leap_grounded = 0;
    }
}

void frost_walrus_walk(struct MainObj* self)
{
    frost_walrus_walk_funcs[self->unk6](self);
}

void frost_walrus_walk_start(struct MainObj* self)
{
    self->unk6++;
    self->x_speed = self->unk15 != 0 ? FIXED(0.75) : FIXED(-0.75);
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    set_animation(self, 6);
    self->hurt_box = (const u8*)&frost_walrus_hurt_box;
    self->attack_box = (const u8*)&frost_walrus_attack_box;
    self->unk7C = 0x80;
}

void frost_walrus_walk_stomp(struct MainObj* self)
{

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 1) {
        func_8001540C(2, SATURN_SOUND(0x92, 0x62), self);
        start_screen_shake_y(0x18, 3, 1);
    }
    if (self->animation_step.fields.event != 2) {
        move_object(MOVING_OBJECT(self));
    }
    if (--self->unk7C <= 0) {
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_shards(struct MainObj* self)
{
    frost_walrus_shards_funcs[self->unk6](self);
}

void frost_walrus_shards_start(struct MainObj* self)
{
    set_animation(self, 7);
    self->hurt_box = (const u8*)&frost_walrus_hurt_box;
    self->attack_box = (const u8*)&frost_walrus_attack_box;
    self->unk6++;
}

void frost_walrus_shards_count(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        self->ext.main_57.leap_grounded = 0;
        if (self->hp >= 0x18) {
            self->ext.main_57.shard_count = 4;
        } else {
            self->ext.main_57.shard_count = 8;
        }
        self->unk7C = 0;
        self->unk6++;
    }
}

void frost_walrus_shards_fire(struct MainObj* self)
{
    u8 i;
    struct ShotObj* shot;

    for (i = 0; i < 2; i++) {
        shot = find_free_shot_obj();
        if (shot != NULL) {
            shot->active = 0x41;
            shot->id = 0x23;
            shot->unk2 = self->unk7C + i;
            shot->unk7C = WEAPON_OBJECT(self);
            shot->unk7 = self->ext.main_57.shard_count;
            self->ext.main_57.shot = shot;
        }
    }

    self->unk7C += 2;
    self->unk7E = 0x20;
    self->unk6++;
}

void frost_walrus_shards_repeat(struct MainObj* self)
{
    if (self->unk7E != 0) {
        self->unk7E--;
        return;
    }
    if (self->unk7C == self->ext.main_57.shard_count) {
        set_animation(self, 1);
        self->unk7C = 0;
        self->unk6++;
    } else {
        self->unk6--;
    }
}

void frost_walrus_shards_finish(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 3) {
        func_8001540C(2, SATURN_SOUND(0x92, 0x62), self);
    }
    if (self->animation_step.fields.event == 2) {
        set_animation(self, 0x1A);
        self->unk7C = 0x40;
        self->unk6++;
    }
}

void frost_walrus_shards_wait(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_breath(struct MainObj* self)
{
    frost_walrus_breath_funcs[self->unk6](self);
}

void frost_walrus_breath_start(struct MainObj* self)
{
    set_animation(self, 4);
    self->hurt_box = (const u8*)&frost_walrus_hurt_box;
    self->attack_box = (const u8*)&frost_walrus_attack_box;
    self->unk7C = 0x80;
    self->unk7E = 0x18;
    self->unk6++;
}

void frost_walrus_breath_blow(struct MainObj* self)
{
    struct VisualObj* vobj;
    struct ShotObj* sobj;

    animate_object(ANIMATED_OBJECT(self));

    if (--self->unk7E == 0) {
        func_8001540C(2, SATURN_SOUND(0x94, 0x64), self);
        self->unk7E = 0x18;
    }

    if (--self->unk7C == 0) {
        self->unk7C = 0x30;
        self->unk6++;
    }

    if (self->animation_step.fields.event == 2) {
        vobj = find_free_visual_obj();
        if (vobj != NULL) {
            vobj->active = 0x41;
            vobj->id = 0x18;
            vobj->unk2 = 0x10;
            vobj->unk15 = self->unk15;
            vobj->unk50 = self;
            vobj->x_pos.i.hi = self->x_pos.i.hi + (self->unk15 ? 0x15 : -0x15);
            vobj->y_pos.i.hi = self->y_pos.i.hi;
        }
    }

    if (self->unk7C == 0x40) {
        sobj = find_free_shot_obj();
        if (sobj != NULL) {
            sobj->active = 0x41;
            sobj->id = 0x23;
            sobj->unk2 = 0x10;
            sobj->unk7C = self;
            self->ext.main_57.shot = sobj;
        }
    }
}

void frost_walrus_breath_wait(struct MainObj* self)
{
    if (--self->unk7C == 0) {
        set_animation(self, 1);
        self->unk6++;
    }
}

void frost_walrus_breath_launch(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 1) {
        self->ext.main_57.shot->unk8C.word = 1;
        spawn_debris(0xA, frost_walrus_breath_debris, self->ext.main_57.shot);
    }
    if (self->animation_step.fields.event == 2) {
        set_animation(self, 0);
        self->unk7C = 0x20;
        self->unk6++;
    }
}

void frost_walrus_breath_finish(struct MainObj* self)
{
    if (--self->unk7C == 0) {
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_blizzard(struct MainObj* self)
{
    frost_walrus_blizzard_funcs[self->unk6](self);
}

void frost_walrus_blizzard_start(struct MainObj* self)
{
    set_animation(self, 0x16);
    self->hurt_box = (const u8*)&frost_walrus_hurt_box;
    self->attack_box = (const u8*)&frost_walrus_attack_box;
    self->unk7C = 0x100;
    self->unk7E = 0x18;
    self->unk6++;
}

void frost_walrus_blizzard_blow(struct MainObj* self)
{
    struct VisualObj* vobj;
    struct ShotObj* sobj;

    animate_object(ANIMATED_OBJECT(self));

    if (--self->unk7E == 0) {
        func_8001540C(2, SATURN_SOUND(0x94, 0x64), self);
        self->unk7E = 0x18;
    }

    if (--self->unk7C == 0) {
#ifdef VERSION_DEMO
        set_animation(self, 0x1A);
#else
        set_animation(self, 0x16);
#endif
        self->unk7C = 0x80;
        self->unk6++;
    }

    if (self->animation_step.fields.event == 2) {
        vobj = find_free_visual_obj();
        if (vobj != NULL) {
            vobj->active = 0x41;
            vobj->id = 0x18;
            vobj->unk2 = 0x30;
            vobj->unk15 = self->unk15;
            vobj->unk50 = self;
            vobj->x_pos.i.hi = self->x_pos.i.hi + (self->unk15 ? 0x15 : -0x15);
            vobj->y_pos.i.hi = self->y_pos.i.hi;
        }
    }

    if (self->unk7C == 0x40) {
        sobj = find_free_shot_obj();
        if (sobj != NULL) {
            sobj->active = 0x41;
            sobj->id = 0x23;
            sobj->unk2 = 0x20;
            sobj->unk7C = self;
            self->ext.main_57.shot = sobj;
        }
    }
}

#ifdef VERSION_DEMO
void func_8007CF68_demo(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        self->unk7C = 0x60;
        self->unk6++;
    }
}
#endif

#ifndef VERSION_DEMO
void frost_walrus_blizzard_wait(struct MainObj* self)
{
    if (--self->unk7C == 0) {
        self->unk7C = 0x60;
        self->unk6++;
    }
}
#endif

void frost_walrus_blizzard_finish(struct MainObj* self)
{
    if (--self->unk7C == 0) {
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_blizzard_idle(struct MainObj* self)
{
}

void frost_walrus_stagger(struct MainObj* self)
{
    frost_walrus_stagger_funcs[self->unk6](self);
}

// frost_walrus_stagger_start
void func_80073E80(struct MainObj* arg0)
{
    struct VisualObj* visual;
    u8 i;

    arg0->ext.main_57.staggered = 1;
    for (i = 0; i < 4; i++) {
        visual = find_free_visual_obj();
        if (visual == NULL)
            continue;
        visual->active = 0x41;
        visual->id = 0x18;
        visual->unk2 = i + 0x40;
        visual->unk15 = arg0->unk15;
        visual->unk50 = (struct PlayerObj*)arg0;
    }
    set_animation(arg0, 0x12);
    func_8001540C(2, SATURN_SOUND(0x99, 0x69), arg0);
    if (arg0->x_pos.i.hi < g_Player.x_pos.i.hi)
        arg0->x_speed = -0x20000;
    else
        arg0->x_speed = 0x20000;
    arg0->y_speed = 0x38000;
    arg0->x_accel = 0;
    arg0->gravity = 0x4200;
    arg0->air_state = 1;
    arg0->ext.main_57.flash_timer = 0xC8;
    arg0->ext.main_57.flashing = 1;
    arg0->collision_data = D_801060F0;
    arg0->unk6++;
}

void frost_walrus_stagger_fall(struct MainObj* self)
{
    struct VisualObj* visual;

    move_with_gravity(ANIMATED_OBJECT(self));
    if (self->y_speed < 0) {
        self->air_state = -1;
    }
    if ((self->air_state == -1) && (self->collision_flags & 8)) {
        set_animation(self, 0x14);
        if (self->ext.main_57.tusks_broken == 0) {
            visual = find_free_visual_obj();
            if (visual != 0) {
                visual->active = 0x41;
                visual->id = 0x18;
                visual->unk2 = 0x50;
                visual->unk15 = self->unk15;
                visual->unk50 = PLAYER_OBJECT(self);
                self->ext.main_57.tusks_broken = 1;
            }
        }
        self->air_state = 0;
        start_screen_shake_y(0x10, 3, 1);
        self->unk6++;
    }
}

void frost_walrus_stagger_slide(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    move_object(MOVING_OBJECT(self));
    if (self->collision_flags & 3) {
        start_screen_shake_x(0x10, 3, 1);
        self->unk7C = 0x20;
        self->unk6++;
    }
}

void frost_walrus_stagger_recover(struct MainObj* self)
{
    if (--self->unk7C != 0) {
        animate_object(ANIMATED_OBJECT(self));
        return;
    }
    if (self->hp >= 0x18) {
        self->ext.main_57.script = frost_walrus_script_recover_high;
    } else {
        self->ext.main_57.script = frost_walrus_script_recover_low;
    }
    self->unk5 = 3;
    self->unk6 = 0;
    self->ext.main_57.flashing = 0;
    self->ext.main_57.flash_timer = 1;
}

void frost_walrus_regrow(struct MainObj* self)
{
    frost_walrus_regrow_funcs[self->unk6](self);
}

void frost_walrus_regrow_start(struct MainObj* self)
{
    struct VisualObj* visual;

#ifdef VERSION_DEMO
    self->ext.main_57.flashing = 1;
    self->ext.main_57.flash_timer = 200;
#endif
    self->collision_data = (const u16*)D_801060F0;
    visual = find_free_visual_obj();
    if (visual != NULL) {
        visual->active = 0x41;
        visual->id = 0x18;
        visual->unk2 = 0x20;
        visual->unk15 = self->unk15;
        visual->unk50 = PLAYER_OBJECT(self);
        visual->x_pos.i.hi = self->x_pos.i.hi;
        visual->y_pos.i.hi = self->y_pos.i.hi;
        set_animation(self, 0x19);
        self->unk6++;
    }
}

void frost_walrus_regrow_finish(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
#ifdef VERSION_DEMO
        self->ext.main_57.flash_timer = 1;
        self->ext.main_57.flashing = 0;
#else
        self->collision_data = (const u16*)D_80107A78;
        self->ext.main_57.flash_timer = 0;
#endif
        self->ext.main_57.tusks_broken = 0;
        self->ext.main_57.staggered = 0;
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void frost_walrus_face_player(struct MainObj* self)
{
    if (self->x_pos.val > g_Player.x_pos.val) {
        self->unk15 = 0;
    } else {
        self->unk15 = PLAYER_FACING_RIGHT;
    }
}

void frost_walrus_choose_script(struct MainObj* self)
{
    u8 index;
    u8** choices;
    u8 i;
    u8 rnd;

    index = (self->hp - 1) / 16;
    choices = frost_walrus_scripts[index];
    rnd = get_random();
    rnd &= 0xF;
    i = 0;
    while (i < 4) {
        if (rnd < frost_walrus_script_weights[index][i]) {
            self->ext.main_57.script = choices[i];
            return;
        }
        i++;
    }
}

void frost_walrus_set_floor_tiles(s32 self)
{
    u16* list;

#ifdef VERSION_DEMO
    s32 i;

    list = frost_walrus_floor_tiles;
    for (i = 0; list[i] != 0; i++) {
#ifdef MMX4_SATURN
        SATURN_TILE_ATTRS[list[i]] = (SATURN_TILE_ATTRS[list[i]] & 0xFFFFFF) | self;
#else
        SP_BG_TILE_ATTRS[list[i]] &= ~0xFF;
        SP_BG_TILE_ATTRS[list[i]] |= self;
#endif
    }
#else
    list = engine_obj.stage == 0xC ? frost_walrus_floor_tiles_rush : frost_walrus_floor_tiles;
    while (*list != 0) {
#ifdef MMX4_SATURN
        SATURN_TILE_ATTRS[*list] = (SATURN_TILE_ATTRS[*list] & 0xFFFFFF) | self;
#else
        SP_BG_TILE_ATTRS[*list] &= ~0xFF;
        SP_BG_TILE_ATTRS[*list] |= self;
#endif
        list++;
    }
#endif
}

#ifdef VERSION_DEMO
u8 frost_walrus_script_2_0[4] = { 3, 6, 4, 0xFF };

u8 frost_walrus_script_2_1[4] = { 3, 6, 5, 0xFF };

u8 frost_walrus_script_1_0[4] = { 6, 4, 7, 0xFF };

u8 frost_walrus_script_1_1[4] = { 6, 5, 7, 0xFF };

u8 frost_walrus_script_0_0[8] = { 6, 8, 8, 5, 0xFF, 0, 0, 0 };

u8 frost_walrus_script_0_1[4] = { 6, 8, 4, 0xFF };

u8 frost_walrus_script_0_2[4] = { 6, 7, 4, 0xFF };

u8 frost_walrus_script_0_3[8] = { 6, 7, 7, 5, 0xFF, 0, 0, 0 };

u8 frost_walrus_script_recover_high[4] = { 4, 11, 0xFF, 0 };

u8 frost_walrus_script_recover_low[4] = { 9, 11, 0xFF, 0 };

u8* frost_walrus_script_table_2[4] = { frost_walrus_script_2_0, frost_walrus_script_2_0, frost_walrus_script_2_1, frost_walrus_script_2_1 };

u8* frost_walrus_script_table_1[4] = { frost_walrus_script_1_0, frost_walrus_script_1_0, frost_walrus_script_1_1, frost_walrus_script_1_1 };

u8* frost_walrus_script_table_0[4] = { frost_walrus_script_0_0, frost_walrus_script_0_1, frost_walrus_script_0_2, frost_walrus_script_0_3 };

u8** frost_walrus_scripts[3] = { frost_walrus_script_table_0, frost_walrus_script_table_1, frost_walrus_script_table_2 };

u8 frost_walrus_script_weights[3][4] = {
    { 2, 10, 14, 0x10 },
    { 5, 7, 12, 0x10 },
    { 5, 7, 12, 0x10 },
};

union AnimationStep frost_walrus_anim_0[1] = { { 1, 0, 0, 0x00 } };

union AnimationStep frost_walrus_anim_1[26] = { { 2, 0, 1, 0x00 }, { 2, 0, 1, 0x01 }, { 2, 0, 1, 0x15 }, { 10, 0, 1, 0x16 }, { 2, 0, 1, 0x15 }, { 1, 0, 1, 0x00 }, { 1, 1, 1, 0x00 }, { 1, 3, 1, 0x17 }, { 1, 0, 1, 0x17 }, { 2, 0, 1, 0x18 }, { 2, 0, 1, 0x17 }, { 2, 0, 1, 0x18 }, { 8, 0, 1, 0x17 }, { 1, 0, 1, 0x00 }, { 1, 2, 1, 0x00 }, { 2, 0, 1, 0x01 }, { 2, 0, 1, 0x15 }, { 10, 0, 1, 0x16 }, { 2, 0, 1, 0x15 }, { 2, 0, 1, 0x00 }, { 1, 3, 1, 0x17 }, { 1, 0, 1, 0x17 }, { 2, 0, 1, 0x18 }, { 2, 0, 1, 0x17 }, { 2, 0, 1, 0x18 }, { 8, 0, 0, 0x17 } };

u8 frost_walrus_anim_2[44] = { 2, 0, 1, 0, 2, 0, 1, 1, 2, 0, 1, 0x15, 0x10, 0, 1, 0x16, 2, 0, 1, 0x15, 1, 1, 1, 4, 3, 0, 1, 4, 4, 0, 1, 5, 1, 2, 1, 6, 7, 0, 1, 6, 2, 0, 0xFF, 7 };

union AnimationStep frost_walrus_anim_3[3] = { { 2, 0, 1, 0x05 }, { 2, 0, 1, 0x04 }, { 2, 0, 0, 0x00 } };

struct Unk_unk68 frost_walrus_anim_4[9] = { { 2, 0, 1, 0 }, { 2, 0, 1, 1 }, { 2, 0, 1, 2 }, { 18, 0, 1, 3 }, { 1, 0, 1, 2 }, { 1, 1, 1, 2 }, { 1, 2, 1, 25 }, { 1, 0, 1, 25 }, { 2, 0, 254, 26 } };

union AnimationStep frost_walrus_anim_5[4] = { { 2, 0, 1, 0x04 }, { 6, 0, 1, 0x05 }, { 2, 0, 1, 0x04 }, { 2, 0, 0, 0x00 } };

struct Unk_unk68 frost_walrus_anim_6[28] = { { 3, 0, 1, 62 }, { 3, 0, 1, 63 }, { 12, 0, 1, 64 }, { 3, 0, 1, 65 }, { 2, 0, 1, 66 }, { 2, 0, 1, 67 }, { 2, 0, 1, 66 }, { 2, 0, 1, 67 }, { 2, 0, 1, 66 }, { 2, 0, 1, 67 }, { 2, 0, 1, 66 }, { 1, 1, 1, 67 }, { 29, 2, 1, 67 }, { 3, 0, 1, 66 }, { 3, 0, 1, 68 }, { 3, 0, 1, 69 }, { 12, 0, 1, 70 }, { 3, 0, 1, 71 }, { 2, 0, 1, 60 }, { 2, 0, 1, 61 }, { 2, 0, 1, 60 }, { 2, 0, 1, 61 }, { 2, 0, 1, 60 }, { 2, 0, 1, 61 }, { 2, 0, 1, 60 }, { 1, 1, 1, 61 }, { 29, 2, 1, 61 }, { 3, 0, 229, 60 } };

union AnimationStep frost_walrus_anim_7[3] = { { 2, 0, 1, 0x00 }, { 2, 0, 1, 0x01 }, { 2, 0, 0, 0x34 } };

union AnimationStep frost_walrus_anim_8[4] = { { 2, 0, 1, 0x2F }, { 2, 0, 1, 0x2E }, { 12, 0, 1, 0x2D }, { 2, 0, 0, 0x2C } };

union AnimationStep frost_walrus_anim_9[7] = { { 2, 0, 1, 0x33 }, { 2, 0, 1, 0x32 }, { 2, 0, 1, 0x31 }, { 2, 0, 1, 0x2F }, { 2, 0, 1, 0x2E }, { 12, 0, 1, 0x2D }, { 2, 0, 0, 0x2C } };

union AnimationStep frost_walrus_anim_10[1] = { { 1, 0, 0, 0x35 } };

union AnimationStep frost_walrus_anim_11[7] = { { 1, 0, 1, 0x36 }, { 1, 0, 1, 0x37 }, { 1, 0, 1, 0x36 }, { 1, 0, 1, 0x37 }, { 1, 0, 1, 0x36 }, { 1, 0, 1, 0x37 }, { 1, 0, 0, 0x36 } };

union AnimationStep frost_walrus_anim_12[1] = { { 1, 0, 0, 0x38 } };

union AnimationStep frost_walrus_anim_13[1] = { { 1, 0, 0, 0x39 } };

union AnimationStep frost_walrus_anim_14[1] = { { 1, 0, 0, 0x3A } };

union AnimationStep frost_walrus_anim_15[1] = { { 1, 0, 0, 0x3B } };

union AnimationStep frost_walrus_anim_16[8] = { { 2, 0, 1, 0x20 }, { 2, 0, 1, 0x1F }, { 2, 0, 1, 0x1E }, { 2, 0, 1, 0x1D }, { 30, 0, 1, 0x33 }, { 2, 0, 1, 0x6A }, { 2, 0, 1, 0x6A }, { 2, 0, 0, 0x6A } };

union AnimationStep frost_walrus_anim_17[8] = { { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 30, 0, 1, 0x03 }, { 2, 0, 1, 0x02 }, { 2, 0, 1, 0x01 }, { 2, 0, 0, 0x00 } };

union AnimationStep frost_walrus_anim_18[1] = { { 1, 0, 0, 0x08 } };

struct Unk_unk68 frost_walrus_anim_19[7] = { { 3, 0, 1, 72 }, { 3, 0, 1, 73 }, { 3, 0, 1, 74 }, { 3, 0, 1, 75 }, { 3, 0, 1, 76 }, { 3, 0, 1, 77 }, { 3, 0, 250, 78 } };

u8 frost_walrus_anim_20[8] = { 2, 0, 1, 0x21, 2, 0, 0xFF, 0x22 };

union AnimationStep frost_walrus_anim_21[9] = { { 2, 0, 1, 0x23 }, { 2, 0, 1, 0x24 }, { 2, 0, 1, 0x25 }, { 2, 0, 1, 0x26 }, { 2, 0, 1, 0x27 }, { 2, 0, 1, 0x28 }, { 2, 0, 1, 0x29 }, { 2, 0, 1, 0x2A }, { 2, 0, 0, 0x2B } };

struct Unk_unk68 frost_walrus_anim_22[8] = { { 2, 0, 1, 20 }, { 2, 0, 1, 27 }, { 18, 0, 1, 28 }, { 1, 0, 1, 27 }, { 1, 1, 1, 27 }, { 1, 2, 1, 107 }, { 1, 0, 1, 107 }, { 2, 0, 254, 108 } };

u8 frost_walrus_anim_23[12] = { 2, 0, 1, 0x14, 2, 0, 1, 10, 2, 0, 0xFF, 11 };

union AnimationStep frost_walrus_anim_24[10] = { { 2, 0, 1, 0x6A }, { 2, 0, 1, 0x6A }, { 2, 0, 1, 0x20 }, { 2, 0, 1, 0x1F }, { 2, 0, 1, 0x1E }, { 2, 0, 1, 0x1D }, { 30, 0, 1, 0x6A }, { 2, 0, 1, 0x6A }, { 2, 0, 1, 0x6A }, { 2, 0, 0, 0x6A } };

union AnimationStep frost_walrus_anim_25[10] = { { 2, 0, 1, 0x14 }, { 2, 0, 1, 0x1B }, { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 2, 0, 1, 0x1C }, { 30, 0, 1, 0x03 }, { 2, 0, 1, 0x02 }, { 2, 0, 1, 0x01 }, { 2, 0, 0, 0x00 } };

struct Unk_unk68 frost_walrus_anim_26[6] = { { 5, 0, 1, 0 }, { 5, 0, 1, 1 }, { 5, 0, 1, 0 }, { 5, 0, 1, 4 }, { 13, 0, 1, 5 }, { 2, 0, 251, 4 } };

union AnimationStep frost_walrus_anim_27[1] = { { 1, 0, 0, 0x09 } };

union AnimationStep frost_walrus_anim_28[1] = { { 1, 0, 0, 0x0C } };

union AnimationStep frost_walrus_anim_29[10] = { { 3, 0, 1, 0x50 }, { 3, 0, 1, 0x51 }, { 3, 0, 1, 0x52 }, { 6, 0, 1, 0x53 }, { 6, 0, 1, 0x54 }, { 6, 0, 1, 0x55 }, { 6, 0, 1, 0x56 }, { 6, 0, 1, 0x57 }, { 6, 0, 1, 0x58 }, { 6, 0, 0, 0x59 } };

union AnimationStep frost_walrus_anim_30[5] = { { 2, 0, 1, 0x61 }, { 2, 0, 1, 0x62 }, { 2, 0, 1, 0x63 }, { 2, 0, 1, 0x64 }, { 2, 1, 0, 0x65 } };

union AnimationStep frost_walrus_anim_31[5] = { { 2, 0, 1, 0x61 }, { 2, 0, 1, 0x62 }, { 2, 0, 1, 0x66 }, { 2, 0, 1, 0x67 }, { 2, 1, 0, 0x68 } };

union AnimationStep frost_walrus_anim_32[1] = { { 1, 0, 0, 0x5A } };

union AnimationStep frost_walrus_anim_33[7] = { { 1, 0, 1, 0x5B }, { 1, 0, 1, 0x5C }, { 1, 0, 1, 0x5B }, { 1, 0, 1, 0x5C }, { 1, 0, 1, 0x5B }, { 1, 0, 1, 0x5C }, { 1, 0, 0, 0x5B } };

union AnimationStep frost_walrus_anim_34[7] = { { 1, 0, 1, 0x5D }, { 1, 0, 1, 0x5E }, { 1, 0, 1, 0x5D }, { 1, 0, 1, 0x5E }, { 1, 0, 1, 0x5D }, { 1, 0, 1, 0x5E }, { 1, 0, 0, 0x5D } };

union AnimationStep frost_walrus_anim_35[1] = { { 1, 0, 0, 0x5F } };

union AnimationStep frost_walrus_anim_36[1] = { { 1, 0, 0, 0x60 } };

u8 frost_walrus_anim_37[8] = { 1, 0, 0, 0x69, 1, 0, 0xFF, 0x6A };

struct Unk_unk68 frost_walrus_anim_38[24] = { { 3, 0, 1, 62 }, { 3, 0, 1, 63 }, { 6, 0, 1, 64 }, { 3, 0, 1, 65 }, { 1, 1, 1, 66 }, { 1, 0, 1, 66 }, { 2, 0, 1, 67 }, { 2, 0, 1, 66 }, { 2, 0, 1, 67 }, { 2, 0, 1, 66 }, { 6, 0, 1, 67 }, { 3, 0, 1, 66 }, { 3, 0, 1, 68 }, { 3, 0, 1, 69 }, { 6, 0, 1, 70 }, { 3, 0, 1, 71 }, { 1, 1, 1, 60 }, { 1, 0, 1, 60 }, { 2, 0, 1, 61 }, { 2, 0, 1, 60 }, { 2, 0, 1, 61 }, { 2, 0, 1, 60 }, { 6, 0, 1, 61 }, { 3, 0, 233, 60 } };

void* frost_walrus_animations[39] = { frost_walrus_anim_0, frost_walrus_anim_1, frost_walrus_anim_2, frost_walrus_anim_3, frost_walrus_anim_4, frost_walrus_anim_5, frost_walrus_anim_6, frost_walrus_anim_7, frost_walrus_anim_8, frost_walrus_anim_9, frost_walrus_anim_10, frost_walrus_anim_11, frost_walrus_anim_12, frost_walrus_anim_13, frost_walrus_anim_14, frost_walrus_anim_15, frost_walrus_anim_16, frost_walrus_anim_17, frost_walrus_anim_18, frost_walrus_anim_19, frost_walrus_anim_20, frost_walrus_anim_21, frost_walrus_anim_22, frost_walrus_anim_23, frost_walrus_anim_24, frost_walrus_anim_25, frost_walrus_anim_26, frost_walrus_anim_27, frost_walrus_anim_28, frost_walrus_anim_29, frost_walrus_anim_30, frost_walrus_anim_31, frost_walrus_anim_32, frost_walrus_anim_33, frost_walrus_anim_34, frost_walrus_anim_35, frost_walrus_anim_36, frost_walrus_anim_37, frost_walrus_anim_38 };

struct Unk_unk68 frost_walrus_terrain_box = { 0, 23, 46, 43 };

struct Unk_unk68 frost_walrus_hurt_box = { -47, -39, 96, 110 };

struct Unk_unk68 frost_walrus_charge_hurt_box = { -67, -4, 136, 75 };

struct Unk_unk68 frost_walrus_attack_box = { -37, -28, 79, 98 };

struct Unk_unk68 frost_walrus_charge_attack_box = { -55, -9, 112, 80 };

s16 frost_walrus_burst_offsets[20][2] = {
    { -78, -6 },
    { -46, 2 },
    { -23, 2 },
    { -46, 13 },
    { -43, 27 },
    { 14, 13 },
    { 17, 24 },
    { 47, -6 },
    { -87, -7 },
    { -64, -7 },
    { -52, -12 },
    { -19, -12 },
    { -52, 10 },
    { -19, 10 },
    { 31, -4 },
    { 57, -4 },
    { 20, 36 },
    { 17, 2 },
    { -49, 2 },
    { -37, 33 },
};

u8 frost_walrus_burst_subtypes[20] = { 0x00, 0x01, 0x01, 0x03, 0x03, 0x02, 0x02, 0x00, 0x00, 0x00, 0x03, 0x02, 0x03, 0x02, 0x00, 0x00, 0x02, 0x02, 0x03, 0x03 };

u8 D_801013B0[10] = { 0x0C, 0x0D, 0x0E, 0x0F, 0x0D, 0x0F, 0x0C, 0x0E, 0x0D, 0x0F };

struct Unk_unk68 frost_walrus_breath_debris[3] = { { 12, 13, 35, 15 }, { 35, 15, 36, 14 }, { 36, 15, 0, 0 } };

u16 frost_walrus_floor_tiles[18] = { 0x387, 0x55B, 0x38C, 0x720, 0x722, 0x724, 0x6BB, 0x3A2, 0x3A6, 0x3AE, 0x3B1, 0x3B9, 0x3C0, 0x388, 0x63A, 0x388, 0, 0 };

void (*frost_walrus_state_funcs[3])(struct MainObj*) = {
    frost_walrus_start,
    func_80072418,
    frost_walrus_death,
};

void (*frost_walrus_start_funcs[2])(struct MainObj*) = {
    frost_walrus_start_warning,
    func_800722A0,
};

void (*frost_walrus_step_funcs[12])() = {
    enemy_hit_reaction,
    frost_walrus_reset,
    frost_walrus_intro,
    frost_walrus_think,
    frost_walrus_charge,
    frost_walrus_leap,
    frost_walrus_walk,
    frost_walrus_shards,
    frost_walrus_breath,
    frost_walrus_blizzard,
    frost_walrus_stagger,
    frost_walrus_regrow,
};

void (*frost_walrus_death_funcs[3])(struct BarObj*) = {
    func_80072628,
    frost_walrus_death_explode,
    frost_walrus_death_finish,
};

void (*frost_walrus_intro_funcs[6])(struct MainObj*) = {
    frost_walrus_intro_walk,
    frost_walrus_intro_approach,
    frost_walrus_intro_roar,
    frost_walrus_intro_burst,
    frost_walrus_intro_start_health_bar,
    frost_walrus_intro_fill_health,
};

void (*frost_walrus_think_funcs[2])(struct MainObj*) = {
    frost_walrus_think_next,
    frost_walrus_think_pause,
};

void (*frost_walrus_charge_funcs[6])(struct MainObj*) = {
    frost_walrus_charge_start,
    frost_walrus_charge_windup,
    frost_walrus_charge_run,
    frost_walrus_charge_slide,
    frost_walrus_charge_recover,
    frost_walrus_charge_finish,
};

void (*frost_walrus_leap_funcs[6])(struct MainObj*) = {
    frost_walrus_leap_start,
    frost_walrus_leap_windup,
    frost_walrus_leap_jump,
    frost_walrus_leap_air,
    frost_walrus_leap_recover,
    frost_walrus_leap_finish,
};

void (*frost_walrus_walk_funcs[2])(struct MainObj*) = {
    frost_walrus_walk_start,
    frost_walrus_walk_stomp,
};

void (*frost_walrus_shards_funcs[6])(struct MainObj*) = {
    frost_walrus_shards_start,
    frost_walrus_shards_count,
    frost_walrus_shards_fire,
    frost_walrus_shards_repeat,
    frost_walrus_shards_finish,
    frost_walrus_shards_wait,
};

void (*frost_walrus_breath_funcs[5])(struct MainObj*) = {
    frost_walrus_breath_start,
    frost_walrus_breath_blow,
    frost_walrus_breath_wait,
    frost_walrus_breath_launch,
    frost_walrus_breath_finish,
};

void (*frost_walrus_blizzard_funcs[5])(struct MainObj*) = {
    frost_walrus_blizzard_start,
    frost_walrus_blizzard_blow,
    func_8007CF68_demo,
    frost_walrus_blizzard_finish,
    frost_walrus_blizzard_idle,
};

void (*frost_walrus_stagger_funcs[4])(struct MainObj*) = {
    func_80073E80,
    frost_walrus_stagger_fall,
    frost_walrus_stagger_slide,
    frost_walrus_stagger_recover,
};

void (*frost_walrus_regrow_funcs[2])(struct MainObj*) = {
    frost_walrus_regrow_start,
    frost_walrus_regrow_finish,
};

#else
u8 frost_walrus_script_2_0[4] = { 3, 6, 4, 255 };

u8 frost_walrus_script_2_1[4] = { 3, 6, 5, 255 };

u8 frost_walrus_script_1_0[4] = { 6, 4, 7, 255 };

u8 frost_walrus_script_1_1[4] = { 6, 5, 7, 255 };

u8 frost_walrus_script_0_0[8] = { 6, 8, 8, 5, 255, 0, 0, 0 };

u8 frost_walrus_script_0_1[4] = { 6, 8, 4, 255 };

u8 frost_walrus_script_0_2[4] = { 6, 7, 4, 255 };

u8 frost_walrus_script_0_3[8] = { 6, 7, 7, 5, 255, 0, 0, 0 };

u8 frost_walrus_script_recover_high[4] = { 4, 11, -1, 0 };

u8 frost_walrus_script_recover_low[4] = { 9, 11, -1, 0 };

u8* frost_walrus_script_table_2[4] = {
    frost_walrus_script_2_0,
    frost_walrus_script_2_0,
    frost_walrus_script_2_1,
    frost_walrus_script_2_1,
};

u8* frost_walrus_script_table_1[4] = {
    frost_walrus_script_1_0,
    frost_walrus_script_1_0,
    frost_walrus_script_1_1,
    frost_walrus_script_1_1,
};

u8* frost_walrus_script_table_0[4] = {
    frost_walrus_script_0_0,
    frost_walrus_script_0_1,
    frost_walrus_script_0_2,
    frost_walrus_script_0_3,
};

u8** frost_walrus_scripts[3] = {
    frost_walrus_script_table_0,
    frost_walrus_script_table_1,
    frost_walrus_script_table_2,
};

u8 frost_walrus_script_weights[3][4] = {
    { 0x02, 0x0A, 0x0E, 0x10 },
    { 0x05, 0x07, 0x0C, 0x10 },
    { 0x05, 0x07, 0x0C, 0x10 },
};

union AnimationStep frost_walrus_anim_0[] = {
    { 1, 0, 0, 0x00 },
};

union AnimationStep frost_walrus_anim_1[] = {
    { 2, 0, 1, 0x00 },
    { 2, 0, 1, 0x01 },
    { 2, 0, 1, 0x15 },
    { 10, 0, 1, 0x16 },
    { 2, 0, 1, 0x15 },
    { 1, 0, 1, 0x00 },
    { 1, 1, 1, 0x00 },
    { 1, 3, 1, 0x17 },
    { 1, 0, 1, 0x17 },
    { 2, 0, 1, 0x18 },
    { 2, 0, 1, 0x17 },
    { 2, 0, 1, 0x18 },
    { 8, 0, 1, 0x17 },
    { 1, 0, 1, 0x00 },
    { 1, 2, 1, 0x00 },
    { 2, 0, 1, 0x01 },
    { 2, 0, 1, 0x15 },
    { 10, 0, 1, 0x16 },
    { 2, 0, 1, 0x15 },
    { 2, 0, 1, 0x00 },
    { 1, 3, 1, 0x17 },
    { 1, 0, 1, 0x17 },
    { 2, 0, 1, 0x18 },
    { 2, 0, 1, 0x17 },
    { 2, 0, 1, 0x18 },
    { 8, 0, 0, 0x17 },
};

u8 frost_walrus_anim_2[44] = { 2, 0, 1, 0, 2, 0, 1, 1, 2, 0, 1, 21, 16, 0, 1, 22, 2, 0, 1, 21, 1, 1, 1, 4, 3, 0, 1, 4, 4, 0, 1, 5, 1, 2, 1, 6, 7, 0, 1, 6, 2, 0, 255, 7 };

union AnimationStep frost_walrus_anim_3[] = {
    { 2, 0, 1, 0x05 },
    { 2, 0, 1, 0x04 },
    { 2, 0, 0, 0x00 },
};

struct Unk_unk68 frost_walrus_anim_4[9] = {
    { 2, 0, 1, 0 },
    { 2, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 18, 0, 1, 3 },
    { 1, 0, 1, 2 },
    { 1, 1, 1, 2 },
    { 1, 2, 1, 25 },
    { 1, 0, 1, 25 },
    { 2, 0, -2, 26 },
};

union AnimationStep frost_walrus_anim_5[] = {
    { 2, 0, 1, 0x04 },
    { 6, 0, 1, 0x05 },
    { 2, 0, 1, 0x04 },
    { 2, 0, 0, 0x00 },
};

struct Unk_unk68 frost_walrus_anim_6[28] = {
    { 3, 0, 1, 62 },
    { 3, 0, 1, 63 },
    { 12, 0, 1, 64 },
    { 3, 0, 1, 65 },
    { 2, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 1, 66 },
    { 1, 1, 1, 67 },
    { 29, 2, 1, 67 },
    { 3, 0, 1, 66 },
    { 3, 0, 1, 68 },
    { 3, 0, 1, 69 },
    { 12, 0, 1, 70 },
    { 3, 0, 1, 71 },
    { 2, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 60 },
    { 1, 1, 1, 61 },
    { 29, 2, 1, 61 },
    { 3, 0, -27, 60 },
};

union AnimationStep frost_walrus_anim_7[] = {
    { 2, 0, 1, 0x00 },
    { 2, 0, 1, 0x01 },
    { 2, 0, 0, 0x34 },
};

union AnimationStep frost_walrus_anim_8[] = {
    { 2, 0, 1, 0x2F },
    { 2, 0, 1, 0x2E },
    { 12, 0, 1, 0x2D },
    { 2, 0, 0, 0x2C },
};

union AnimationStep frost_walrus_anim_9[] = {
    { 2, 0, 1, 0x33 },
    { 2, 0, 1, 0x32 },
    { 2, 0, 1, 0x31 },
    { 2, 0, 1, 0x2F },
    { 2, 0, 1, 0x2E },
    { 12, 0, 1, 0x2D },
    { 2, 0, 0, 0x2C },
};

union AnimationStep frost_walrus_anim_10[] = {
    { 1, 0, 0, 0x35 },
};

union AnimationStep frost_walrus_anim_11[] = {
    { 1, 0, 1, 0x36 },
    { 1, 0, 1, 0x37 },
    { 1, 0, 1, 0x36 },
    { 1, 0, 1, 0x37 },
    { 1, 0, 1, 0x36 },
    { 1, 0, 1, 0x37 },
    { 1, 0, 0, 0x36 },
};

union AnimationStep frost_walrus_anim_12[] = {
    { 1, 0, 0, 0x38 },
};

union AnimationStep frost_walrus_anim_13[] = {
    { 1, 0, 0, 0x39 },
};

union AnimationStep frost_walrus_anim_14[] = {
    { 1, 0, 0, 0x3A },
};

union AnimationStep frost_walrus_anim_15[] = {
    { 1, 0, 0, 0x3B },
};

union AnimationStep frost_walrus_anim_16[] = {
    { 2, 0, 1, 0x20 },
    { 2, 0, 1, 0x1F },
    { 2, 0, 1, 0x1E },
    { 2, 0, 1, 0x1D },
    { 30, 0, 1, 0x33 },
    { 2, 0, 1, 0x6A },
    { 2, 0, 1, 0x6A },
    { 2, 0, 0, 0x6A },
};

union AnimationStep frost_walrus_anim_17[] = {
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 30, 0, 1, 0x03 },
    { 2, 0, 1, 0x02 },
    { 2, 0, 1, 0x01 },
    { 2, 0, 0, 0x00 },
};

union AnimationStep frost_walrus_anim_18[] = {
    { 1, 0, 0, 0x08 },
};

struct Unk_unk68 frost_walrus_anim_19[7] = {
    { 3, 0, 1, 72 },
    { 3, 0, 1, 73 },
    { 3, 0, 1, 74 },
    { 3, 0, 1, 75 },
    { 3, 0, 1, 76 },
    { 3, 0, 1, 77 },
    { 3, 0, -6, 78 },
};

u8 frost_walrus_anim_20[8] = { 2, 0, 1, 33, 2, 0, 255, 34 };

union AnimationStep frost_walrus_anim_21[] = {
    { 2, 0, 1, 0x23 },
    { 2, 0, 1, 0x24 },
    { 2, 0, 1, 0x25 },
    { 2, 0, 1, 0x26 },
    { 2, 0, 1, 0x27 },
    { 2, 0, 1, 0x28 },
    { 2, 0, 1, 0x29 },
    { 2, 0, 1, 0x2A },
    { 2, 0, 0, 0x2B },
};

struct Unk_unk68 frost_walrus_anim_22[8] = {
    { 2, 0, 1, 20 },
    { 2, 0, 1, 27 },
    { 18, 0, 1, 28 },
    { 1, 0, 1, 27 },
    { 1, 1, 1, 27 },
    { 1, 2, 1, 107 },
    { 1, 0, 1, 107 },
    { 2, 0, -2, 108 },
};

u8 frost_walrus_anim_23[12] = { 2, 0, 1, 20, 2, 0, 1, 10, 2, 0, 255, 11 };

union AnimationStep frost_walrus_anim_24[] = {
    { 2, 0, 1, 0x6A },
    { 2, 0, 1, 0x6A },
    { 2, 0, 1, 0x20 },
    { 2, 0, 1, 0x1F },
    { 2, 0, 1, 0x1E },
    { 2, 0, 1, 0x1D },
    { 30, 0, 1, 0x6A },
    { 2, 0, 1, 0x6A },
    { 2, 0, 1, 0x6A },
    { 2, 0, 0, 0x6A },
};

union AnimationStep frost_walrus_anim_25[] = {
    { 2, 0, 1, 0x14 },
    { 2, 0, 1, 0x1B },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1C },
    { 30, 0, 1, 0x03 },
    { 2, 0, 1, 0x02 },
    { 2, 0, 1, 0x01 },
    { 2, 0, 0, 0x00 },
};

struct Unk_unk68 frost_walrus_anim_26[6] = {
    { 5, 0, 1, 0 },
    { 5, 0, 1, 1 },
    { 5, 0, 1, 0 },
    { 5, 0, 1, 4 },
    { 13, 0, 1, 5 },
    { 2, 0, -5, 4 },
};

union AnimationStep frost_walrus_anim_27[] = {
    { 1, 0, 0, 0x09 },
};

union AnimationStep frost_walrus_anim_28[] = {
    { 1, 0, 0, 0x0C },
};

union AnimationStep frost_walrus_anim_29[] = {
    { 3, 0, 1, 0x50 },
    { 3, 0, 1, 0x51 },
    { 3, 0, 1, 0x52 },
    { 6, 0, 1, 0x53 },
    { 6, 0, 1, 0x54 },
    { 6, 0, 1, 0x55 },
    { 6, 0, 1, 0x56 },
    { 6, 0, 1, 0x57 },
    { 6, 0, 1, 0x58 },
    { 6, 0, 0, 0x59 },
};

union AnimationStep frost_walrus_anim_30[] = {
    { 2, 0, 1, 0x61 },
    { 2, 0, 1, 0x62 },
    { 2, 0, 1, 0x63 },
    { 2, 0, 1, 0x64 },
    { 2, 1, 0, 0x65 },
};

union AnimationStep frost_walrus_anim_31[] = {
    { 2, 0, 1, 0x61 },
    { 2, 0, 1, 0x62 },
    { 2, 0, 1, 0x66 },
    { 2, 0, 1, 0x67 },
    { 2, 1, 0, 0x68 },
};

union AnimationStep frost_walrus_anim_32[] = {
    { 1, 0, 0, 0x5A },
};

union AnimationStep frost_walrus_anim_33[] = {
    { 1, 0, 1, 0x5B },
    { 1, 0, 1, 0x5C },
    { 1, 0, 1, 0x5B },
    { 1, 0, 1, 0x5C },
    { 1, 0, 1, 0x5B },
    { 1, 0, 1, 0x5C },
    { 1, 0, 0, 0x5B },
};

union AnimationStep frost_walrus_anim_34[] = {
    { 1, 0, 1, 0x5D },
    { 1, 0, 1, 0x5E },
    { 1, 0, 1, 0x5D },
    { 1, 0, 1, 0x5E },
    { 1, 0, 1, 0x5D },
    { 1, 0, 1, 0x5E },
    { 1, 0, 0, 0x5D },
};

union AnimationStep frost_walrus_anim_35[] = {
    { 1, 0, 0, 0x5F },
};

union AnimationStep frost_walrus_anim_36[] = {
    { 1, 0, 0, 0x60 },
};

u8 frost_walrus_anim_37[8] = { 1, 0, 0, 105, 1, 0, 255, 106 };

struct Unk_unk68 frost_walrus_anim_38[24] = {
    { 3, 0, 1, 62 },
    { 3, 0, 1, 63 },
    { 6, 0, 1, 64 },
    { 3, 0, 1, 65 },
    { 1, 1, 1, 66 },
    { 1, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 1, 66 },
    { 6, 0, 1, 67 },
    { 3, 0, 1, 66 },
    { 3, 0, 1, 68 },
    { 3, 0, 1, 69 },
    { 6, 0, 1, 70 },
    { 3, 0, 1, 71 },
    { 1, 1, 1, 60 },
    { 1, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 60 },
    { 6, 0, 1, 61 },
    { 3, 0, -23, 60 },
};

void* frost_walrus_animations[39] = {
    frost_walrus_anim_0,
    frost_walrus_anim_1,
    frost_walrus_anim_2,
    frost_walrus_anim_3,
    frost_walrus_anim_4,
    frost_walrus_anim_5,
    frost_walrus_anim_6,
    frost_walrus_anim_7,
    frost_walrus_anim_8,
    frost_walrus_anim_9,
    frost_walrus_anim_10,
    frost_walrus_anim_11,
    frost_walrus_anim_12,
    frost_walrus_anim_13,
    frost_walrus_anim_14,
    frost_walrus_anim_15,
    frost_walrus_anim_16,
    frost_walrus_anim_17,
    frost_walrus_anim_18,
    frost_walrus_anim_19,
    frost_walrus_anim_20,
    frost_walrus_anim_21,
    frost_walrus_anim_22,
    frost_walrus_anim_23,
    frost_walrus_anim_24,
    frost_walrus_anim_25,
    frost_walrus_anim_26,
    frost_walrus_anim_27,
    frost_walrus_anim_28,
    frost_walrus_anim_29,
    frost_walrus_anim_30,
    frost_walrus_anim_31,
    frost_walrus_anim_32,
    frost_walrus_anim_33,
    frost_walrus_anim_34,
    frost_walrus_anim_35,
    frost_walrus_anim_36,
    frost_walrus_anim_37,
    frost_walrus_anim_38,
};

struct Unk_unk68 frost_walrus_terrain_box = { 0, 23, 46, 43 };

struct Unk_unk68 frost_walrus_hurt_box = { -47, -39, 96, 110 };

struct Unk_unk68 frost_walrus_charge_hurt_box = { -67, -4, -120, 75 };

struct Unk_unk68 frost_walrus_attack_box = { -37, -28, 79, 98 };

struct Unk_unk68 frost_walrus_charge_attack_box = { -55, -9, 112, 80 };

s16 frost_walrus_burst_offsets[20][2] = {
    { -78, -6 },
    { -46, 2 },
    { -23, 2 },
    { -46, 13 },
    { -43, 27 },
    { 14, 13 },
    { 17, 24 },
    { 47, -6 },
    { -87, -7 },
    { -64, -7 },
    { -52, -12 },
    { -19, -12 },
    { -52, 10 },
    { -19, 10 },
    { 31, -4 },
    { 57, -4 },
    { 20, 36 },
    { 17, 2 },
    { -49, 2 },
    { -37, 33 },
};

u8 frost_walrus_burst_subtypes[20] = { 0x00, 0x01, 0x01, 0x03, 0x03, 0x02, 0x02, 0x00, 0x00, 0x00, 0x03, 0x02, 0x03, 0x02, 0x00, 0x00, 0x02, 0x02, 0x03, 0x03 };

u8 D_801013B0[10] = { 0x0C, 0x0D, 0x0E, 0x0F, 0x0D, 0x0F, 0x0C, 0x0E, 0x0D, 0x0F };

struct Unk_unk68 frost_walrus_breath_debris[3] = {
    { 12, 13, 35, 15 },
    { 35, 15, 36, 14 },
    { 36, 15, 0, 0 },
};

u16 frost_walrus_floor_tiles[18] = {
#ifdef VERSION_JP
    0x0387,
    0x055B,
    0x038C,
    0x0720,
    0x0722,
    0x0724,
    0x06BB,
    0x03A2,
    0x03A6,
    0x03AE,
    0x03B1,
    0x03B9,
    0x03C0,
    0x0388,
    0x063A,
    0x0388,
#else
    0x0388,
    0x055D,
    0x038D,
    0x0722,
    0x0724,
    0x0726,
    0x068D,
    0x03A3,
    0x03A7,
    0x03AF,
    0x03B2,
    0x03BA,
    0x03C2,
    0x03C1,
    0x0389,
    0x063C,
#endif
    0x0000,
    0x0000,
};

u16 frost_walrus_floor_tiles_rush[20] = {
    0x0383,
    0x03A0,
    0x0390,
    0x0392,
    0x0394,
    0x0396,
    0x0380,
    0x0562,
    0x038D,
    0x03C3,
    0x03AC,
    0x03AF,
    0x03B2,
    0x03B5,
    0x0388,
    0x038D,
    0x0563,
    0x03AC,
    0x0000,
    0x0000,
};

void (*frost_walrus_state_funcs[3])() = {
    frost_walrus_start,
    func_80072418,
    frost_walrus_death,
};

void (*frost_walrus_start_funcs[2])(struct MainObj*) = {
    frost_walrus_start_warning,
    func_800722A0,
};

void (*frost_walrus_step_funcs[12])() = {
    enemy_hit_reaction,
    frost_walrus_reset,
    frost_walrus_intro,
    frost_walrus_think,
    frost_walrus_charge,
    frost_walrus_leap,
    frost_walrus_walk,
    frost_walrus_shards,
    frost_walrus_breath,
    frost_walrus_blizzard,
    frost_walrus_stagger,
    frost_walrus_regrow,
};

void (*frost_walrus_death_funcs[3])() = {
    func_80072628,
    frost_walrus_death_explode,
    frost_walrus_death_finish,
};

void (*frost_walrus_intro_funcs[6])(struct MainObj*) = {
    frost_walrus_intro_walk,
    frost_walrus_intro_approach,
    frost_walrus_intro_roar,
    frost_walrus_intro_burst,
    frost_walrus_intro_start_health_bar,
    frost_walrus_intro_fill_health,
};

void (*frost_walrus_think_funcs[2])() = {
    frost_walrus_think_next,
    frost_walrus_think_pause,
};

void (*frost_walrus_charge_funcs[6])(struct MainObj*) = {
    frost_walrus_charge_start,
    frost_walrus_charge_windup,
    frost_walrus_charge_run,
    frost_walrus_charge_slide,
    frost_walrus_charge_recover,
    frost_walrus_charge_finish,
};

void (*frost_walrus_leap_funcs[6])(struct MainObj*) = {
    frost_walrus_leap_start,
    frost_walrus_leap_windup,
    frost_walrus_leap_jump,
    frost_walrus_leap_air,
    frost_walrus_leap_recover,
    frost_walrus_leap_finish,
};

void (*frost_walrus_walk_funcs[2])() = {
    frost_walrus_walk_start,
    frost_walrus_walk_stomp,
};

void (*frost_walrus_shards_funcs[6])() = {
    frost_walrus_shards_start,
    frost_walrus_shards_count,
    frost_walrus_shards_fire,
    frost_walrus_shards_repeat,
    frost_walrus_shards_finish,
    frost_walrus_shards_wait,
};

void (*frost_walrus_breath_funcs[5])() = {
    frost_walrus_breath_start,
    frost_walrus_breath_blow,
    frost_walrus_breath_wait,
    frost_walrus_breath_launch,
    frost_walrus_breath_finish,
};

void (*frost_walrus_blizzard_funcs[5])() = {
    frost_walrus_blizzard_start,
    frost_walrus_blizzard_blow,
    frost_walrus_blizzard_wait,
    frost_walrus_blizzard_finish,
    frost_walrus_blizzard_idle,
};

void (*frost_walrus_stagger_funcs[4])() = {
    func_80073E80,
    frost_walrus_stagger_fall,
    frost_walrus_stagger_slide,
    frost_walrus_stagger_recover,
};

void (*frost_walrus_regrow_funcs[2])() = {
    frost_walrus_regrow_start,
    frost_walrus_regrow_finish,
};
#endif

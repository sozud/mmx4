// 80038678..8003B3DC
#include "common.h"
#include "main/objects.h"
#include "main/player.h"
#include "main/player_common.h"
#include "main/player_special.h"
#include "main/player_weapon.h"
#include "main/1CF60.h"
#include "main/player_check.h"
#include "main/player_enter.h"
#include "main/55C4.h"
#include "main/object_motion.h"
#include "main/sprite_animations.h"

extern s8 player_hover_bob[16];

void player_set_shoot_animation(struct PlayerObj*);

s32 player_zero_check_raijingeki(struct PlayerObj*);

s32 func_80039F28(struct PlayerObj*);

s32 player_hover_check_end(struct PlayerObj*);

void player_hover_set_direction(struct PlayerObj*, s32);

void player_soul_body_cast(struct PlayerObj*);
void player_soul_body_wait(struct PlayerObj*);

// player_hover_funcs
extern void (*player_hover_funcs[])(struct PlayerObj*);
void player_hover_start(struct PlayerObj*);
void player_hover_rise(struct PlayerObj*);
void player_hover_hold(struct PlayerObj*);
void player_hover_forward(struct PlayerObj*);
void player_hover_forward_stop(struct PlayerObj*);
void player_hover_back(struct PlayerObj*);
void player_hover_back_stop(struct PlayerObj*);

// player_nova_strike_funcs
extern void (*player_nova_strike_funcs[])(struct PlayerObj*);
void player_nova_strike_windup(struct PlayerObj*);
void player_nova_strike_dash(struct PlayerObj*);
void player_nova_strike_end(struct PlayerObj*);

// player_rising_fire_charged_funcs
extern void (*player_rising_fire_charged_funcs[])(struct PlayerObj*);

void player_rising_fire_charged_rise(struct PlayerObj*);
void player_rising_fire_charged_peak(struct PlayerObj*);
void player_rising_fire_charged_fall(struct PlayerObj*);

// player_zero_hyouretsuzan_funcs
extern void (*player_zero_hyouretsuzan_funcs[])(struct PlayerObj*);

void player_zero_hyouretsuzan_drop(struct PlayerObj*);
void player_zero_hyouretsuzan_land(struct PlayerObj*);

// player_zero_ryuenjin_funcs
extern void (*player_zero_ryuenjin_funcs[])(struct PlayerObj*);
void player_zero_ryuenjin_start(struct PlayerObj*);
void player_zero_ryuenjin_rise(struct PlayerObj*);
void player_zero_ryuenjin_peak(struct PlayerObj*);
void player_zero_ryuenjin_fall(struct PlayerObj*);

#ifdef MMX4_SATURN
#include "saturn/player_resources.h"
extern u32 saturn_frame_counter;
#define PLAYER_FRAME_COUNTER saturn_frame_counter
#define PLAYER_ZERO_SOUND_7 0x27
#define PLAYER_ZERO_SOUND_8 0x28
#define PLAYER_NOVA_SOUND 0x26
#define PLAYER_RYUENJIN_SOUND 0x24
#define PLAYER_HYOURETSUZAN_SOUND 0x23
#else
#define PLAYER_FRAME_COUNTER main_bss_state.frame_counter
#define PLAYER_ZERO_SOUND_7 7
#define PLAYER_ZERO_SOUND_8 8
#define PLAYER_NOVA_SOUND 0x20
#define PLAYER_RYUENJIN_SOUND 0x1B
#define PLAYER_HYOURETSUZAN_SOUND 0x1A
#define PLAYER_EFFECT_TEXTURE_BASE 0
#define PLAYER_PALETTE_BASE 0x7800
#endif

s32 func_8003A1DC(struct PlayerObj* self);

s32 player_nova_strike_hit_wall(struct PlayerObj* self);
void player_set_ladder_shoot_animation(struct PlayerObj* self);
void player_zero_attack_finish(struct PlayerObj* self);
#ifdef VERSION_DEMO
#define player_zero_begin_attack(self) ((self)->attacking = 1, (self)->combo = 0, (self)->afterimage = 0)
#else
void player_zero_begin_attack(struct PlayerObj* self);
#endif
s32 player_zero_check_hyouretsuzan(struct PlayerObj* self);
s32 player_zero_check_ladder_or_walk(struct PlayerObj* self);
s32 player_zero_check_slash_input(struct PlayerObj* self);
void player_zero_ryuenjin_spawn_flame(struct PlayerObj* self);
void player_zero_saber_on_event(struct PlayerObj* self, s8 saber_id);
void player_zero_spawn_saber(struct PlayerObj* self, s8 saber_id);

void player_update(void);

void player_update_normal(struct PlayerObj* self);

void player_beam_in(struct PlayerObj* self);

void player_beam_out(struct PlayerObj* self);

void player_idle(struct PlayerObj* self);

void player_walk_start(struct PlayerObj* self);

void player_walk(struct PlayerObj* self);

void player_settle(struct PlayerObj* self);

void player_jump(struct PlayerObj* self);

void player_fall(struct PlayerObj* self);

void player_land(struct PlayerObj* self);

void player_wall_cling(struct PlayerObj* self);

void player_wall_jump(struct PlayerObj* self);

void player_wall_jump_push(struct PlayerObj* self);

void player_wall_jump_rise(struct PlayerObj* self);

void player_wall_slide_down(struct PlayerObj* self);

void player_wall_slide_release(struct PlayerObj* self);

void player_wall_slide(struct PlayerObj* self);

void player_wall_slide_down(struct PlayerObj* self);

void player_wall_slide_release(struct PlayerObj* self);

void player_dash(struct PlayerObj* self);

void player_dash_start(struct PlayerObj* self);

void player_dash_move(struct PlayerObj* self);

void player_dash_end(struct PlayerObj* self);

void player_air_dash(struct PlayerObj* self);

void player_air_dash_start(struct PlayerObj* self);

void player_air_dash_move(struct PlayerObj* self);

void player_air_dash_end(struct PlayerObj* self);

void player_ladder_transition(struct PlayerObj* self);

void player_ladder_grab(struct PlayerObj* self);

void player_ladder_climb_off_top(struct PlayerObj* self);

void player_ladder_climb_on_top(struct PlayerObj* self);

void player_ladder_step_off_bottom(struct PlayerObj* self);

void player_ladder_let_go(struct PlayerObj* self);

void player_ladder_up(struct PlayerObj* self);

void player_ladder_down(struct PlayerObj* self);

void player_hurt(struct PlayerObj* self);

void player_hurt_slide(struct PlayerObj* self);

void player_hurt_knockback(struct PlayerObj* self);

void player_hurt_launch(struct PlayerObj* self);

void player_hurt_stun(struct PlayerObj* self);

void player_hurt_slide(struct PlayerObj* self);

void player_ride(struct PlayerObj* self);

void player_capsule(struct PlayerObj* self);

// player_capsule_enter

void player_capsule_fall(struct PlayerObj* self);

void player_script_wait(struct PlayerObj* self);

// player_script_walk

void player_script_vanish(struct PlayerObj* self);

void player_script_jump(struct PlayerObj* self);

void player_script_victory(struct PlayerObj* self);

void player_stage_clear(struct PlayerObj* self);

s32 player_check_dash_jump_walk(struct PlayerObj* self);

s32 player_check_dash_jump(struct PlayerObj* self);

s32 player_check_walk_start(struct PlayerObj* self);

s32 player_check_walk(struct PlayerObj* self);

void player_check_fall(struct PlayerObj* self);

s32 player_check_dash_input(struct PlayerObj* self);

void player_update_double_tap(struct PlayerObj* self);

s32 player_dash_should_end(struct PlayerObj* self);

void player_check_capsule(struct PlayerObj* self);

void player_check_ride(struct PlayerObj* self);

s32 player_check_air_move(struct PlayerObj* self);

s32 player_check_wall(struct PlayerObj* self);

s32 player_check_wall_jump(struct PlayerObj* self);

s32 player_is_pushing_wall(struct PlayerObj* self);

void player_check_damage(struct PlayerObj* self);

void player_reset_actions(struct PlayerObj* self);

// player_take_hit

u8 func_8002D8B8(struct PlayerObj* arg0);

u8 func_8002D94C(struct PlayerObj* arg0);

s32 player_check_ladder(struct PlayerObj* self);

s32 player_check_ladder_air(struct PlayerObj* self);

// player_check_ladder_end

s32 player_check_off_ladder(struct PlayerObj* self);

s32 player_check_script(struct PlayerObj* self);

void player_script_walk_to_mark(struct PlayerObj* self);

s32 player_leap_check_peak(struct PlayerObj* self);

void player_leap_check_wall(struct PlayerObj* self);

void player_noop(void);

void player_enter_idle(struct PlayerObj* self);

void player_enter_stand(struct PlayerObj* self);

void player_enter_walk_start(struct PlayerObj* self);

void player_enter_walk(struct PlayerObj* self);

void player_enter_jump(struct PlayerObj* self);

void player_enter_fall(struct PlayerObj* self);

void player_enter_land(struct PlayerObj* self);

void player_enter_land_or_fall(struct PlayerObj* self);

void player_enter_dash(struct PlayerObj* self);

void player_enter_dash_end(struct PlayerObj* self);

void player_enter_air_dash(struct PlayerObj* self);

void player_enter_air_dash_end(struct PlayerObj* self);

void player_enter_fall_shooting(struct PlayerObj* self);

void player_enter_wall_cling(struct PlayerObj* self);

// player_enter_wall_jump

void player_enter_wall_slide(struct PlayerObj* self);

// player_enter_wall_slide_release

void player_enter_ladder_grab(struct PlayerObj* self);

void player_enter_ladder_climb_off_top(struct PlayerObj* self);

void player_enter_ladder_climb_on_top(struct PlayerObj* self);

void player_enter_ladder_step_off_bottom(struct PlayerObj* self);

void player_enter_ladder_up(struct PlayerObj* self);

void player_enter_ladder_down(struct PlayerObj* self);

// player_start_script

void player_start_stage_clear(struct PlayerObj* self);

void player_enter_beam_out(struct PlayerObj* self);

s32 player_set_animation(struct PlayerObj* self, s32 animation);

void player_set_animation_frame(struct PlayerObj* self, s32 animation, s32 frame);

extern s16 player_afterimage_cluts[];

void player_spawn(void);

void player_init_clone(void);

void player_update_init(struct PlayerObj* self);

void player_entry_beam_in(struct PlayerObj* self);

void player_entry_placed(struct PlayerObj* self);

void player_entry_ride(struct PlayerObj* self);

void player_update_death(struct PlayerObj* self);

void player_death_start(struct PlayerObj* self);

void player_death_wait(struct PlayerObj* self);

// player_death_explode

void player_death_end(struct PlayerObj* self);

void player_spawn_death_orb(s8 direction);

void player_spawn_death_orbs(s8 pattern);

void player_update_inactive(struct PlayerObj* self);

void player_update_frame_hitbox(struct PlayerObj* self);

void player_set_collision_bounds(struct PlayerObj* self);

void player_read_input(void);

u16 player_map_buttons(s32 pad);

void player_clear_dash(struct PlayerObj* self);

void player_clear_attack(struct PlayerObj* self);

void player_clear_dash_and_attack(struct PlayerObj* self);

void player_clear_flash(struct PlayerObj* self);

void player_update_flash(struct PlayerObj* self);

void player_copy_palette(struct PlayerObj* self, s32 source, s32 dest);

void player_reset_palette(struct PlayerObj* self);

void player_set_palette(struct PlayerObj* self, s32 palette);

void player_play_voice(struct PlayerObj* self, u8 voice);

void player_check_low_hp_alarm(struct PlayerObj* self);

void player_damage(s8 damage);

void player_set_idle_animation(struct PlayerObj* self);

void player_air_steer(struct PlayerObj* self);

void player_spawn_dash_dust(struct PlayerObj* self);

void player_spawn_dash_spark(struct PlayerObj* self);

void player_spawn_dash_splash(struct PlayerObj* self);

extern f32 player_wall_kick_spark_offsets[];

void player_spawn_wall_kick_spark(struct PlayerObj* self);

void player_spawn_wall_slide_dust(struct PlayerObj* self);

void player_start_script_action(s8 action, s8 facing);

void player_end_script_action(void);

void player_check_splash_tile(struct PlayerObj* self);

void player_check_splash(struct PlayerObj* self);

// player_spawn_splash

struct WeaponObj* player_spawn_weapon(s8 active, s8 id, s8 type, struct PlayerObj* owner);

struct VisualObj* player_spawn_visual(s8 active, s8 id, s8 variant, void* owner);

void player_reset_weapon(struct PlayerObj* self);

void player_update_weapon(struct PlayerObj* self);

// player_select_weapon

void player_update_shot_types(struct PlayerObj* self);

void player_update_charged_shot_type(struct PlayerObj* self, s32 button);

void player_equip_weapon(struct PlayerObj* self);

s32 player_check_shoot(struct PlayerObj* self);

s32 player_check_shoot_air(struct PlayerObj* self);

s32 player_check_shoot_ladder(struct PlayerObj* self);

// player_enter_weapon_pose

s32 player_check_hover(struct PlayerObj* self);

s32 player_check_nova_strike(struct PlayerObj* self);

void player_update_shooting(struct PlayerObj* self);

void player_check_shoot_button(struct PlayerObj* self);

void player_check_special_button(struct PlayerObj* self);

s32 player_has_weapon_energy(struct PlayerObj* self);

void player_use_weapon_energy(struct PlayerObj* self, s8 shot_type);

void player_fire_none(struct PlayerObj* self);

void player_fire_weapon(struct PlayerObj* self);

void player_fire_charged_buster(struct PlayerObj* self);

// player_fire_twin_slasher

void player_fire_lightning_web_charged(struct PlayerObj* self);

void player_enter_frost_tower_pose(struct PlayerObj* self);

void player_enter_soul_body(struct PlayerObj* self);

void player_enter_rising_fire(struct PlayerObj* self, s32 airborne);

void player_enter_rising_fire_charged(struct PlayerObj* self, s32 airborne);

void player_enter_double_cyclone_pose(struct PlayerObj* self);

void player_update_charge(struct PlayerObj* self);

s32 player_set_charge_flash(struct PlayerObj* self, s8 button);

s32 player_charge_released(struct PlayerObj* self);

void player_charge_shoot_button(struct PlayerObj* self);

void player_charge_special_button(struct PlayerObj* self);

void player_reset_charge_and_weapon(struct PlayerObj* self);

void player_reset_charge(struct PlayerObj* self);

void player_set_animation_shooting(struct PlayerObj* self, s32 animation);

// player_continue_animation

void player_cancel_released_charge(void);

#ifdef VERSION_DEMO
void func_800440B8_demo(struct PlayerObj* self);

#ifdef VERSION_SATURN_PROTO
u8 player_shoot_animations[21] = { 0x50, 0x50, 0x50, 0x50, 0, 0x50, 0x51, 0, 0x50, 0x52, 0x50, 0x50, 0, 0x50, 0x50, 0x51, 0, 0x50, 0x53, 0x52, 0x53 };

u8 player_ladder_shoot_animations[21] = { 0x54, 0x54, 0x50, 0x54, 0, 0x50, 0x55, 0, 0x50, 0x54, 0x54, 0x50, 0, 0x50, 0x80, 0x55, 0, 0x50, 0x54, 0x54, 0x54 };
#else
u8 player_shoot_animations[24] = { 0x50, 0x50, 0, 0x50, 0, 0x50, 0x51, 0, 0x50, 0x52, 0x50, 0, 0, 0x50, 0x50, 0x51, 0, 0x50, 0x53, 0x52, 0x53, 0, 0, 0 };

u8 player_ladder_shoot_animations[24] = { 0x54, 0x54, 0, 0x54, 0, 0x54, 0x55, 0, 0x54, 0x54, 0x54, 0, 0, 0x50, 0x54, 0x55, 0, 0x54, 0x54, 0x54, 0x54, 0, 0, 0 };
#endif

void (*player_hover_funcs[3])(struct PlayerObj*) = {
    func_800440B8_demo,
    player_hover_rise,
    player_hover_hold,
};

s8 player_hover_bob[16] = { 0, 1, 0, 1, 1, 0, 1, 0, 0, -1, 0, -1, -1, 0, -1, 0 };

u8 player_zero_combo_sounds[4][2] = {
    { PLAYER_ZERO_SOUND_7, 3 },
    { PLAYER_ZERO_SOUND_8, 4 },
    { PLAYER_ZERO_SOUND_7, 5 },
    { 0, 0 },
};

u8 D_800CC868_demo[4][3] = {
    { 0x50, PLAYER_ZERO_SOUND_7, 3 },
    { 0x53, PLAYER_ZERO_SOUND_8, 0 },
    { 0x56, PLAYER_ZERO_SOUND_7, 8 },
    { 0x57, PLAYER_ZERO_SOUND_7, 8 },
};

u8 D_800CC874_demo[1][3] = {
    { 0x58, 0, 0 },
};

u8 player_special_data_pad = 0;

#else
u8 player_shoot_animations[] = {
    0x58,
    0x58,
    0x00,
    0x58,
    0x00,
    0x58,
    0x59,
    0x00,
    0x58,
    0x5A,
    0x58,
    0x00,
    0x00,
    0x00,
    0x58,
    0x59,
    0x00,
    0x5B,
    0x5B,
    0x5A,
    0x5B,
    0x00,
    0x00,
    0x00,
};

u8 player_ladder_shoot_animations[] = {
    0x5C,
    0x5C,
    0x00,
    0x5C,
    0x00,
    0x5C,
    0x5D,
    0x00,
    0x5C,
    0x5C,
    0x5C,
    0x00,
    0x00,
    0x00,
    0x5C,
    0x5D,
    0x00,
    0x5C,
    0x5C,
    0x5C,
    0x5C,
    0x00,
    0x00,
    0x00,
};

void (*player_hover_funcs[])(struct PlayerObj*) = {
    player_hover_start,
    player_hover_rise,
    player_hover_hold,
    player_hover_forward,
    player_hover_forward_stop,
    player_hover_back,
    player_hover_back_stop,
};

s8 player_hover_bob[16] = {
    0,
    1,
    0,
    1,
    1,
    0,
    1,
    0,
    0,
    -1,
    0,
    -1,
    -1,
    0,
    -1,
    0,
};

void (*player_nova_strike_funcs[])(struct PlayerObj*) = {
    player_nova_strike_windup,
    player_nova_strike_dash,
    player_nova_strike_end,
};

void (*player_rising_fire_charged_funcs[])(struct PlayerObj*) = {
    player_rising_fire_charged_start,
    player_rising_fire_charged_rise,
    player_rising_fire_charged_peak,
    player_rising_fire_charged_fall,
};

u8 player_zero_combo_sounds[4][2] = {
    { PLAYER_ZERO_SOUND_7, 3 },
    { PLAYER_ZERO_SOUND_8, 4 },
    { PLAYER_ZERO_SOUND_7, 5 },
    { 0, 0 },
};

void (*player_zero_hyouretsuzan_funcs[])(struct PlayerObj*) = {
    player_zero_hyouretsuzan_start,
    player_zero_hyouretsuzan_drop,
    player_zero_hyouretsuzan_land,
};

void (*player_zero_ryuenjin_funcs[])(struct PlayerObj*) = {
    player_zero_ryuenjin_start,
    player_zero_ryuenjin_rise,
    player_zero_ryuenjin_peak,
    player_zero_ryuenjin_fall,
};
#endif

void player_idle_animate(struct PlayerObj* self)
{
    if (self->unk2 == 0) {
        if (self->shot_fired != 0) {
            player_set_shoot_animation(self);
            return;
        }
        if (self->attack_ended != 0) {
            player_set_idle_animation(self);
            return;
        }
    }
#ifndef VERSION_DEMO
    if (self->unk17 == 6) {
        if (self->hp >= engine_obj.max_hp / 3) {
            player_set_animation(self, 5);
            return;
        }
    }
#endif
    animate_object(ANIMATED_OBJECT(self));
}

extern u8 player_shoot_animations[];

void player_set_shoot_animation(struct PlayerObj* self)
{
    u32 animation;

    animation = player_shoot_animations[self->shot_type];
    player_set_animation(self, animation);
    if (animation == PLAYER_ANIM(0x59)) {
        self->animation_step.fields.duration = self->attack_pose_timer - 8;
    }
}

void player_enter_ladder_shoot(struct PlayerObj* self)
{
    player_set_ladder_shoot_animation(self);
    self->x_pos.i.hi = (self->x_pos.i.hi & 0xFFF0) + 8;
    self->x_pos.i.lo = 0;
    self->y_pos.i.lo = 0;
    self->unk5 = PLAYER_LADDER_SHOOT;
    self->unk6 = 0;
}

#ifdef VERSION_DEMO
void func_80043D90_demo(struct PlayerObj* self)
{
    player_set_animation(self, 0x57);
    self->controlling_clone = 1;
    self->air_state = 1;
    self->unk5 = 0x22;
    self->unk6 = 0;
}
#endif

#ifdef VERSION_DEMO
void func_80043DD4_demo(struct PlayerObj* self)
{
    if (self->shot_type == 7) {
        player_set_animation(self, 0x5A);
        player_play_voice(self, 4);
    } else {
        player_set_animation(self, 0x5B);
        player_play_voice(self, 8);
    }
    self->air_state = 1;
    self->unk5 = 0x25;
    self->unk6 = 0;
}
#endif

#ifdef VERSION_DEMO
void func_80043E4C_demo(struct PlayerObj* self)
{
    player_set_animation(self, 0x5C);
    player_play_voice(self, 7);
    self->air_state = 1;
    self->unk5 = 0x26;
    self->unk6 = 0;
}
#endif

#ifdef VERSION_DEMO
void func_80043E98_demo(struct PlayerObj* self)
{
    player_set_animation(self, 0x5D);
    player_play_voice(self, 7);
    self->air_state = 1;
    self->unk5 = 0x26;
    self->unk6 = 0;
}
#endif

#ifdef VERSION_DEMO
void func_80043EE4_demo(struct PlayerObj* self)
{
    player_set_animation(self, 0x5F);
    self->air_state = 1;
    self->unk5 = 0x25;
    self->unk6 = 0;
}
#endif

#ifdef VERSION_DEMO
void func_80043F24_demo(struct PlayerObj* self)
{
    if ((player_check_off_ladder(self) == 0) && (player_check_shoot_air(self) == 0)) {
        animate_object(ANIMATED_OBJECT(self));
        if (self->pressed_input & PLAYER_INPUT_LEFT) {
            self->unk15 = 0;
        }
        if (self->pressed_input & PLAYER_INPUT_RIGHT) {
            self->unk15 = PLAYER_FACING_RIGHT;
        }
        if (self->shot_fired != 0) {
            player_set_ladder_shoot_animation(self);
            return;
        }
        if (self->attack_ended != 0) {
            player_set_animation_frame(self, PLAYER_ANIM(0x20), 3);
            player_enter_ladder_down(self);
        }
    }
}
#endif

void player_set_ladder_shoot_animation(struct PlayerObj* self)
{
    u8 animation;

    animation = player_ladder_shoot_animations[self->last_shot_type];
    player_set_animation(self, animation);
    if (animation == PLAYER_ANIM(0x5D)) {
        self->animation_step.fields.duration = self->attack_pose_timer - 8;
    }
}

#ifndef VERSION_DEMO
void player_ladder_shoot(struct PlayerObj* self)
{
    if ((player_check_off_ladder(self) == 0) && (player_check_shoot_ladder(self) == 0)) {
        animate_object(ANIMATED_OBJECT(self));
        if (self->pressed_input & PLAYER_INPUT_LEFT) {
            self->unk15 = 0;
        }
        if (self->pressed_input & PLAYER_INPUT_RIGHT) {
            self->unk15 = PLAYER_FACING_RIGHT;
        }
        if (self->attack_ended != 0) {
            player_set_animation_frame(self, PLAYER_ANIM(0x20), 3);
            player_enter_ladder_down(self);
        }
    }
}
#endif

#ifdef VERSION_DEMO
void func_80040540_demo(struct PlayerObj* self);
void func_8004345C_demo(struct PlayerObj* self);
#endif

void player_hover(struct PlayerObj* self)
{
    if (self->input_locked != 0) {
        DEMO_ALT(player_enter_fall, func_80040540_demo)
        (self);
#ifdef VERSION_DEMO
    } else {
        animate_object(ANIMATED_OBJECT(self));
        func_8004345C_demo(self);
#else
    } else if (player_check_shoot_air(self) == 0) {
        animate_object(ANIMATED_OBJECT(self));
#endif
        player_hover_funcs[self->unk6](self);
    }
}

#ifdef VERSION_DEMO
void func_800440B8_demo(struct PlayerObj* self)
{
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        self->unk6++;
        return;
    }
    func_80038568(self, 0x15);
}
#endif

#ifndef VERSION_DEMO
void player_hover_start(struct PlayerObj* self)
{
    func_80038568(self, 0x15);
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        player_spawn_visual(0x21, 0x21, 0, 0);
        self->unk6++;
    }
}
#endif

void player_hover_rise(struct PlayerObj* self)
{
    s32 direction;

    if (player_hover_check_end(self) != 0) {
        return;
    }
    if (player_check_wall(self) != 0) {
        return;
    }
    if ((player_check_dash_input(self) != 0) && (self->shot_cooldown == 0)) {
        player_enter_air_dash(self);
        return;
    }
#ifdef VERSION_DEMO
    player_hover_steer(self);
    if (self->x_vel.val != 0) {
        self->hover_timer = 0x28;
        self->unk6++;
    }
#else
    direction = player_hover_steer(self);
    if (direction != 0) {
        self->hover_timer = 0x28;
        player_hover_set_direction(self, direction);
        return;
    }
    func_80038568(self, 0x15);
#endif
}

void player_hover_hold(struct PlayerObj* self)
{
    s32 direction;

    if ((player_hover_check_end(self) == 0) && (player_check_wall(self) == 0)) {
#ifdef VERSION_DEMO
        player_hover_steer(self);
#else
        direction = player_hover_steer(self);
        if (direction != 0) {
            player_hover_set_direction(self, direction);
            return;
        }
        func_80038568(self, 0x16);
#endif
    }
}

#ifndef VERSION_DEMO
void player_hover_forward(struct PlayerObj* self)
{
    s32 direction;

    if (player_hover_check_end(self) != 0) {
        return;
    }
    if (player_check_wall(self) != 0) {
        return;
    }

    direction = player_hover_steer(self);
    if (direction != 0) {
        if (direction > 0) {
            move_object(MOVING_OBJECT(self));
            func_80038568(self, 0x17);
            return;
        }
        player_set_animation_shooting(self, 0x19);
        self->unk6 = 5;
    } else {
        player_set_animation_shooting(self, 0x18);
        self->unk6 = 4;
    }
}
#endif

#ifndef VERSION_DEMO
void player_hover_forward_stop(struct PlayerObj* self)
{
    s32 action;

    if (player_hover_check_end(self) == 0 && player_check_wall(self) == 0) {
        action = player_hover_steer(self);
        if (action != PLAYER_BEAM_IN) {
            player_hover_set_direction(self, action);
            return;
        }
        if (self->animation_step.fields.relative_step == 0) {
            player_set_animation_shooting(self, 0x16);
            self->unk6 = 2;
            return;
        }
        func_80038568(self, 0x18);
    }
}
#endif

#ifndef VERSION_DEMO
void player_hover_back(struct PlayerObj* self)
{
    s32 direction;

    if ((player_hover_check_end(self) == 0) && (player_check_wall(self) == 0)) {
        direction = player_hover_steer(self);
        if (direction != 0) {
            if (direction > 0) {
                player_set_animation_shooting(self, 0x17);
                self->unk6 = 3;
            } else {
                move_object(MOVING_OBJECT(self));
                func_80038568(self, 0x19);
                return;
            }
        } else {
            player_set_animation_shooting(self, 0x1A);
            self->unk6 = 6;
        }
    }
}
#endif

#ifndef VERSION_DEMO
void player_hover_back_stop(struct PlayerObj* self)
{
    s32 action;

    if (player_hover_check_end(self) == 0 && player_check_wall(self) == 0) {
        action = player_hover_steer(self);
        if (action != PLAYER_BEAM_IN) {
            player_hover_set_direction(self, action);
            return;
        }
        if (self->animation_step.fields.relative_step == 0) {
            player_set_animation_shooting(self, 0x16);
            self->unk6 = 2;
            return;
        }
        func_80038568(self, 0x1A);
    }
}
#endif

#if defined(VERSION_EU) && !defined(MMX4_PC)
INCLUDE_ASM("main/nonmatchings/player_special", player_hover_check_end);
#else
s32 player_hover_check_end(struct PlayerObj* self)
{
    s32 result;
    u32 trigger;

    trigger = 0;
#ifdef VERSION_DEMO
    if (!(self->input.buttons.held & PLAYER_INPUT_JUMP)) {
#else
    if (self->pressed_input & PLAYER_INPUT_JUMP) {
#endif
        trigger = 1;
    }
    if (--self->hover_timer == 0) {
        trigger = 1;
    }
    if (trigger != 0) {
        player_enter_fall(self);
        result = 1;
    } else {
        result = 0;
    }
    return result;
}
#endif

#ifdef VERSION_DEMO
#ifdef VERSION_SATURN_PROTO
s8 D_8013E370_demo;
#else
extern s8 D_8013E370_demo;
#endif

void player_hover_steer(struct PlayerObj* self)
{
    u16 buttons;

    buttons = self->input.buttons.held;
    self->y_pos.i.hi += player_hover_bob[D_8013E370_demo];
    D_8013E370_demo = (D_8013E370_demo + 1) & 0xF;
    if (buttons & (PLAYER_INPUT_RIGHT | PLAYER_INPUT_LEFT)) {
        if (buttons & PLAYER_INPUT_RIGHT) {
            if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_RIGHT) {
                return;
            }
            self->x_vel.val = FIXED(2);
        } else {
            if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_LEFT) {
                return;
            }
            self->x_vel.val = FIXED(-2);
        }
        move_object(MOVING_OBJECT(self));
    }
}
#else
s32 player_hover_steer(struct PlayerObj* self)
{
    u16 buttons;

    self->y_pos.i.hi += player_hover_bob[self->hover_bob];
    self->hover_bob = (self->hover_bob + 1) & 0xF;
    self->x_vel.val = 0;
    buttons = self->input.buttons.held;

    if (!(buttons & (PLAYER_INPUT_RIGHT | PLAYER_INPUT_LEFT))) {
        return 0;
    }

    if (buttons & PLAYER_INPUT_RIGHT) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_RIGHT) {
            return 0;
        }
        self->x_vel.val = FIXED(2);
        if (self->unk15 != 0) {
            return 1;
        }
        return -1;
    }

    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_LEFT) {
        return 0;
    }
    self->x_vel.val = FIXED(-2);
    if (self->unk15 != 0) {
        return -1;
    }
    return 1;
}
#endif

#ifndef VERSION_DEMO
void player_hover_set_direction(struct PlayerObj* self, s32 direction)
{
    if (direction > 0) {
        player_set_animation_shooting(self, 0x17);
        self->unk6 = 3;
    } else {
        player_set_animation_shooting(self, 0x19);
        self->unk6 = 5;
    }
}
#endif

#ifndef VERSION_DEMO
void player_nova_strike(struct PlayerObj* self)
{
    if (self->input_locked != 0) {
        SPIKE_IMMUNE_SET(*self, 0);
        self->nova_strike_active = 0;
        player_reset_palette(self);
        player_enter_land_or_fall(self);
    } else {
        animate_object(ANIMATED_OBJECT(self));
        player_nova_strike_funcs[self->unk6](self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_nova_strike_windup(struct PlayerObj* self)
{
    player_nova_strike_hit_wall(self);
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event = 0;
        self->unk6++;
        return;
    }
    move_with_gravity(ANIMATED_OBJECT(self));
}
#endif

#ifndef VERSION_DEMO
void player_nova_strike_dash(struct PlayerObj* self)
{
    if (player_nova_strike_hit_wall(self) != 0 && ((u8)self->animation_step.fields.event & 0x40)) {
        SPIKE_IMMUNE_SET(*self, 0);
        self->nova_strike_active = 0;
        engine_obj.gameplay_locked = 0;
        player_enter_land_or_fall(self);
        return;
    }
    if ((u8)self->animation_step.fields.event & 0x20) {
        self->animation_step.fields.event = 0;
        player_spawn_weapon(1, 0x16, 0, NULL);
        player_set_palette(self, 0x49);
        func_8001540C(1, 5, self);
        func_8001540C(0, PLAYER_NOVA_SOUND, self);
        if (self->unk15 != 0) {
            self->x_vel.val = FIXED(8);
        } else {
            self->x_vel.val = FIXED(-8);
        }
        self->unk28 = 0;
        self->y_vel.val = 0;
        self->unk2C = 0;
        self->unk6++;
    }
}
#endif

#ifndef VERSION_DEMO
void player_nova_strike_end(struct PlayerObj* self)
{
    u32 should_reset;
    u8 timer;

    should_reset = 0;
    if (player_nova_strike_hit_wall(self) != 0) {
        should_reset = 1;
    }
    timer = self->nova_strike_timer;
    if (timer == 0) {
        should_reset = 1;
    }
    if (should_reset != 0) {
        SPIKE_IMMUNE_SET(*self, 0);
        self->nova_strike_active = 0;
        engine_obj.gameplay_locked = 0;
        player_reset_palette(self);
        player_enter_land_or_fall(self);
    } else {
        self->nova_strike_timer = timer - 1;
        move_object(MOVING_OBJECT(self));
    }
}
#endif

#ifndef VERSION_DEMO
s32 player_nova_strike_hit_wall(struct PlayerObj* self)
{
    u8 wall_flag;

    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_CEILING) {
        self->y_vel.val = 0;
        self->unk2C = 0;
    }
    if (self->unk15 != 0) {
        wall_flag = PLAYER_COLLIDE_RIGHT;
    } else {
        wall_flag = PLAYER_COLLIDE_LEFT;
    }
    if (self->unk88.bytes.collision_flags & wall_flag) {
        self->x_vel.val = 0;
        self->unk28 = 0;
        return 1;
    }
    return 0;
}
#endif

void player_soul_body(struct PlayerObj* self)
{
    if (self->unk6 == 0) {
        player_soul_body_cast(self);
    } else {
        player_soul_body_wait(self);
    }
}

void player_soul_body_cast(struct PlayerObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
#ifdef VERSION_DEMO
        func_8001540C(1, 9, self);
        player_play_voice(self, 5U);
        self->animation_step.fields.event &= 0x7F;
#else
        self->animation_step.fields.event &= 0x7F;
        func_8001540C(1, 9, self);
        player_play_voice(self, 5U);
#endif
        player_init_clone();
        g_Entity.active = 1;
        g_Entity.x_pos.val = self->x_pos.val;
        g_Entity.y_pos.val = self->y_pos.val;
        g_Entity.unk15 = self->unk15;
        g_Entity.air_state = 1;
        g_Entity.clone_timer = 0xF0;
        g_Entity.clone_offset.value = 0;
        player_set_collision_bounds(&g_Entity);
        self->unk6++;
    }
}

#ifdef VERSION_DEMO
#define SOUL_BODY_LAND_OR_FALL(self)                                   \
    if ((self)->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) { \
        (self)->air_state = 0;                                         \
        player_enter_idle(self);                                       \
    } else {                                                           \
        player_enter_fall(self);                                       \
    }
#else
#define SOUL_BODY_LAND_OR_FALL(self) player_enter_land_or_fall(self)
#endif

void player_soul_body_wait(struct PlayerObj* self)
{
    if (self->controlling_clone == 0) {
        SOUL_BODY_LAND_OR_FALL(self);
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
}

void player_soul_body_clone_advance(struct PlayerObj* self)
{
    u32 done;

    done = 0;
    self->unk15 = g_Player.unk15;
    if (self->unk15 != 0) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_RIGHT) {
            done = 1;
        } else {
            self->x_pos.i.hi = g_Player.x_pos.i.hi + self->clone_offset.value;
        }
    } else if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_LEFT) {
        done = 1;
    } else {
        self->x_pos.i.hi = g_Player.x_pos.i.hi - self->clone_offset.value;
    }

    if (self->clone_offset.value == 0x40) {
        done = 1;
    }
    if (done != 0) {
        SOUL_BODY_LAND_OR_FALL(self);
    } else {
        self->clone_offset.value += 8;
    }
}

void player_soul_body_clone_vanish(struct PlayerObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        self->active = 0;
        self->on_screen = 0;
        g_Player.controlling_clone = 0;
#ifndef VERSION_DEMO
        SPIKE_IMMUNE_SET(g_Player, 0);
#endif
    }
}

#ifdef VERSION_DEMO
void func_8004456C_demo(struct PlayerObj* self)
{
    struct WeaponObj* weapon;
    struct VisualObj* visual;
    s8 row;
    s8 column;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
#ifndef VERSION_SATURN_PROTO
        if (self->shot_type == 2) {
            weapon = find_free_weapon_obj();
            if (weapon != NULL) {
                weapon->active = 1;
                weapon->id = 2;
                weapon->unk2 = 0;
            }
            visual = find_free_visual_obj();
            if (visual != NULL) {
                visual->active = 1;
                visual->id = 0x1A;
                visual->unk2 = 1;
                visual->unk50 = (struct PlayerObj*)weapon;
            }
            self->shot_count++;
            self->special_shot_count++;
        }
        if (self->shot_type == 0xB) {
            weapon = find_free_weapon_obj();
            if (weapon != NULL) {
                weapon->active = 1;
                weapon->id = 0xB;
                weapon->unk2 = 0;
            }
            self->shot_count++;
            self->special_shot_count++;
        }
#endif
        if (self->shot_type == 7) {
            weapon = find_free_weapon_obj();
            if (weapon != NULL) {
                weapon->active = 1;
                weapon->id = 7;
                weapon->unk2 = 0;
            }
            weapon = find_free_weapon_obj();
            if (weapon != NULL) {
                weapon->active = 1;
                weapon->id = 7;
                weapon->unk2 = 1;
            }
            self->shot_count += 2;
            self->special_shot_count += 2;
        }
#ifdef VERSION_SATURN_PROTO
        else {
#else
        if (self->shot_type == 0x10) {
#endif
            visual = find_free_visual_obj();
            if (visual != NULL) {
                visual->active = 1;
                visual->id = 0x13;
                visual->unk2 = 0;
            }
            visual = find_free_visual_obj();
            if (visual != NULL) {
                visual->active = 1;
                visual->id = 0x13;
                visual->unk2 = 1;
            }
            for (row = 0; row < 2; row++) {
                for (column = 0; column < 5; column++) {
                    weapon = find_free_weapon_obj();
                    if (weapon != NULL) {
                        weapon->active = 1;
                        weapon->id = 0x10;
                        weapon->unk2 = (row << 7) | column;
                    }
                }
            }
            self->shot_count++;
            self->special_shot_count++;
        }
    }
    if (self->animation_step.fields.relative_step == 0) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
            self->air_state = 0;
            player_enter_idle(self);
        } else {
            player_enter_fall(self);
        }
    }
}
#endif

#ifndef VERSION_DEMO
void player_weapon_pose(struct PlayerObj* self)
{
    struct WeaponObj* weapon;
    s8 row;
    s8 column;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        if (self->shot_type == 2) {
            weapon = player_spawn_weapon(1, 2, 0, NULL);
            if (weapon != NULL) {
                player_spawn_visual(1, 0x1A, 1, weapon);
            }
            self->shot_count++;
            self->special_shot_count++;
        }
        if (self->shot_type == 0xB) {
            player_spawn_weapon(1, 0xB, 0, NULL);
            self->shot_count++;
            self->special_shot_count++;
        }
        if (self->shot_type == 7) {
            player_spawn_weapon(1, 7, 0, NULL);
            player_spawn_weapon(1, 7, 1, NULL);
            self->shot_count += 2;
            self->special_shot_count += 2;
        }
        if (self->shot_type == 0x10) {
            player_spawn_visual(1, 0x13, 0, NULL);
            player_spawn_visual(1, 0x13, 1, NULL);
            for (row = 0; row < 2; row++) {
                for (column = 0; column < 5; column++) {
                    player_spawn_weapon(1, 0x10, (row << 7) | column, NULL);
                }
            }
            self->shot_count++;
            self->special_shot_count++;
        }
    }
    if (self->animation_step.fields.relative_step == 0) {
        player_enter_land_or_fall(self);
    }
}
#endif

#ifdef VERSION_DEMO
void player_rising_fire(struct PlayerObj* self)
{
    struct WeaponObj* weapon;
    struct VisualObj* visual;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        weapon = find_free_weapon_obj();
        if (weapon != NULL) {
            weapon->active = 1;
            weapon->id = 4;
            if (self->unk17 == 0x5C) {
                weapon->unk2 = 0;
            } else {
                weapon->unk2 = 1;
            }
        }
        visual = find_free_visual_obj();
        if (visual != NULL) {
            visual->active = 1;
            visual->id = 0x1A;
            visual->unk2 = 0;
            visual->unk50 = (struct PlayerObj*)weapon;
        }
        self->shot_count++;
        self->special_shot_count++;
    }

    if ((self->unk17 == 0x5C) && (self->attacking == 0)) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
            self->air_state = 0;
            if (player_check_script(self) != 0) {
                return;
            }
            if (player_check_ladder(self) != 0) {
                return;
            }
            if (player_check_shoot(self) != 0) {
                return;
            }
            if (player_check_dash_jump(self) != 0) {
                return;
            }
            if (player_check_walk_start(self) != 0) {
                player_enter_walk_start(self);
                return;
            }
            if (self->shot_fired != 0) {
                player_set_shoot_animation(self);
                self->unk5 = PLAYER_IDLE;
                self->unk6 = 0;
                return;
            }
            self->air_state = 1;
        } else {
            player_enter_fall(self);
            return;
        }
    }

    if (self->animation_step.fields.relative_step == 0) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
            self->air_state = 0;
            player_enter_idle(self);
        } else {
            player_enter_fall(self);
        }
    }
}
#else
void player_rising_fire(struct PlayerObj* self)
{
    struct WeaponObj* weapon;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        if (self->unk17 == 0x63) {
            weapon = player_spawn_weapon(1, 4, 0, NULL);
        } else {
            weapon = player_spawn_weapon(1, 4, 1, NULL);
        }
        if (weapon != NULL) {
            player_spawn_visual(1, 0x1A, 0, weapon);
        }
        self->shot_count++;
        self->special_shot_count++;
    }

    if ((self->unk17 == 0x63) && (self->attacking == 0)) {
        if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
            self->air_state = 0;
            if (player_check_script(self) != 0) {
                return;
            }
            if (player_check_ladder(self) != 0) {
                return;
            }
            if (player_check_shoot(self) != 0) {
                return;
            }
            if (player_check_dash_jump(self) != 0) {
                return;
            }
            if (player_check_walk_start(self) != 0) {
                player_enter_walk_start(self);
                return;
            }
            if (self->shot_fired != 0) {
                player_set_shoot_animation(self);
                self->unk5 = PLAYER_IDLE;
                self->unk6 = 0;
                return;
            }
            self->air_state = 1;
        } else {
            player_enter_fall(self);
            return;
        }
    }

    if (self->animation_step.fields.relative_step == 0) {
        player_enter_land_or_fall(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_rising_fire_charged(struct PlayerObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    player_rising_fire_charged_funcs[self->unk6](self);
}
#endif

#ifndef VERSION_DEMO
void player_rising_fire_charged_start(struct PlayerObj* self)
{
    if (self->animation_step.fields.event != 0) {
        self->animation_step.fields.event &= 0x7F;
        if (self->unk15 != 0) {
            self->x_vel.val = FIXED(4);
        } else {
            self->x_vel.val = FIXED(-4);
        }
        self->unk28 = FIXED(-0.25);
        self->y_vel.val = FIXED(6.75);
        self->unk2C = FIXED(0.2578125);
        self->unk6++;
    }
}
#endif

#ifndef VERSION_DEMO
void player_rising_fire_charged_rise(struct PlayerObj* self)
{
    if (player_leap_check_peak(self) == 0) {
        player_leap_check_wall(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_rising_fire_charged_peak(struct PlayerObj* self)
{
    if (player_leap_check_peak(self) != 0) {
        return;
    }
}
#endif

#ifndef VERSION_DEMO
void player_rising_fire_charged_fall(struct PlayerObj* self)
{
    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
        SPIKE_IMMUNE_SET(*self, 0);
        player_enter_land(self);
        return;
    }

    move_with_gravity(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        player_set_animation_shooting(self, 0xB);
        SPIKE_IMMUNE_SET(*self, 0);
        self->unk5 = PLAYER_FALL;
        self->unk6 = 0;
    }
}
#endif

#ifndef VERSION_DEMO
s32 player_zero_check_ground_technique(struct PlayerObj* self)
{
    if (self->unk2 == 0) {
        return 0;
    } else if (self->input_locked != 0) {
        return 0;
    } else if (func_80039F28(self) != 0) {
        return 1;
    }
    if (player_zero_check_ryuenjin(self) != 0) {
        return 1;
    }
    if (player_zero_check_raijingeki(self) != 0) {
        return 1;
    }
    return 0;
}
#endif

s32 player_zero_check_saber(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }
    player_set_animation(self, PLAYER_ANIM(0x58));
    func_8001540C(1, PLAYER_ZERO_SOUND_7, self);
    player_play_voice(self, 3);
    self->dash_momentum = 0;
    self->air_action = 0;
    self->unk5 = PLAYER_ZERO_SABER;
    self->unk6 = 0;
    player_zero_saber(self);
    return 1;
}

s32 player_zero_check_jump_slash(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }
#ifdef VERSION_DEMO
    player_set_animation(self, PLAYER_ANIM(0x5B));
    func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
    self->unk5 = PLAYER_ZERO_JUMP_SLASH;
    self->unk6 = 0;
#else
    if (self->boss_flags & 4) {
        player_set_animation(self, 0x64);
        func_8001540C(1, PLAYER_ZERO_SOUND_7, self);
        self->unk5 = PLAYER_ZERO_SPIN_JUMP_SLASH;
        self->unk6 = 0;
    } else {
        player_set_animation(self, 0x5B);
        func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
        self->unk5 = PLAYER_ZERO_JUMP_SLASH;
        self->unk6 = 0;
    }
#endif
    player_zero_jump_slash(self);
    return 1;
}

#ifdef VERSION_DEMO
s32 player_zero_check_fall_slash(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }
    player_set_animation(self, PLAYER_ANIM(0x5B));
    func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
    self->unk5 = PLAYER_ZERO_FALL_SLASH;
    self->unk6 = 0;
    player_zero_fall_slash(self);
    return 1;
}
#endif

#ifdef VERSION_DEMO
void func_800453F4_demo(struct PlayerObj* self);
s32 func_80044B40_demo(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }
    player_set_animation(self, 0x55);
    func_8001540C(1, 8, self);
    player_play_voice(self, 9);
    self->dash_momentum = 0;
    self->air_action = 0;
    if (self->unk15 != 0) {
        self->x_vel.val = 0x42000;
    } else {
        self->x_vel.val = 0xFFFBE000;
    }
    self->unk28 = -0x3800;
    self->y_vel.val = 0;
    self->unk2C = 0;
    self->unk5 = PLAYER_ZERO_DEMO_SLASH;
    self->unk6 = 0;
    func_800453F4_demo(self);
    return 1;
}
#endif

#ifndef VERSION_DEMO
s32 player_zero_check_fall_slash(struct PlayerObj* self)
{
    if (self->unk2 == 0) {
        return 0;
    }
    if (self->input_locked != 0) {
        return 0;
    }
    if (player_zero_check_hyouretsuzan(self) != 0) {
        return 1;
    }
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }

    if (self->boss_flags & 4) {
        player_set_animation(self, 0x64);
        func_8001540C(1, PLAYER_ZERO_SOUND_7, self);
        self->unk5 = PLAYER_ZERO_SPIN_FALL_SLASH;
        self->unk6 = 0;
    } else {
        player_set_animation(self, 0x5B);
        func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
        self->unk5 = PLAYER_ZERO_FALL_SLASH;
        self->unk6 = 0;
    }
    player_zero_fall_slash(self);
    return 1;
}
#endif

s32 player_zero_check_ladder_slash(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }
    player_set_animation(self, PLAYER_ZERO_ANIM(0x5D));
    func_8001540C(1, PLAYER_ZERO_SOUND_7, self);
    player_play_voice(self, 8);
    self->dash_momentum = 0;
    self->air_action = 0;
    self->unk5 = PLAYER_ZERO_LADDER_SLASH;
    self->unk6 = 0;
    player_zero_ladder_slash(self);
    return 1;
}

s32 player_zero_check_wall_slash(struct PlayerObj* self)
{
    if (player_zero_check_slash_input(self) == 0) {
        return 0;
    }

    player_set_animation(self, PLAYER_ZERO_ANIM(0x5E));
    func_8001540C(1, PLAYER_ZERO_SOUND_7, self);
    player_play_voice(self, 8);
    self->unk5 = PLAYER_ZERO_WALL_SLASH;
    self->unk6 = 0;
    player_zero_wall_slash(self);
    return 1;
}

s32 player_zero_check_slash_input(struct PlayerObj* self)
{
    if (self->unk2 == 0) {
        return 0;
    }
    if (self->input_locked != 0) {
        return 0;
    }
    if ((self->pressed_input & PLAYER_INPUT_SHOOT) == 0) {
        return 0;
    }
    if (self->attacking != 0) {
        return 0;
    }
    player_zero_begin_attack(self);
    return 1;
}

#ifndef VERSION_DEMO
void player_zero_begin_attack(struct PlayerObj* self)
{
    self->attacking = 1;
    self->combo = 0;
    self->afterimage = 0;
}
#endif

s32 player_zero_check_raijingeki(struct PlayerObj* self)
{
#ifdef VERSION_DEMO
    if (self->unk2 == 0)
        return 0;
    if (self->input_locked != 0)
        return 0;
#else
    if (!(self->boss_flags & 1))
        return 0;
#endif
    if (!(self->pressed_input & PLAYER_INPUT_SPECIAL))
        return 0;
    if (self->attacking != 0)
        return 0;

    player_zero_begin_attack(self);
    player_set_animation(self, PLAYER_ZERO_ANIM(0x5F));
    self->unk5 = PLAYER_ZERO_RAIJINGEKI;
    self->unk6 = 0;
    player_zero_raijingeki(self);
    return 1;
}

#ifndef VERSION_DEMO
s32 player_zero_check_hyouretsuzan(struct PlayerObj* self)
{
    if (!(self->boss_flags & 2)) {
        return 0;
    }
    if (!(self->input.buttons.held & PLAYER_INPUT_DOWN)) {
        return 0;
    }
    if (!(self->pressed_input & PLAYER_INPUT_SPECIAL)) {
        return 0;
    }
    if (self->attacking != 0) {
        return 0;
    }

    player_zero_begin_attack(self);
    player_set_animation(self, 0x61);
    player_play_voice(self, 5);
    if (self->input.buttons.held & PLAYER_INPUT_LEFT) {
        self->unk15 = 0;
    }
    if (self->input.buttons.held & PLAYER_INPUT_RIGHT) {
        self->unk15 = PLAYER_FACING_RIGHT;
    }
    self->unk5 = PLAYER_ZERO_HYOURETSUZAN;
    self->unk6 = 0;
    player_zero_hyouretsuzan(self);
    return 1;
}
#endif

#ifndef VERSION_DEMO
s32 player_zero_check_double_jump(struct PlayerObj* self)
{
    if (!(self->boss_flags & 4)) {
        return 0;
    } else if (!(self->pressed_input & PLAYER_INPUT_JUMP)) {
        return 0;
    } else {
        player_set_animation(self, 0x63);
        func_8001540C(1, 1, self);
        player_play_voice(self, 7);
        self->x_vel.val = 0;
        self->unk28 = 0;
        self->y_vel.val = FIXED(5.8125);
        self->unk2C = FIXED(0.2578125);
        self->dash_momentum = 0;
        self->air_action = 6;
        self->afterimage = 0;
        player_air_steer(self);
        self->unk5 = PLAYER_JUMP;
        self->unk6 = 0;
        return 1;
    }
}
#endif

#ifndef VERSION_DEMO
s32 player_zero_check_ryuenjin(struct PlayerObj* self)
{
    if (!(self->boss_flags & 8)) {
        return 0;
    }
    if (!(self->input.buttons.held & PLAYER_INPUT_UP)) {
        return 0;
    }
    if (!(self->pressed_input & PLAYER_INPUT_SPECIAL)) {
        return 0;
    }
    if (self->attacking != 0) {
        return 0;
    }

    player_zero_begin_attack(self);
    player_set_animation(self, 0x65);
    func_8001540C(0, PLAYER_RYUENJIN_SOUND, self);
    player_play_voice(self, 9);
    self->air_state = 1;
    SPIKE_IMMUNE_SET(*self, 1);
    self->unk5 = PLAYER_ZERO_RYUENJIN;
    self->unk6 = 0;
    player_zero_ryuenjin(self);
    return 1;
}
#endif

// player_zero_check_rakuhouha
#ifndef VERSION_DEMO
s32 func_80039F28(struct PlayerObj* arg)
{
    struct PlayerObj* player = arg;

    if (!(player->boss_flags & 0x20)) {
        return 0;
    }
    if (player->weapon_energy[0] < 0xC) {
        return 0;
    }
    if (!(player->pressed_input & 0x40)) {
        return 0;
    }
    if (player->attacking != 0) {
        return 0;
    }
    player_zero_begin_attack(arg);
    player_set_animation(arg, 0x67);
    player_play_voice(arg, 0xAU);
    player->invincibility_timer = 0;
    player->hurt_phase = 0;
    player_reset_palette(arg);
    player->air_state = 1;
    SPIKE_IMMUNE_SET(*player, 1);
    player->weapon_energy[0] -= 0xC;
    player->unk5 = 0x3A;
    player->unk6 = 0;
    player_zero_rakuhouha(arg);
    return 1;
}
#endif
#ifndef VERSION_DEMO
s32 player_zero_check_shippuuga(struct PlayerObj* self)
{
    if (self->unk2 == 0) {
        return 0;
    }
    if (self->input_locked != 0) {
        return 0;
    }
    if (((u8)self->boss_flags & 0x80) == 0) {
        return 0;
    }
    if ((self->pressed_input & PLAYER_INPUT_SPECIAL) == 0) {
        return 0;
    }
    if (self->attacking != 0) {
        return 0;
    }
    self->attacking = 1;
    self->combo = 0;
    player_clear_dash(self);
    player_set_animation(self, 0x68);
    func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
    player_play_voice(self, 9);
    if (self->unk15 != 0) {
        self->x_vel.val = FIXED(4.125);
    } else {
        self->x_vel.val = FIXED(-4.125);
    }
    self->unk28 = FIXED(-0.21875);
    self->y_vel.val = 0;
    self->unk2C = 0;
    self->unk5 = PLAYER_ZERO_SHIPPUUGA;
    self->unk6 = 0;
    player_zero_shippuuga(self);
    return 1;
}
#endif

#ifdef VERSION_DEMO
s32 func_80044FA0_demo(struct PlayerObj* self);
s32 func_80045980_demo(struct PlayerObj* self, s32 index);
s32 func_80045A4C_demo(struct PlayerObj* self, s32 index);
#endif

void player_zero_saber(struct PlayerObj* self)
{
    if (self->unk6 == 0) {
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
        player_zero_saber_on_event(self, 0x18);
        if (func_8003A1DC(self) != 0) {
            return;
        }
    }

    if (self->input_locked == 0) {
#ifdef VERSION_DEMO
        if (func_80044FA0_demo(self) != 0) {
            return;
        }
        if (func_80045980_demo(self, 0) != 0) {
            return;
        }
        if (func_80045A4C_demo(self, 0) != 0) {
            self->unk5 = PLAYER_ZERO_RAIJINGEKI;
            self->unk6 = 1;
            return;
        }
        if (player_zero_check_ladder_or_walk(self) != 0) {
            return;
        }
#else
        self->attacking = 0;
        if (player_check_dash_jump(self) != 0) {
            return;
        }
        if (self->animation_step.fields.event & 0x40) {
            if (player_zero_check_ground_technique(self) != 0) {
                return;
            }
            if (player_zero_check_saber(self) != 0) {
                return;
            }
            if (player_zero_check_ladder_or_walk(self) != 0) {
                return;
            }
        }
        self->attacking = 1;
#endif
    }
    player_zero_attack_finish(self);
}

// player_zero_check_combo

#if defined(MMX4_PC) || defined(MMX4_SATURN)
s32 func_8003A1DC(struct PlayerObj* arg0);
void player_zero_raijingeki(struct PlayerObj*);
#endif

s32 func_8003A1DC(struct PlayerObj* arg0)
{
    if (arg0->input_locked != 0) {
        return 0;
    }
    if (!(arg0->animation_step.fields.event & 0x20)) {
        return 0;
    }
    if (arg0->pressed_input & 0x10) {
        arg0->combo++;
        player_set_animation(arg0, arg0->combo + DEMO_ALT(0x58, 0x50));
        func_8001540C(1, player_zero_combo_sounds[arg0->combo][0], arg0);
        player_play_voice(arg0, player_zero_combo_sounds[arg0->combo][1]);
#ifdef VERSION_DEMO
        return 0;
#else
        player_zero_spawn_saber(arg0, (s8)(arg0->combo + 0x18));
        return 1;
#endif
    }
#ifdef VERSION_DEMO
    if (arg0->pressed_input & 0x20) {
        player_set_animation(arg0, 0x5F);
        arg0->combo = 1;
        arg0->unk5 = 0x36;
        arg0->unk6 = 0;
        player_zero_raijingeki(arg0);
        return 1;
    }
    return 0;
#else
    arg0->attacking = 0;
    if (player_zero_check_ryuenjin(arg0) != 0) {
        return 1;
    }
    arg0->attacking = 1;
    if (!(arg0->boss_flags & 1) || !(arg0->pressed_input & 0x20)) {
        return 0;
    }
    player_set_animation(arg0, 0x60);
    arg0->combo = 1;
    arg0->unk5 = 0x35;
    arg0->unk6 = 0;
    player_zero_raijingeki(arg0);
    return 1;
#endif
}

#ifdef VERSION_DEMO
s32 func_80044FA0_demo(struct PlayerObj* self)
{
    if (player_check_dash_jump(self) != 0) {
        self->attacking = 0;
        return 1;
    }
    return 0;
}
#endif
s32 player_zero_check_ladder_or_walk(struct PlayerObj* self)
{
#ifdef VERSION_DEMO
    if (!(self->animation_step.fields.event & 0x40)) {
        return 0;
    }
    if (player_check_ladder(self)) {
        self->attacking = 0;
        return 1;
    }
    if (player_check_walk_start(self)) {
        self->attacking = 0;
        player_enter_walk_start(self);
        return 1;
    }
#else
    if (player_check_ladder(self)) {
        return 1;
    }
    if (player_check_walk_start(self)) {
        player_enter_walk_start(self);
        return 1;
    }
#endif
    return 0;
}

void player_zero_attack_finish(struct PlayerObj* self)
{
    if (self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
        if (engine_obj.unkF != 0) {
            player_start_stage_clear(self);
            return;
        }
        if (self->script_state != 0) {
            func_80034E2C(self);
            return;
        }
        player_enter_idle(self);
    }
}

#ifdef VERSION_DEMO
s32 func_8004532C_demo(struct PlayerObj* self);

void player_zero_jump_slash(struct PlayerObj* self)
{
    if (self->unk6 == 0) {
        player_zero_spawn_saber(self, 0x1B);
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
    if (self->input_locked != 0) {
        self->y_vel.val = 0;
    }
    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_CEILING) {
        self->y_vel.val = 0;
    }
    if (!(self->input.buttons.held & PLAYER_INPUT_JUMP)) {
        self->y_vel.val = 0;
    }
    if (self->attacking != 0 && self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
    }
    if (func_8004532C_demo(self) != 0) {
        return;
    }
    player_air_steer(self);
    player_check_splash(self);
    if (self->y_vel.val <= 0) {
        if (self->attacking != 0) {
            self->unk5 = PLAYER_ZERO_FALL_SLASH;
            self->unk6 = 1;
        } else {
            player_set_animation_frame(self, 0xB, 5);
            self->unk5 = PLAYER_FALL;
            self->unk6 = 0;
        }
        self->air_state = -1;
    }
}
#else
void player_zero_jump_slash(struct PlayerObj* self)
{
    s8 saved_unk8E;

    if (self->unk6 == 0) {
        if (self->unk5 == PLAYER_ZERO_JUMP_SLASH) {
            player_zero_saber_on_event(self, 0x1B);
        }
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
        if (self->unk5 == PLAYER_ZERO_SPIN_JUMP_SLASH) {
            player_zero_saber_on_event(self, 0x22);
        }
    }
    if (self->input_locked != 0) {
        self->y_vel.val = 0;
    }
    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_CEILING) {
        self->y_vel.val = 0;
    }
    if (!(self->input.buttons.held & PLAYER_INPUT_JUMP)) {
        self->y_vel.val = 0;
    }
    if (self->attacking != 0 && self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
    }
    if (player_zero_check_jump_slash(self) != 0) {
        return;
    }
    saved_unk8E = self->attacking;
    self->attacking = 0;
    if ((self->animation_step.fields.event & 0x40) && player_zero_check_jump_slash(self) != 0) {
        return;
    }
    if (self->unk8A.bytes.high == 0) {
        if (player_check_ladder_air(self) != 0) {
            return;
        }
        if (player_check_wall(self) != 0) {
            return;
        }
        if (player_check_air_move(self) != 0) {
            return;
        }
    } else {
        self->unk8A.bytes.high--;
    }

    self->attacking = saved_unk8E;
    player_air_steer(self);
    player_check_splash(self);
    if (self->y_vel.val <= 0) {
        if (self->attacking != 0) {
            if (self->unk5 == PLAYER_ZERO_JUMP_SLASH) {
                self->unk5 = PLAYER_ZERO_FALL_SLASH;
            } else {
                self->unk5 = PLAYER_ZERO_SPIN_FALL_SLASH;
            }
            self->unk6 = 1;
        } else {
            player_set_animation_frame(self, 0xB, 5);
            self->unk8A.bytes.low = 0;
            self->unk5 = PLAYER_FALL;
            self->unk6 = 0;
        }
        self->air_state = -1;
    }
}
#endif

#ifdef VERSION_DEMO
void player_zero_fall_slash(struct PlayerObj* self)
{
    u8 duration;

    if (self->unk6 == 0) {
        player_zero_spawn_saber(self, 0x1B);
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
    if (self->attacking != 0 && self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
    }
    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
        if (self->attacking != 0) {
            duration = self->animation_step.fields.duration;
            player_set_animation_frame(self, 0x54, self->animation_step.fields.event & 0x1F);
            self->unk5 = PLAYER_ZERO_SABER;
            self->animation_step.fields.duration = duration;
            self->air_state = 0;
            self->unk6 = 1;
        } else {
            player_enter_land(self);
        }
        return;
    }
    if (func_8004532C_demo(self) != 0) {
        return;
    }
    player_air_steer(self);
    player_check_splash(self);
    if (self->attacking == 0) {
        player_set_animation_frame(self, 0xB, 5);
        self->unk8A.bytes.low = 0;
        self->unk5 = PLAYER_FALL;
        self->unk6 = 0;
    }
}
#else
void player_zero_fall_slash(struct PlayerObj* self)
{
    u8 duration;
    u8 saved_unk8E;

    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
        self->air_state = 0;
        self->dash_momentum = 0;
        self->air_action = 0;
        self->afterimage = 0;
        if (self->attacking != 0) {
            if (self->unk5 == PLAYER_ZERO_FALL_SLASH) {
                duration = self->animation_step.fields.duration;
                player_set_animation_frame(self, 0x5C, self->animation_step.fields.event & 0x1F);
                self->animation_step.fields.duration = duration;
                player_zero_spawn_saber(self, 0x1C);
                self->unk5 = PLAYER_ZERO_SABER;
                self->unk6 = 1;
                return;
            }
            self->attacking = 0;
            player_enter_land(self);
        } else {
            player_enter_land(self);
        }
        return;
    }

    if (self->unk6 == 0) {
        if (self->unk5 == PLAYER_ZERO_FALL_SLASH) {
            player_zero_saber_on_event(self, 0x1B);
        }
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
        if (self->unk5 == PLAYER_ZERO_SPIN_FALL_SLASH) {
            player_zero_saber_on_event(self, 0x22);
        }
    }

    if (self->attacking != 0 && self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
    }
    if (player_zero_check_fall_slash(self) != 0) {
        return;
    }
    saved_unk8E = self->attacking;
    self->attacking = 0;
    if ((self->animation_step.fields.event & 0x40) && player_zero_check_fall_slash(self) != 0) {
        return;
    }
    if (player_check_ladder_air(self) != 0) {
        return;
    }
    if (player_check_wall(self) != 0) {
        return;
    }
    if (player_check_air_move(self) != 0) {
        return;
    }

    self->attacking = saved_unk8E;
    player_air_steer(self);
    player_check_splash(self);
    if (self->attacking == 0) {
        player_set_animation_frame(self, 0xB, 5);
        self->unk5 = PLAYER_FALL;
        self->unk6 = 0;
    }
}
#endif

#ifdef VERSION_DEMO
s32 func_80045554_demo(struct PlayerObj* self);

s32 func_8004532C_demo(struct PlayerObj* self)
{
    if (self->input_locked != 0) {
        return 0;
    }
    if (player_check_wall(self) != 0) {
        self->attacking = 0;
        return 1;
    }
    if ((self->armor_parts & 8) && self->air_action == 0 && player_check_dash_input(self) != 0) {
        self->attacking = 0;
        player_enter_air_dash(self);
        return 1;
    }
    if (func_80045980_demo(self, 1) != 0) {
        player_zero_spawn_saber(self, 0x1B);
        player_air_steer(self);
        player_check_splash(self);
        return 1;
    }
    return 0;
}

void func_800453F4_demo(struct PlayerObj* self)
{
    u8 side_mask;

    if (self->unk6 == 0) {
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
    player_zero_spawn_saber(self, 0x1D);
    if (func_80045554_demo(self) != 0) {
        return;
    }
    if (self->animation_step.fields.event & 0x20) {
        self->animation_step.fields.event = 0;
        self->x_vel.val = 0;
    }
    if (self->unk15 != 0) {
        side_mask = PLAYER_COLLIDE_RIGHT;
    } else {
        side_mask = PLAYER_COLLIDE_LEFT;
    }
    if (self->unk88.bytes.collision_flags & side_mask) {
        self->x_vel.val = 0;
    }
    if (self->x_vel.val != 0) {
        move_with_gravity(ANIMATED_OBJECT(self));
    }
    if (self->unk15 != 0) {
        if (self->x_vel.val < 0) {
            self->x_vel.val = 0;
        }
    } else {
        if (self->x_vel.val > 0) {
            self->x_vel.val = 0;
        }
    }
    if (self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
        if (engine_obj.unkF != 0) {
            player_start_stage_clear(self);
            return;
        }
        if (self->script_state != 0) {
            func_80034E2C(self);
            return;
        }
        player_enter_idle(self);
    }
}
#endif

#ifdef VERSION_DEMO
s32 func_80045554_demo(struct PlayerObj* self)
{
    if (self->input_locked != 0) {
        return 0;
    }
    if (!(self->animation_step.fields.event & 0x40)) {
        return 0;
    }
    if (player_check_ladder(self)) {
        self->attacking = 0;
        return 1;
    }
    if (func_80045980_demo(self, 0) != 0) {
        self->unk5 = PLAYER_ZERO_SABER;
        self->unk6 = 1;
        return 1;
    }
    if (player_check_dash_jump(self)) {
        self->attacking = 0;
        return 1;
    }
    if (player_check_walk_start(self)) {
        self->attacking = 0;
        player_enter_walk_start(self);
        return 1;
    }
    return 0;
}
#endif

#ifdef VERSION_DEMO
s32 func_80045980_demo(struct PlayerObj* self, s32 index);
void func_80040A9C_demo(struct PlayerObj* self);
#define ZERO_SABER_CHAIN(self, check, index)    \
    if (func_80045980_demo(self, index) != 0) { \
        return;                                 \
    }
#else
#define ZERO_SABER_CHAIN(self, check, index) \
    (self)->attacking = 0;                   \
    if (check(self) != 0) {                  \
        return;                              \
    }                                        \
    (self)->attacking = 1;
#endif

void player_zero_ladder_slash(struct PlayerObj* self)
{
    s8 state;

    if (player_check_off_ladder(self) != 0) {
        self->attacking = 0;
        return;
    }

    state = self->unk6;
    if (state == 0) {
        self->unk6 = state + 1;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }

    player_zero_saber_on_event(self, 0x1E);
    if ((u8)self->animation_step.fields.event & 0x40) {
        ZERO_SABER_CHAIN(self, player_zero_check_ladder_slash, 2);
    }

#ifndef VERSION_DEMO
    if (self->pressed_input & PLAYER_INPUT_LEFT) {
        self->unk15 = 0;
    }
    if (self->pressed_input & PLAYER_INPUT_RIGHT) {
        self->unk15 = PLAYER_FACING_RIGHT;
    }
#endif
    if (self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
        player_set_animation_frame(self, PLAYER_ANIM(0x1F), 2);
        player_enter_ladder_up(self);
    }
}

void player_zero_wall_slash(struct PlayerObj* self)
{
    u8 collision_flags;
    s8 substate;
    u32 airborne;

    collision_flags = self->unk88.bytes.collision_flags;
    if (collision_flags & PLAYER_COLLIDE_GROUND) {
        self->attacking = 0;
        player_enter_land(self);
        return;
    }
#ifdef VERSION_DEMO
    if (self->input_locked != 0) {
        self->attacking = 0;
        func_80040540_demo(self);
        return;
    }
    if (!(collision_flags & (PLAYER_COLLIDE_RIGHT | PLAYER_COLLIDE_LEFT))) {
        self->attacking = 0;
        func_80040A9C_demo(self);
        return;
    }
#else
    airborne = 0;
    if (self->input_locked != 0) {
        airborne = 1;
    }
    if (!(collision_flags & (PLAYER_COLLIDE_RIGHT | PLAYER_COLLIDE_LEFT))) {
        airborne = 1;
    }
    if (airborne) {
        self->attacking = 0;
        player_enter_fall(self);
        return;
    }
#endif
    if (player_check_wall_jump(self) != 0) {
        self->attacking = 0;
        return;
    }
    if (player_is_pushing_wall(self) != 0) {
        substate = self->unk6;
        if (substate == 0) {
            self->unk6 = substate + 1;
        } else {
            animate_object(ANIMATED_OBJECT(self));
        }
        player_zero_saber_on_event(self, 0x1F);
        if (self->animation_step.fields.event & 0x40) {
            ZERO_SABER_CHAIN(self, player_zero_check_wall_slash, 3);
        }
        move_object(MOVING_OBJECT(self));
        player_check_splash(self);
        if (self->animation_step.fields.relative_step == 0) {
            self->attacking = 0;
            player_set_animation(self, 0xF);
            self->unk5 = PLAYER_WALL_SLIDE;
            self->unk6 = 0;
        }
    } else {
        self->attacking = 0;
        func_80034B64(self);
    }
}

void player_zero_raijingeki(struct PlayerObj* self)
{
    if (self->unk6 == 0) {
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
    player_zero_saber_on_event(self, 0x20);
    if (self->animation_step.fields.event & 0x10) {
        self->animation_step.fields.event = 0;
        func_8001540C(1, PLAYER_ZERO_SOUND_8, self);
        player_play_voice(self, DEMO_ALT(6, 0xA));
    }
    if (self->input_locked == 0) {
#ifdef VERSION_DEMO
        if (func_80044FA0_demo(self) != 0) {
            return;
        }
        if (func_80045980_demo(self, 0) != 0) {
            self->unk5 = PLAYER_ZERO_SABER;
            self->unk6 = 1;
            return;
        }
        if (func_80045A4C_demo(self, 0) != 0) {
            return;
        }
        if (player_zero_check_ladder_or_walk(self) != 0) {
            return;
        }
#else
        self->attacking = 0;
        if (player_check_dash_jump(self) != 0) {
            return;
        }
        if (self->animation_step.fields.event & 0x40) {
            if (player_zero_check_ground_technique(self) != 0) {
                return;
            }
            if (player_zero_check_saber(self) != 0) {
                return;
            }
            if (player_zero_check_ladder_or_walk(self) != 0) {
                return;
            }
        }
        self->attacking = 1;
#endif
    }
    player_zero_attack_finish(self);
}

#ifndef VERSION_DEMO
void player_zero_hyouretsuzan(struct PlayerObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    player_zero_hyouretsuzan_funcs[self->unk6](self);
}
#endif

#ifndef VERSION_DEMO
void player_zero_hyouretsuzan_start(struct PlayerObj* self)
{
    player_zero_saber_on_event(self, 0x21);

    if (self->input_locked == 0) {
        if (self->input.buttons.held & PLAYER_INPUT_LEFT) {
            self->unk15 = 0;
        }
        if (self->input.buttons.held & PLAYER_INPUT_RIGHT) {
            self->unk15 = PLAYER_FACING_RIGHT;
        }
    }

    if (self->animation_step.fields.event & 0x10) {
        self->animation_step.fields.event = 0;
        self->x_vel.val = 0;
        self->unk28 = 0;
        self->y_vel.val = FIXED(-3);
        self->unk2C = FIXED(0.2578125);
        self->air_state = -1;
        self->unk6++;
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_hyouretsuzan_drop(struct PlayerObj* self)
{
    struct MiscObj* debris;
    u32 i;

    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
        player_set_animation(self, 0x62);
        i = 0;
        self->air_state = 0;
        self->dash_momentum = 0;
        self->air_action = 0;
        self->afterimage = 0;
        do {
            debris = find_free_misc_obj();
            if (debris != NULL) {
                debris->active = 0x21;
                debris->id = 0x2F;
                debris->unk2 = 0;
                debris->bg_offset = self->bg_offset;
                if (self->unk15 == 0) {
                    debris->x_pos.i.hi = self->x_pos.i.hi - 0x10;
                } else {
                    debris->x_pos.i.hi = self->x_pos.i.hi + 0x10;
                }
                debris->y_pos.i.hi = self->y_pos.i.hi;
            }
            i++;
        } while (i < 8);
        func_8001540C(0, PLAYER_HYOURETSUZAN_SOUND, self);
        self->unk6++;
        return;
    }

    self->attacking = 0;
    if (player_check_ladder_air(self) == 0 && player_check_wall(self) == 0 && player_check_air_move(self) == 0) {
        self->attacking = 1;
        self->x_vel.val = 0;
        if (self->input_locked == 0) {
            if (self->input.buttons.held & PLAYER_INPUT_LEFT) {
                self->x_vel.val = FIXED(-1.5);
            }
            if (self->input.buttons.held & PLAYER_INPUT_RIGHT) {
                self->x_vel.val = FIXED(1.5);
            }
        }
        move_with_gravity(ANIMATED_OBJECT(self));
        player_check_splash(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_hyouretsuzan_land(struct PlayerObj* self)
{
    if (self->input_locked == 0) {
        self->attacking = 0;
        if (player_check_dash_jump(self) != 0) {
            return;
        }
        if (self->animation_step.fields.event & 0x40) {
            if (player_zero_check_ground_technique(self) != 0) {
                return;
            }
            if (player_zero_check_saber(self) != 0) {
                return;
            }
            if (player_zero_check_ladder_or_walk(self) != 0) {
                return;
            }
        }
        self->attacking = 1;
    }
    player_zero_attack_finish(self);
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin(struct PlayerObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    player_zero_ryuenjin_funcs[self->unk6](self);
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin_start(struct PlayerObj* self)
{
    player_zero_saber_on_event(self, 0x23);
    if (self->animation_step.fields.event & 0x20) {
        self->animation_step.fields.event &= 0x1F;
        if (self->unk15 != 0) {
            self->x_vel.val = FIXED(4);
        } else {
            self->x_vel.val = -FIXED(4);
        }
        self->unk28 = -FIXED(0.25);
        self->y_vel.val = FIXED(6.75);
        self->unk2C = FIXED(0.2578125);
        SPIKE_IMMUNE_SET(*self, 0);
        self->unk6++;
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin_rise(struct PlayerObj* self)
{
    if (player_leap_check_peak(self) == 0) {
        player_leap_check_wall(self);
        player_zero_ryuenjin_spawn_flame(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin_peak(struct PlayerObj* self)
{
    if (player_leap_check_peak(self) == 0) {
        player_zero_ryuenjin_spawn_flame(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin_fall(struct PlayerObj* self)
{
    if (self->unk88.bytes.collision_flags & PLAYER_COLLIDE_GROUND) {
        self->attacking = 0;
        player_enter_land(self);
        return;
    }

    move_with_gravity(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.relative_step == 0) {
        player_set_animation_frame(self, 0xB, 4);
        self->attacking = 0;
        self->unk5 = PLAYER_FALL;
        self->unk6 = 0;
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_ryuenjin_spawn_flame(struct PlayerObj* self)
{
    struct MiscObj* obj;

    if (!(PLAYER_FRAME_COUNTER & 1)) {
        self->animation_step.fields.event &= 0xFE;
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x21;
            obj->id = 0x30;
            obj->unk2 = 0;
            obj->bg_offset = self->bg_offset;
        }
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_rakuhouha(struct PlayerObj* self)
{
    u32 i;
    s32* sprite_frames;
    struct VisualObj* visual_obj;
    struct WeaponObj* weapon;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event = 0;
        visual_obj = find_free_visual_obj();
        if (visual_obj != NULL) {
            visual_obj->active = 0x21;
            visual_obj->id = 3;
            visual_obj->unk2 = 0xD;
            visual_obj->bg_offset = self->bg_offset;
            sprite_frames = SP_SPRITE_FRAMES;
            visual_obj->unk3C = (u8*)sprite_frames + sprite_frames[6];
            visual_obj->animation_table = D_8011C018;
            visual_obj->unk40 = PLAYER_EFFECT_TEXTURE_BASE;
            visual_obj->unk42 = PLAYER_PALETTE_BASE + 3;
            visual_obj->unk16 = 0;
            visual_obj->x_pos.val = self->x_pos.val;
            visual_obj->y_pos.val = self->y_pos.val;
            visual_obj->unk15 = self->unk15;
        }
    }
    if (self->animation_step.fields.event & 0x40) {
        self->animation_step.fields.event = 0;
        i = 0;
        do {
            weapon = find_free_weapon_obj();
            if (weapon != NULL) {
                weapon->active = 0x21;
                weapon->id = 0x24;
                weapon->unk2 = i;
                weapon->bg_offset = self->bg_offset;
            }
            i++;
        } while (i < 9);
    }
    if (self->animation_step.fields.relative_step == 0) {
        self->attacking = 0;
        SPIKE_IMMUNE_SET(*self, 0);
        player_enter_land_or_fall(self);
    }
}
#endif

#ifndef VERSION_DEMO
void player_zero_saber_on_event(struct PlayerObj* self, s8 saber_id)
{
    if (self->animation_step.fields.event & 0x80) {
        self->animation_step.fields.event &= 0x7F;
        player_zero_spawn_saber(self, saber_id);
    }
}
#endif

void player_zero_spawn_saber(struct PlayerObj* self, s8 saber_id)
{
    struct WeaponObj* weapon;

#ifdef VERSION_DEMO
    if (!(self->animation_step.fields.event & 0x80)) {
        return;
    }
    self->animation_step.fields.event &= 0x7F;
#endif
    weapon = find_free_weapon_obj();
    if (weapon != NULL) {
        weapon->active = 1;
        weapon->id = saber_id;
        weapon->unk2 = self->combo;
        weapon->bg_offset = self->bg_offset;
#ifndef VERSION_DEMO
        weapon->unk84.word = self->unk17;
#endif
    }
}

#ifdef VERSION_DEMO
extern u8 D_800CC868_demo[][3];
extern u8 D_800CC874_demo[][3];

s32 func_80045980_demo(struct PlayerObj* self, s32 index)
{
    if (self->input_locked != 0) {
        return 0;
    }
    if (!(self->animation_step.fields.event & 0x40)) {
        return 0;
    }
    if (self->pressed_input & 0x10) {
        player_set_animation(self, D_800CC868_demo[index][0]);
        if (D_800CC868_demo[index][1] != 0) {
            func_8001540C(1, D_800CC868_demo[index][1], self);
        }
        if (D_800CC868_demo[index][2] != 0) {
            player_play_voice(self, D_800CC868_demo[index][2]);
        }
        self->combo = 0;
        return 1;
    }
    return 0;
}

s32 func_80045A4C_demo(struct PlayerObj* self, s32 index)
{
    if (self->input_locked != 0) {
        return 0;
    }
    if (!(self->animation_step.fields.event & 0x40)) {
        return 0;
    }
    if (self->pressed_input & 0x20) {
        player_set_animation(self, D_800CC874_demo[index][0]);
        if (D_800CC874_demo[index][1] != 0) {
            func_8001540C(1, D_800CC874_demo[index][1], self);
        }
        if (D_800CC874_demo[index][2] != 0) {
            player_play_voice(self, D_800CC874_demo[index][2]);
        }
        self->combo = 0;
        return 1;
    }
    return 0;
}
#endif

#ifndef VERSION_DEMO
void player_zero_shippuuga(struct PlayerObj* self)
{
    u8 side_mask;

    if (self->unk6 == 0) {
        self->unk6++;
    } else {
        animate_object(ANIMATED_OBJECT(self));
    }
    player_zero_saber_on_event(self, 0x1D);
    if (player_zero_shippuuga_cancel(self) == 0) {
        if (self->animation_step.fields.event & 0x20) {
            self->animation_step.fields.event = 0;
            self->x_vel.val = 0;
        }
        if (self->unk15 != 0) {
            if (self->x_vel.val < 0) {
                self->x_vel.val = 0;
            }
            side_mask = PLAYER_COLLIDE_RIGHT;
        } else {
            if (self->x_vel.val > 0) {
                self->x_vel.val = 0;
            }
            side_mask = PLAYER_COLLIDE_LEFT;
        }
        if (self->unk88.bytes.collision_flags & side_mask) {
            self->x_vel.val = 0;
        }
        if (self->x_vel.val != 0) {
            move_with_gravity(ANIMATED_OBJECT(self));
        }
        player_zero_attack_finish(self);
    }
}
#endif

#ifndef VERSION_DEMO
s32 player_zero_shippuuga_cancel(struct PlayerObj* self)
{
    if (self->input_locked != 0) {
        return 0;
    }
    if (!(self->animation_step.fields.event & 0x40)) {
        return 0;
    }

    self->attacking = 0;
    if (player_check_ladder(self) != 0) {
        return 1;
    }
    if (player_zero_check_ground_technique(self) != 0) {
        return 1;
    }
    if (player_check_dash_jump_walk(self) != 0) {
        return 1;
    }
    if (player_zero_check_saber(self) != 0) {
        return 1;
    }
    self->attacking = 1;
    return 0;
}
#endif

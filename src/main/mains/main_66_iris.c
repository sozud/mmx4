// MainObj, main_object_update_funcs[66]
// 800806A0..80082434
#include "common.h"
#include "weapon_resources.h"
#include "main/mains/main_66_iris.h"
#include "main/objects.h"
#include "main/player_common.h"
#include "main/128C4.h"
#include "main/55C4.h"
#include "main/collision.h"
#include "main/collision_bounds.h"
#include "main/object_motion.h"
#include "main/1E1BC.h"

#if defined(MMX4_PC) || defined(MMX4_SATURN)
#include "main/1E1BC.h"
#endif

void iris_face_player(struct MainObj* self);

void iris_death(struct BarObj* arg0);
void iris_despawn(struct MainObj*);

void iris_robot_decide(struct MainObj* arg0);
void iris_intro(struct MainObj* arg0);
void iris_robot_hover(struct MainObj* arg0);
void iris_robot_dash(struct MainObj* arg0);
void iris_robot_release_crystal(struct MainObj* arg0);

void iris_crystal_drop(struct MainObj* arg0);

// iris_death_funcs
extern void (*iris_death_funcs[])(struct MainObj*);
void iris_death_start(struct MainObj*);

void iris_death_wait_explosion(struct MainObj*);
void iris_death_finish(struct MainObj*);

// iris_intro_funcs
extern void (*iris_intro_funcs[])(struct MainObj*);
void iris_intro_wait_player(struct MainObj*);
void iris_intro_wait_camera(struct MainObj*);
void iris_intro_warning(struct MainObj*);
void iris_intro_wait_warning(struct MainObj*);
void iris_intro_dialogue(struct MainObj*);
void iris_intro_wait_dialogue(struct MainObj*);

void iris_intro_wait_transform(struct MainObj* arg0);
void iris_intro_transform(struct MainObj*);
void iris_intro_pose(struct MainObj*);
void iris_intro_voice(struct MainObj*);
void iris_intro_fill_health(struct MainObj*);

// iris_robot_hover_funcs
extern void (*iris_robot_hover_funcs[])(struct MainObj*);

// iris_robot_dash_funcs
extern void (*iris_robot_dash_funcs[])(struct MainObj*);
void iris_robot_dash_land(struct MainObj*);
void func_800818C4(struct MainObj*);
void iris_robot_dash_run(struct MainObj*);

void func_80081AD0(struct MainObj*);

// iris_robot_release_crystal_funcs
extern void (*iris_robot_release_crystal_funcs[])(struct MainObj*);

void iris_robot_release_crystal_wait(struct MainObj*);
void iris_robot_release_crystal_finish(struct MainObj*);

// iris_crystal_drop_funcs
extern void (*iris_crystal_drop_funcs[])(struct MainObj*);
void iris_crystal_drop_fall(struct MainObj*);
void iris_crystal_drop_chase(struct MainObj*);
void iris_crystal_drop_aim(struct MainObj* arg0);

void iris_crystal_drop_return(struct MainObj*);

extern void (*iris_state_funcs[])(struct MainObj*);

void iris_update(struct MainObj* self)
{
    iris_state_funcs[self->state](self);
    if (self->unk2 == 0) {
        CollisionRelated(PLAYER_OBJECT(self));
    }
}

// iris_init
#if defined(MMX4_PC) || defined(MMX4_SATURN)
ret_s8 func_8002DD04(struct MainObj* object);
#endif

extern void* iris_animations[];
extern struct Unk_unk68 D_801035BC;
extern struct Unk_unk68 D_801035C4;
extern struct Unk_unk68 D_801035C8;
extern struct Unk_unk68 D_801035C0;
extern struct Unk_unk68 D_801035CC;
#if defined(MMX4_PC) || defined(MMX4_SATURN)
void func_80080700(struct MainObj* self);
void func_80080834(struct MainObj* self);
void func_80081718(struct MainObj* self);
void func_80081BA0(struct MainObj* self);
void func_80081E44(struct MainObj* self);
extern struct Unk_unk68 D_80107DFC[];
void iris_face_player(struct MainObj*);
extern ret_u8 func_8002938C(s32);
#endif

void func_80080700(struct MainObj* self)
{
    if (engine_obj.cur_character == 0) {
        despawn_object_permanently(OBJECT_HEADER(self));
        return;
    }
    self->hp = 0;
    self->contact_damage = 4;
    self->invincibility_timer = 0;
    self->collision_data = D_80107DFC;
    self->unk40 = OBJECT_STAGE_TEXTURE(func_8002938C(0x42));
    self->bg_offset = g_Player.bg_offset;
    self->unk18 = self->x_pos;
    self->unk1C = self->y_pos;
    self->x_speed = 0;
    self->y_speed = 0;
    self->x_accel = 0;
    self->gravity = 0;
    self->air_state = 0;
    self->animation_table = (const u8* const*)iris_animations;
    self->unk16 = VISUAL_SATURN_LAYER(6);
    self->unk2 = 0;
    self->terrain_box = &D_801035CC;
    self->hurt_box = &D_801035C0;
    self->attack_box = &D_801035BC;
    self->unk15 = 0;
    set_animation(self, 9);
    self->ext.main_66.drone_count = 0;
    self->ext.main_66.hover_timer = 0xF0;
    self->ext.main_66.crystal_released = 0;
    self->ext.main_66.release_countdown = 8;
    self->ext.main_66.flash_timer = 0;
    self->ext.main_66.blink_timer = 0;
    self->ext.main_66.active = 0;
    self->state = 1;
    self->unk5 = 2;
    self->unk6 = 0;
}

// iris_run
void func_80080834(struct MainObj* self)
{
    struct MiscObj* misc;
    struct ShotObj* shot;
    s32 hit;
    s32 i;
    u8 first;
    u8 value;

    self->unk18.val = self->x_pos.val;
    self->unk1C.val = self->y_pos.val;
    if (self->ext.main_66.active != 0 && self->unk5 == 3) {
        if (--self->ext.main_66.hover_timer == 0) {
            self->y_speed = -0x20000;
            self->x_speed = 0;
            set_animation(self, 2);
            self->collision_data = D_80107E84;
            self->unk5 = 4;
            self->unk6 = 0;
        } else if (self->ext.main_66.crystal_released == 0 && g_Player.hp < 8) {
            set_animation(self, 0x20);
            self->collision_data = D_80107E84;
            self->unk5 = 5;
            self->unk6 = 0;
        }
    }
    iris_step_funcs[self->unk5](self);
    if (self->ext.main_66.active != 0) {
        if (self->unk2 == 0) {
            self->hp = 0x7F;
            hit = func_8002DD04(self);
            self->hp = 0x30;
        } else {
            hit = func_8002DD04(self);
        }
        if (self->ext.main_66.flash_timer != 0) {
            if (self->ext.main_66.blink_timer != 0) {
                if (--self->ext.main_66.blink_timer & 1) {
                    self->unk42 |= 0x8000;
                    self->ext.main_66.partner->unk42 |= 0x8000;
                } else {
                    self->unk42 &= 0x7FFF;
                    self->ext.main_66.partner->unk42 &= 0x7FFF;
                }
            }
            if (--self->ext.main_66.flash_timer == 0) {
                if (self->ext.main_66.crystal_released != 0) {
                    self->ext.main_66.partner->unk42 &= 0x7FFF;
                }
                if (self->unk2 != 0) {
                    self->collision_data = D_80107E84;
                }
                self->unk42 &= 0x7FFF;
                self->invincibility_timer = 0;
            }
        }
        if (hit < 0) {
            STOP_SOUND(2, 0xE1, 0x6);
            SPIKE_IMMUNE_SET(g_Player, 1);
            self->state = 2;
            self->unk5 = 0;
            self->ext.main_66.partner->state = 3;
            self->ext.main_66.partner->unk5 = 0;
            return;
        }
        if (hit != 0 && hit != 0x7F) {
            if (self->unk2 == 0) {
                self->ext.main_66.flash_timer = 0x18;
                self->invincibility_timer = 1;
                misc = find_free_misc_obj();
                if (misc != NULL) {
                    misc->active = 0x41;
                    misc->id = 0x16;
                    misc->unk2 = 8;
                    misc->bg_offset = self->bg_offset;
                    misc->animation_table = (u32**)self->animation_table;
                    misc->unk40 = self->unk40;
                    misc->unk3C = (void*)self->sprite_frames;
                    misc->unk42 = self->unk42 & 0x7FFF;
                    misc->ext.unk.unk50 = (void*)self;
                    set_animation(misc, 0x22);
                    misc->ext.unk.unk56.byte = 0x12;
                    misc->unk5 = 0;
                    misc->unk6 = 1;
                }
                if (self->unk5 != 4) {
                    for (i = 0; i < 2; i++) {
                        if ((s8)self->ext.main_66.drone_count == 0x10) {
                            continue;
                        }
                        self->ext.main_66.drone_count++;
                        shot = find_free_shot_obj();
                        if (shot == NULL) {
                            continue;
                        }
                        shot->active = 0x41;
                        shot->id = 0x2C;
                        shot->unk2 = i;
                        if (i == 0) {
                            first = (u32)(get_random() & 0xFF) % 9;
                            shot->unk84.value = first;
                        } else {
                            do {
                                value = (u32)(get_random() & 0xFF) % 9;
                                shot->unk84.value = value;
                            } while (first == value);
                        }
                        if (self->unk15 != 0) {
                            shot->unk84.value += 8;
                        }
                        shot->x_pos.val = self->x_pos.val;
                        shot->y_pos.val = self->y_pos.val;
                        shot->unk67 = 0;
                        shot->bg_offset = self->bg_offset;
                        shot->animation_table = (u32**)self->animation_table;
                        shot->unk40 = self->unk40;
                        shot->unk3C = (void*)self->sprite_frames;
                        shot->unk42 = self->unk42 & 0x7FFF;
                        shot->unk15 = self->unk15;
                        shot->unk7C = WEAPON_OBJECT(self);
                        shot->state = 0;
                    }
                }
            } else {
                self->ext.main_66.flash_timer = 0x18;
                self->ext.main_66.blink_timer = 0x18;
                self->collision_data = D_801060F0;
            }
        }
        if (self->unk2 == 0) {
            self->unk42 &= 0x7FFF;
        } else {
            self->ext.main_66.partner->unk42 = self->unk42;
        }
        func_8002D9BC(self);
    }
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
}

void iris_death(struct BarObj* self)
{
    iris_death_funcs[self->unk5](self);
}

void iris_death_start(struct MainObj* self)
{
    g_Player.stun_timer = 0;
    player_start_script_action(0x14, g_Player.unk15);
    self->unk5 = 1;
    self->unk42 &= 0x7FFF;
    self->ext.main_66.partner->unk42 &= 0x7FFF;
    set_animation(self->ext.main_66.partner, 8);
    self->unk7C = 0x7F;
    self->unk7E = 0x19;
    self->invincibility_timer = 0x19;
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
}

// iris_death_blink
void func_80080DF4(struct MainObj* self)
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
            self->ext.main_66.effect = effect;
        }
    }
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
    if (self->unk7E-- == 0) {
        self->unk42 ^= 0x8000;
        self->ext.main_66.partner->unk42 ^= 0x8000;
        if ((self->invincibility_timer -= 5) > 0x19) {
            self->invincibility_timer = 0;
        }
        self->unk7E = self->invincibility_timer <= 5 ? 5 : self->invincibility_timer;
    }
}

void iris_death_wait_explosion(struct MainObj* self)
{
    struct EffectObj* effect;
    struct MainObj* linked;

    self->on_screen = 0;
    self->ext.main_66.partner->on_screen = 0;
    self->on_screen = 0;
    effect = self->ext.main_66.effect;

    if (effect->active != 0) {
        if (effect->unk7 == 0) {
            if (self->unk7E-- == 0) {
                linked = self->ext.main_66.partner;
                linked->unk42 ^= 0x8000;
                self->unk42 ^= 0x8000;
                self->unk7E = 5;
            }
            update_on_screen(BASE_OBJECT(self->ext.main_66.partner), 0x60, 0x60);
            update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
        } else {
            linked = self->ext.main_66.partner;
            if (linked->active != 0) {
                linked->unk5 = 1;
            }
            self->unk15 = self->ext.main_66.partner->unk15 ^ PLAYER_FACING_RIGHT;
            self->x_pos.i.hi = self->ext.main_66.partner->x_pos.i.hi;
            self->y_pos.i.hi = 0x1CA;
            self->unk16 = 0;
            set_animation(self, 0x23);
            update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
        }
        return;
    }

    if (g_Player.x_pos.i.hi > self->x_pos.i.hi) {
        player_start_script_action(0x14, 0);
    } else {
        player_start_script_action(0x14, PLAYER_FACING_RIGHT);
    }
    engine_obj.enable_boss = 0;
    engine_obj.boss_ptr = 0;
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
    self->unk7C = 0x3C;
    self->unk5 = 3;
}

void iris_death_finish(struct MainObj* self)
{
    if (--self->unk7C == 0) {
        engine_obj.unkF = 0x40;
    }
    update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
}

void iris_despawn(struct MainObj* self)
{
    if (self->unk5 == 0) {
        update_on_screen(BASE_OBJECT(self), 0x60, 0x60);
    } else {
        self->on_screen = 0;
        ZeroObjectState(OBJECT_HEADER(self));
    }
}

void iris_robot_decide(struct MainObj* self)
{
    if ((self->ext.main_66.crystal_released == 0) && (--self->ext.main_66.release_countdown == 0)) {
        set_animation(self, 0x20);
        self->collision_data = (const u16*)D_80107E84;
        self->unk5 = 5;
        self->unk6 = 0;
    } else {
        set_animation(self, 1);
#ifdef MMX4_GAMECUBE
        stop_sound(2, 0xE1);
#endif
        func_8001540C(2, SATURN_SOUND(0xE1, 0xA2), self);
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void iris_intro(struct MainObj* self)
{
    iris_intro_funcs[self->unk6](self);
}

void iris_intro_wait_player(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (g_Player.x_pos.i.hi >= 0x80B) {
        background_objects[0].unk26 = 0x7F0;
        background_objects[0].unk24 = 0x830;
        self->unk6 = 1;
    }
}

void iris_intro_wait_camera(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (background_objects[0].x_pos.i.hi == 0x7F0) {
        player_start_script_action(0x15, 0);
        self->unk6 = 2;
    }
}

void iris_intro_warning(struct MainObj* self)
{
    struct EffectObj* effect;

    animate_object(ANIMATED_OBJECT(self));
    if (g_Player.script_state == -1) {
        effect = find_free_effect_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x18;
            self->ext.main_66.effect = effect;
        }
        self->unk6 = 3;
    }
}

void iris_intro_wait_warning(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->ext.main_66.effect->active == 0) {
        engine_obj.enable_boss = 1;
        engine_obj.unk25 = 1;
        engine_obj.boss_ptr = self;
        self->unk7C = 0x3C;
        self->unk6 = 4;
    }
}

void iris_intro_dialogue(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        func_8002217C(0x20, 0xFF, (u8)engine_obj.character_state.bytes[9]);
        engine_obj.character_state.bytes[9] = 1;
        self->unk6 = 5;
    }
}

void iris_intro_wait_dialogue(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (abc_object.unkC == 0) {
        self->unk7C = 0x28;
        self->unk6 = 6;
    }
}

void iris_intro_toss_crystal(struct MainObj* self)
{
    struct MiscObj* obj;

    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        set_animation(self, 0xA);
        obj = find_free_misc_obj();
        if (obj != 0) {
            obj->active = 0x41;
            obj->id = 0x27;
            obj->x_pos.val = self->x_pos.val + FIXED(-1);
            obj->y_pos.val = self->y_pos.val + FIXED(-31);
            obj->bg_offset = self->bg_offset;
            obj->animation_table = self->animation_table;
            obj->unk40 = self->unk40;
            obj->unk3C = self->sprite_frames;
            obj->unk42 = self->unk42 & 0x7FFF;
            obj->ext.misc_7.position = self;
            obj->state = 0;
            obj->unk5 = 0;
        }
        self->unk7C = 0x3E;
        self->unk6 = 7;
    }
}

void iris_intro_wait_transform(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
}

void iris_intro_transform(struct MainObj* self)
{

    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        set_animation(self, 0x1F);
        self->unk7C = 0xC8;
        self->unk6 = 9;
    }
}

void iris_intro_pose(struct MainObj* self)
{

    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        set_animation(self, 0);
        self->unk6 = 0xA;
    }
}

void iris_intro_voice(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 2) {
        func_8001540C(2, SATURN_SOUND(0xDF, 0xA0), self);
    }
    if (self->animation_step.fields.event == 1) {
        self->unk6 = 0xB;
        self->unk7E = 3;
        play_boss_voice(9);
    }
}

void iris_intro_fill_health(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (update_boss_music_delay() == 0) {
        if (--self->unk7E == 0) {
            func_8001540C(0, SATURN_SOUND(0xE, 0x14), 0);
            self->unk7E = 3;
        }
        if (++self->hp == 0x30) {
            self->ext.main_66.active = 1;
            set_animation(self, 1);
            func_8001540C(2, SATURN_SOUND(0xE1, 0xA2), self);
            self->unk5 = 3;
            self->unk6 = 0;
            player_end_script_action();
        }
    }
}

void iris_robot_hover(struct MainObj* self)
{
    iris_robot_hover_funcs[self->unk6](self);
}

// iris_robot_hover_chase
void func_80081718(struct MainObj* self)
{
    s32 saved_y = g_Player.y_pos.val;
    u8 direction;

    if (g_Player.y_pos.i.hi < 0x150) {
        g_Player.y_pos.i.hi = 0x150;
    }
    direction = angle_to_object(OBJECT_HEADER(self), OBJECT_HEADER(&g_Player));
    g_Player.y_pos.val = saved_y;
    set_velocity_from_angle(MOVING_OBJECT(self), direction);
    self->x_speed += self->x_speed >> 16;
    self->y_speed += self->y_speed >> 16;
    if ((self->x_pos.i.hi - g_Player.x_pos.i.hi >= 0 ? self->x_pos.i.hi - g_Player.x_pos.i.hi : g_Player.x_pos.i.hi - self->x_pos.i.hi) > 2
        || (self->y_pos.i.hi - g_Player.y_pos.i.hi >= 0 ? self->y_pos.i.hi - g_Player.y_pos.i.hi : g_Player.y_pos.i.hi - self->y_pos.i.hi) > 2) {
        iris_face_player(self);
        move_object(MOVING_OBJECT(self));
    }
    animate_object(ANIMATED_OBJECT(self));
}

void iris_robot_dash(struct MainObj* self)
{
    iris_robot_dash_funcs[self->unk6](self);
}

void iris_robot_dash_land(struct MainObj* self)
{
    move_object(MOVING_OBJECT(self));
    animate_object(ANIMATED_OBJECT(self));
    if (self->collision_flags & 8) {
        set_animation(self, 3);
        self->y_speed = 0;
        self->unk6 = 1;
    }
}

// iris_robot_dash_start
void func_800818C4(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event != 0) {
        if (self->x_pos.i.hi > g_Player.x_pos.i.hi) {
            self->unk15 = 0;
            self->x_speed = FIXED(4);
        } else {
            self->unk15 = PLAYER_FACING_RIGHT;
            self->x_speed = FIXED(-4);
        }
#ifdef MMX4_GAMECUBE
        stop_sound(2, 0xE1);
#endif
        func_8001540C(2, SATURN_SOUND(0xE0, 0xA1), self);
        set_animation(self, 4);
        self->unk6 = 2;
    }
}

void iris_robot_dash_run(struct MainObj* self)
{
    move_object(MOVING_OBJECT(self));
    animate_object(ANIMATED_OBJECT(self));
    if (self->unk15 == 0) {
        if (self->collision_flags & 1) {
            set_animation(self, 5);
            self->unk6 = 3;
        }
    } else if (self->collision_flags & 2) {
        set_animation(self, 5);
        self->unk6 = 3;
    }
}

void iris_robot_dash_laser(struct MainObj* self)
{
    s32 i;
    struct ShotObj* shot;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event != 0) {
        func_8001540C(2, SATURN_SOUND(0xE2, 0xA3), self);
#ifdef MMX4_GAMECUBE
        func_8001540C(2, 0xE1, self);
#endif
        set_animation(self, 6);
        self->x_speed = 0;
        self->unk7C = 0xB4;
        i = 0;
        do {
            shot = find_free_shot_obj();
            if (shot != NULL) {
                shot->active = 0x41;
                shot->id = 0x2C;
                shot->unk2 = i;
                shot->x_pos.val = self->x_pos.val;
                shot->y_pos.val = self->y_pos.val;
                shot->unk67 = 0;
                shot->bg_offset = self->bg_offset;
                shot->animation_table = (u32**)self->animation_table;
                shot->unk40 = self->unk40;
                shot->unk3C = (void*)self->sprite_frames;
                shot->unk42 = self->unk42 & 0x7FFF;
                shot->unk15 = self->unk15;
                shot->unk7C = WEAPON_OBJECT(self);
                shot->state = 3;
            }
            i++;
        } while (i < 2);
        self->unk6 = 4;
    }
}

// iris_robot_dash_recover
void func_80081AD0(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        if (self->hp < 0x18) {
            self->ext.main_66.hover_timer = 0xB4;
        } else {
            self->ext.main_66.hover_timer = 0xF0;
        }
        set_animation(self, 1);
        self->collision_data = D_80107DFC;
#ifdef MMX4_GAMECUBE
        stop_sound(2, 0xE1);
#endif
        func_8001540C(2, SATURN_SOUND(0xE1, 0xA2), self);
        self->unk5 = 3;
        self->unk6 = 0;
    }
}

void iris_robot_release_crystal(struct MainObj* self)
{
    iris_robot_release_crystal_funcs[self->unk6](self);
}

// iris_robot_release_crystal_spawn
void func_80081BA0(struct MainObj* self)
{
    struct MainObj* body;

    animate_object(ANIMATED_OBJECT(self));
    if (self->animation_step.fields.event == 0) {
        return;
    }
    body = find_free_main_obj();
    if (body != NULL) {
        body->active = 0x41;
        body->id = 0x42;
        body->unk2 = 1;
        body->contact_damage = 4;
        body->x_pos.val = self->x_pos.val;
        body->y_pos.val = self->y_pos.val;
        body->air_state = 0;
        body->collision_data = D_80107E84;
        body->hurt_box = &D_801035C8;
        body->attack_box = &D_801035C4;
        body->terrain_box = NULL;
        body->bg_offset = self->bg_offset;
        body->animation_table = self->animation_table;
        body->unk40 = self->unk40;
        body->sprite_frames = self->sprite_frames;
        body->unk42 = self->unk42 & 0x7FFF;
        body->unk16 = VISUAL_SATURN_LAYER(5);
        body->hp = 0x30;
        body->unk15 = self->unk15;
        body->x_speed = 0;
        body->x_accel = 0;
        body->y_speed = 0x10000;
        body->gravity = 0;
        body->unk7C = 0x60;
        body->state = 1;
        body->unk5 = 5;
        body->unk6 = 2;
        engine_obj.boss_ptr = body;
        set_animation(body, 0x10);
        body->ext.main_66.active = 1;
        body->ext.main_66.partner = self;
        self->ext.main_66.partner = body;
    }
    self->unk6 = 1;
}

void iris_robot_release_crystal_wait(struct MainObj* self)
{
    if (self->hp < 0x18) {
        self->ext.main_66.hover_timer = 0xB4;
    } else {
        self->ext.main_66.hover_timer = 0xF0;
    }
    animate_object(ANIMATED_OBJECT(self));
}

void iris_robot_release_crystal_finish(struct MainObj* self)
{
    struct MainObj* crystal;
    s16 timer;
    s16* out_y;
    u16* out_x;
    s32 i;

    if (self->unk7C > 0x10) {
        move_object(MOVING_OBJECT(self));
    }
    animate_object(ANIMATED_OBJECT(self));

    timer = --self->unk7C;
    if (timer == 0) {
        self->y_speed = 0;
        self->ext.main_66.partner->ext.main_66.crystal_released = 1;
        set_animation(self->ext.main_66.partner, 1);
        self->ext.main_66.partner->collision_data = D_80107DFC;
        func_8001540C(2, SATURN_SOUND(0xE1, 0xA2), self);

        i = 0;
        out_y = D_8013B878;
        self->ext.main_66.partner->unk5 = 3;
        out_x = D_8013B858;
        self->ext.main_66.partner->unk6 = 0;
        do {
            *out_x++ = self->ext.main_66.partner->x_pos.i.hi;
            *out_y++ = self->ext.main_66.partner->y_pos.i.hi - 0x50;
        } while (++i < 0xF);

        self->ext.main_66.trail_write = 0xF;
        self->ext.main_66.trail_read = 0;
        self->unk5 = 6;
        self->unk6 = 0;
    }
}

// iris_crystal_follow
void func_80081E44(struct MainObj* self)
{
    s32 direction;

    if (!(WEAPON_FRAME_COUNTER & 1)) {
        D_8013B858[self->ext.main_66.trail_write] = self->ext.main_66.partner->x_pos.i.hi;
        D_8013B878[self->ext.main_66.trail_write] = self->ext.main_66.partner->y_pos.i.hi - 0x50;
        if (++self->ext.main_66.trail_write == 0x10) {
            self->ext.main_66.trail_write = 0;
        }
        direction = angle_to_point(OBJECT_HEADER(self), (s16)D_8013B858[self->ext.main_66.trail_read] << 16, D_8013B878[self->ext.main_66.trail_read] << 16);
        self->ext.main_66.trail_target = self->ext.main_66.trail_read;
        if (++self->ext.main_66.trail_read == 0x10) {
            self->ext.main_66.trail_read = 0;
        }
        set_velocity_from_angle(MOVING_OBJECT(self), direction & 0xFF);
        self->x_speed *= 2;
        self->y_speed *= 2;
    }
    if ((self->x_pos.i.hi - (s16)D_8013B858[self->ext.main_66.trail_target] >= 0 ? self->x_pos.i.hi - (s16)D_8013B858[self->ext.main_66.trail_target] : (s16)D_8013B858[self->ext.main_66.trail_target] - self->x_pos.i.hi) >= 3
        || (self->y_pos.i.hi - D_8013B878[self->ext.main_66.trail_target] >= 0 ? self->y_pos.i.hi - D_8013B878[self->ext.main_66.trail_target] : D_8013B878[self->ext.main_66.trail_target] - self->y_pos.i.hi) >= 3) {
        move_object(MOVING_OBJECT(self));
    }
    animate_object(ANIMATED_OBJECT(self));
    if (self->ext.main_66.partner->unk5 == 4) {
        self->x_speed = 0;
        self->y_speed = -0x40000;
        self->unk5 = 7;
        self->unk6 = 0;
    }
}

void iris_crystal_drop(struct MainObj* self)
{
    iris_crystal_drop_funcs[self->unk6](self);
}

void iris_crystal_drop_fall(struct MainObj* self)
{
    move_object(MOVING_OBJECT(self));
    animate_object(ANIMATED_OBJECT(self));
    if (self->y_pos.i.hi > 0x1DC) {
        self->y_pos.i.hi = 0x1DC;
        self->y_speed = 0;
        self->unk6 = 1;
    }
}

void iris_crystal_drop_chase(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (!(WEAPON_FRAME_COUNTER & 1)) {
        if (self->x_pos.i.hi < g_Player.x_pos.i.hi) {
            self->x_speed = FIXED(4);
        } else {
            self->x_speed = FIXED(-4);
        }
    }

    if (ABS(self->x_pos.i.hi, g_Player.x_pos.i.hi) > 2) {
        move_object(MOVING_OBJECT(self));
    }

    if (self->ext.main_66.partner->unk6 == 4) {
        self->unk7C = 0x3C;
        self->unk6 = 2;
    }
}

void iris_crystal_drop_aim(struct MainObj* self)
{
    animate_object(ANIMATED_OBJECT(self));
    if (!(WEAPON_FRAME_COUNTER & 1)) {
        if (self->x_pos.i.hi < g_Player.x_pos.i.hi) {
            self->x_speed = FIXED(4);
        } else {
            self->x_speed = FIXED(-4);
        }
    }

    if (ABS(self->x_pos.i.hi, g_Player.x_pos.i.hi) > 2) {
        move_object(MOVING_OBJECT(self));
    }

    if (--self->unk7C == 0) {
        func_8001540C(2, SATURN_SOUND(0xE2, 0xA3), self);
        set_animation(self, 0x11);
        self->unk7C = 0x3C;
        self->unk6 = 3;
    }
}

void iris_crystal_drop_fire(struct MainObj* self)
{
    struct ShotObj* shot;

    animate_object(ANIMATED_OBJECT(self));
    if (--self->unk7C == 0) {
        func_8001540C(2, SATURN_SOUND(0xE3, 0xA4), self);
        shot = find_free_shot_obj();
        if (shot != NULL) {
            shot->active = 0x41;
            shot->id = 0x2C;
            shot->unk2 = 0;
            shot->x_pos.val = self->x_pos.val;
            shot->y_pos.val = self->y_pos.val;
            shot->unk67 = 0;
            shot->bg_offset = self->bg_offset;
            shot->animation_table = (u32**)self->animation_table;
            shot->unk40 = self->unk40;
            shot->unk3C = (void*)self->sprite_frames;
            shot->unk42 = self->unk42 & 0x7FFF;
            shot->unk15 = self->unk15;
            shot->unk7C = WEAPON_OBJECT(self);
            shot->timer = 0x3C;
            shot->state = 6;
        }
        self->unk7C = 0x86;
        self->unk6 = 4;
    }
}

void iris_crystal_drop_return(struct MainObj* self)
{
    s32 i;
    u16* dst_x;
    s16* dst_y;

    animate_object(ANIMATED_OBJECT(self));
    self->unk7C--;
    i = 0;
    if (self->unk7C == 0) {
        dst_y = D_8013B878;
        dst_x = D_8013B858;
        do {
            *dst_x++ = self->ext.main_66.partner->x_pos.i.hi;
            i++;
            *dst_y++ = self->ext.main_66.partner->y_pos.i.hi - 0x50;
        } while (i < 0xF);
        self->ext.main_66.trail_write = 0xF;
        self->ext.main_66.trail_read = 0;
        set_animation(self, 0x10);
        self->unk5 = 6;
        self->unk6 = 0;
    }
}

void iris_face_player(struct MainObj* self)
{
    if (self->x_pos.val > g_Player.x_pos.val) {
        self->unk15 = 0;
    } else {
        self->unk15 = PLAYER_FACING_RIGHT;
    }
}

struct Unk_unk68 D_801035BC = { -21, -26, 36, 51 };

struct Unk_unk68 D_801035C0 = { -27, -31, 51, 62 };

struct Unk_unk68 D_801035C4 = { -8, -9, 13, 16 };

struct Unk_unk68 D_801035C8 = { -12, -11, 22, 20 };

struct Unk_unk68 D_801035CC = { 0, 0, 28, 20 };

union AnimationStep D_801035D0[] = {
    { 20, 0, 1, 0x00 },
    { 8, 0, 1, 0x01 },
    { 4, 0, 1, 0x02 },
    { 4, 2, 1, 0x03 },
    { 3, 0, 1, 0x04 },
    { 20, 0, 1, 0x05 },
    { 18, 0, 1, 0x06 },
    { 2, 0, 1, 0x07 },
    { 1, 1, 0, 0x07 },
};

struct Unk_unk68 D_801035F4[4] = {
    { 1, 0, 1, 8 },
    { 1, 0, 1, 9 },
    { 1, 0, 1, 10 },
    { 1, 1, -3, 11 },
};

struct Unk_unk68 D_80103604[4] = {
    { 1, 0, 1, 12 },
    { 1, 0, 1, 13 },
    { 1, 0, 1, 14 },
    { 1, 1, -3, 15 },
};

union AnimationStep D_80103614[] = {
    { 4, 0, 1, 0x10 },
    { 3, 0, 1, 0x11 },
    { 4, 0, 1, 0x10 },
    { 5, 0, 1, 0x02 },
    { 1, 1, 0, 0x02 },
};

struct Unk_unk68 D_80103628[4] = {
    { 2, 0, 1, 18 },
    { 2, 0, 1, 19 },
    { 2, 0, 1, 20 },
    { 2, 1, -3, 21 },
};

union AnimationStep D_80103638[] = {
    { 4, 0, 1, 0x01 },
    { 3, 0, 1, 0x16 },
    { 4, 0, 1, 0x01 },
    { 5, 0, 1, 0x17 },
    { 1, 1, 0, 0x17 },
};

struct Unk_unk68 D_8010364C[4] = {
    { 1, 0, 1, 24 },
    { 1, 0, 1, 25 },
    { 1, 0, 1, 26 },
    { 1, 1, -3, 23 },
};

struct Unk_unk68 D_8010365C[4] = {
    { 1, 0, 1, 27 },
    { 1, 0, 1, 28 },
    { 1, 0, 1, 29 },
    { 1, 1, -3, 30 },
};

union AnimationStep D_8010366C[] = {
    { 1, 1, 0, 0x1F },
};

struct Unk_unk68 D_80103670[4] = {
    { 5, 0, 1, 40 },
    { 5, 0, 1, 41 },
    { 5, 0, 1, 42 },
    { 5, 1, -3, 43 },
};

union AnimationStep D_80103680[] = {
    { 1, 1, 0, 0x2C },
};

union AnimationStep D_80103684[] = {
    { 1, 1, 0, 0x2D },
};

struct Unk_unk68 D_80103688[3] = {
    { 3, 0, 1, 46 },
    { 3, 0, 1, 47 },
    { 3, 1, -2, 48 },
};

struct Unk_unk68 D_80103694[4] = {
    { 5, 0, 1, 49 },
    { 5, 0, 1, 50 },
    { 5, 0, 1, 51 },
    { 5, 1, -3, 52 },
};

union AnimationStep D_801036A4[] = {
    { 2, 0, 1, 0x35 },
    { 2, 0, 1, 0x36 },
    { 2, 0, 1, 0x37 },
    { 2, 0, 1, 0x38 },
    { 2, 0, 1, 0x39 },
    { 2, 0, 1, 0x3A },
    { 2, 0, 1, 0x3B },
    { 2, 0, 1, 0x3C },
    { 2, 0, 1, 0x3D },
    { 2, 0, 1, 0x3E },
    { 1, 0, 1, 0x3D },
    { 1, 0, 1, 0x3D },
    { 1, 0, 1, 0x3F },
    { 1, 0, 1, 0x3F },
    { 5, 0, 1, 0x40 },
    { 1, 1, 0, 0x40 },
};

union AnimationStep D_801036E4[] = {
    { 3, 0, 1, 0x41 },
    { 3, 0, 1, 0x42 },
    { 3, 0, 1, 0x43 },
    { 3, 0, 1, 0x44 },
    { 5, 0, 1, 0x45 },
    { 2, 0, 1, 0x46 },
    { 1, 1, 0, 0x47 },
};

union AnimationStep D_80103700[] = {
    { 2, 0, 1, 0x47 },
    { 2, 0, 1, 0x48 },
    { 2, 0, 1, 0x49 },
    { 2, 0, 1, 0x47 },
    { 2, 0, 1, 0x48 },
    { 2, 0, 1, 0x49 },
    { 1, 0, 1, 0x47 },
    { 1, 0, 1, 0x48 },
    { 1, 1, 0, 0x49 },
};

union AnimationStep D_80103724[] = {
    { 3, 0, 1, 0x4A },
    { 3, 0, 1, 0x4B },
    { 4, 0, 1, 0x4C },
    { 3, 0, 1, 0x4D },
    { 3, 2, 1, 0x4E },
    { 2, 0, 1, 0x4F },
    { 2, 0, 1, 0x50 },
    { 3, 0, 1, 0x51 },
    { 3, 0, 1, 0x52 },
    { 3, 0, 1, 0x53 },
    { 3, 0, 1, 0x54 },
    { 1, 1, 0, 0x54 },
};

struct Unk_unk68 D_80103754[20] = {
    { 3, 0, 1, 85 },
    { 3, 0, 1, 86 },
    { 1, 0, 1, 93 },
    { 1, 0, 1, 87 },
    { 1, 0, 1, 93 },
    { 1, 0, 1, 88 },
    { 1, 0, 1, 94 },
    { 1, 0, 1, 88 },
    { 1, 0, 1, 95 },
    { 1, 0, 1, 89 },
    { 1, 0, 1, 96 },
    { 1, 0, 1, 90 },
    { 1, 0, 1, 96 },
    { 1, 0, 1, 90 },
    { 1, 0, 1, 97 },
    { 1, 0, 1, 91 },
    { 1, 0, 1, 97 },
    { 1, 0, 1, 92 },
    { 1, 0, 1, 98 },
    { 1, 1, -19, 92 },
};

struct Unk_unk68 D_801037A4[8] = {
    { 3, 0, 1, 85 },
    { 3, 0, 1, 99 },
    { 3, 0, 1, 100 },
    { 3, 0, 1, 101 },
    { 3, 0, 1, 102 },
    { 3, 0, 1, 103 },
    { 3, 0, 1, 104 },
    { 3, 1, -7, 105 },
};

struct Unk_unk68 D_801037C4[8] = {
    { 2, 0, 1, 108 },
    { 2, 0, 1, 109 },
    { 2, 0, 1, 108 },
    { 2, 0, 1, 109 },
    { 2, 0, 1, 108 },
    { 2, 0, 1, 109 },
    { 2, 0, 1, 110 },
    { 2, 1, -7, 111 },
};

u8 D_801037E4[8] = { 1, 0, 1, 107, 1, 1, 255, 106 };

struct Unk_unk68 D_801037EC[8] = {
    { 2, 0, 1, 114 },
    { 2, 0, 1, 115 },
    { 2, 0, 1, 114 },
    { 2, 0, 1, 115 },
    { 2, 0, 1, 114 },
    { 2, 0, 1, 115 },
    { 2, 0, 1, 116 },
    { 2, 1, -7, 117 },
};

u8 D_8010380C[8] = { 1, 0, 1, 113, 1, 1, 255, 112 };

struct Unk_unk68 D_80103814[6] = {
    { 1, 0, 1, 118 },
    { 2, 0, 1, 119 },
    { 1, 0, 1, 120 },
    { 2, 0, 1, 121 },
    { 1, 0, 1, 122 },
    { 2, 1, -5, 123 },
};

struct Unk_unk68 D_8010382C[3] = {
    { 1, 0, 1, 124 },
    { 1, 0, 1, 125 },
    { 1, 1, -2, 126 },
};

union AnimationStep D_80103838[] = {
    { 1, 0, 1, 0x8A },
    { 1, 0, 1, 0x89 },
    { 1, 0, 1, 0x88 },
    { 1, 0, 1, 0x87 },
    { 1, 0, 1, 0x86 },
    { 1, 0, 1, 0x85 },
    { 1, 0, 1, 0x84 },
    { 1, 0, 1, 0x83 },
    { 1, 0, 1, 0x82 },
    { 1, 0, 1, 0x81 },
    { 1, 0, 1, 0x80 },
    { 1, 0, 1, 0x7F },
    { 1, 0, 1, 0x95 },
    { 1, 0, 1, 0x94 },
    { 1, 0, 1, 0x93 },
    { 1, 0, 1, 0x92 },
    { 1, 0, 1, 0x91 },
    { 1, 0, 1, 0x90 },
    { 1, 0, 1, 0x8F },
    { 1, 0, 1, 0x8E },
    { 1, 0, 1, 0x8D },
    { 1, 0, 1, 0x8C },
    { 1, 0, -22, 0x8B },
};

struct Unk_unk68 D_80103894[31] = {
    { 2, 0, 1, -106 },
    { 2, 0, 1, -105 },
    { 2, 0, 1, -104 },
    { 2, 0, 1, -103 },
    { 2, 0, 1, -102 },
    { 2, 0, 1, -101 },
    { 2, 0, 1, -100 },
    { 1, 2, 1, -99 },
    { 1, 0, 1, -98 },
    { 1, 0, 1, -99 },
    { 1, 0, 1, -96 },
    { 1, 0, 1, -97 },
    { 1, 0, 1, -96 },
    { 1, 0, 1, -95 },
    { 1, 0, 1, -94 },
    { 1, 0, 1, -95 },
    { 1, 0, 1, -92 },
    { 1, 0, 1, -93 },
    { 1, 0, 1, -92 },
    { 1, 0, 1, -91 },
    { 1, 0, 1, -90 },
    { 1, 0, 1, -91 },
    { 1, 0, 1, -88 },
    { 1, 0, 1, -89 },
    { 1, 0, 1, -88 },
    { 1, 0, 1, -87 },
    { 1, 0, 1, -86 },
    { 1, 0, 1, -87 },
    { 1, 0, 1, -84 },
    { 1, 0, 1, -85 },
    { 1, 0, -23, -84 },
};

union AnimationStep D_80103910[] = {
    { 2, 0, 1, 0x9C },
    { 2, 0, 1, 0x9B },
    { 2, 0, 1, 0x9A },
    { 2, 0, 1, 0x99 },
    { 2, 0, 1, 0x98 },
    { 2, 0, 1, 0x97 },
    { 1, 0, 1, 0x96 },
    { 1, 1, 0, 0x96 },
};

struct Unk_unk68 D_80103930[31] = {
    { 2, 0, 1, -69 },
    { 2, 0, 1, -83 },
    { 2, 0, 1, -82 },
    { 2, 0, 1, -81 },
    { 2, 0, 1, -80 },
    { 2, 0, 1, -79 },
    { 2, 0, 1, -78 },
    { 1, 2, 1, -77 },
    { 1, 0, 1, -76 },
    { 1, 0, 1, -77 },
    { 1, 0, 1, -74 },
    { 1, 0, 1, -75 },
    { 1, 0, 1, -74 },
    { 1, 0, 1, -73 },
    { 1, 0, 1, -72 },
    { 1, 0, 1, -73 },
    { 1, 0, 1, -70 },
    { 1, 0, 1, -71 },
    { 1, 0, 1, -70 },
    { 1, 0, 1, -66 },
    { 1, 0, 1, -65 },
    { 1, 0, 1, -66 },
    { 1, 0, 1, -63 },
    { 1, 0, 1, -64 },
    { 1, 0, 1, -63 },
    { 1, 0, 1, -62 },
    { 1, 0, 1, -61 },
    { 1, 0, 1, -62 },
    { 1, 0, 1, -59 },
    { 1, 0, 1, -60 },
    { 1, 0, -23, -59 },
};

union AnimationStep D_801039AC[] = {
    { 2, 0, 1, 0xB2 },
    { 2, 0, 1, 0xB1 },
    { 2, 0, 1, 0xB0 },
    { 2, 0, 1, 0xAF },
    { 2, 0, 1, 0xAE },
    { 2, 0, 1, 0xAD },
    { 1, 0, 1, 0xBB },
    { 1, 1, 0, 0xBB },
};

struct Unk_unk68 D_801039CC[31] = {
    { 2, 0, 1, -69 },
    { 2, 0, 1, -69 },
    { 2, 0, 1, -104 },
    { 2, 0, 1, -103 },
    { 2, 0, 1, -102 },
    { 2, 0, 1, -101 },
    { 2, 0, 1, -100 },
    { 1, 2, 1, -99 },
    { 1, 0, 1, -98 },
    { 1, 0, 1, -99 },
    { 1, 0, 1, -96 },
    { 1, 0, 1, -97 },
    { 1, 0, 1, -96 },
    { 1, 0, 1, -95 },
    { 1, 0, 1, -94 },
    { 1, 0, 1, -95 },
    { 1, 0, 1, -92 },
    { 1, 0, 1, -93 },
    { 1, 0, 1, -92 },
    { 1, 0, 1, -91 },
    { 1, 0, 1, -90 },
    { 1, 0, 1, -91 },
    { 1, 0, 1, -88 },
    { 1, 0, 1, -89 },
    { 1, 0, 1, -88 },
    { 1, 0, 1, -87 },
    { 1, 0, 1, -86 },
    { 1, 0, 1, -87 },
    { 1, 0, 1, -84 },
    { 1, 0, 1, -85 },
    { 1, 0, -23, -84 },
};

union AnimationStep D_80103A48[] = {
    { 2, 0, 1, 0x9C },
    { 2, 0, 1, 0x9B },
    { 2, 0, 1, 0x9A },
    { 2, 0, 1, 0x99 },
    { 2, 0, 1, 0x98 },
    { 2, 0, 1, 0x97 },
    { 1, 0, 1, 0x96 },
    { 1, 1, 0, 0x96 },
};

union AnimationStep D_80103A68[] = {
    { 2, 0, 1, 0xC6 },
    { 2, 0, 1, 0xC7 },
    { 2, 0, 1, 0xC8 },
    { 2, 0, 1, 0xC9 },
    { 2, 0, 1, 0xCA },
    { 2, 0, 1, 0xCB },
    { 2, 0, 1, 0xCC },
    { 2, 0, 1, 0xCD },
    { 2, 0, 1, 0xCE },
    { 2, 0, 1, 0xCF },
    { 2, 0, 1, 0xD0 },
    { 2, 0, 1, 0xD1 },
    { 2, 0, 1, 0xD2 },
    { 2, 0, 1, 0xD3 },
    { 2, 0, 1, 0xD4 },
    { 2, 0, 1, 0xD5 },
    { 2, 0, 1, 0xD6 },
    { 2, 0, 1, 0xD7 },
    { 2, 0, 1, 0xD8 },
    { 2, 0, 1, 0xD9 },
    { 2, 0, 1, 0xDA },
    { 2, 0, 1, 0xDB },
    { 2, 0, 1, 0xDC },
    { 2, 0, 1, 0xDD },
    { 2, 0, 1, 0xDE },
    { 2, 0, 1, 0xDF },
    { 2, 0, 1, 0xE0 },
    { 2, 0, 1, 0xE1 },
    { 2, 0, 1, 0xE2 },
    { 2, 0, 1, 0xE3 },
    { 2, 0, 1, 0xE4 },
    { 2, 0, 1, 0xE5 },
    { 2, 0, 1, 0xE6 },
    { 2, 0, 1, 0xE7 },
    { 2, 0, 1, 0xE8 },
    { 2, 0, 1, 0xE9 },
    { 2, 0, 1, 0xEA },
    { 2, 0, 1, 0xEB },
    { 8, 0, 1, 0xEC },
    { 19, 0, 1, 0xEB },
    { 1, 1, 0, 0xEB },
};

union AnimationStep D_80103B0C[] = {
    { 7, 0, 1, 0xEC },
    { 1, 1, 0, 0xEC },
};

union AnimationStep D_80103B14[] = {
    { 2, 0, 1, 0x20 },
    { 2, 0, 1, 0x21 },
    { 2, 0, 1, 0x22 },
    { 2, 0, 1, 0x23 },
    { 2, 0, 1, 0x24 },
    { 2, 0, 1, 0x25 },
    { 1, 0, 1, 0x20 },
    { 1, 0, 1, 0x21 },
    { 1, 0, 1, 0x22 },
    { 1, 0, 1, 0x23 },
    { 1, 0, 1, 0x24 },
    { 1, 1, 0, 0x25 },
};

union AnimationStep D_80103B44[] = {
    { 1, 1, 0, 0x26 },
};

void* iris_animations[37] = {
    D_801035D0,
    D_801035F4,
    D_80103604,
    D_80103614,
    D_80103628,
    D_80103638,
    D_8010364C,
    D_8010365C,
    D_8010366C,
    D_80103670,
    D_80103680,
    D_80103694,
    D_801036A4,
    D_801036E4,
    D_80103700,
    D_80103724,
    D_80103754,
    D_801037A4,
    D_801037C4,
    D_801037E4,
    D_801037EC,
    D_8010380C,
    D_80103814,
    D_8010382C,
    D_80103838,
    D_80103894,
    D_80103910,
    D_80103930,
    D_801039AC,
    D_801039CC,
    D_80103A48,
    D_80103A68,
    D_80103B0C,
    D_80103684,
    D_80103B14,
    D_80103B44,
    D_80103688,
};

void (*iris_state_funcs[4])() = {
    func_80080700,
    func_80080834,
    iris_death,
    iris_despawn,
};

void (*iris_step_funcs[8])() = {
    enemy_hit_reaction,
    iris_robot_decide,
    iris_intro,
    iris_robot_hover,
    iris_robot_dash,
    iris_robot_release_crystal,
    func_80081E44,
    iris_crystal_drop,
};

void (*iris_death_funcs[4])() = {
    iris_death_start,
    func_80080DF4,
    iris_death_wait_explosion,
    iris_death_finish,
};

void (*iris_intro_funcs[12])(struct MainObj*) = {
    iris_intro_wait_player,
    iris_intro_wait_camera,
    iris_intro_warning,
    iris_intro_wait_warning,
    iris_intro_dialogue,
    iris_intro_wait_dialogue,
    iris_intro_toss_crystal,
    iris_intro_wait_transform,
    iris_intro_transform,
    iris_intro_pose,
    iris_intro_voice,
    iris_intro_fill_health,
};

void (*iris_robot_hover_funcs[1])() = {
    func_80081718,
};

void (*iris_robot_dash_funcs[5])() = {
    iris_robot_dash_land,
    func_800818C4,
    iris_robot_dash_run,
    iris_robot_dash_laser,
    func_80081AD0,
};

void (*iris_robot_release_crystal_funcs[3])() = {
    func_80081BA0,
    iris_robot_release_crystal_wait,
    iris_robot_release_crystal_finish,
};

void (*iris_crystal_drop_funcs[5])(struct MainObj*) = {
    iris_crystal_drop_fall,
    iris_crystal_drop_chase,
    iris_crystal_drop_aim,
    iris_crystal_drop_fire,
    iris_crystal_drop_return,
};

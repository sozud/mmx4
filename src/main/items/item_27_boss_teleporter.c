// ItemObj, item_object_update_funcs[27]
// 800C7164..800C7A68
#include "common.h"
#include "main/items/item_11_teleporter.h"
#include "main/items/item_27_boss_teleporter.h"
#include "main/objects.h"
#include "main/player_common.h"
#include "main/1E1BC.h"
#include "main/55C4.h"

// boss_teleporter_state_funcs
extern void (*boss_teleporter_state_funcs[])(struct ItemObj*);

void boss_teleporter_main(struct ItemObj*);
void boss_teleporter_close(struct ItemObj*);
void boss_teleporter_idle(struct ItemObj*);
void boss_teleporter_despawn(struct ItemObj*);

// boss_teleporter_step_funcs
extern void (*boss_teleporter_step_funcs[])(struct ItemObj*);
void boss_teleporter_wait_player(struct ItemObj*);

void boss_teleporter_wait_enter(struct ItemObj*);
void boss_teleporter_warp(struct ItemObj*);
void boss_teleporter_arrive(struct ItemObj*);

// boss_teleporter_warp_funcs
extern void (*boss_teleporter_warp_funcs[])(struct ItemObj*);

void boss_teleporter_warp_charge(struct ItemObj*);
void boss_teleporter_warp_leave(struct ItemObj*);
void boss_teleporter_warp_finish(struct ItemObj*);
#include "weapon_resources.h"

#ifdef VERSION_DEMO
void boss_teleporter_warp_start(struct ItemObj* arg0)
{
    struct EffectObj* effect;

    effect = find_free_effect_obj();
    if (effect != NULL) {
        effect->active = 1;
        effect->id = 0x25;
        effect->unk2 = arg0->tail_ext.unk1.unk84.bytes[0];
        effect->x_pos.val = arg0->x_pos.val;
        effect->y_pos.val = arg0->y_pos.val;
    }
}
#else
struct Item26AnimationStep {
    u8 duration;
    u8 mode;
    u8 frame;
    u8 command;
};

extern struct Item26AnimationStep boss_teleporter_anim_0[];
extern struct Item26AnimationStep boss_teleporter_anim_1[];
extern struct Item26AnimationStep boss_teleporter_anim_2[];
extern struct Item26AnimationStep boss_teleporter_anim_3[];
extern struct Item26AnimationStep boss_teleporter_anim_4[];
extern struct Item26AnimationStep boss_teleporter_anim_5[];
extern struct Item26AnimationStep boss_teleporter_anim_6[];
extern struct Item26AnimationStep boss_teleporter_anim_7[];
extern struct Item26AnimationStep boss_teleporter_anim_8[];
extern struct Item26AnimationStep boss_teleporter_anim_9[];
extern struct Item26AnimationStep boss_teleporter_anim_10[];

struct Item26AnimationStep boss_teleporter_anim_0[1] = {
    { 1, 0, 0, 0 },
};

struct Item26AnimationStep boss_teleporter_anim_1[36] = {
    { 4, 0, 1, 0 },
    { 2, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 2, 0, 1, 1 },
    { 2, 0, 1, 3 },
    { 2, 0, 1, 4 },
    { 2, 0, 1, 5 },
    { 2, 0, 1, 6 },
    { 2, 0, 1, 7 },
    { 2, 0, 1, 8 },
    { 2, 0, 1, 9 },
    { 2, 0, 1, 10 },
    { 2, 0, 1, 11 },
    { 2, 0, 1, 12 },
    { 2, 0, 1, 13 },
    { 2, 0, 1, 14 },
    { 2, 0, 1, 15 },
    { 2, 0, 1, 16 },
    { 2, 0, 1, 17 },
    { 2, 0, 1, 18 },
    { 2, 0, 1, 19 },
    { 2, 0, 1, 20 },
    { 2, 0, 1, 21 },
    { 2, 0, 1, 22 },
    { 2, 0, 1, 23 },
    { 2, 0, 1, 24 },
    { 2, 0, 1, 25 },
    { 2, 0, 1, 26 },
    { 2, 0, 1, 27 },
    { 2, 0, 1, 28 },
    { 2, 0, 1, 29 },
    { 2, 0, 1, 30 },
    { 2, 0, 1, 31 },
    { 2, 0, 1, 32 },
    { 2, 0, 1, 33 },
    { 2, 0, 221, 34 },
};

struct Item26AnimationStep boss_teleporter_anim_2[36] = {
    { 4, 0, 1, 111 },
    { 2, 0, 1, 35 },
    { 2, 0, 1, 36 },
    { 2, 0, 1, 35 },
    { 2, 0, 1, 37 },
    { 2, 0, 1, 38 },
    { 2, 0, 1, 39 },
    { 2, 0, 1, 40 },
    { 2, 0, 1, 41 },
    { 2, 0, 1, 42 },
    { 2, 0, 1, 43 },
    { 2, 0, 1, 44 },
    { 2, 0, 1, 45 },
    { 2, 0, 1, 46 },
    { 2, 0, 1, 47 },
    { 2, 0, 1, 48 },
    { 2, 0, 1, 49 },
    { 2, 0, 1, 50 },
    { 2, 0, 1, 51 },
    { 2, 0, 1, 52 },
    { 2, 0, 1, 53 },
    { 2, 0, 1, 54 },
    { 2, 0, 1, 55 },
    { 2, 0, 1, 56 },
    { 2, 0, 1, 57 },
    { 2, 0, 1, 58 },
    { 2, 0, 1, 59 },
    { 2, 0, 1, 60 },
    { 2, 0, 1, 61 },
    { 2, 0, 1, 62 },
    { 2, 0, 1, 63 },
    { 2, 0, 1, 64 },
    { 2, 0, 1, 65 },
    { 2, 0, 1, 66 },
    { 2, 0, 1, 67 },
    { 2, 0, 221, 68 },
};

struct Item26AnimationStep boss_teleporter_anim_3[3] = {
    { 3, 0, 1, 70 },
    { 3, 0, 1, 71 },
    { 30, 0, 0, 72 },
};

struct Item26AnimationStep boss_teleporter_anim_4[1] = {
    { 8, 0, 0, 73 },
};

struct Item26AnimationStep boss_teleporter_anim_5[8] = {
    { 1, 0, 1, 74 },
    { 1, 0, 1, 111 },
    { 1, 0, 1, 76 },
    { 1, 0, 1, 111 },
    { 1, 0, 1, 75 },
    { 1, 0, 1, 111 },
    { 1, 0, 1, 77 },
    { 1, 0, 249, 111 },
};

struct Item26AnimationStep boss_teleporter_anim_6[1] = {
    { 8, 0, 0, 78 },
};

struct Item26AnimationStep boss_teleporter_anim_7[45] = {
    { 2, 0, 1, 79 },
    { 2, 0, 1, 80 },
    { 2, 0, 1, 81 },
    { 2, 0, 1, 82 },
    { 2, 0, 1, 83 },
    { 2, 0, 1, 84 },
    { 2, 0, 1, 85 },
    { 2, 0, 1, 86 },
    { 2, 0, 1, 87 },
    { 2, 0, 1, 88 },
    { 2, 0, 1, 89 },
    { 2, 0, 1, 90 },
    { 2, 0, 1, 91 },
    { 2, 0, 1, 92 },
    { 2, 0, 1, 93 },
    { 1, 0, 1, 79 },
    { 1, 0, 1, 80 },
    { 1, 0, 1, 81 },
    { 1, 0, 1, 82 },
    { 1, 0, 1, 83 },
    { 1, 0, 1, 84 },
    { 1, 0, 1, 85 },
    { 1, 0, 1, 86 },
    { 1, 0, 1, 87 },
    { 1, 0, 1, 88 },
    { 1, 0, 1, 89 },
    { 1, 0, 1, 90 },
    { 1, 0, 1, 91 },
    { 1, 0, 1, 92 },
    { 1, 0, 1, 93 },
    { 1, 0, 1, 79 },
    { 1, 0, 1, 80 },
    { 1, 0, 1, 81 },
    { 1, 0, 1, 82 },
    { 1, 0, 1, 83 },
    { 1, 0, 1, 84 },
    { 1, 0, 1, 85 },
    { 1, 0, 1, 86 },
    { 1, 0, 1, 87 },
    { 1, 0, 1, 88 },
    { 1, 0, 1, 89 },
    { 1, 0, 1, 90 },
    { 1, 0, 1, 91 },
    { 1, 0, 1, 92 },
    { 1, 0, 212, 93 },
};

struct Item26AnimationStep boss_teleporter_anim_8[15] = {
    { 1, 0, 1, 94 },
    { 1, 0, 1, 95 },
    { 1, 0, 1, 96 },
    { 1, 0, 1, 97 },
    { 1, 0, 1, 98 },
    { 1, 0, 1, 99 },
    { 1, 0, 1, 100 },
    { 1, 0, 1, 101 },
    { 1, 0, 1, 102 },
    { 1, 0, 1, 103 },
    { 1, 0, 1, 104 },
    { 1, 0, 1, 105 },
    { 1, 0, 1, 106 },
    { 1, 0, 1, 107 },
    { 1, 0, 0, 108 },
};

struct Item26AnimationStep boss_teleporter_anim_9[18] = {
    { 2, 0, 1, 76 },
    { 2, 0, 1, 77 },
    { 2, 0, 1, 111 },
    { 2, 0, 1, 76 },
    { 2, 0, 1, 77 },
    { 2, 0, 1, 111 },
    { 2, 0, 1, 76 },
    { 2, 0, 1, 77 },
    { 3, 0, 1, 111 },
    { 3, 0, 1, 74 },
    { 3, 0, 1, 75 },
    { 3, 0, 1, 111 },
    { 3, 0, 1, 74 },
    { 3, 0, 1, 75 },
    { 3, 0, 1, 111 },
    { 3, 0, 1, 74 },
    { 3, 0, 1, 75 },
    { 3, 0, 0, 111 },
};

struct Item26AnimationStep boss_teleporter_anim_10[6] = {
    { 45, 0, 1, 73 },
    { 7, 0, 1, 109 },
    { 8, 0, 1, 110 },
    { 9, 0, 1, 69 },
    { 10, 0, 1, 0 },
    { 11, 0, 0, 78 },
};

struct Item26AnimationStep* boss_teleporter_animations[11] = {
    boss_teleporter_anim_0,
    boss_teleporter_anim_1,
    boss_teleporter_anim_2,
    boss_teleporter_anim_3,
    boss_teleporter_anim_4,
    boss_teleporter_anim_5,
    boss_teleporter_anim_6,
    boss_teleporter_anim_7,
    boss_teleporter_anim_8,
    boss_teleporter_anim_9,
    boss_teleporter_anim_10,
};

void boss_teleporter_update(struct ItemObj* arg0)
{
    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    boss_teleporter_state_funcs[arg0->state](arg0);
    collide_with_players(arg0);
}

// boss_teleporter_init

extern u8 boss_teleporter_box[4];
#if defined(MMX4_PC) || defined(MMX4_SATURN)
void func_800C71C0(struct ItemObj* arg0);
extern ret_u8 func_8002938C(s32);
#endif

void func_800C71C0(struct ItemObj* arg0)
{
    s32 resource;
    s32 row;
    struct MiscObj* misc;

    arg0->active = 0x41;
    arg0->unk16 = VISUAL_SATURN_LAYER(6);
    arg0->unk15 = 0;
    arg0->unk40 = OBJECT_STAGE_TEXTURE(func_8002938C(0x88));
    arg0->sprite_frames = (u8*)SP_MENU_FRAMES + SP_MENU_FRAMES[func_8002938C(0x88)];
    arg0->unk42 = OBJECT_STAGE_CLUT(0x88);
    arg0->animation_table = (const u8* const*)boss_teleporter_animations;
    arg0->unk67 = 0;
    arg0->unk75 = 0;
    arg0->unk68 = (struct Unk_unk68*)boss_teleporter_box;
    if (arg0->unk2 & 0x10) {
        resource = func_8002938C(0x88);
        row = func_8002938C(0x88);
        arg0->unk42 = OBJECT_CLUT(((resource * 4 + 0x1A) % 16) | ((((row + 6) / 4) + 0x1E0) << 6));
        set_animation(ANIMATED_OBJECT(arg0), 6);
        arg0->unk2 &= 0xF;
        arg0->state = 1;
        arg0->unk5 = 4;
        arg0->unk6 = 0;
        return;
    }
    switch (engine_obj.character_state.bytes[6 + arg0->unk2]) {
    case 0:
        set_animation(ANIMATED_OBJECT(arg0), 1);
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 0x41;
            misc->id = 0x33;
            misc->unk2 = 0;
            misc->x_pos.val = arg0->x_pos.val;
            misc->y_pos.val = arg0->y_pos.val;
            misc->ext.misc_51.source = MAIN_OBJECT(arg0);
            arg0->unk7C.misc = misc;
        }
        arg0->state = 1;
        break;
    case 1:
        set_animation(ANIMATED_OBJECT(arg0), 10);
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 0x41;
            misc->id = 0x33;
            misc->unk2 = 0x30;
            misc->x_pos.val = arg0->x_pos.val;
            misc->y_pos.val = arg0->y_pos.val;
            misc->ext.misc_51.source = MAIN_OBJECT(arg0);
            arg0->unk7C.misc = misc;
        }
        arg0->state = 2;
        break;
    case 2:
        set_animation(ANIMATED_OBJECT(arg0), 6);
        arg0->state = 3;
        break;
    default:
        arg0->unk6 = 0;
        return;
    }
    arg0->unk5 = 0;
    arg0->unk6 = 0;
}

void boss_teleporter_main(struct ItemObj* arg0)
{
    boss_teleporter_step_funcs[arg0->unk5](arg0);
    animate_object(ANIMATED_OBJECT(arg0));
    if (func_8002B160(BASE_OBJECT(arg0)) == 0) {
        is_on_screen(BASE_OBJECT(arg0));
        return;
    }
    arg0->state = 4;
}

void boss_teleporter_close(struct ItemObj* arg0)
{
    if (arg0->animation_step.fields.relative_step == 0) {
        arg0->state = 3;
        engine_obj.character_state.bytes[arg0->unk2 + 6] = 2;
    } else {
        animate_object(ANIMATED_OBJECT(arg0));
    }
    is_on_screen(BASE_OBJECT(arg0));
}

void boss_teleporter_idle(struct ItemObj* arg0)
{
    is_on_screen(BASE_OBJECT(arg0));
}

void boss_teleporter_despawn(struct ItemObj* arg0)
{
    despawn_object(OBJECT_HEADER(arg0));
}

void boss_teleporter_wait_player(struct ItemObj* self)
{
    struct MiscObj* effect;
    u8 height;

    if (func_800C7970(self, &g_Player)) {
        g_Player.x_pos.i.hi = (s16)(u16)self->x_pos.i.hi;
        height = self->unk68->unk3;
        g_Player.y_pos.i.hi = ((u16)self->y_pos.i.hi - height) - g_Player.unk68->unk3;
        player_start_script_action(0x14, g_Player.unk15);
        reset_main_and_shots();
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 0x41;
            effect->id = 0x33;
            effect->unk2 = 0x10;
            effect->x_pos.val = self->x_pos.val;
            effect->y_pos.val = self->y_pos.val;
            effect->ext.misc_5.owner = MAIN_OBJECT(self);
        }
        self->unk5 = 1;
    }
}

void boss_teleporter_wait_enter(struct ItemObj* arg0)
{
    if (g_Player.script_state < 0) {
        arg0->tail_ext.unk1.unk84.timer = 0;
        background_objects[0].unk26 = background_objects[0].x_pos.i.hi;
        background_objects[0].unk24 = background_objects[0].x_pos.i.hi;
        arg0->unk5 = 2;
        arg0->unk6 = 0;
#ifdef MMX4_PC
        if (mmx4_pc_fast_teleport) {
            // Skips the two second beam of boss_teleporter_warp_start.
            arg0->tail_ext.unk1.unk84.timer = 1;
            arg0->unk6 = 1;
            return;
        }
#endif
        func_8001540C(5, SATURN_SOUND(0, 0x29), NULL);
    }
}

void boss_teleporter_warp(struct ItemObj* arg0)
{
    boss_teleporter_warp_funcs[arg0->unk6](arg0);
}

void boss_teleporter_warp_start(struct ItemObj* arg0)
{
    struct MiscObj* misc;

    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0x33;
        misc->unk2 = 0x20;
        misc->x_pos.val = arg0->x_pos.val;
        misc->y_pos.val = arg0->y_pos.val;
        misc->ext.misc_24.main = MAIN_OBJECT(arg0);
        arg0->tail_ext.unk1.unk84.timer = 0x78;
        arg0->unk6++;
    }
}

void boss_teleporter_warp_charge(struct ItemObj* arg0)
{
    if (--arg0->tail_ext.unk1.unk84.timer == 0) {
        set_animation(arg0, 4);
        set_animation(arg0->unk7C.object, 8);
        arg0->tail_ext.unk1.unk84.timer = 0x78;
#ifdef MMX4_PC
        if (mmx4_pc_fast_teleport)
            arg0->tail_ext.unk1.unk84.timer = 1;
#endif
        arg0->unk6++;
    }
}

void boss_teleporter_warp_leave(struct ItemObj* arg0)
{
    if (--arg0->tail_ext.unk1.unk84.timer == 0) {
        player_start_script_action(0x16, g_Player.unk15);
#ifdef MMX4_GAMECUBE
        stop_sound(5, 0);
#endif
        func_8001540C(5, SATURN_SOUND(1, 0x2A), NULL);
        arg0->tail_ext.unk1.unk84.timer = 0x28;
        arg0->unk6++;
    }
}

void boss_teleporter_warp_finish(struct ItemObj* arg0)
{
    if (--arg0->tail_ext.unk1.unk84.timer == 0) {
        arg0->unk5 = 3;
        arg0->unk6 = 0;
    }
}

void boss_teleporter_arrive(struct ItemObj* arg0)
{
    u8 checkpoint;

    if (g_Player.script_state < 0) {
        player_end_script_action();
        checkpoint = (u8)arg0->unk2;
        engine_obj.checkpoint = checkpoint & 0xF;
        engine_obj.unkF = -0x40;
        arg0->state = 3;
        arg0->unk5 = 0;
    }
}

void boss_teleporter_wait_bosses_cleared(struct ItemObj* self)
{
    u8 slot;
    struct MiscObj* misc;

    for (slot = 8; slot < 0x10; slot++) {
        if (engine_obj.character_state.bytes[slot] == 0) {
            break;
        }
    }

    if (slot == 0x10) {
        set_animation(self, 1);
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 0x41;
            misc->id = 0x33;
            misc->unk2 = 0;
            misc->x_pos.val = self->x_pos.val;
            misc->y_pos.val = self->y_pos.val;
            misc->ext.misc_51.source = MAIN_OBJECT(self);
            self->unk7C.misc = misc;
        }
        self->unk5 = 0;
    }
}

// boss_teleporter_player_inside
s8 func_800C7970(struct ItemObj* item, struct PlayerObj* player)
{
    struct ItemObj* teleporter = item;
    struct PlayerObj* character;
    struct Unk_unk68* player_box;
    struct Unk_unk68* teleporter_box;
    s16 player_y;
    s16 teleporter_y;
    s16 distance;
    s16 teleporter_left;
    s16 player_left;
    s16 teleporter_right;
    s16 player_right;

    player_box = player->unk68;
    if (player_box == NULL) {
        return 0;
    }

    character = player;
    teleporter_box = teleporter->unk68;

    teleporter_left = teleporter->x_pos.i.hi - (teleporter_box->unk2 - 0x10);
    player_left = character->x_pos.i.hi - player_box->unk2;
    if (teleporter_left > player_left) {
        return 0;
    }
    teleporter_right = teleporter->x_pos.i.hi + (teleporter_box->unk2 - 0x10);
    player_right = character->x_pos.i.hi + player_box->unk2;
    if (teleporter_right < player_right) {
        return 0;
    }

    teleporter_y = teleporter->y_pos.i.hi + teleporter_box->unk1;
    player_y = character->y_pos.i.hi + player_box->unk1;
    distance = teleporter_y - player_y >= 0
        ? teleporter_y - player_y
        : player_y - teleporter_y;
    return distance <= teleporter->unk68->unk3 + character->unk68->unk3;
}

void (*boss_teleporter_state_funcs[])(struct ItemObj*) = {
    func_800C71C0,
    boss_teleporter_main,
    boss_teleporter_close,
    boss_teleporter_idle,
    boss_teleporter_despawn,
};

void (*boss_teleporter_step_funcs[])(struct ItemObj*) = {
    boss_teleporter_wait_player,
    boss_teleporter_wait_enter,
    boss_teleporter_warp,
    boss_teleporter_arrive,
    boss_teleporter_wait_bosses_cleared,
};

u8 boss_teleporter_box[4] = { 0, 0, 0x20, 8 };

u8* boss_teleporter_boss_flags[8] = {
    &engine_obj.character_state.bytes[8],
    &engine_obj.character_state.bytes[9],
    &engine_obj.character_state.bytes[10],
    &engine_obj.character_state.bytes[11],
    &engine_obj.character_state.bytes[12],
    &engine_obj.character_state.bytes[13],
    &engine_obj.character_state.bytes[14],
    &engine_obj.character_state.bytes[15],
};

void (*boss_teleporter_warp_funcs[])(struct ItemObj*) = {
    boss_teleporter_warp_start,
    boss_teleporter_warp_charge,
    boss_teleporter_warp_leave,
    boss_teleporter_warp_finish,
};
#endif

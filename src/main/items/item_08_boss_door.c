// ItemObj, item_object_update_funcs[8]
// 800C1994..800C20AC
#include "common.h"
#include "main/items/item_08_boss_door.h"
#include "main/objects.h"
#include "main/1E1BC.h"
#include "main/55C4.h"
#include "main/player_common.h"

// boss_door_step_funcs
typedef void (*Item08StateFunc)(struct ItemObj*, struct EngineObj*, struct PlayerObj*);

// boss_door_state_funcs
extern void (*boss_door_state_funcs[])(struct ItemObj*);
void boss_door_init(struct ItemObj*);
void boss_door_main(struct ItemObj*);
void boss_door_locked(struct ItemObj*);

extern Item08StateFunc boss_door_step_funcs[];
void boss_door_wait_player(struct ItemObj*, struct EngineObj*, struct PlayerObj*);
void boss_door_open(struct ItemObj*, struct EngineObj*, struct PlayerObj*);

void boss_door_walk_through(struct ItemObj*, struct EngineObj*, struct PlayerObj*);
void boss_door_close(struct ItemObj*, struct EngineObj*, struct PlayerObj*);
#include "weapon_resources.h"

struct Item08AnimationStep {
    u8 duration;
    u8 mode;
    u8 frame;
    u8 command;
};

struct Item08AnimationStep boss_door_open_steps[30] = {
    { 1, 0, 1, 0 },
    { 2, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 3, 0, 1, 3 },
    { 2, 0, 1, 2 },
    { 1, 0, 1, 4 },
    { 3, 0, 1, 1 },
    { 3, 0, 1, 0 },
    { 3, 0, 1, 5 },
    { 3, 0, 1, 6 },
    { 3, 0, 1, 7 },
    { 3, 0, 1, 8 },
    { 3, 0, 1, 9 },
    { 3, 0, 1, 0 },
    { 3, 0, 1, 5 },
    { 3, 0, 1, 6 },
    { 3, 0, 1, 7 },
    { 3, 0, 1, 8 },
    { 3, 0, 1, 9 },
    { 3, 0, 1, 0 },
    { 1, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 2, 0, 1, 3 },
    { 3, 0, 1, 2 },
    { 2, 0, 1, 4 },
    { 1, 0, 1, 1 },
    { 3, 0, 1, 0 },
    { 4, 1, 1, 10 },
    { 4, 0, 1, 11 },
    { 4, 2, 0, 12 },
};

struct Item08AnimationStep boss_door_close_steps[30] = {
    { 4, 0, 1, 12 },
    { 4, 0, 1, 11 },
    { 4, 1, 1, 10 },
    { 3, 0, 1, 0 },
    { 1, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 2, 0, 1, 3 },
    { 3, 0, 1, 2 },
    { 2, 0, 1, 4 },
    { 1, 0, 1, 1 },
    { 3, 0, 1, 0 },
    { 3, 0, 1, 9 },
    { 3, 0, 1, 8 },
    { 3, 0, 1, 7 },
    { 3, 0, 1, 6 },
    { 3, 0, 1, 5 },
    { 3, 0, 1, 0 },
    { 3, 0, 1, 9 },
    { 3, 0, 1, 8 },
    { 3, 0, 1, 7 },
    { 3, 0, 1, 6 },
    { 3, 0, 1, 5 },
    { 3, 0, 1, 0 },
    { 1, 0, 1, 1 },
    { 2, 0, 1, 2 },
    { 2, 0, 1, 3 },
    { 3, 0, 1, 2 },
    { 2, 0, 1, 4 },
    { 1, 0, 1, 1 },
    { 2, 2, 0, 0 },
};

#ifndef VERSION_DEMO
struct Unk_unk68 boss_door_terrain_box = { 0, 0, 0x10, 0x20 };

struct Item08AnimationStep* boss_door_animations[2] = {
    boss_door_open_steps,
    boss_door_close_steps,
};

#else
extern struct Unk_unk68 boss_door_terrain_box;
extern struct Item08AnimationStep* boss_door_animations[2];
#endif

void boss_door_update(struct ItemObj* arg0)
{
    arg0->unk18.val = arg0->x_pos.val;
    arg0->unk1C.val = arg0->y_pos.val;
    boss_door_state_funcs[arg0->state](arg0);
    is_on_screen(BASE_OBJECT(arg0));
}

void boss_door_init(struct ItemObj* arg0)
{
    arg0->active = 0x49;
    arg0->unk16 = VISUAL_SATURN_LAYER(6);
    arg0->unk40 = OBJECT_STAGE_TEXTURE(func_8002938C(0x80));
    arg0->sprite_frames = (u8*)SP_MENU_FRAMES + SP_MENU_FRAMES[func_8002938C(0x80)];
    arg0->unk42 = VISUAL_STAGE_PALETTE(func_8002938C(0x80));
    arg0->animation_table = (const u8* const*)boss_door_animations;
    arg0->bg_offset = g_Player.bg_offset;
    arg0->unk15 = 0;
    arg0->unk67 = 0;
#ifdef VERSION_DEMO
    arg0->unk68 = &boss_door_terrain_box;
#endif
    arg0->unk75 = 1;
#ifdef VERSION_DEMO
    arg0->state = 1;
#else
    arg0->unk7C.timer = arg0->unk2 & 0x10;
    arg0->ext.packed = arg0->unk2 & 0x40;
    if (arg0->unk2 & 0xC0) {
        arg0->state = 2;
        arg0->unk68 = NULL;
    } else {
        arg0->state = 1;
        arg0->unk68 = &boss_door_terrain_box;
    }
    arg0->unk2 &= 0xF;
#endif
    arg0->unk5 = 0;
    set_animation(ANIMATED_OBJECT(arg0), 0);
}

void boss_door_main(struct ItemObj* arg0)
{
    struct EngineObj* engine = &engine_obj;
    struct PlayerObj* player = &g_Player;

    boss_door_step_funcs[arg0->unk5](arg0, engine, player);
}

void boss_door_wait_player(struct ItemObj* arg0, struct EngineObj* arg1,
    struct PlayerObj* arg2)
{
    collide_with_players(PLAYER_OBJECT(arg0));
#ifdef VERSION_DEMO
    if (func_800C1E7C(arg0)) {
        reset_main_and_shots();
        arg2->capsule_state = 1;
        arg0->unk5 = 1;
    }
#else
    boss_door_block_player(arg0);
    if (func_800C1E7C(arg0)) {
        if (arg0->unk7C.timer == 0) {
            reset_main_and_shots();
        }
        arg2->capsule_state = 1;
        background_objects[0].unk3E.half &= 0xF;
        arg0->unk5 = 1;
    }
#endif
}

void boss_door_open(struct ItemObj* arg0, struct EngineObj* arg1, struct PlayerObj* arg2)
{
    if (arg2->capsule_state < 0) {
        arg1->unk10 = 1;
        arg1->unk12 = 1;
        func_8001540C(0, SATURN_SOUND(0x10, 0x12), arg0);
        arg2->unk68 = NULL;
        arg0->unk5 = 2;
    }
}

// boss_door_opening

#if defined(MMX4_PC) || defined(MMX4_SATURN)
s8 func_800C1E7C(struct ItemObj* arg0);
void func_800C1C88(struct ItemObj* arg0, struct EngineObj* arg1, struct PlayerObj* arg2);
#endif

void func_800C1C88(struct ItemObj* arg0, struct EngineObj* arg1,
    struct PlayerObj* arg2)
{
    (void)arg2;

    if (arg0->animation_step.fields.event < 2) {
        animate_object(ANIMATED_OBJECT(arg0));
        if (arg0->animation_step.fields.event == 1) {
            func_8001540C(0, SATURN_SOUND(0x11, 0x13), arg0);
            arg0->animation_step.fields.event = 0;
        }
        return;
    }
    arg1->unk10 = 0;
    arg1->unk12 = 0;
    switch (arg0->unk2) {
    case 0:
        background_objects[0].unk24 = arg0->x_pos.i.hi;
        break;
    case 1:
        background_objects[0].unk24 = arg0->x_pos.i.hi + 0x30;
        break;
    case 2:
        background_objects[0].unk24 = arg0->x_pos.i.hi + 0xA0;
        break;
    case 3:
        background_objects[0].unk24 = arg0->x_pos.i.hi;
        break;
#ifndef VERSION_DEMO
    case 4:
        background_objects[0].unk24 = arg0->x_pos.i.hi + 0x50;
        break;
    case 5:
        background_objects[0].unk24 = arg0->x_pos.i.hi + 0xB0;
        break;
    case 6:
        background_objects[0].unk24 = arg0->x_pos.i.hi + 0x5A0;
        break;
#endif
    }
    background_objects[0].unk26 = arg0->x_pos.i.hi;
    arg0->unk5 = 3;
}

#ifdef MMX4_GAMECUBE
extern u8 gc_stage_music_opened;
#endif

void boss_door_walk_through(struct ItemObj* arg0, struct EngineObj* arg1,
    struct PlayerObj* arg2)
{
    arg2->x_pos.val += 0xA400;
    if (background_objects[0].x_pos.i.hi == background_objects[0].unk26) {
        arg2->capsule_state = 0;
        player_set_collision_bounds(arg2);
        arg0->unk5 = 4;
        set_animation(arg0, 1);
#ifdef MMX4_GAMECUBE
        if (gc_stage_music_opened == 0) {
            func_8001540C(0, SATURN_SOUND(0x11, 0x13), arg0);
        }
#else
        func_8001540C(0, SATURN_SOUND(0x11, 0x13), arg0);
#endif
    }
}

void boss_door_close(struct ItemObj* arg0, struct EngineObj* arg1,
    struct PlayerObj* arg2)
{
    if (arg0->animation_step.fields.event < 2) {
        animate_object(ANIMATED_OBJECT(arg0));
        if (arg0->animation_step.fields.event == 1) {
#ifdef MMX4_GAMECUBE
            if (gc_stage_music_opened == 0) {
                func_8001540C(0, SATURN_SOUND(0x10, 0x12), arg0);
            }
#else
            func_8001540C(0, SATURN_SOUND(0x10, 0x12), arg0);
#endif
            arg0->animation_step.fields.event = 0;
        }
    } else {
        arg0->state = 2;
        arg0->unk5 = 0;
#ifdef VERSION_DEMO
        if ((engine_obj.stage == 0 || engine_obj.stage == 5) && arg0->unk2 != 0) {
            engine_obj.unkF = 1;
        }
#endif
    }
}

// boss_door_player_touching
#ifdef MMX4_SATURN
s8 func_800C1E7C(struct ItemObj* arg0)
{
    struct Unk_unk68* item_bounds;
    struct Unk_unk68* player_bounds;
    s16 item_x;
    s16 player_x;
    s16 dx;

    if (g_Player.hurt_phase != 0 || g_Player.unk5 == 3 || g_Player.unk5 == 0xB)
        return 0;
    if (g_Player.unk2 != 0 && g_Player.attacking != 0)
        return 0;
    if (SPIKE_IMMUNE(g_Player) != 0 || arg0->x_pos.i.hi < g_Player.x_pos.i.hi)
        return 0;

    item_bounds = arg0->unk68;
    player_bounds = g_Player.unk68;
    if (item_bounds == NULL || player_bounds == NULL)
        return 0;
    item_x = arg0->x_pos.i.hi + item_bounds->unk0;
    player_x = g_Player.x_pos.i.hi + player_bounds->unk0;
    dx = item_x >= player_x ? item_x - player_x : player_x - item_x;
    if (dx > item_bounds->unk2 + player_bounds->unk2)
        return 0;
    if (g_Player.y_pos.i.hi - player_bounds->unk3 < arg0->y_pos.i.hi - item_bounds->unk3)
        return 0;
    return arg0->y_pos.i.hi + item_bounds->unk3 >= g_Player.y_pos.i.hi + player_bounds->unk3;
}
#else
s8 func_800C1E7C(struct ItemObj* arg0)
{
    struct PlayerObj* player = &g_Player;
    struct ItemObj* item;
    struct PlayerObj* other;
    s16 item_x;
    s16 player_x;
    s16 dx;

    if (g_Player.hurt_phase != 0 || g_Player.unk5 == 3 || g_Player.unk5 == 0xB)
        return 0;
    if (g_Player.unk2 != 0 && g_Player.attacking != 0)
        return 0;
#ifndef VERSION_DEMO
    if (SPIKE_IMMUNE(*player) != 0)
        return 0;
#endif
    item = arg0;
    other = player;
    if (other->x_pos.i.hi > item->x_pos.i.hi)
        return 0;
#ifdef MMX4_PC
    if (item->unk68 == NULL || other->unk68 == NULL)
        return 0;
#endif
    item_x = item->x_pos.i.hi + item->unk68->unk0;
    player_x = other->x_pos.i.hi + other->unk68->unk0;
    if (item_x - player_x >= 0)
        dx = item_x - player_x;
    else
        dx = player_x - item_x;
    if (dx > item->unk68->unk2 + other->unk68->unk2)
        return 0;
    if ((s16)(item->y_pos.i.hi - item->unk68->unk3) > (s16)(other->y_pos.i.hi - other->unk68->unk3))
        return 0;
    if ((s16)(item->y_pos.i.hi + item->unk68->unk3) < (s16)(other->y_pos.i.hi + other->unk68->unk3))
        return 0;
    return 1;
}
#endif

#ifdef VERSION_DEMO
void func_800A5544_demo(struct ItemObj* arg0)
{
    collide_with_players(PLAYER_OBJECT(arg0));
}
#else
void boss_door_locked(struct ItemObj* arg0)
{
    collide_with_players(PLAYER_OBJECT(arg0));
    boss_door_block_player(arg0);
    if (arg0->ext.packed != 0 && engine_obj.character_state.fields.active != 0) {
        arg0->state = 1;
        arg0->unk5 = 0;
        arg0->unk68 = &boss_door_terrain_box;
    }
}

void boss_door_block_player(struct ItemObj* arg0)
{
    struct PlayerObj* player = &g_Player;

    if (arg0->unk72 & 4) {
        player->unk71 &= 0xB;
    }
    if (arg0->unk72 & 8) {
        player->unk71 &= 7;
    }
}

void (*boss_door_state_funcs[])(struct ItemObj*) = {
    boss_door_init,
    boss_door_main,
    boss_door_locked,
};

Item08StateFunc boss_door_step_funcs[5] = {
    boss_door_wait_player,
    boss_door_open,
    func_800C1C88,
    boss_door_walk_through,
    boss_door_close,
};
#endif

#ifdef VERSION_DEMO
struct Item08AnimationStep* boss_door_animations[2] = {
    boss_door_open_steps,
    boss_door_close_steps,
};

void (*boss_door_state_funcs[])(struct ItemObj*) = {
    boss_door_init,
    boss_door_main,
    func_800A5544_demo,
};

struct Unk_unk68 boss_door_terrain_box = { 0, 0, 0x10, 0x20 };

Item08StateFunc boss_door_step_funcs[5] = {
    boss_door_wait_player,
    boss_door_open,
    func_800C1C88,
    boss_door_walk_through,
    boss_door_close,
};
#endif

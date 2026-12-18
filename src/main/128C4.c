#include "common.h"
#include "main/objects.h"
#include "main/1263C.h"
#include "main/128C4.h"
#include "main/14A60.h"
#include "main/55C4.h"
#include "archive_memory.h"
#ifdef MMX4_SATURN
#include "main/13A8C.h"
extern struct DialogueGlyphData D_801396C8;
#include "weapon_resources.h"
#include "saturn/game_low.h"
#define DIALOGUE_TEXTURE(index, high) \
    ((u16)(((((saturn_stage_graphics_offsets_pointer[index] >> 7) + ((high) ? SATURN_DIALOGUE_HIGH_TEXTURE : 0)) << 7) + SATURN_DIALOGUE_TEXTURE_BASE) >> 3))
#define DIALOGUE_PAD_PRESSED (saturn_pad_pressed & SATURN_DIALOGUE_PAD_MASK)
#define DIALOGUE_PAD_HELD (saturn_pad_held & SATURN_DIALOGUE_PAD_MASK)
#elif defined(MMX4_GAMECUBE)
#define DIALOGUE_PAD_PRESSED (controller_input.pressed & 0xFF0)
#else
#define DIALOGUE_PAD_PRESSED (*(u8*)&controller_input.pressed)
#endif

#ifdef MMX4_PC
#include <psyz/audio.h>
#include <psyz/spu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
void func_80016F0C();
extern u8 D_800F2B5C[DEMO_ALT(21, 16)][12];
extern u8 D_800F2C58[];
extern u8 D_800F2D18[];
extern u32 D_800F2F08[12];
extern const u32* D_800F2FD4[];
extern union MainPaletteData D_800F1660;
extern u32 D_800F2F38[2];
extern union AnimationStep D_800F2F60[];
extern union AnimationStep D_800F3000[10];
extern union AnimationStep D_800F3028[11];
extern union AnimationStep D_800F3054[10];
extern union AnimationStep* D_800F307C[3];
extern s16 D_800F3088[16];
extern s16 D_800F30A8[16];
extern struct HudSpriteOrigin D_800F30F4[8];
extern struct PlayerGaugePosition D_800F3124[2];

void func_80021DBC(s16* arg0, s16* arg1, s32 arg2);

void func_80021E3C(void);

#ifdef MMX4_PC
struct SerializedEngineObj {
    s8 state, unk1, unk2, unk3;
    s16 unk4;
    s8 unk6, unk7;
    s16 unk8, unkA;
    s8 stage, substage, unkE, unkF;
    s8 unk10, unk11, unk12, unk13;
    s8 unk14, unk15, unk16, unk17;
    s8 unk18, unk19, unk1A, unk1B;
    s8 gameplay_locked, checkpoint, unk1E, unk1F;
    u32 boss_ptr;
    s8 enable_boss, unk25;
    union EngineCharacterState character_state;
    s8 unk36, unk37;
    u32 unk38, unk3C;
    u8 unk40;
    s8 unk41;
    u8 unk42;
    s8 cur_character, player_lives;
    u8 checkpoint_hp;
    s8 max_hp, armor_parts, arm_type;
    s8 player_initial_data[0x10];
    s8 palette_flags;
    u16 collected_upgrades;
    s8 sub_tanks[3];
    u8 unk5F, unk60;
    u8 pad61[3];
};

_Static_assert(sizeof(struct SerializedEngineObj) == 0x64,
    "replay engine state must use the PSX layout");

struct ReplayData {
    u32 frame;
    s32 flags;
    u16 random;
    u16 padA;
    struct SerializedEngineObj initial_engine;
    struct SerializedEngineObj saved_engine;
    u16 inputs[0xE10];
};

#define PSX_MAIN_OBJECTS_ADDRESS 0x8013BED0
#define PSX_MAIN_OBJ_SIZE 0x9C

struct MainObj* restore_replay_main_object(u32 address);

u32 save_replay_main_object(struct MainObj* object);

void restore_replay_engine(const struct SerializedEngineObj* source);

void save_replay_engine(struct SerializedEngineObj* target);
#else
struct ReplayData {
    u32 frame;
    s32 flags;
    u16 random;
    u16 padA;
    struct EngineObj initial_engine;
    struct EngineObj saved_engine;
    u16 inputs[0xE10];
};
#define REPLAY_SAVED_ENGINE (((struct ReplayData*)REPLAY_DATA)->saved_engine)
#endif

void func_80021E74(void);

void func_80022074(void);

void func_800220C4(void)
{
    struct ReplayData* replay = (struct ReplayData*)REPLAY_DATA;

    replay->frame = 0;
    replay->flags = main_bss_state.frame_counter;
    replay->random = cur_random;
#ifdef MMX4_PC
    save_replay_engine(&replay->initial_engine);
#else
    replay->initial_engine = engine_obj;
#endif
}
void func_80022138(void)
{
    struct ReplayData* replay = (struct ReplayData*)REPLAY_DATA;
    s32 frame;

    frame = replay->frame;
    if (frame != 0xE10) {
        replay->inputs[frame] = g_Player.input.buttons.held;
        replay->frame += 1;
    }
}

#ifdef VERSION_DEMO
void demo_start_dialogue(arg_u16 message, arg_u8 portrait)
{
    abc_object.unkC = 0x80;
    abc_object.unkA = 0x5A;
    if (0) {
        demo_start_dialogue(message, portrait);
    }
}
#endif
// start_dialogue
#ifndef VERSION_DEMO
#ifdef MMX4_SATURN
static void hide_dialogue_part(struct MiscObj* part)
{
    if (part != NULL && part->id == 0x16) {
        part->active = 0;
        part->on_screen = 0;
    }
}

static void copy_dialogue_palette(u16* dst, const u16* src, u32 count)
{
    u32 i;

    for (i = 0; i < count; i++) {
        dst[i] = src[i];
    }
}

void func_8002217C(arg_u16 message, arg_u8 portrait, s32 delay_only)
{
    struct MiscObj* window;
    u16* dialogue_palette;
    u8 track;

    if (abc_object.unkC != 0) {
        if (abc_object.unkC != 0x80) {
            hide_dialogue_part(D_801397C0);
            hide_dialogue_part(D_801397C4);
            hide_dialogue_part(D_801397CC);
            hide_dialogue_part(D_801397C8);
            hide_dialogue_part(D_801397D4);
            hide_dialogue_part(D_801397D0);
            abc_object.unkC = 0x80;
            abc_object.unkA = 0x27;
            abc_object.unkD = 4;
        }
        abc_object.unk10 = message | 0x8000;
        return;
    }
    abc_object.unkC = 0x80;
    abc_object.unk10 = 0;
    D_801397D8 = portrait;
    D_801397BC = D_801397C0 = D_801397C4 = D_801397C8 = NULL;
    D_801397CC = D_801397D0 = D_801397D4 = NULL;
    abc_object.unkE = 0;
    if (delay_only) {
        abc_object.unkA = 0x3C;
        abc_object.unkD = 6;
        return;
    }
    D_80139828 = engine_obj.enable_boss;
    D_80139824 = engine_obj.unk1F;
    engine_obj.unk1F = 0;
    engine_obj.enable_boss = 0;
    dialogue_palette = saturn_color_ram + (engine_obj.stage == 0xD ? SATURN_DIALOGUE_FORTRESS_PALETTE : SATURN_DIALOGUE_PALETTE);
    copy_dialogue_palette(D_801397E4, dialogue_palette, 0x20);
    copy_dialogue_palette(dialogue_palette, SATURN_DIALOGUE_WINDOW_PALETTE, 0x20);
    if (!(portrait & 0x80)) {
        D_801397DC = (struct Func80022730Config*)(D_800F2DD0[(u8)engine_obj.cur_character] + portrait * sizeof(struct Func80022730Config));
        if (engine_obj.cur_character == 0) {
            copy_dialogue_palette(saturn_color_ram + (D_801397DC->unk3 * 4 + SATURN_DIALOGUE_PORTRAIT_PALETTE) * 16, D_800F2F40, 16);
        }
    }
    need_palette_load |= 1;
    abc_object.unk0 = (u16*)((u8*)SATURN_DIALOGUE_MESSAGES + SATURN_DIALOGUE_MESSAGES[message]);
    abc_object.unk4 = *abc_object.unk0;
    abc_object.unk6 = -0x78;
    abc_object.unk8 = 0x1D;
    abc_object.unkF = 1;
    D_801397E0 = 0;
    window = find_free_misc_obj();
    if (window != NULL) {
        D_801397BC = window;
        window->active = 1;
        window->id = 0x16;
        window->unk2 = 2;
        window->unk16 = 0x11;
        window->animation_table = (u32**)saturn_dialogue_window_animations;
        window->unk40 = SATURN_DIALOGUE_WINDOW_TEXTURE;
        window->unk42 = engine_obj.stage == 0xD ? SATURN_DIALOGUE_FORTRESS_WINDOW_PALETTE : SATURN_DIALOGUE_WINDOW_PALETTE_INDEX;
        window->unk3C = (u8*)SATURN_OPTION_CURSOR_FRAMES + *(s32*)SATURN_OPTION_CURSOR_FRAMES;
        window->bg_offset = -1;
        window->x_pos.i.hi = 0xA0;
        if (!(abc_object.unk4 & 0x800)) {
            saturn_dialogue_flags = SATURN_DIALOGUE_TOP;
            window->y_pos.i.hi = portrait == 0x80 ? 0x74 : 0x3C;
        } else {
            saturn_dialogue_flags = SATURN_DIALOGUE_BOTTOM;
            window->y_pos.i.hi = portrait == 0xFF ? 0xB4 : 0xAC;
        }
        window->unk15 = 0;
        set_animation(window, 0);
    }
    if (engine_obj.cur_character == 0) {
        if (message >= SATURN_DIALOGUE_X_TRACK_FIRST) {
            track = saturn_dialogue_tracks[message - SATURN_DIALOGUE_X_TRACK_FIRST];
        } else if (message == SATURN_DIALOGUE_CAPSULE_MESSAGE) {
            track = SATURN_DIALOGUE_CAPSULE_TRACK;
        } else {
            track = SATURN_DIALOGUE_KEEP_TRACK;
        }
    } else {
        if (message >= SATURN_DIALOGUE_ZERO_TRACK_FIRST) {
            track = saturn_dialogue_tracks[SATURN_DIALOGUE_X_TRACKS + message - SATURN_DIALOGUE_ZERO_TRACK_FIRST];
        } else if (message == SATURN_DIALOGUE_CAPSULE_MESSAGE) {
            track = SATURN_DIALOGUE_CAPSULE_TRACK;
        } else {
            track = SATURN_DIALOGUE_KEEP_TRACK;
        }
    }
    if (track != SATURN_DIALOGUE_KEEP_TRACK) {
        if (track == SATURN_DIALOGUE_STOP_TRACK) {
            saturn_music_stop();
        } else {
            saturn_music_play(track, 0);
        }
    }
    abc_object.unkA = 0x27;
    abc_object.unkD = 0;
}

#elif defined(VERSION_EU) && !defined(MMX4_PC)
INCLUDE_ASM("main/nonmatchings/128C4", func_8002217C);
#elif !defined(MMX4_PC)
#define HIDE_DIALOGUE_PART(part)                \
    if ((part != NULL) && (part->id == 0x16)) { \
        part->active = 0;                       \
        part->on_screen = 0;                    \
    }

// clang-format off
void func_8002217C(message, portrait, delay_only)
    u16 message;
    u8 portrait;
    s32 delay_only;
// clang-format on
{
    u8 one;
    u16* dst;
    struct AbcObj* abc;
    s8* boss_flag;
    s32 final_track;
    s32 index;
    s32 src;
    u16 v0;
    u16 v1;
    u16 v2;
    u32 msg;
    s32 count;
    u8 saved_boss;
    u8 saved_1F;
    u8 track;
    u8* config;
    struct MiscObj* window;
    s32 offset;

    abc = &abc_object;
    if (abc->unkC != 0) {
        if (abc->unkC == 0x80) {
            abc->unk10 = message | 0x8000;
            return;
        }
        HIDE_DIALOGUE_PART(D_801397C0);
        HIDE_DIALOGUE_PART(D_801397C4);
        HIDE_DIALOGUE_PART(D_801397CC);
        HIDE_DIALOGUE_PART(D_801397C8);
        HIDE_DIALOGUE_PART(D_801397D4);
        HIDE_DIALOGUE_PART(D_801397D0);
        abc->unkC = 0x80;
        abc->unkA = 0x27;
        abc->unkD = 4;
        abc->unk10 = message | 0x8000;
        return;
    }
    *(volatile u8*)&abc_object.unkC = 0x80;
    *(volatile u8*)&abc_object.unkC = 0x80;
    abc->unk10 = 0;
    D_801397D8 = portrait;
    D_801397BC = NULL;
    D_801397C0 = NULL;
    D_801397C4 = NULL;
    D_801397C8 = NULL;
    D_801397CC = NULL;
    D_801397D0 = NULL;
    D_801397D4 = NULL;
    abc->unkE = 0;
    if (delay_only & 0xFF) {
        abc->unkA = 0x3C;
        abc->unkD = 6;
        return;
    }
    boss_flag = &engine_obj.enable_boss;
    saved_boss = *boss_flag;
    saved_1F = engine_obj.unk1F;
    dst = &D_801397E4[0];
    engine_obj.unk1F = 0;
    *boss_flag = 0;
    D_80139828 = saved_boss;
    D_80139824 = saved_1F;
    if (engine_obj.stage != 0xD) {
        src = (s32)((u8*)SP_PALETTE + 0x2A0);
    } else {
        src = (s32)((u8*)SP_PALETTE + 0x7C0);
    }
    count = 0;
    do {
        v0 = *(u16*)src;
        src += 2;
        count++;
        *(dst++) = v0;
    } while (count < 0x20);
    if (engine_obj.stage != 0xD) {
        dst = (u16*)((u8*)SP_PALETTE + 0x2A0);
    } else {
        dst = (u16*)((u8*)SP_PALETTE + 0x7C0);
    }
    src = (s32)&D_800F1660.raw[0xA0];
    count = 0;
    do {
        v1 = *(u16*)src;
        src += 2;
        count++;
        *(dst++) = v1;
    } while (count < 0x20);
    src = D_801397D8;
    index = message & 0xFFFF;
    if (!(src & 0x80)) {
        config = (u8*)D_800F2DD0[engine_obj.cur_character] + (src * 6);
        D_801397DC = (struct Func80022730Config*)config;
        if (engine_obj.cur_character == 0) {
            count = 0;
            src = (s32)&D_800F2F40[0];
            dst = (u16*)((u8*)SP_PALETTE + ((config[3] << 7) + 0x360));
            do {
                v2 = *(u16*)src;
                src += 2;
                count++;
                *(dst++) = v2;
            } while (count < 0x10);
        }
        index = message & 0xFFFF;
    }
    index <<= 1;
    one = 1;
    count = (s32)SP_ARC_48;
    index += count;
    index = *(u16*)index;
    need_palette_load |= one;
    count += index;
    abc->unk0 = (u16*)count;
    index = *(u16*)count;
    abc->unk6 = -0x78;
    abc->unk8 = 0x1D;
    abc->unkF = one;
    D_801397E0 = 0;
    abc->unk4 = index;
    window = find_free_misc_obj();
    if (window != NULL) {
        D_801397BC = window;
        window->id = 0x16;
        window->unk2 = 2;
        window->unk16 = 0x11;
        window->animation_table = (u32**)&D_800F2FD4[0];
        window->active = one;
        *(volatile u16*)&window->unk40 = 0x1E00;
        if (engine_obj.stage == 0xD) {
            window->unk42 = 0x78CF;
        } else {
            window->unk42 = 0x7846;
        }
        offset = *(s32*)(WINDOW_ARCHIVE_DATA + 8);
        window->bg_offset = -1;
        window->x_pos.i.hi = 0xA0;
        window->unk3C = (void*)(offset + (s32)WINDOW_ARCHIVE_DATA);
        if (!(abc->unk4 & 0x800)) {
            if (D_801397D8 == 0x80) {
                window->y_pos.i.hi = 0x74;
            } else {
                window->y_pos.i.hi = 0x3C;
            }
        } else {
            if (D_801397D8 == 0xFF) {
                window->y_pos.i.hi = 0xB4;
            } else {
                window->y_pos.i.hi = 0xAC;
            }
        }
        window->unk15 = 0;
        set_animation(window, 0);
    }
    msg = message & 0xFFFF;
    if (engine_obj.cur_character == 0) {
        if (msg >= 0x1E) {
            track = ((u8*)D_800F2F08)[msg - 0x1E];
        } else {
            track = 0xFE;
            if (msg == 0xC) {
                track = 0x19;
            }
        }
    } else {
        if (msg < 0x19) {
            track = 0xFE;
            if (msg == 0xC) {
                track = 0x19;
            }
        } else {
            track = ((u8*)D_800F2F08)[0x18 + (msg - 0x19)];
        }
    }
    final_track = track & 0xFF;
    if (final_track != 0xFE) {
        if (final_track == 0xFF) {
            func_80016F0C();
        } else {
            func_8001663C(final_track, 0x7F);
        }
    }
    abc->unkA = 0x27;
    abc->unkD = 0;
}
#endif
#endif
void func_8002328C(struct AbcObj*);

#define CONFIG D_801397DC

#ifdef VERSION_DEMO
#define DEMO_READY_TEXT 0

void func_80022730(struct AbcObj* arg0)
{
    u16 value;

    value = --abc_object.unkA;
    if ((value << 0x10) == 0) {
        if (DEMO_READY_TEXT) {
            find_free_misc_obj();
        }
        abc_object.unkC = 0;
    }
}
#else
#ifdef MMX4_PC
static void request_dialogue_skip(struct AbcObj* abc)
{
    // Opening, printing or waiting; not closing (4) or a delay-only call (6).
    if (mmx4_pc_skip_dialogue && abc->unkC != 0 && abc->unkD <= 3 && (controller_input.pressed & PADstart)) {
        mmx4_pc_dialogue_skip_pending = 1;
        abc->unkF = 0;
    }
}
#define REQUEST_DIALOGUE_SKIP(abc) request_dialogue_skip(abc)
#else
#define REQUEST_DIALOGUE_SKIP(abc)
#endif

void func_80022730(struct AbcObj* arg0)
{
    s32 charOffset;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_v0;
    slong_ptr temp_v1;
    u16 temp_a2;
    struct MiscObj* obj;
    u8* readyText;
    u16 value;
    u16* src;
    u16* dst;

    REQUEST_DIALOGUE_SKIP(arg0);
    switch (arg0->unkD) {
    case 0:
        value = --arg0->unkA;

        if ((value << 0x10) == 0) {
            if (!(D_801397D8 & 0x80)) {
                readyText = D_800F2DD8[engine_obj.cur_character][D_801397D8];

                obj = find_free_misc_obj();
                if (obj != NULL) {
                    obj->active = 0x41;
                    obj->id = 0x16;
                    obj->unk2 = 5;
                    obj->unk15 = 0;
                    obj->bg_offset = -1;

                    if (CONFIG->unk5 != 0) {
                        obj->x_pos.i.hi = 0xA0;
                    } else {
                        obj->x_pos.i.hi = 0x50;
                    }

                    obj->y_pos.i.hi = 0x48;
                    obj->unk16 = 0x10;

                    obj->animation_table = D_800F2EE8[engine_obj.cur_character];

#ifdef MMX4_SATURN
                    obj->unk40 = DIALOGUE_TEXTURE(CONFIG->unk0 + engine_obj.cur_character + 2, CONFIG->unk4);
                    obj->unk42 = CONFIG->unk3 * 4 + engine_obj.cur_character + 0x1A;
#else
                    if (CONFIG->unk4 != 0) {
                        obj->unk40 = (D_801406A8[CONFIG->unk0 + engine_obj.cur_character + 2] >> 7) + 0xB0;
                    } else {
                        obj->unk40 = D_801406A8[CONFIG->unk0 + engine_obj.cur_character + 2] >> 7;
                    }

                    obj->unk42 = ((CONFIG->unk3 * 4 + 0x1A + engine_obj.cur_character) % 16) | (((CONFIG->unk3 * 4 + 0x1A + engine_obj.cur_character) / 16 + 0x1E0) << 6);
#endif

                    temp_v0 = func_8002938C(engine_obj.cur_character + 0x91);

                    temp_v1 = (slong_ptr)SP_MENU_FRAMES;
                    temp_v0 = ((s32*)temp_v1)[temp_v0];

                    obj->ext.pointer.unk50 = readyText;
                    obj->state = 0;
                    temp_v1 += temp_v0;
                    obj->unk3C = (void*)temp_v1;

                    if ((engine_obj.armor_parts & 3) == 3) {
                        obj->ext.title_logo
                            .palette_shift_speed
                            = 6;
                    } else if (engine_obj.armor_parts & 1) {
                        obj->ext.title_logo
                            .palette_shift_speed
                            = 2;
                    } else if (engine_obj.armor_parts & 2) {
                        obj->ext.title_logo
                            .palette_shift_speed
                            = 4;
                    } else {
                        obj->ext.title_logo
                            .palette_shift_speed
                            = 0;
                    }

                    obj->ext.title_logo
                        .palette_shift_value
                        = 0;

                    set_animation(
                        obj,
                        (s32)(s8)obj->ext.title_logo
                            .palette_shift_speed);
                }

                D_801397C8 = obj;

                obj = find_free_misc_obj();
                if (obj != NULL) {
                    obj->active = 0x41;
                    obj->id = 0x16;
                    obj->unk2 = 4;
                    obj->unk15 = 0;
                    obj->bg_offset = -1;

                    if (CONFIG->unk5 != 0) {
                        obj->x_pos.i.hi = 0xA0;
                    } else {
                        obj->x_pos.i.hi = 0x50;
                    }

                    value = 0x48;
                    obj->y_pos.i.hi = value;

                    value = 0x11;
                    obj->unk16 = value;

                    obj->animation_table = D_800F2EE8[6];

#ifdef MMX4_SATURN
                    obj->unk40 = DIALOGUE_TEXTURE(CONFIG->unk0, CONFIG->unk4);
                    obj->unk42 = CONFIG->unk3 * 4 + 0x18;
#else
                    if (CONFIG->unk4 != 0) {
                        obj->unk40 = (D_801406A8[CONFIG->unk0] >> 7) + 0xB0;
                    } else {
                        obj->unk40 = D_801406A8[CONFIG->unk0] >> 7;
                    }

                    value = CONFIG->unk3;
                    obj->unk42 = ((value * 4 + 0x18) % 16) | ((((value + 6) / 4) + 0x1E0) << 6);
#endif

                    temp_v0 = func_8002938C(0x97);
                    temp_v1 = (slong_ptr)SP_MENU_FRAMES;
                    temp_v0 = ((s32*)temp_v1)[temp_v0];

                    obj->state = 0;
                    temp_v1 += temp_v0;
                    obj->unk3C = (void*)temp_v1;

                    set_animation(obj, 0);
                }

                D_801397D0 = obj;

                if (CONFIG->unk5 == 0) {
#ifdef MMX4_SATURN
                    saturn_dialogue_flags |= SATURN_DIALOGUE_TWO_SPEAKERS;
#endif
                    obj = find_free_misc_obj();

                    if (obj != NULL) {
                        obj->active = 0x41;
                        obj->id = 0x16;
                        obj->unk2 = 3;
                        obj->bg_offset = -1;
                        obj->unk15 = 0;
                        obj->unk16 = 0x10;
                        obj->x_pos.i.hi = 0xF0;
                        obj->y_pos.i.hi = 0x48;

                        obj->animation_table = D_800F2EE8[CONFIG->unk2 - 0x91];

#ifdef MMX4_SATURN
                        obj->unk40 = DIALOGUE_TEXTURE(CONFIG->unk1, CONFIG->unk4);
                        obj->unk42 = CONFIG->unk3 * 4 + 0x19;
#else
                        if (CONFIG->unk4 != 0) {
                            obj->unk40 = (D_801406A8[CONFIG->unk1] >> 7) + 0xB0;
                        } else {
                            obj->unk40 = D_801406A8[CONFIG->unk1] >> 7;
                        }

                        value = CONFIG->unk3;
                        obj->unk42 = ((value * 4 + 0x19) % 16) | ((((value + 6) / 4) + 0x1E0) << 6);
#endif

                        temp_v0 = func_8002938C(CONFIG->unk2);

                        temp_v1 = (slong_ptr)SP_MENU_FRAMES;
                        temp_v0 = ((s32*)temp_v1)[temp_v0];

                        obj->state = 0;
                        obj->ext.pointer.unk50 = readyText;

                        obj->ext.title_logo
                            .palette_shift_value
                            = 0;

                        temp_v1 += temp_v0;
                        obj->unk3C = (void*)temp_v1;

                        set_animation(obj, 0);
                    }

                    D_801397CC = obj;

                    obj = find_free_misc_obj();

                    if (obj != NULL) {
                        obj->active = 0x41;
                        obj->id = 0x16;
                        obj->unk2 = 4;
                        obj->unk15 = PLAYER_FACING_RIGHT;
                        obj->bg_offset = -1;

                        *(volatile s16*)&obj->x_pos.i.hi = 0xF0;

                        *(volatile s16*)&obj->y_pos.i.hi = 0x48;

                        *(volatile u8*)&obj->unk16 = 0x11;

                        obj->animation_table = D_800F2EE8[6];

#ifdef MMX4_SATURN
                        obj->unk40 = DIALOGUE_TEXTURE(CONFIG->unk0, CONFIG->unk4);
                        obj->unk42 = CONFIG->unk3 * 4 + 0x18;
#else
                        if (CONFIG->unk4 != 0) {
                            obj->unk40 = (D_801406A8[CONFIG->unk0] >> 7) + 0xB0;
                        } else {
                            obj->unk40 = D_801406A8[CONFIG->unk0] >> 7;
                        }

                        value = CONFIG->unk3;
                        obj->unk42 = ((value * 4 + 0x18) % 16) | ((((value + 6) / 4) + 0x1E0) << 6);
#endif

                        temp_v0 = func_8002938C(0x97);

                        temp_v1 = (slong_ptr)SP_MENU_FRAMES;
                        temp_v0 = ((s32*)temp_v1)[temp_v0];

                        obj->state = 0;
                        temp_v1 += temp_v0;
                        obj->unk3C = (void*)temp_v1;

                        set_animation(obj, 0);
                    }

                    D_801397D4 = obj;
                }
            }

            arg0->unkC = 1;
            arg0->unkD = 1;
            return;
        }

    default:
        return;

    case 1:
        func_8002328C(arg0);
        return;

    case 2:
        if (DIALOGUE_PAD_PRESSED != 0) {
            arg0->unkF = 0;
        }

        value = --arg0->unkA;

        if ((value << 0x10) == 0) {
            arg0->unkD = 1;
            return;
        }
        break;

    case 3:
        if (DIALOGUE_PAD_PRESSED != 0 || DIALOGUE_SKIP_PENDING) {
            if ((D_801397C4 != NULL) && (D_801397C4->id == 0x16)) {
                D_801397C4->active = 0;
                D_801397C4->on_screen = 0;
            }

            if ((arg0->unk4 & 0x8000) || DIALOGUE_SKIP_PENDING) {
                if ((D_801397C0 != NULL) && (D_801397C0->id == 0x16)) {
                    D_801397C0->active = 0;
                    D_801397C0->on_screen = 0;
                }

                if ((D_801397CC != NULL) && (D_801397CC->id == 0x16)) {
                    D_801397CC->active = 0;
                    D_801397CC->on_screen = 0;
                }

                if ((D_801397D4 != NULL) && (D_801397D4->id == 0x16)) {
                    D_801397D4->active = 0;
                    D_801397D4->on_screen = 0;
                }

                if ((D_801397C8 != NULL) && (D_801397C8->id == 0x16)) {
                    D_801397C8->active = 0;
                    D_801397C8->on_screen = 0;
                }

                if (D_801397D0 != NULL) {
                    if (D_801397D0->id == 0x16) {
                        D_801397D0->active = 0;
                        D_801397D0->on_screen = 0;
                    }
                }

                arg0->unkA = 0x27;
                arg0->unkD = 4;
                arg0->unkC = 0x80;
                return;
            }

            D_801397E0 = 0;
            arg0->unkC = 1;
            arg0->unk6 = -0x78;
            arg0->unk8 = 0x1D;
            arg0->unkE = (u8)(arg0->unkE + 1);

            func_8002328C(arg0);
            return;
        }
        break;

    case 4:
        value = --arg0->unkA;

        if ((value << 0x10) == 0) {
#ifdef MMX4_SATURN
            if (engine_obj.stage != 0xD) {
                dst = saturn_color_ram + SATURN_DIALOGUE_PALETTE;
            } else {
                dst = saturn_color_ram + SATURN_DIALOGUE_FORTRESS_PALETTE;
            }
#else
            if (engine_obj.stage != 0xD) {
                dst = SP_PALETTE + 0x150;
            } else {
                dst = SP_PALETTE + 0x3E0;
            }
#endif

            src = D_801397E4;
            temp_a0 = 0;

            do {
                *dst = *src;
                src += 1;
                temp_a0 += 1;
                dst += 1;
            } while (temp_a0 < 0x20);

            need_palette_load |= 1;

            engine_obj.enable_boss = D_80139828;
            engine_obj.unk1F = D_80139824;

            if ((D_801397BC != NULL) && (D_801397BC->id == 0x16)) {
                D_801397BC->active = 0;
                D_801397BC->on_screen = 0;
            }

            if ((D_801397C0 != NULL) && (D_801397C0->id == 0x16)) {
                D_801397C0->active = 0;
                D_801397C0->on_screen = 0;
            }

            if ((D_801397C4 != NULL) && (D_801397C4->id == 0x16)) {
                D_801397C4->active = 0;
                D_801397C4->on_screen = 0;
            }

            if ((D_801397CC != NULL) && (D_801397CC->id == 0x16)) {
                D_801397CC->active = 0;
                D_801397CC->on_screen = 0;
            }

            if ((D_801397C8 != NULL) && (D_801397C8->id == 0x16)) {
                D_801397C8->active = 0;
                D_801397C8->on_screen = 0;
            }

            if ((D_801397D4 != NULL) && (D_801397D4->id == 0x16)) {
                D_801397D4->active = 0;
                D_801397D4->on_screen = 0;
            }

            if (D_801397D0 != NULL) {
                if (D_801397D0->id == 0x16) {
                    D_801397D0->active = 0;
                    D_801397D0->on_screen = 0;
                }
            }

            arg0->unkE = 0;
            arg0->unkD = 5;
            goto block_110;
        }
        break;

    case 6:
        value = --arg0->unkA;

        if ((value << 0x10) != 0) {
            return;
        }

    block_110:
        arg0->unkC = 0;
        break;
    }
}
#endif

#ifdef VERSION_SATURN_PROTO
#define SATURN_PROTO_DIALOGUE_ARROW_TEXTURE 0xD5F0
void func_8002328C(struct AbcObj* arg0)
{
    struct MiscObj* text;

    do {
        arg0->unk4 = *arg0->unk0;
        if ((arg0->unk4 & 0x1FF) != 0x1FF) {
            if (D_801397E0 == 0) {
                text = find_free_misc_obj();
                if (text != NULL) {
                    D_801397C0 = text;
                    text->active = 1;
                    text->id = 0x16;
                    text->unk2 = 0;
                    text->unk16 = 0x10;
                    text->unk40 = SATURN_DIALOGUE_TEXT_TEXTURE;
                    text->unk3C = &D_801396C8.count;
                    text->unk42 = SATURN_DIALOGUE_TEXT_PALETTE;
                    text->bg_offset = -1;
                    text->x_pos.val = 0xA00000;
                    text->y_pos.val = arg0->unk4 & 0x800 ? 0x780000 : 0;
                    text->animation_step.fields.frame_index = 0;
                    text->unk15 = 0;
                }
                D_801396C8.active = 1;
            }
            D_801396C8.glyphs[D_801397E0].frame = 0;
            D_801396C8.glyphs[D_801397E0].character = (u8)arg0->unk4;
            D_801396C8.glyphs[D_801397E0].x = (u8)arg0->unk6;
            D_801396C8.glyphs[D_801397E0].y = (u8)arg0->unk8;
            D_801397E0++;
            D_801396C8.count = D_801397E0;
        }
        arg0->unk0++;
        if (arg0->unk4 & 0x4000) {
            arg0->unk8 += 0x12;
            arg0->unk6 = -0x78;
        } else {
            arg0->unk6 += 0x10;
        }
    } while (!(arg0->unk4 & 0xB000));
    func_8001540C(0, SATURN_SOUND(0xE, 0x14), 0);
    if ((arg0->unk4 & 0xB000) == 0x1000) {
        if (arg0->unkF != 0) {
            if (DIALOGUE_PAD_HELD == 0)
                arg0->unkF = 0;
            arg0->unkA = 4;
        } else {
            arg0->unkA = DIALOGUE_PAD_HELD != 0 ? 1 : 4;
        }
        arg0->unkD = 2;
        return;
    }
    if (arg0->unk4 & 0x2000) {
        text = find_free_misc_obj();
        if (text != NULL) {
            D_801397C4 = text;
            text->active = 1;
            text->id = 0x16;
            text->unk2 = 1;
            text->unk16 = 0x10;
            text->unk40 = SATURN_PROTO_DIALOGUE_ARROW_TEXTURE;
            text->unk3C = D_800F2F38;
            text->unk42 = SATURN_DIALOGUE_TEXT_PALETTE;
            text->bg_offset = -1;
            text->x_pos.i.hi = 0x98;
            text->y_pos.i.hi = arg0->unk4 & 0x800 ? 0xC5 : 0x4D;
            text->animation_step.fields.frame_index = 0;
            text->unk15 = 0;
            text->ext.title_logo.palette_shift_speed = 0;
            text->ext.ready_text.stay_up_timer = 0x20;
        }
    }
    arg0->unkC = 0xFF;
    arg0->unkD = 3;
}
#elif defined(MMX4_SATURN)
void func_8002328C(struct AbcObj* arg0)
{
    struct MiscObj* text;
    u8 skip;

    do {
        arg0->unk4 = *arg0->unk0;
        if ((arg0->unk4 & 0x1FF) != 0x1FF) {
            if (D_801397E0 == 0 && D_801397C0 == NULL) {
                text = find_free_misc_obj();
                if (text != NULL) {
                    D_801397C0 = text;
                    text->active = 1;
                    text->id = 0x16;
                    text->unk2 = 0;
                    text->unk16 = 0x10;
                    text->unk40 = SATURN_DIALOGUE_TEXT_TEXTURE;
                    text->unk3C = &D_801396C8.count;
                    text->unk42 = engine_obj.stage == 0xD ? SATURN_DIALOGUE_FORTRESS_TEXT_PALETTE : SATURN_DIALOGUE_TEXT_PALETTE;
                    text->bg_offset = -1;
                    text->x_pos.val = 0xA00000;
                    if (!(arg0->unk4 & 0x800)) {
                        text->y_pos.val = D_801397D8 == 0x80 ? 0x380000 : 0;
                    } else {
                        text->y_pos.val = D_801397D8 == 0xFF ? 0x780000 : 0x700000;
                    }
                    text->animation_step.fields.frame_index = 0;
                    text->unk15 = 0;
                }
                D_801396C8.active = 1;
            }
            D_801396C8.glyphs[D_801397E0].frame = 0;
            D_801396C8.glyphs[D_801397E0].character = (u8)arg0->unk4;
            D_801396C8.glyphs[D_801397E0].x = (u8)arg0->unk6;
            D_801396C8.glyphs[D_801397E0].y = (u8)arg0->unk8;
            D_801397E0++;
            D_801396C8.count = D_801397E0;
        }
        arg0->unk0++;
        if (arg0->unk4 & 0x4000) {
            arg0->unk8 += 0x12;
            arg0->unk6 = -0x78;
        } else {
            arg0->unk6 += 0xC;
        }
        if (arg0->unkF == 0) {
            arg0->unk4 &= 0xEFFF;
        }
    } while (!(arg0->unk4 & 0xB000));
    func_8001540C(0, SATURN_SOUND(0xE, 0x14), 0);
    if ((arg0->unk4 & 0xB000) == 0x1000) {
        if (DIALOGUE_PAD_PRESSED != 0 && arg0->unkF != 0) {
            arg0->unkF--;
        }
        arg0->unkA = 4;
        arg0->unkD = 2;
        return;
    }
    arg0->unkF = 2;
    if (arg0->unk4 & 0x2000) {
        text = find_free_misc_obj();
        if (text != NULL) {
            D_801397C4 = text;
            text->active = 1;
            text->id = 0x16;
            text->unk2 = 1;
            text->unk16 = 0x10;
            text->unk40 = SATURN_DIALOGUE_ARROW_TEXTURE;
            text->unk3C = D_800F2F38;
            text->unk42 = engine_obj.stage == 0xD ? SATURN_DIALOGUE_FORTRESS_TEXT_PALETTE : SATURN_DIALOGUE_TEXT_PALETTE;
            text->bg_offset = -1;
            text->x_pos.i.hi = 0x98;
            if (!(arg0->unk4 & 0x800)) {
                text->y_pos.i.hi = D_801397D8 == 0x80 ? 0x85 : 0x4D;
            } else {
                text->y_pos.i.hi = D_801397D8 == 0xFF ? 0xC5 : 0xBD;
            }
            text->animation_step.fields.frame_index = 0;
            text->unk15 = 0;
            text->ext.title_logo.palette_shift_speed = 0;
            text->ext.ready_text.stay_up_timer = 0x20;
        }
    }
    arg0->unkC = 0xFF;
    arg0->unkD = 3;
}
#endif

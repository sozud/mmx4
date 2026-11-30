#include "common.h"
#include "main/character_select.h"
#include "main/objects.h"
#include "main/144A4.h"
#include "main/1AC84.h"
#include "main/2824.h"
#include "main/323C.h"
#include "main/55C4.h"
#include "main/background.h"
#include "main/game_info.h"
#include "main/object_update.h"
#include "main/stage_objects.h"
#include "main/xa_sequence_data.h"
#ifdef MMX4_SATURN
#include "saturn/menu.h"
#define SELECT_PAD_PRESSED saturn_pad_pressed
#define SELECT_PAD_HELD saturn_pad_held
#define SELECT_PAD_X (SATURN_PAD_DOWN | SATURN_PAD_LEFT)
#define SELECT_PAD_ZERO (SATURN_PAD_UP | SATURN_PAD_RIGHT)
#define SELECT_PAD_CONFIRM (SATURN_PAD_START | SATURN_PAD_CONFIRM)
#define SELECT_PAD_SHOULDER SATURN_PAD_R
#else
#define SELECT_PAD_PRESSED controller_input.pressed
#define SELECT_PAD_HELD controller_input.held
#define SELECT_PAD_X (PADLdown | PADLleft)
#define SELECT_PAD_ZERO (PADLup | PADLright)
#define SELECT_PAD_CONFIRM (PAD_CONFIRM | PADstart)
#define SELECT_PAD_SHOULDER PADR1
#endif

// D_800F4498
extern void (*character_select_state_2_update_funcs[])(struct EngineObj*);
void character_select_state_2_substate_0(struct EngineObj*);

// D_800F44A0 character_select_state_3_update_funcs
extern void (*character_select_state_3_update_funcs[])();

// D_800F44A8
extern void (*D_800F44A8[])(struct EngineObj*);

void func_80029A48(void);
void func_80029BD8(void);

extern u16 D_800F44D6;

void character_select_state_0(struct EngineObj* arg0)
{
    u8 var_v1;

    for (var_v1 = 0; var_v1 < 0x10; var_v1++) {
        arg0->character_state.bytes[var_v1] = 0;
    }
    func_8001D134();
    arg0->stage = 14;
    arg0->substage = 1;
    func_80013014();
    func_800160AC();
    reset_objects();
    func_8002AB20();
    func_80028BF0();
    func_8002771C();
    func_80023CE0();
#ifdef VERSION_SATURN_PROTO
    need_palette_load = 1;
    saturn_display_mode = 1;
#elif defined(MMX4_SATURN)
    need_palette_load |= 1;
    saturn_display_mode = 4;
    func_800127C8(1);
    saturn_music_start(arg0->stage, 0);
#else
    REQUEST_PALETTE_LOAD();
    background_objects[0].unk3 = DEMO_ALT(0, 1);
    background_objects[1].unk3 = 0;
    background_objects[2].unk3 = DEMO_ALT(1, 0);
#ifndef VERSION_DEMO
    func_8001663C(MUSIC_CHARACTER_SELECT, 0x70);
#endif
#endif
#ifndef VERSION_DEMO
    arg0->unk37 = 0;
#endif
    func_800129A4(8);
    arg0->cur_character = CHARACTER_X;
#ifndef VERSION_DEMO
    arg0->character_state.bytes[3] = arg0->cur_character;
#endif
    arg0->unk1++;
    arg0->unk2 = 0;
#ifndef VERSION_DEMO
    arg0->unkA = 3;
#endif
}

void character_select_state_1(struct EngineObj* arg0)
{
    s8 var_s0;
    struct MiscObj* misc;

    if (main_bss_state.transition.active == 0) {
        if (arg0->unk2 == 0) {
            arg0->unk2++;
            var_s0 = 0;
            // spawn X, Zero character portraits
            do {
                misc = find_free_misc_obj();
                if (misc != NULL) {
                    misc->active = 0x41;
                    misc->id = 0x1C;
                    misc->unk2 = var_s0; // SelectACharacterUpdate 0, 1
                }
                var_s0 += 1;
            } while (var_s0 < 2U);
        }
        if (arg0->character_state.bytes[2] != 0) {
            arg0->unk1 = (u8)(arg0->unk1 + 1);
            arg0->unk2 = 0;
#ifdef MMX4_SATURN
            D_8013E188[0] = 0x4F;
#else
            D_8013E188[0] = -1;
            D_8013E188[1] = -1;
            D_8013E188[2] = -1;
            D_8013E188[3] = -1;
#endif
            arg0->unk4 = 2;
        }
    }
}

void character_select_state_2_substate_0(struct EngineObj* arg0)
{
    if (arg0->unk4 != 0) {
        g_FilterAmountR = 0x1F;
        g_FilterAmountG = 0x3E0;
        g_FilterAmountB = 0x7C00;
        arg0->unk4--;
    } else {
        arg0->unk2++;
        g_FilterAmountR = 0;
        g_FilterAmountG = 0;
        g_FilterAmountB = 0;
#ifdef MMX4_SATURN
        D_8013E188[0] = 0;
#else
        D_8013E188[0] = 0;
        D_8013E188[1] = 0;
        D_8013E188[2] = 0;
        D_8013E188[3] = 0;
        REQUEST_PALETTE_LOAD();
#endif
    }
}

// state 2 substate 1
void character_select_spawn_objects(struct EngineObj* arg0)
{
    u8 var_s0;
    struct MiscObj* obj;

    var_s0 = 0;
    // spawn SelectACharacterUpdate
    do {
        // spawn upper/lower "PLAYER SELECT" text
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0x1C;
            obj->unk2 = var_s0 + 2; // subtype 2,3
        }
        // spawn X, Zero
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0x1C;
            obj->unk2 = var_s0 + 7; // subtype 7,8
        }
        // Not sure
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0x1C;
            obj->unk2 = var_s0 + 4; // subtype 4,5
        }
        var_s0 += 1;
    } while (var_s0 < 2);
    // spawn green selector
    obj = find_free_misc_obj();
    if (obj != NULL) {
        obj->active = 0x41;
        obj->id = 0x1C;
        obj->unk2 = 6;
    }
    arg0->unk1++;
    arg0->unk2 = 0;
}

void character_select_state_2(struct EngineObj* arg0)
{
    character_select_state_2_update_funcs[arg0->unk2](arg0);
}

#if defined(VERSION_DEMO) && defined(MMX4_SATURN)
void func_80038418_demo(struct EngineObj* arg0)
{
    if (SELECT_PAD_PRESSED & SELECT_PAD_X) {
        arg0->cur_character = CHARACTER_X;
    }
    if (SELECT_PAD_PRESSED & SELECT_PAD_ZERO) {
        arg0->cur_character = CHARACTER_ZERO;
    }
    if (SELECT_PAD_PRESSED & SELECT_PAD_CONFIRM) {
        arg0->character_state.bytes[0] = 1;
        arg0->unk1++;
    }
}
#elif defined(VERSION_DEMO)
extern u16 D_8012CCFC_demo;
void func_80038418_demo(struct EngineObj* arg0)
{
    u16* pressed = &D_8012CCFC_demo;

    if (*pressed & 0xC000) {
        arg0->cur_character = 0;
    }
    if (*pressed & 0x3000) {
        arg0->cur_character = 1;
    }
    if (*pressed & 0x820) {
        arg0->character_state.bytes[0] = 1;
        arg0->unk1++;
    }
}
#endif

#ifndef VERSION_DEMO
void character_select_state_3(struct EngineObj* arg0)
{
    s8 temp_v1;

    // select X
    if (SELECT_PAD_PRESSED & SELECT_PAD_X) {
        arg0->cur_character = CHARACTER_X;
    }
    // select Zero
    if (SELECT_PAD_PRESSED & SELECT_PAD_ZERO) {
        arg0->cur_character = CHARACTER_ZERO;
    }
    temp_v1 = arg0->character_state.bytes[3];
    if (temp_v1 == arg0->cur_character) {
        character_select_state_3_update_funcs[temp_v1]();
    } else {
        engine_obj.character_state.fields.secret_code_phase = 0;
        arg0->unk37 = 0;
    }
    if (SELECT_PAD_PRESSED & SELECT_PAD_CONFIRM) {
        arg0->character_state.bytes[0] = 1;
        arg0->unk1++;
#ifdef MMX4_SATURN
        func_8001540C(0, 0x1C, 0);
#else
        func_8001540C(5, 1, 0);
#endif
    }
    arg0->character_state.bytes[3] = arg0->cur_character;
}
#endif

void character_select_state_4(struct EngineObj* arg0)
{
    if (arg0->unk2 == 0) {
        if (arg0->character_state.bytes[1] & (1 << arg0->cur_character)) {
            arg0->unk2++;
            arg0->character_state.bytes[1] |= 0x80;
        }
    } else if (!(arg0->character_state.bytes[1] & 0x7F)) {
#ifdef VERSION_DEMO
        arg0->unk1 = 6;
        arg0->unk2 = 0;
        func_800129F0(8);
#else
        arg0->unk1++;
        arg0->unk2 = 0;
        arg0->unk4 = 20; // how long to wait on green background before fading out
#endif
    }
}

void character_select_state_5(struct EngineObj* arg0)
{
    if (arg0->unk4 == 0) {
        arg0->unk1++;
        func_800129F0(8);
        return;
    }
    arg0->unk4--;
}

void character_select_state_6(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
#ifdef VERSION_SATURN_PROTO
        saturn_display_mode = 0;
        saturn_stage_commit_video();
        reset_objects();
        saturn_archive_load_blocking(arg0->cur_character != 0 ? "PL01.ARC" : "PL00.ARC");
#elif defined(MMX4_SATURN)
        saturn_vram_clear_alternate(8);
        saturn_sound_stop_all();
        saturn_display_mode = 0;
        saturn_stage_commit_video();
        reset_objects();
#else
#ifndef VERSION_DEMO
        func_8001D134();
#endif
        background_objects[0].unk3 = 0;
        background_objects[1].unk3 = 0;
        background_objects[2].unk3 = 0;
        reset_objects();
        func_80012EB8();
#ifdef VERSION_DEMO
        func_80013530();
#endif
#endif
        arg0->state = DEMO_ALT(3, arg0->state + 1);
        arg0->unk1 = 0;
        arg0->stage = 0;
        arg0->substage = 0;
    }
}

void engine_state_1(struct EngineObj* arg0)
{
    D_800F44A8[arg0->unk1](arg0);
#ifdef MMX4_SATURN
    saturn_sprite_reset_queues();
#else
    func_8002B460();
#endif
    update_misc_objects();
    func_8002A484();
    func_80023D68();
}

#ifdef MMX4_WIN32
INCLUDE_ASM("main/nonmatchings/character_select", func_80029A48);
INCLUDE_ASM("main/nonmatchings/character_select", func_80029BD8);
#else
// character_select_state_3_update_funcs state 0
#ifndef VERSION_DEMO
void func_80029A48(void)
{
    s8* const phase = &engine_obj.character_state.fields.secret_code_phase;
    u16 input = SELECT_PAD_PRESSED;
    u16 held = SELECT_PAD_HELD;

    switch (engine_obj.character_state.fields.secret_code_phase) {
    case 0:
        engine_obj.character_state.fields.secret_code_index = 0;
        if (input != 0 && input == D_800F44C4[0] && held == input) {
            engine_obj.character_state.fields.secret_code_index = 1;
            (*phase)++;
        }
        break;
    case 1:
        if (input == 0) {
            break;
        }
        if (input != D_800F44C4[engine_obj.character_state.fields.secret_code_index] || held != input) {
            *phase = 0;
            break;
        }
        if (engine_obj.character_state.fields.secret_code_index == 7) {
            (*phase)++;
        }
        engine_obj.character_state.fields.secret_code_index++;
        break;
    case 2:
        if (input == 0) {
            break;
        }
        if (input & SELECT_PAD_CONFIRM) {
            u16 expected = D_800F44C4[engine_obj.character_state.fields.secret_code_index];

            if ((held & expected) == expected) {
                engine_obj.unk37 = 1;
            }
        } else if (input & D_800F44C4[engine_obj.character_state.fields.secret_code_index]) {
            break;
        }
        engine_obj.character_state.fields.secret_code_phase = 0;
        break;
    }
}
#endif

// character_select_state_3_update_funcs state 1
#ifndef VERSION_DEMO
void func_80029BD8(void)
{
    s8* const phase = &engine_obj.character_state.fields.secret_code_phase;
    u16 input = SELECT_PAD_PRESSED;
    u16 held = SELECT_PAD_HELD;

    switch (engine_obj.character_state.fields.secret_code_phase) {
    case 0:
        engine_obj.character_state.fields.secret_code_index = 0;
        if (input != 0 && input == D_800F44D8[0]) {
            if (held != (D_800F44D8[0] | SELECT_PAD_SHOULDER)) {
                *phase = 0;
            } else {
                engine_obj.character_state.fields.secret_code_index = 1;
                (*phase)++;
            }
        }
        break;
    case 1:
        if (input == 0) {
            break;
        }
        if (input != D_800F44D8[engine_obj.character_state.fields.secret_code_index] || held != (D_800F44D8[engine_obj.character_state.fields.secret_code_index] | SELECT_PAD_SHOULDER)) {
            *phase = 0;
            break;
        }
        if (engine_obj.character_state.fields.secret_code_index == 5) {
            (*phase)++;
        }
        engine_obj.character_state.fields.secret_code_index++;
        break;
    case 2:
        if (held == 0) {
            (*phase)++;
        } else if (!(held & (D_800F44D8[engine_obj.character_state.fields.secret_code_index - 1] | SELECT_PAD_SHOULDER)) || input != 0) {
            *phase = 0;
        }
        break;
    case 3:
        if (input == 0) {
            break;
        }
        if (input & SELECT_PAD_CONFIRM) {
            u16 expected = D_800F44D8[engine_obj.character_state.fields.secret_code_index];

            if ((held & expected) == expected) {
                engine_obj.unk37 = 1;
            }
        } else if (input & D_800F44D8[engine_obj.character_state.fields.secret_code_index]) {
            break;
        }
        engine_obj.character_state.fields.secret_code_phase = 0;
        break;
    }
}
#endif

#endif

void (*character_select_state_2_update_funcs[])(struct EngineObj*) = {
    character_select_state_2_substate_0,
    character_select_spawn_objects,
};

#ifndef VERSION_DEMO
void (*character_select_state_3_update_funcs[])() = {
    func_80029A48,
    func_80029BD8,
};
#endif

void character_select_state_0(struct EngineObj*);

void character_select_state_1(struct EngineObj*);

void character_select_state_2(struct EngineObj*);

void character_select_state_3(struct EngineObj*);

void character_select_state_4(struct EngineObj*);

void character_select_state_5(struct EngineObj*);

void character_select_state_6(struct EngineObj*);

void (*D_800F44A8[])(struct EngineObj*) = {
    character_select_state_0,
    character_select_state_1,
    character_select_state_2,
#ifdef VERSION_DEMO
    func_80038418_demo,
#else
    character_select_state_3,
#endif
    character_select_state_4,
    character_select_state_5,
    character_select_state_6,
};

#ifdef MMX4_SATURN
#ifdef VERSION_DEMO
extern u16 D_800F44C4[9];
extern u16 D_800F44D8[7];
#else
u16 D_800F44C4[9] = {
    SATURN_PAD_B,
    SATURN_PAD_B,
    SATURN_PAD_LEFT,
    SATURN_PAD_LEFT,
    SATURN_PAD_LEFT,
    SATURN_PAD_LEFT,
    SATURN_PAD_LEFT,
    SATURN_PAD_LEFT,
    SATURN_PAD_R | SATURN_PAD_L,
};

u16 D_800F44D8[7] = {
    SATURN_PAD_RIGHT,
    SATURN_PAD_RIGHT,
    SATURN_PAD_RIGHT,
    SATURN_PAD_RIGHT,
    SATURN_PAD_RIGHT,
    SATURN_PAD_RIGHT,
    SATURN_PAD_B,
};
#endif
#elif defined(MMX4_WIN32)
#ifdef VERSION_DEMO
extern u32 D_800F44D8;
extern u32 D_800F44C4;
#else
u32 D_800F44D8 = 0x4000;
u32 D_800F44C4 = 0x1000;
#endif
#else
#ifdef VERSION_DEMO
extern u16 D_800F44C4[9];
extern u16 D_800F44D6;
extern u16 D_800F44D8[8];
#else
u16 D_800F44C4[9] = {
#ifdef VERSION_JP
    0x40,
    0x40,
#else
    0x20,
    0x20,
#endif
    0x8000,
    0x8000,
    0x8000,
    0x8000,
    0x8000,
    0x8000,
    6,
};

u16 D_800F44D6 = 0;

u16 D_800F44D8[8] = {
    0x2000,
    0x2000,
    0x2000,
    0x2000,
    0x2000,
    0x2000,
#ifdef VERSION_JP
    0x40,
#else
    0x20,
#endif
    0,
};
#endif
#endif

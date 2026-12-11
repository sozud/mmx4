#include "common.h"
#include "main/1EC20.h"
#include "main/objects.h"
#include "main/144A4.h"
#include "main/128C4.h"
#include "main/2824.h"
#include "main/323C.h"
#include "main/55C4.h"
#include "main/background.h"
#include "main/game_info.h"
#include "main/stage_objects.h"
#include "main/xa_sequence_data.h"
#ifdef MMX4_SATURN
#include "saturn/menu.h"
#define BRIEFING_PAD_PRESSED saturn_pad_pressed
#define BRIEFING_PAD_HELD saturn_pad_held
#define BRIEFING_PAD_UP SATURN_PAD_UP
#define BRIEFING_PAD_DOWN SATURN_PAD_DOWN
#define BRIEFING_PAD_LEFT SATURN_PAD_LEFT
#define BRIEFING_PAD_RIGHT SATURN_PAD_RIGHT
#define BRIEFING_PAD_CONFIRM (SATURN_PAD_START | SATURN_PAD_CONFIRM)
#define BRIEFING_CURSOR_SOUND() func_8001540C(0, 0x18, 0)
#define BRIEFING_SELECT_SOUND() func_8001540C(0, 0x19, 0)
#else
#define BRIEFING_PAD_PRESSED controller_input.pressed
#define BRIEFING_PAD_HELD controller_input.held
#define BRIEFING_PAD_UP PADLup
#define BRIEFING_PAD_DOWN PADLdown
#define BRIEFING_PAD_LEFT PADLleft
#define BRIEFING_PAD_RIGHT PADLright
#define BRIEFING_PAD_CONFIRM (PADstart | PAD_CONFIRM)
#define BRIEFING_CURSOR_SOUND() func_8001540C(5, 0, 0)
#define BRIEFING_SELECT_SOUND() func_8001540C(5, 1, 0)
#endif
#ifdef MMX4_SATURN
extern u8 mission_stage_order[];
extern char* saturn_route_movies[5];
extern u16 saturn_stage_select_word;
#endif

extern u8 mission_palette_order[8];
extern u8 mission_route_b[8];
extern RECT mission_route_a_positions;
extern RECT mission_route_b_positions;
extern u16 briefing_voice_ids[10];

extern u8* D_800F4834[10];

#ifdef MMX4_PC
extern void func_8002E5E0(void);
#endif

// D_800F485C briefing_room_state_9_update_funcs
extern void (*briefing_room_state_9_update_funcs[])(struct EngineObj*);
void func_8002F1B4(struct EngineObj* arg0);
void func_8002F264(struct EngineObj* arg0);
void func_8002F2A0(struct EngineObj* arg0);
void func_8002F47C(struct EngineObj* arg0);

#ifndef VERSION_DEMO
// engine_state_3_update_funcs state 0 (load video)
void func_8002E420(struct EngineObj* arg0)
{
    s32 completed;
    u32 i;

#ifdef MMX4_SATURN
    saturn_vram_clear(0xF);
#endif
    i = 0;
    arg0->stage = 0xD;
    arg0->substage = 0;
    arg0->checkpoint = 0;
    main_bss_state.character_mode = 0;
    for (i = 0; i < 0x10; i++) {
        arg0->character_state.bytes[i] = 0;
    }
    arg0->unk1F = 0;
    arg0->enable_boss = 0;
    arg0->unk8 = 0;
    arg0->unkA = 0;
#ifdef MMX4_SATURN
    saturn_frame_dma_copy(0x06002000, (u32)SP_PALETTE, 0xC0);
    while (saturn_frame_dma_result() == 2) {
    }
#endif
    func_80013014();
    reset_objects();
    func_8002AB20();
    func_80028BF0();
    func_8002771C();
#ifndef MMX4_SATURN
    func_80023CE0();
#endif
    D_8013B810 = 0;
    D_8013B814 = 0;
    arg0->unkE = 0;

    switch (arg0->unk5F) {
    case 0:
        arg0->unkE = arg0->cur_character;
        arg0->unk1 = 8;
        break;
    case 1:
    case 2:
        arg0->unkE = 2;
        arg0->unk1 = 8;
        break;
    case 3:
        completed = 0;
        for (i = 0; i < 8; i++)
            if (((u8)arg0->palette_flags >> i) & 1)
                completed++;
        if (completed == 4) {
            arg0->unkE = (arg0->cur_character != 0 ? 7 : 2);
        }
        arg0->unk1 = 1;
        break;
    case 5:
        arg0->unkE = (arg0->cur_character != 0 ? 8 : 3);
        arg0->unk1 = 1;
        break;
    case 7:
        arg0->unkE = (arg0->cur_character != 0 ? 9 : 4);
        arg0->unk1 = 1;
        break;
    case 8:
        if (arg0->cur_character != CHARACTER_X)
            arg0->unk5F = 9;
        arg0->unk1 = 1;
        break;
    case 9:
    case 10:
    default:
        arg0->unk1 = 1;
        break;
    }
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    D_80171EA8 = 0;
}

void func_8002E5E0(void)
{
    u8 r, g, b;
    u16* palette_ptr;
    u16 t;
    u16 color;
    u32 var_j;
    u32 var_i;
    u8 var_d = engine_obj.palette_flags;

    for (var_i = 0; var_i < 8; var_i++) {
        palette_ptr = SP_PALETTES[mission_palette_order[var_i]];
        if ((var_d >> var_i) & 1) {
            for (var_j = 0; var_j < 0x10; var_j++) {
                color = *palette_ptr;
                r = color & 0x1F;
                g = (color & 0x3E0) >> 5;
                b = (color & 0x7C00) >> 10;
                t = (r + g + b) / 3;
                *palette_ptr = t + (t << 5) + (t << 10);
                palette_ptr++;
            }
        }
    }
}

#else
void func_8002E698(struct EngineObj* arg0)
{
    struct MiscObj* misc;

#ifdef MMX4_SATURN
    if (saturn_archive_queue_busy != 0) {
        return;
    }
    saturn_stage_sound_finalize();
    func_800129A4(8);
    need_palette_load = 1;
    func_800160AC();
    func_80023CE0();
    saturn_music_start(13, 0);
#else
    func_800129A4(8);
    func_8001663C(3, 0x70);
#endif
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0xA;
        misc->unk2 = 0;
    }
    arg0->unk1++;
}

void func_8002E7BC(struct EngineObj* arg0)
{
    struct MiscObj* misc;
    struct QuadObj* quad;
    u8 i;

    if (BRIEFING_PAD_PRESSED & BRIEFING_PAD_CONFIRM) {
        background_objects[0].y_pos.i.hi = 0x110;
        background_objects[0].unk4C = 1;
    }
    if (background_objects[0].y_pos.i.hi < 0x110) {
        background_objects[0].y_pos.i.hi++;
        return;
    }

    arg0->unk1++;
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0xD;
        misc->unk2 = 0;
    }
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0xF;
        misc->unk2 = 0;
    }
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0xF;
        misc->unk2 = 1;
    }
    for (i = 0; i < 8; i++) {
        quad = find_free_quad_obj();
        if (quad != NULL) {
            quad->active = -0x7F;
            quad->id = 1;
            quad->unk2 = i;
        }
    }
    arg0->unk3C = BASE_OBJECT(quad);
}

u8 D_800C81BC_demo[16][2] = {
    { 0, 0 },
    { 1, 0 },
    { 1, 0 },
    { 0, 0 },
    { 1, 0 },
    { 1, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
    { 0, 0 },
};

u8 mission_stage_order[8] = { 1, 6, 7, 4, 5, 3, 8, 2 };

#ifdef VERSION_SATURN_PROTO
s8 D_800F59DC_demo = 0;
#else
extern s8 D_800F59DC_demo;
#endif

void func_8002E994(struct EngineObj* arg0)
{
    if (arg0->unk3C->state != 2) {
        return;
    }

    switch (BRIEFING_PAD_HELD & 0xF000) {
    case BRIEFING_PAD_UP:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_UP)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
        } else {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if (arg0->unk3 >= 4) {
                arg0->unk3 -= 4;
                BRIEFING_CURSOR_SOUND();
            }
        }
        break;
    case BRIEFING_PAD_DOWN:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_DOWN)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
        } else {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if (arg0->unk3 < 4) {
                arg0->unk3 += 4;
                BRIEFING_CURSOR_SOUND();
            }
        }
        break;
    case BRIEFING_PAD_RIGHT:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_RIGHT)) {
            break;
        }

        if (arg0->unk8 == 0) {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if ((arg0->unk3 & 3) != 3) {
                arg0->unk3++;
                BRIEFING_CURSOR_SOUND();
            }
        } else {
            arg0->unk8--;
        }
        break;
    case BRIEFING_PAD_LEFT:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_LEFT)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
            break;
        }

        if (arg0->unkA++ < 3) {
            arg0->unk8 = 0x1E;
        } else {
            arg0->unk8 = 0xA;
        }
        if (arg0->unk3 & 3) {
            arg0->unk3--;
            BRIEFING_CURSOR_SOUND();
        }
        break;
    default:
        arg0->unk8 = 0;
        arg0->unkA = 0;
        break;
    }

    D_8013B814 = mission_stage_order[arg0->unk3];
    if (BRIEFING_PAD_PRESSED & BRIEFING_PAD_CONFIRM) {
        if (D_800C81BC_demo[(s8)D_8013B814][D_800F59DC_demo] != 0) {
            BRIEFING_SELECT_SOUND();
            arg0->stage = D_8013B814;
            arg0->substage = D_800F59DC_demo;
            arg0->unk1++;
        }
    }
}

void func_8002ED98(struct EngineObj* arg0)
{
#ifdef MMX4_SATURN
    saturn_stage_commit_video();
#endif
    reset_objects();
    arg0->unk1++;
}
#endif
#ifndef VERSION_DEMO
// engine_state_3_update_funcs state 1 (load briefing room)
void func_8002E698(struct EngineObj* arg0)
{
    s8 var_a0;
    s8 var_a1;
    struct MiscObj* misc;
    struct MiscObj* temp_v0_2;

#ifdef MMX4_SATURN
    if (saturn_archive_queue_busy != 0) {
        return;
    }
    saturn_stage_sound_finalize();
    func_800127C8(1);
    saturn_music_start((u8)arg0->unk5F >= 5 ? 28 : 13, 0);
    func_800129A4(8);
    need_palette_load = 1;
    func_800160AC();
    func_80023CE0();
#else
    func_800129A4(8);
    var_a0 = MUSIC_BRIEFING;
    if ((u8)arg0->unk5F >= 5) {
        var_a0 = MUSIC_BRIEFING_LATE;
        var_a1 = 0x75;
        func_8001663C(var_a0, var_a1);
    } else {
        var_a1 = 0x72;
        func_8001663C(var_a0, var_a1);
    }
#endif
    func_8002E5E0();
    misc = find_free_misc_obj();
    if (misc != 0) {
        misc->active = 0x41;
        misc->id = 0xA;
        misc->unk2 = 0;
    }
    if (arg0->cur_character == 0) {
        if ((u8)arg0->unk5F < 9) {
            if (arg0->unkE != 0xA) {
                temp_v0_2 = find_free_misc_obj();
                if (temp_v0_2 != 0) {
                    temp_v0_2->active = 0x41;
                    temp_v0_2->id = 0xA;
                    temp_v0_2->unk2 = 1;
                }
            }
        }
    } else {
        if ((u8)arg0->unk5F < 7) {
            if (arg0->unkE != 5) {
                temp_v0_2 = find_free_misc_obj();
                if (temp_v0_2 != 0) {
                    temp_v0_2->active = 0x41;
                    temp_v0_2->id = 0xA;
                    temp_v0_2->unk2 = 1;
                }
            }
        }
    }
    if (arg0->unkE != 0) {
        arg0->unk1 = 9;
    } else {
        arg0->unk1++;
    }
    arg0->unk2 = 0;
}

// engine_state_3_update_funcs state 2
void func_8002E7BC(struct EngineObj* arg0)
{
    struct MiscObj* misc;
    struct QuadObj* quad;
    u8 i;

    if (BRIEFING_PAD_PRESSED & BRIEFING_PAD_CONFIRM) {
        background_objects[0].y_pos.i.hi = 0x110;
        background_objects[0].unk4C = 1;
    }
    if (background_objects[0].y_pos.i.hi < 0x110) {
        background_objects[0].y_pos.i.hi++;
        return;
    }

    arg0->unk1++;
    arg0->unk2 = 0;
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 0x41;
        misc->id = 0xD;
        misc->unk2 = 0;
    }
    for (i = 0; i < 8; i++) {
        quad = find_free_quad_obj();
        if (quad != NULL) {
            quad->active = -0x7F;
            quad->id = 1;
            quad->unk2 = i;
        }
    }
    arg0->unk3C = BASE_OBJECT(quad);
    if (arg0->unk5F >= 5) {
        arg0->unk3 = 8;
    }
}

// engine_state_3_update_funcs state 3
void func_8002E8D4(struct EngineObj* arg0)
{
    struct MiscObj* obj;

    if (arg0->unk3C->state == 2) {
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xF;
            obj->unk2 = 0;
        }
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xF;
            obj->unk2 = 1;
        }
        obj = find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xC;
            obj->unk2 = 9;
        }
        arg0->unk1++;
    }
}

// engine_state_3_update_funcs state 4 (mission selection)
void func_8002E994(struct EngineObj* arg0)
{
    u8 var_a0;
    u8 var_v1;

    switch (BRIEFING_PAD_HELD & 0xF000) {
    case BRIEFING_PAD_UP:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_UP)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
        } else {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if (arg0->unk5F >= 5) {
                if (arg0->unk3 == 8) {
                    arg0->unk3 = 0;
                    BRIEFING_CURSOR_SOUND();
                } else if (arg0->unk3 >= 4) {
                    arg0->unk3 = 8;
                    BRIEFING_CURSOR_SOUND();
                }
            } else {
                if (arg0->unk3 >= 4) {
                    arg0->unk3 -= 4;
                    BRIEFING_CURSOR_SOUND();
                }
            }
        }
        break;
    case BRIEFING_PAD_DOWN:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_DOWN)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
        } else {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if (arg0->unk5F >= 5) {
                if (arg0->unk3 == 8) {
                    arg0->unk3 = 4;
                    BRIEFING_CURSOR_SOUND();
                } else if (arg0->unk3 < 4) {
                    arg0->unk3 = 8;
                    BRIEFING_CURSOR_SOUND();
                }
            } else {
                if (arg0->unk3 < 4) {
                    arg0->unk3 += 4;
                    BRIEFING_CURSOR_SOUND();
                }
            }
        }
        break;
    case BRIEFING_PAD_RIGHT:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_RIGHT)) {
            break;
        }

        if (arg0->unk8 == 0) {
            if (arg0->unkA++ < 3) {
                arg0->unk8 = 0x1E;
            } else {
                arg0->unk8 = 0xA;
            }
            if (arg0->unk3 != 8) {
                if ((arg0->unk3 & 3) != 3) {
                    arg0->unk3++;
                    BRIEFING_CURSOR_SOUND();
                }
            }
        } else {
            arg0->unk8--;
        }
        break;
    case BRIEFING_PAD_LEFT:
        if (!((BRIEFING_PAD_HELD ^ BRIEFING_PAD_PRESSED) & BRIEFING_PAD_LEFT)) {
            break;
        }

        if (arg0->unk8 != 0) {
            arg0->unk8--;
            break;
        }

        if (arg0->unkA++ < 3) {
            arg0->unk8 = 0x1E;
        } else {
            arg0->unk8 = 0xA;
        }
        if (arg0->unk3 != 8) {
            if (arg0->unk3 & 3) {
                arg0->unk3--;
                BRIEFING_CURSOR_SOUND();
            }
        }
        break;
    default:
        arg0->unk8 = 0;
        arg0->unkA = 0;
        break;
    }

    if (BRIEFING_PAD_PRESSED & BRIEFING_PAD_CONFIRM) {
        if (arg0->unk3 == 8) {
            var_a0 = 0x11;
            if (arg0->unk5F < 7U) {
                arg0->stage = 0xA;
                if (arg0->cur_character == 0) {
                    var_a0 = 0x31;
                }
                arg0->unk40 = var_a0;
            } else {
                if (arg0->unk5F >= 0xAU) {
                    arg0->stage = 0xC;
                } else {
                    arg0->stage = 0xB;
                }
                arg0->unk40 = 0x11;
            }
            D_8013B814 = 0;
        } else {
            var_v1 = 0x11;
            if (arg0->cur_character == 0) {
                var_v1 = 0x31;
            }
            arg0->unk40 = var_v1;
            arg0->stage = mission_stage_order[arg0->unk3];
            arg0->substage = D_8013B814;
        }
        BRIEFING_SELECT_SOUND();
        arg0->unk1++;
        arg0->unk2 = 0;
    }
}

// engine_state_3_update_funcs state 5
void func_8002ED80(struct EngineObj* arg0)
{
    arg0->unk40 = 0;
    arg0->unk1++;
    arg0->unk2 = 0;
}

// engine_state_3_update_funcs state 6
void func_8002ED98(struct EngineObj* arg0)
{
    func_800129F0(8);
    arg0->unk1++;
    arg0->unk2 = 0;
}

// engine_state_3_update_funcs state 7
void func_8002EDD4(struct EngineObj* arg0)
{
#ifdef MMX4_PC
    const char* scene = getenv("MMX4_ORACLE_SCENE");
    const char* loadout = getenv("MMX4_DIRECT_LOADOUT");

    if (scene != NULL && strcmp(scene, "mission-briefing") == 0 && loadout != NULL && strtoul(loadout, NULL, 0) == 2 && arg0->stage >= 1 && arg0->stage <= 8) {
        arg0->palette_flags = (u8)(0xFF & ~(1 << (arg0->stage - 1)));
    }
#endif
    if (main_bss_state.transition.active == 0) {
#ifdef MMX4_SATURN
        saturn_vram_clear_alternate(0xF);
        saturn_stage_commit_video();
        saturn_sound_stop_all();
#else
        func_8001D134();
#endif
        reset_objects();
        if (arg0->cur_character == 0) {
            if ((arg0->stage == 0xB) && (arg0->unk5F == 8)) {
                arg0->unkE = 3;
                arg0->unk1 = 8;
                goto block_17;
            }
        }
        if (arg0->cur_character != 0) {
            if ((arg0->unkE == 9) && (arg0->unk5F < 4)) {
                arg0->unkE = 4;
                arg0->unk1 = 8;
            } else if (arg0->cur_character != 0) {
                if (arg0->stage == 9) {
                    arg0->state = 9;
                    arg0->unk1 = 0;
                } else {
                    goto block_12;
                }
            } else {
                goto block_12;
            }
        } else {
        block_12:
            if (SKIP_BOSS_INTRO || (arg0->stage > 8) || (arg0->stage == 0) || ((((u8)arg0->palette_flags >> (arg0->stage - 1)) & 1) != 0)) {
                arg0->state++;
                arg0->unk1 = 0;
            } else {
                arg0->unk1 = 0xB;
            }
        }
    block_17:
        arg0->unk2 = 0;
        arg0->unk3 = 0;
#ifdef MMX4_SATURN
        saturn_frame_dma_copy((u32)SP_PALETTE, 0x06002000, 0xC0);
        while (saturn_frame_dma_result() == 2) {
        }
#endif
    }
}

// engine_state_3_update_funcs state 8 (play video)
#if !defined(MMX4_PC) && !defined(MMX4_PSX_MOD)
extern RECT D_800F4768;
extern RECT D_800F4770;
#endif

#ifdef MMX4_SATURN
void func_8002EF14(struct EngineObj* arg0)
{
    s32 i;
    s8 next;

    saturn_archive_queue_cancel();
    for (i = 0; i < 6; i++) {
        saturn_warm_buffer[0x8A + i] = 0;
    }
    saturn_video_start();
    saturn_movie_play(saturn_route_movies[arg0->unkE], 1);
    saturn_video_start();
    saturn_archive_load_blocking("ASCII.ARC");
    if (arg0->cur_character != 0) {
        saturn_archive_load_blocking("PL01.ARC");
    } else if (arg0->unk37 != 0) {
        saturn_archive_load_blocking("PL02.ARC");
    } else {
        saturn_archive_load_blocking("PL00.ARC");
    }
    switch (arg0->unkE) {
    case 0:
    case 1:
        saturn_frame_dma_copy(0x06002000, (u32)SP_PALETTE, 0xC0);
        while (saturn_frame_dma_result() == 2) {
        }
        next = arg0->unkE != 0 ? 5 : 10;
        goto load_archive;
    case 2:
        next = 1;
        if (arg0->cur_character != 0) {
            next = 6;
        }
    load_archive:
        arg0->unkE = next;
        arg0->unk1 = 1;
        func_80013014();
        break;
    case 3:
        arg0->unk5F = 9;
        arg0->unkE = 0;
        arg0->unk1 = 7;
        arg0->stage = 0xB;
        arg0->substage = 0;
        saturn_stage_select_word = 0;
        func_800129F0(8);
        break;
    case 4:
        arg0->unkE = 0;
        arg0->stage = 9;
        arg0->unk1 = 7;
        arg0->unk5F = 4;
        break;
    }
    arg0->unk2 = 0;
}
#else
void func_8002EF14(struct EngineObj* arg0)
{
    s8 next;

#if defined(MMX4_PC) || defined(MMX4_PSX_MOD)
    MoveImage(&mission_route_a_positions, 576, 0);
#else
    MoveImage(&D_800F4768, 576, 0);
#endif
    DrawSync(0);
    func_80018000(mission_route_b[arg0->unkE]);
#if defined(MMX4_PC) || defined(MMX4_PSX_MOD)
    MoveImage(&mission_route_b_positions, 320, 176);
#else
    MoveImage(&D_800F4770, 320, 176);
#endif
    DrawSync(0);
    switch (arg0->unkE) {
    case 0:
    case 1:
        next = arg0->unkE != 0 ? 5 : 10;
        goto load_archive;
    case 2:
        next = 1;
        if (arg0->cur_character != 0) {
            next = 6;
        }
    load_archive:
        arg0->unkE = next;
        arg0->unk1 = 1;
        func_80013014();
        arg0->unk2 = 0;
        break;
    case 3:
        arg0->unk5F = 9;
        arg0->unkE = 0;
        arg0->unk1 = 7;
        arg0->stage = 0xB;
        arg0->substage = 0;
        func_800129F0(8);
        arg0->unk2 = 0;
        return;
    case 4:
        arg0->unkE = 0;
        arg0->stage = 9;
        arg0->unk1 = 7;
        arg0->unk5F = 4;
        /* fallthrough */
    default:
        arg0->unk2 = 0;
        return;
    }
}
#endif

void func_8002F048(void)
{
    struct MiscObj* misc;
    struct EffectObj* effect;

    switch (*D_8013B80C) {
    case 0x0:
        D_8013B80C++;
        return;
    case 0x40:
        D_8013B80C++;
        effect = find_free_effect_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 3;
            effect->unk2 = 0;
        }
        misc = find_free_misc_obj();
        D_8013B808 = misc;
        if (misc != NULL) {
            misc->active = 0x41;
            D_8013B808->id = 0xD;
            D_8013B808->unk2 = 1;
        }
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 0x41;
            misc->id = 0xC;
            misc->unk2 = 8;
            misc->ext.pointer.unk50 = D_8013B808;
            return;
        }
    case 0xFF:
        return;
    default:
        if (*D_8013B80C & 0x40) {
            ZeroObjectState(D_8013B808);
        }
        engine_obj.unk40 = *D_8013B80C & 0x3F;
        D_8013B80C++;
        break;
    }
}

// briefing_room_state_9_update_funcs state 0

void func_8002F1B4(struct EngineObj* arg0)
{
    // if the player presses a button, skip to the bottom
    if (BRIEFING_PAD_PRESSED & BRIEFING_PAD_CONFIRM) {
        background_objects[0].y_pos.i.hi = 272;
        background_objects[0].unk4C = 1;
    }
    // scroll down
    if (background_objects[0].y_pos.i.hi < 272) {
        background_objects[0].y_pos.i.hi++;
        return;
    }
    arg0->unk2++;
    D_8013B80C = D_800F4834[arg0->unkE - 1];
    func_8002217C((u16)briefing_voice_ids[arg0->unkE - 1], 0xFF, 0);
}

// briefing_room_state_9_update_funcs state 1
void func_8002F264(struct EngineObj* arg0)
{
    if (abc_object.unkC != 0x80) {
        arg0->unk2++;
        func_8002F048();
    }
}

// briefing_room_state_9_update_funcs state 2
void func_8002F2A0(struct EngineObj* arg0)
{
    s8 temp_v0;
    u8 var_s0;
    struct BaseObj* obj;

    if (abc_object.unkC == 0xFF) {
        arg0->unk2++;
        func_8002F048();
        return;
    } else if (abc_object.unkC == 0) {
        temp_v0 = arg0->unkE - 2;
        switch (temp_v0) {
        case 1:
        case 6:
            arg0->unk5F = 6;
            break;
        case 2:
        case 7:
            arg0->unk5F = 8;
            break;
        case 3:
        case 8:
            arg0->unk1 = 7;
            arg0->unk2 = 0;
            arg0->stage = 0;
            arg0->substage = 0;
            arg0->unk5F = 1;
            func_800129F0(8);
            return;
        case 5:
            arg0->unk1 = 7;
            arg0->unk2 = 0;
            arg0->unkE = 9;
            func_800129F0(8);
            return;
        case 0:
            arg0->unk1 = 7;
            arg0->unk2 = 0;
            arg0->stage = 9;
            arg0->substage = 0;
            func_800129F0(8);
            return;
        }

        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xD;
            obj->unk2 = 0;
        }
        if (arg0->unk5F == 2) {
            arg0->unk1 = 0xA;
        } else {
            arg0->unk1 = 3;
            for (var_s0 = 0; var_s0 < 8; var_s0++) {
                obj = (struct BaseObj*)find_free_quad_obj();
                if (obj != NULL) {
                    obj->active = -0x7F;
                    obj->id = 1;
                    obj->unk2 = var_s0;
                }
            }
            arg0->unk3C = obj;
            if (arg0->unk5F >= 5) {
                arg0->unk3 = 8;
            }
        }
        arg0->unk2 = 0;
        return;
    }
}

// briefing_room_state_9_update_funcs state 3
void func_8002F47C(struct EngineObj* arg0)
{
    if ((abc_object.unkC == 1) || (abc_object.unkC == 0x80)) {
        arg0->unk2--;
        func_8002F048();
    }
}

// engine_state_3_update_funcs state 9 (briefing room)
void func_8002F4C4(struct EngineObj* arg0)
{
    arg0->unk40 = 0;
    briefing_room_state_9_update_funcs[arg0->unk2](arg0);
    func_80022730(&abc_object);
}

#ifdef MMX4_WIN32
u8 mission_stage_order[16] = {
#else
u8 mission_stage_order[12] = {
#endif
    1,
    6,
    7,
    4,
    5,
    3,
    8,
    2,
    9,
    10,
    11,
    0,
};
u8 mission_palette_order[8] = { 0, 7, 5, 3, 4, 1, 2, 6 };
#ifdef MMX4_SATURN
char* saturn_route_movies[5] = {
    "X1.CPK",
    "Z1.CPK",
    "X2.CPK",
    "X3.CPK",
    "Z2.CPK",
};
#endif
u8 mission_route_b[8] = { 2, 6, 3, 4, 7, 0, 0, 0 };
RECT mission_route_a_positions = { 0x0140, 0x00B0, 0x0100, 0x0050 };
RECT mission_route_b_positions = { 0x0240, 0, 0x0100, 0x50 };

u16 briefing_voice_ids[10] = {
    0x20,
    0x21,
    0x24,
    0x26,
    0x19,
    0x1B,
    0x1C,
    0x1D,
    0x1F,
    0x1E,
};

#ifdef VERSION_JP
u8 briefing_script_10[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x12,
    0x13,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_1[] = {
    0x12,
    0x13,
    0x22,
    0x23,
    0x24,
    0x25,
    0x12,
    0x13,
    0x24,
    0x25,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_2[] = {
    0x24,
    0x25,
    0x40,
    0x00,
    0x00,
    0x00,
    0x66,
    0x27,
    0x14,
    0x15,
    0x11,
    0xFF,
};
u8 briefing_script_3[] = {
    0x24,
    0x25,
    0x12,
    0x13,
    0x24,
    0x25,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_4[] = {
    0x24,
    0x25,
    0x14,
    0x15,
    0x26,
    0x28,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_5[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x12,
    0x13,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_6[] = {
    0x12,
    0x13,
    0x22,
    0x23,
    0x00,
    0x00,
    0x22,
    0x23,
    0x24,
    0x25,
    0x12,
    0x13,
    0x12,
    0x13,
    0x22,
    0x23,
    0x16,
    0x18,
    0xFF,
    0x00,
};
u8 briefing_script_7[] = {
    0x22,
    0x23,
    0x40,
    0x00,
    0x00,
    0x00,
    0x64,
    0x26,
    0x14,
    0x15,
    0x16,
    0x18,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_8[] = {
    0x22,
    0x23,
    0x12,
    0x13,
    0x24,
    0x25,
    0x22,
    0x23,
    0x14,
    0x15,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_9[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x14,
    0x15,
    0x12,
    0x13,
    0x00,
    0x00,
    0x14,
    0x15,
    0x16,
    0x18,
    0xFF,
    0x00,
};
#else
u8 briefing_script_10[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x12,
    0x13,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_1[] = {
    0x12,
    0x13,
    0x22,
    0x23,
    0x24,
    0x25,
    0x24,
    0x25,
    0x12,
    0x13,
    0x12,
    0x13,
    0x24,
    0x25,
    0x24,
    0x25,
    0x16,
    0x18,
    0xFF,
    0x00,
};
u8 briefing_script_2[] = {
    0x24,
    0x25,
    0x24,
    0x25,
    0x40,
    0x00,
    0x00,
    0x00,
    0x66,
    0x27,
    0x14,
    0x15,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_3[] = {
    0x24,
    0x25,
    0x12,
    0x13,
    0x24,
    0x25,
    0x24,
    0x25,
    0x16,
    0x18,
    0xFF,
    0x00,
};
u8 briefing_script_4[] = {
    0x24,
    0x25,
    0x24,
    0x25,
    0x14,
    0x15,
    0x14,
    0x15,
    0x26,
    0x28,
    0x26,
    0x28,
    0x16,
    0x18,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_5[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x00,
    0x12,
    0x13,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_6[] = {
    0x12,
    0x13,
    0x22,
    0x23,
    0x12,
    0x13,
    0x22,
    0x23,
    0x24,
    0x25,
    0x12,
    0x13,
    0x12,
    0x13,
    0x12,
    0x13,
    0x22,
    0x23,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_7[] = {
    0x22,
    0x23,
    0x40,
    0x00,
    0x00,
    0x00,
    0x64,
    0x26,
    0x14,
    0x15,
    0x16,
    0x18,
    0x11,
    0xFF,
    0x00,
    0x00,
};
u8 briefing_script_8[] = {
    0x22,
    0x23,
    0x12,
    0x13,
    0x24,
    0x25,
    0x22,
    0x23,
    0x14,
    0x15,
    0x16,
    0x18,
    0xFF,
    0x00,
    0x00,
    0x00,
};
u8 briefing_script_9[] = {
    0x00,
    0x00,
    0x00,
    0x00,
    0x14,
    0x15,
    0x12,
    0x13,
    0x00,
    0x00,
    0x14,
    0x15,
    0x16,
    0x18,
    0xFF,
    0x00,
};
#endif

u8* D_800F4834[10] = {
    briefing_script_1,
    briefing_script_2,
    briefing_script_3,
    briefing_script_4,
    briefing_script_5,
    briefing_script_6,
    briefing_script_7,
    briefing_script_8,
    briefing_script_9,
    briefing_script_10,
};

void (*briefing_room_state_9_update_funcs[])(struct EngineObj*) = {
    func_8002F1B4,
    func_8002F264,
    func_8002F2A0,
    func_8002F47C,
};
#endif

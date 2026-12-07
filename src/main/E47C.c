// 8001DC7C..8001F118
#include "common.h"
#include "main/2824.h"
#include "main/E47C.h"
#include "main/E47C_menu_funcs.h"
#include "main/game_info.h"
#include "main/objects.h"
#include "main/144A4.h"
#include "main/object_motion.h"
#include "main/102FC.h"
#include "main/10CA4.h"
#include "main/1AC84.h"
#include "main/323C.h"
#include "main/55C4.h"
#include "main/E47C_menu_data.h"
#include "main/background.h"
#include "main/menu.h"
#include "main/object_update.h"
#include "main/stage_objects.h"
#include "main/xa_sequence_data.h"
#ifdef MMX4_SATURN
#include "saturn/menu.h"
#endif

#if defined(VERSION_JP) || defined(VERSION_SATURN_PROTO)
#define TITLE_JP
#endif

extern u16 D_800F21DC[];
extern u8 D_800F21F8[];

// D_800F2294
extern void (*D_800F2294[])(struct GameInfo* arg0);
void func_8001DCCC(struct GameInfo* arg0);
void func_8001E690(struct GameInfo* arg0);
void func_8001DDB0(struct GameInfo* arg0);
void func_8001DE20(struct GameInfo* arg0);
void func_8001DE54(struct GameInfo* arg0);
void func_8001DF48(struct GameInfo* arg0);
void func_8001DF7C(struct GameInfo* arg0);
void func_8001E000(struct GameInfo* arg0);

void func_8001E3FC(struct GameInfo* arg0);
void func_8001E458(struct GameInfo* arg0);
void func_8001E4F0(struct GameInfo* arg0);

void tick_title_demo_timer(struct GameInfo* arg0);
void func_8001E6BC(struct GameInfo* arg0);

#ifdef MMX4_PC
#include <psyz/audio.h>
#include <psyz/spu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
extern union TitleScratch D_80169498;
void func_80016F0C();
extern u8 D_80171EA9;
#ifdef VERSION_DEMO
extern s32 D_8013A4F4_demo;
#endif
void func_800153D4(u8 arg0);

#ifdef TITLE_JP
#ifdef VERSION_DEMO
u8 D_800F21F8[8] = { 0x10, 0x11, 0x14, 0x17, 0x18, 0x19, 0x00, 0x00 };
#else
u8 D_800F21F8[8] = { 0x00, 0x01, 0x04, 0x07, 0x09, 0x08, 0x00, 0x00 };
#endif

s16 D_800F2204[36] = {
    -176,
    -220,
    308,
    -220,
    374,
    -220,
    792,
    -220,
    -77,
    -143,
    176,
    -154,
    407,
    -176,
    -550,
    693,
    -143,
    627,
    -110,
    693,
    110,
    605,
    363,
    583,
    -22,
    693,
    484,
    693,
    11,
    187,
    220,
    0,
    275,
    242,
    66,
    429,
};

s16 D_800F224C[36] = {
    181,
    27,
    225,
    27,
    231,
    27,
    269,
    27,
    190,
    34,
    213,
    33,
    234,
    31,
    147,
    110,
    184,
    104,
    187,
    110,
    207,
    102,
    230,
    100,
    195,
    110,
    241,
    110,
    198,
    64,
    217,
    47,
    222,
    69,
    203,
    86,
};

extern void func_8001DF24_jp(struct GameInfo*);
extern void func_8001E194_jp(struct GameInfo*);

void (*D_800F2294[15])(struct GameInfo*) = {
    func_8001DCCC,
    func_8001E690,
    func_8001DDB0,
    func_8001DE20,
    func_8001DF24_jp,
    func_8001DE54,
    func_8001DF48,
    func_8001DF7C,
    func_8001E194_jp,
    func_8001E000,
    func_8001E130,
    func_8001E3FC,
    func_8001E54C,
    tick_title_demo_timer,
    func_8001E6BC,
};

#else
#ifdef MMX4_SATURN
u16 D_800F21DC[14] = {
    0x8442,
    0x8C84,
    0x94C6,
    0x9908,
    0xA16B,
    0xA9AD,
    0xADEF,
    0xB631,
    0xBE73,
    0xC6D6,
    0xCB18,
    0xD35A,
    0xDB9C,
    0xE3FF,
};

u8 D_800F21F8[10] = {
    0x12,
    0x13,
    0x00,
    0x0B,
    0x0C,
    0x04,
    0x07,
    0x09,
    0x11,
    0xFF,
};

s16 D_800F2204[36] = {
    -154,
    -297,
    319,
    -297,
    429,
    -297,
    869,
    -297,
    -77,
    -187,
    176,
    -220,
    473,
    -242,
    -605,
    649,
    -220,
    605,
    -154,
    649,
    132,
    572,
    396,
    572,
    -11,
    649,
    473,
    649,
    11,
    154,
    231,
    -33,
    275,
    154,
    77,
    308,
};

s16 D_800F224C[36] = {
    169,
    26,
    212,
    26,
    222,
    26,
    262,
    26,
    176,
    36,
    199,
    33,
    229,
    31,
    128,
    112,
    163,
    108,
    169,
    112,
    195,
    105,
    219,
    105,
    182,
    112,
    226,
    112,
    184,
    67,
    204,
    50,
    208,
    67,
    190,
    81,
};
#else
u16 D_800F21DC[14] = {
    0x8442,
    0x8C84,
    0x94C6,
    0x9908,
    0xA16B,
    0xA9AD,
    0xADEF,
    0xB631,
    0xBE73,
    0xC6D6,
    0xCB18,
    0xD35A,
    0xDB9C,
    0xE3FF,
};

#ifdef MMX4_WIN32
u8 D_800F21F8[] = { 0x12, 0x13, 0x00, 0x0b, 0x0c, 0x04, 0x06, 0x09 };
#else
u8 D_800F21F8[] = {
    0x12, 0x13, 0x00, 0x0b, 0x0c, 0x04, 0x07, 0x09, 0x11, 0, 0, 0
};
#endif

s16 D_800F2204[36] = {
    -154,
    -297,
    319,
    -297,
    429,
    -297,
    869,
    -297,
    -77,
    -187,
    176,
    -220,
    473,
    -242,
    -605,
    649,
    -220,
    605,
    -154,
    649,
    132,
    572,
    396,
    572,
    -11,
    649,
    473,
    649,
    11,
    154,
    231,
    -33,
    275,
    154,
    77,
    308,
};

s16 D_800F224C[36] = {
    169,
    26,
    212,
    26,
    222,
    26,
    262,
    26,
    176,
    36,
    199,
    33,
    229,
    31,
    128,
    112,
    163,
    108,
    169,
    112,
    195,
    105,
    219,
    105,
    182,
    112,
    226,
    112,
    184,
    67,
    204,
    50,
    208,
    67,
    190,
    81,
};
#endif

void (*D_800F2294[15])(struct GameInfo*) = {
    func_8001DCCC,
    func_8001E690,
    func_8001DDB0,
    func_8001DE20,
    func_8001DE54,
    func_8001DF48,
    func_8001DF7C,
    func_8001E000,
    func_8001E130,
    func_8001E3FC,
    func_8001E458,
    func_8001E4F0,
    func_8001E54C,
    tick_title_demo_timer,
    func_8001E6BC,
};

#endif

extern u8 D_800F22D0[];
extern u8 D_800F22E0[];
extern u8 D_800F22F0[];
extern u8 D_800F2300[];
extern u8 D_800F2310[];
extern u8 D_800F231C[];
extern u8 D_800F2328[];
#ifndef MMX4_SATURN
extern RECT D_800F2388;
#endif
extern void (*D_800F2390[3])(struct GameInfo*);
extern void (*D_800F239C[5])(struct GameInfo*);
#ifdef VERSION_JP
extern u8 D_800F2474_jp[4];
#endif

#ifdef MMX4_PC
u8 direct_u8(const char* name);

static void apply_direct_progress(u8 stage, u8 character, u8 loadout, u8 story)
{
    engine_obj.unk5F = story;
    if (loadout != 1 && loadout != 2)
        return;
    engine_obj.player_lives = 4;
    engine_obj.checkpoint_hp = 0x30;
    engine_obj.max_hp = 0x30;
    engine_obj.palette_flags = 0xFF;
    if (loadout == 2 && stage >= 1 && stage <= 8)
        engine_obj.palette_flags &= (u8) ~(1 << (stage - 1));
    engine_obj.collected_upgrades = 0xF0FF;
    engine_obj.sub_tanks[0] = 0xA0;
    engine_obj.sub_tanks[1] = 0xA0;
    engine_obj.sub_tanks[2] = 0x20;
    if (character == CHARACTER_X) {
        engine_obj.armor_parts = 0x0F;
        engine_obj.arm_type = 2;
    }
}
#endif

void func_8001D064(void);

void func_8001D104(void);

void PlayCapcomLogo(void);

void func_8001D134(void);

void func_8001D178(struct GameInfo* arg0);

void func_8001D1A4(struct GameInfo* arg0);

void func_8001D1F0(struct GameInfo* arg0);

void func_8001D230(struct GameInfo* arg0);

void func_8001D284(struct GameInfo* arg0);

void func_8001D294(struct GameInfo* arg0);

void func_8001D2D0(struct GameInfo* arg0);

void func_8001D364(struct GameInfo* arg0);

void func_8001D460(struct GameInfo* arg0);

void func_8001D514(struct GameInfo* arg0);

void func_8001D57C(struct GameInfo* arg0);

void func_8001D5C8(struct GameInfo* arg0);

void func_8001D64C(struct GameInfo* arg0);

void func_8001D698(struct GameInfo* arg0);

void func_8001D6DC(struct GameInfo* arg0);

void func_8001D77C(struct GameInfo* arg0);

void func_8001D7D0(struct GameInfo* /* D_80173C70 */ arg0);

void func_8001D8DC(struct GameInfo* arg0);

void func_8001D9D0(struct GameInfo* arg0);

// never called?
void func_8001DA70(void);

// never called?
void func_8001DAA0(void);

void func_8001DAD0(struct GameInfo* arg0);

void func_8001DAF8(void);

void func_8001DC30(void);

struct QuadObj* func_8001DC7C(s8 arg0, s8 arg1)
{
    struct QuadObj* quad = find_free_quad_obj();
    if (quad != NULL) {
        quad->active = 1;
        quad->id = arg0;
        quad->unk2 = arg1;
        return quad;
    }
    return NULL;
}

void func_8001DCCC(struct GameInfo* arg0)
{
    arg0->unkD = 2;
    arg0->unkA = 0;
    func_8001D134();
    reset_game_engine();
    engine_obj.stage = 0xE;
    engine_obj.substage = 0;
    func_80013014();
    func_800160AC();
    reset_objects();
    func_8002AB20();
    func_80028BF0();
    func_8002771C();
    func_80023CE0();
    REQUEST_PALETTE_LOAD();
#ifdef VERSION_DEMO
    background_objects[1].x_pos.i.hi = 0;
    background_objects[1].unk4C = 1;
#endif
#ifdef MMX4_SATURN
    saturn_display_mode = 2;
#else
    background_objects[0].unk3 = 0;
    background_objects[1].unk3 = 1;
    background_objects[2].unk3 = 0;
#endif
#ifdef TITLE_JP
    func_8001DC7C(0xB, 0);
    func_8001DC7C(0xB, 1);
    func_8001DC7C(0xB, 5);
    func_8001DC7C(0xB, 9);
#else
    D_80139690 = OBJECT_HEADER(func_8001DC7C(0xB, 0xA));
#endif
    func_800129A4(8);
    arg0->mode++;
#ifndef VERSION_DEMO
    arg0->unk4 = 0;
#endif
}

void func_8001DDB0(struct GameInfo* arg0)
{
#if defined(MMX4_SATURN) && !defined(VERSION_SATURN_PROTO)
    if (arg0->unk4 == 0 && saturn_title_skip == 0) {
        func_8001663C(0x50, 0);
    }
    if (++arg0->unk4 >= 28) {
        arg0->unkD = 1;
        arg0->mode++;
        arg0->unk4 = 0xA;
    }
#else
#ifndef VERSION_DEMO
    if (arg0->unk4 == 0) {
        func_8001663C(MUSIC_TITLE, 0x7F);
        arg0->unk4 = 1;
    }
#endif
    if (DEMO_ALT(D_80173C84 == 2, 1)) {
        arg0->unkD = 1;
#ifdef TITLE_JP
        D_80139690 = OBJECT_HEADER(func_8001DC7C(0xB, 2));
        func_8001DC7C(0xB, 3);
        func_8001DC7C(0xB, 4);
        arg0->unk4 = 0x3C;
        arg0->mode++;
#else
        arg0->mode++;
        arg0->unk4 = 0xA;
#endif
    }
#endif
}

void func_8001DE20(struct GameInfo* arg0)
{
    if (--arg0->unk4 == 0) {
#ifdef TITLE_JP
        arg0->unkA = 1;
        arg0->unk4 = DEMO_ALT(0x46, 0x28);
#else
        arg0->unkA = 2;
#endif
        arg0->mode++;
    }
}

extern s16 D_800F2204[];

#ifdef TITLE_JP
void func_8001DF24_jp(struct GameInfo* arg0)
{
    if (--arg0->unk4 == 0) {
        arg0->unkA = 2;
        arg0->mode++;
    }
#ifndef VERSION_DEMO
    if (background_objects[1].x_pos.i.hi >= 10) {
        background_objects[1].x_pos.i.hi -= 9;
    }
#endif
}
#endif
void func_8001DE54(struct GameInfo* arg0)
{
    s16 var_a2;
    s16* var_a1;
    s32* var_a0;
    struct MiscObj* misc;
#ifdef TITLE_JP
    struct MiscObj* first;
#else
    struct MiscUnk50_2* saved_reg_s2;
#endif

#ifndef VERSION_DEMO
    background_objects[1].x_pos.i.hi = 0x400;
    background_objects[1].unk4C = 1;
#endif
    if (D_80139690->state == 2) {
#ifdef TITLE_JP
        first = find_free_misc_obj();
        if (first != NULL) {
#ifdef VERSION_DEMO
            first->active = 1;
            first->id = 0x13;
#else
            first->id = 0x13;
            first->active = 1;
#endif
            first->unk2 = DEMO_ALT(0xA, 0x1A);
        }
#endif
        misc = find_free_misc_obj();
        if (misc != 0) {
            misc->active = 1;
            misc->id = 0x1D;
            misc->unk2 = 0x20;
#ifdef TITLE_JP
            misc->ext.unk.unk50 = (struct MiscUnk50_2*)first;
#else
            misc->ext.unk.unk50 = saved_reg_s2;
#endif
            D_80139690 = OBJECT_HEADER(misc);
        }
        var_a1 = D_800F2204;
        var_a0 = D_80169498.sector;
        for (var_a2 = 0; var_a2 < 0x24; var_a2++) {
            *var_a0 = *var_a1 * 0x10000;
            var_a0++;
            var_a1 += 1;
        }
        D_80169498.title.settled = 1;
#ifdef MMX4_SATURN
        saturn_display_mode = 3;
#else
        background_objects[0].unk3 = 1;
#endif
        arg0->mode++;
    }
}

void func_8001DF48(struct GameInfo* arg0)
{
    if (D_80139690->id == 0x13) {
#ifdef TITLE_JP
        ZeroObjectState(OBJECT_HEADER(((struct MiscObj*)D_80139690)->ext.pointer.unk50));
#endif
#ifdef VERSION_EU
        arg0->unk4 = 0x14;
#else
        arg0->unk4 = 0x32;
#endif
        arg0->mode++;
    }
}

void func_8001DF7C(struct GameInfo* arg0)
{
    struct EffectObj* obj;

    if (--arg0->unk4 == 0) {
        obj = find_free_effect_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 2;
            obj->unk2 = 0xC;
            D_80139690 = OBJECT_HEADER(obj);
        }
        arg0->mode++;
#ifdef VERSION_EU
        arg0->unk4 = 0;
#else
        arg0->unk4 = 0xA;
#endif
    }
#if defined(TITLE_JP) && !defined(VERSION_DEMO)
    background_objects[0].x_pos.i.hi += 6;
#endif
}
#ifdef TITLE_JP
void func_8001E194_jp(struct GameInfo* arg0)
{
    if (--arg0->unk4 == 0) {
        arg0->mode++;
    }
}
#endif
void func_8001E000(struct GameInfo* arg0)
{
#ifndef TITLE_JP
    if (arg0->unk4 != 0) {
        arg0->unk4--;
        return;
    }
#endif
    if (D_80139690->active == 0) {
        g_FilterAmountR = g_FilterAmountG = g_FilterAmountB = 0;
#ifdef MMX4_SATURN
        D_8013E188[0] = 0;
        func_8001DC7C(0xC, 0);
        func_8001DC7C(0xC, 1);
        func_8001DC7C(0xC, 2);
        func_8001DC7C(0xC, 3);
        func_8001DC7C(0xC, 4);
        func_8001DC7C(0xC, 5);
        func_8001DC7C(0xC, 6);
        arg0->unk6 = 0x3C;
        saturn_display_mode = 2;
#else
        D_8013E188[0] = 0;
        D_8013E188[1] = 0;
        D_8013E188[2] = 0;
        D_8013E188[3] = 0;
        REQUEST_PALETTE_LOAD();
        func_8001DC7C(0xC, 0);
        func_8001DC7C(0xC, 1);
        func_8001DC7C(0xC, 2);
        func_8001DC7C(0xC, 3);
        func_8001DC7C(0xC, 4);
        func_8001DC7C(0xC, 5);
        func_8001DC7C(0xC, 6);
        func_8001DC7C(0xC, 7);
        func_8001DC7C(0xC, 8);
        arg0->unk6 = 0x3C;
        background_objects[0].unk3 = 0;
#endif
        arg0->unkA = 0;
        arg0->mode++;
    }
#if defined(TITLE_JP) && !defined(VERSION_DEMO)
    background_objects[0].x_pos.i.hi += 11;
#endif
}

void func_8001E130(struct GameInfo* game)
{
    struct MiscObj* effect;
    u8 angle;
    s32 dy;
    s32 dx;
    s16* target;
    struct TitlePointState* title;
    f32* reset;
    f32* x;
    s32 i;

    title = &D_80169498.title;
    x = title->coordinates;
    for (i = 0; i < 0x12; i++) {
        target = &D_800F224C[i * 2];
        dx = x->val - FIXED(target[0]);
        dy = x[1].val - FIXED(target[1]);
        angle = angle_from_delta(dx, dy);

        if ((((title->unkA2[i] ^ angle) & 0x10) || (title->unk90[i] != 0))
            && (D_80169498.title.settled == 0)) {
            x->val = FIXED(target[0]);
            x[1].val = FIXED(target[1]);
            title->unk90[i] = 1;
        } else {
            x->val -= dx / game->unk6;
            x[1].val -= dy / game->unk6;
            title->unk90[i] = 0;
            if (i == 0x11) {
                D_80169498.title.settled = 0;
            }
        }
        x += 2;
        title->unkA2[i] = angle;
    }

    if (--game->unk6 == 0) {
        target = D_800F224C;
        reset = D_80169498.title.coordinates;
        for (i = 0; i < 0x24; i++) {
            reset->val = FIXED(*target);
            reset++;
            target++;
        }

        game->mode++;

#ifdef VERSION_DEMO
        game->unk4 = 0x1E;
        game->mode++;
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x13;
            effect->unk2 = 0x10;
        }
#else
#ifdef TITLE_JP
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x1D;
            effect->unk2 = 0x22;
        }
#else
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x13;
            effect->unk2 = 0xC;
        }
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x13;
            effect->unk2 = 0x14;
        }
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x13;
            effect->unk2 = 0x15;
        }
#endif
        effect = find_free_misc_obj();
        if (effect != NULL) {
            effect->active = 1;
            effect->id = 0x1D;
            effect->unk2 = 0x21;
        }
        D_80139690 = OBJECT_HEADER(effect);
#endif
    }
}

void func_8001E3FC(struct GameInfo* arg0)
{
    if (D_80139690->active == 0) {
#ifdef TITLE_JP
        arg0->unk4 = 6;
#else
        arg0->unk4 = 0x10;
        arg0->unk6 = 0;
#endif
        arg0->mode++;
#ifndef TITLE_JP
        SP_PALETTE[0x306 / 2] = 0x8000;
        need_palette_load |= 1;
#endif
    }
}
#ifndef TITLE_JP
void func_8001E458(struct GameInfo* arg0)
{
    s16 temp_a1;

    if (--arg0->unk4 == 0) {
        temp_a1 = arg0->unk6;
        if (temp_a1 != 0xE) {
            arg0->unk6++;
            SP_PALETTE[0x106 / 2] = D_800F21DC[temp_a1];
            arg0->unk4 = 6;
            need_palette_load |= 1;
            return;
        }
        arg0->unk4 = 1;
        arg0->mode++;
    }
}
#endif
#ifndef TITLE_JP
void func_8001E4F0(struct GameInfo* arg0)
{
    if (--arg0->unk4 == 0) {
        reset_objects();
        arg0->mode++;
        arg0->unk4 = 1;
    }
}
#endif
void func_8001E54C(struct GameInfo* /* D_80173C70 */ arg0)
{
    u32 var_s0;
    struct BaseObj* obj;

    if (--arg0->unk4 == 0) {
#ifdef VERSION_DEMO
        reset_objects();
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 0x13;
            obj->unk2 = 0x10;
        }
#endif
        obj = (struct BaseObj*)find_free_effect_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 2;
            obj->unk2 = 0xD;
        }
        for (var_s0 = DEMO_ALT(0, 1);
#ifdef TITLE_JP
             var_s0 < DEMO_ALT(5, 6);
#elif defined(MMX4_WIN32)
             var_s0 < 8;
#else
             var_s0 < 9;
#endif
             var_s0++) {
            obj = (struct BaseObj*)find_free_misc_obj();
            if (obj != NULL) {
                obj->active = 1;
                obj->id = 0x13;
                obj->unk2 = D_800F21F8[var_s0];
            }
        }
#ifdef VERSION_EU
        arg0->unk4 = 0x5DC;
#else
        arg0->unk4 = 0x258;
#endif
        arg0->mode++;
#ifdef MMX4_SATURN
        saturn_display_mode = 6;
#else
        background_objects[2].unk3 = 1;
#endif
        arg0->unkD = 0;
    }
}

void tick_title_demo_timer(struct GameInfo* arg0)
{
    if (--arg0->unk4 == 0) {
        func_800129F0(8);
        arg0->mode++;
    }
}

void func_8001E690(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        arg0->mode++;
    }
}

void func_8001E6BC(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        arg0->unkD = 1;
        func_8001D134();
#ifdef MMX4_SATURN
        saturn_stage_commit_video();
#endif
        arg0->unk0++;
        arg0->mode = 0;
    }
}

#if defined(MMX4_SATURN) && defined(VERSION_SATURN_PROTO)
void func_8001E708(struct GameInfo* arg0)
{
    struct BaseObj* obj;

    if ((saturn_pad_pressed & SATURN_PAD_START) && arg0->unkD == 1) {
        arg0->mode = 0xC;
        g_FilterAmountR = g_FilterAmountG = g_FilterAmountB = 0;
        D_8013E188[0] = 0;
        saturn_display_mode = 0;
        reset_objects();
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 0x13;
            obj->unk2 = 0x10;
        }
        background_objects[1].x_pos.i.hi = 0;
        background_objects[1].unk4C = 1;
        arg0->unk4 = 2;
    }
    D_800F2294[arg0->mode](arg0);
    saturn_sprite_reset_queues();
    update_effect_objects();
    update_misc_objects();
    update_quad_objects();
    func_8002A484();
    func_80023D68();
}
#elif defined(MMX4_SATURN)
void func_8001E708(struct GameInfo* arg0)
{
    D_800F2294[arg0->mode](arg0);
    if (((saturn_pad_pressed & SATURN_PAD_START) && arg0->unkD == 1) || (saturn_title_skip != 0 && arg0->unkD == 1)) {
        if (saturn_title_skip != 0) {
            saturn_title_skip = 0;
        } else {
            func_8001540C(0, SATURN_SE_CONFIRM, 0);
            saturn_music_stop();
        }
        arg0->mode = 0xC;
        g_FilterAmountR = g_FilterAmountG = g_FilterAmountB = 0;
        D_8013E188[0] = 0;
        saturn_display_mode = 0;
        reset_objects();
        background_objects[1].x_pos.i.hi = 0x400;
        background_objects[1].unk4C = 1;
        arg0->unk4 = 1;
    }
    saturn_sprite_reset_queues();
    update_effect_objects();
    update_misc_objects();
    update_quad_objects();
    func_8002A484();
    func_80023D68();
}
#else
void func_8001E708(struct GameInfo* arg0)
{
#ifdef VERSION_DEMO
    struct BaseObj* obj;
#else
    D_800F2294[arg0->mode](arg0);
#endif
    if (controller_input.pressed & PADstart && arg0->unkD == 1) {
#ifndef VERSION_DEMO
        func_80016F0C();
        func_8001540C(0, 0x22, 0);
#endif
        arg0->mode = 0xC;
        g_FilterAmountR = g_FilterAmountG = g_FilterAmountB = 0;
        D_8013E188[0] = 0;
        D_8013E188[1] = 0;
        D_8013E188[2] = 0;
        D_8013E188[3] = 0;
#ifdef VERSION_DEMO
        need_palette_load = 1;
#else
        need_palette_load |= 1;
#endif
        background_objects[0].unk3 = 0;
        background_objects[1].unk3 = 1;
        background_objects[2].unk3 = 0;
        reset_objects();
#ifdef VERSION_DEMO
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 0x13;
            obj->unk2 = 0x10;
        }
        background_objects[1].x_pos.i.hi = 0;
        background_objects[1].unk4C = 1;
        arg0->unk4 = 2;
#else
        background_objects[1].x_pos.i.hi = 0x400;
        background_objects[1].unk4C = 1;
        arg0->unk4 = 1;
#endif
    }
#ifdef VERSION_DEMO
    D_800F2294[arg0->mode](arg0);
#endif
    update_effect_objects();
    update_misc_objects();
    update_quad_objects();
    func_8002A484();
    func_80023D68();
}
#endif

#ifdef VERSION_DEMO
u8 func_8001E850(u8* arg0)
#else
u8 func_8001E850(u8* arg0, u8 arg1)
#endif
{
    s8 counter = 0;
    struct MiscObj* misc;

#ifdef VERSION_DEMO
    misc = find_free_misc_obj();
    if (misc != NULL) {
        misc->active = 1;
        misc->id = 0x20;
        misc->ext.pointer.unk50 = arg0;
        misc->x_pos.i.hi = arg0[0];
        arg0++;
    }
#else
    if (arg0[0] != 0) {
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 1;
            misc->id = 0x20;
            misc->ext.pointer.unk50 = arg0;
            misc->x_pos.i.hi = arg0[0];
            arg0++;
            misc->ext.title_logo.palette_shift_value = arg1;
        }
    } else {
        arg0++;
    }
#endif

    while (arg0[0] != 0xFF) {
        misc = find_free_misc_obj();
        if (misc != NULL) {
            misc->active = 1;
            misc->id = 0x1F;
            misc->unk2 = arg0[0];
            arg0++;
            misc->unk7 = counter++;
#if defined(VERSION_JP) || defined(VERSION_SATURN_PROTO)
            misc->y_pos.i.hi = arg0[0];
#else
            misc->y_pos.i.hi = arg0[0];
            misc->y_pos.i.hi &= 0xF0;
#endif
#ifndef VERSION_DEMO
            misc->ext.title_logo.palette_shift_value = arg1;
#endif
            arg0++;
        }
    }
    return arg0[1];
}

void func_8001E954(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        arg0->mode++;
    }
}

#ifdef MMX4_SATURN
#ifdef MMX4_GAMECUBE
void fn_4_DABD0(s32 mode);
#endif

#ifndef VERSION_SATURN_PROTO
void func_8001E980(u8 arg0)
{
    s32 i;

    if (arg0 == 0) {
        for (i = 0; i < 0x1F0; i++) {
            saturn_title_palette_backup[i] = saturn_color_ram[i];
            saturn_color_ram[i] = saturn_title_palette[i];
        }
        for (i = 0; i < 16; i++) {
            saturn_title_window_backup[i] = saturn_color_ram[0x400 + i];
            saturn_color_ram[0x400 + i] = menu_window_palette[i];
        }
    } else {
        for (i = 0; i < 0x1F0; i++) {
            saturn_color_ram[i] = saturn_title_palette_backup[i];
        }
        for (i = 0; i < 16; i++) {
            saturn_color_ram[0x400 + i] = saturn_title_window_backup[i];
        }
    }
    need_palette_load |= 1;
}

#define TITLE_DISPLAY_MODE 4
#define TITLE_WINDOW_VRAM 0x25E78000
#define TITLE_WINDOW_SOURCE 0x002C5400
#define TITLE_WINDOW_BYTES 0x200
#define TITLE_NBG2_SCROLL 0x90

extern volatile u8 saturn_frame_dma_pending;
extern volatile u32 saturn_frame_dma_count;
extern volatile u32 saturn_frame_dma_arg_0;
extern volatile u32 saturn_frame_dma_arg_1;
extern u16 saturn_vdp2_shadow[];

void saturn_title_upload_window(void)
{
    saturn_display_mode = TITLE_DISPLAY_MODE;
    saturn_frame_dma_pending = 1;
    saturn_frame_dma_arg_0 = TITLE_WINDOW_VRAM;
    saturn_frame_dma_arg_1 = TITLE_WINDOW_SOURCE;
    saturn_frame_dma_count = TITLE_WINDOW_BYTES;
    *(u16*)((u8*)saturn_vdp2_shadow + TITLE_NBG2_SCROLL) = 0;
    *(u16*)((u8*)saturn_vdp2_shadow + TITLE_NBG2_SCROLL + 2) = 0;
}

static void saturn_menu_restore_backgrounds(struct GameInfo* arg0)
{
    background_objects[2].x_pos.i.hi = 0;
    background_objects[0].unk0 = 1;
    background_objects[1].unk0 = 1;
    background_objects[2].unk0 = 1;
    saturn_background_refresh();
    saturn_display_mode = 6;
    arg0->unk0 = 6;
    arg0->mode = 0;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
}
#endif

void func_8001E9E0(struct GameInfo* arg0)
{
    struct MiscObj* obj;

#ifdef VERSION_SATURN_PROTO
    func_8001D134();
#else
    reset_objects();
#endif
    obj = find_free_misc_obj();
    if (obj != 0) {
        obj->active = 1;
        obj->id = 0x1F;
        obj->unk2 = 0x56;
        obj->y_pos.i.hi = 0x80;
    }
    main_bss_state.transition.selection = 0;
#ifdef VERSION_SATURN_PROTO
    arg0->unk8 = func_8001E850(D_800F22F0) & 0xFF;
#else
    arg0->unk8 = func_8001E850(D_800F22F0, 0) & 0xFF;
#endif
    saturn_stage_commit_video();
    saturn_display_mode = 0;
#ifndef VERSION_SATURN_PROTO
    func_8001E980(0);
    saturn_title_upload_window();
#endif
    func_800129A4(8);
    arg0->mode++;
}

void func_8001EA90(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
#ifdef VERSION_SATURN_PROTO
        if (saturn_pad_pressed & SATURN_PAD_START) {
#else
        if (saturn_pad_pressed & SATURN_PAD_BACK) {
#endif
            func_800129F0(8);
            main_bss_state.transition.selection = 2;
            arg0->mode++;
            return;
        }
        if ((saturn_pad_pressed & SATURN_PAD_CONFIRM) && main_bss_state.transition.selection != 1) {
#ifndef VERSION_SATURN_PROTO
            func_8001540C(0, SATURN_SE_CONFIRM, 0);
#endif
            func_800129F0(8);
            arg0->mode++;
            return;
        }
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
#ifdef VERSION_SATURN_PROTO
        if ((saturn_pad_pressed & (SATURN_PAD_LEFT | SATURN_PAD_RIGHT)) && main_bss_state.transition.selection == 1) {
            saturn_sound_output ^= 0x80;
        }
#else
        if ((saturn_pad_pressed & SATURN_PAD_TOGGLE) && main_bss_state.transition.selection == 1) {
            func_8001540C(0, SATURN_SE_TOGGLE, 0);
            saturn_sound_output ^= 0x80;
            saturn_sound_set_output(saturn_sound_output);
        }
#endif
    }
}

#ifdef VERSION_SATURN_PROTO
void func_8001EBA0(struct GameInfo* info)
{
    if (main_bss_state.transition.active != 0) {
        return;
    }
    saturn_display_mode = 6;
    background_objects[2].x_pos.i.hi = 0;
    background_objects[2].unk4C = 1;
    info->unk0 = 6;
    info->mode = 0;
    info->unk2 = 0;
    info->unk3 = 0;
}
#else
void func_8001EBA0(struct GameInfo* info)
{
    if (main_bss_state.transition.active != 0) {
        return;
    }
    if (main_bss_state.transition.selection == 0) {
        info->unk0 = 0xA;
        info->mode = 0;
        info->unk2 = 0;
        info->unk3 = 0;
        return;
    }
    func_8001E980(1);
    saturn_menu_restore_backgrounds(info);
}
#endif

void func_8001EC34(struct GameInfo* arg0)
{
    D_800F2390[arg0->mode](arg0);
    saturn_sprite_reset_queues();
    update_misc_objects();
    func_8002A484();
    func_80023D68();
}

#ifdef VERSION_SATURN_PROTO
void func_8001EC90(struct GameInfo* arg0)
{
    func_8001D134();
    if (saturn_backup_cart_status != SATURN_BACKUP_UNAVAILABLE) {
        arg0->unk8 = func_8001E850(D_800F22D0) & 0xFF;
    } else {
        arg0->unk8 = func_8001E850(D_800F22E0) & 0xFF;
    }
    saturn_stage_commit_video();
    saturn_display_mode = 0;
    func_800129A4(8);
    arg0->mode++;
}
#else
void func_8001EC90(struct GameInfo* arg0)
{
    reset_objects();
    main_bss_state.transition.selection = 0;
    if (D_800F1D90.save.character != 0xFF) {
        arg0->unk8 = func_8001E850(D_800F22D0, 0) & 0xFF;
        arg0->mode = arg0->mode + 1;
    } else {
        arg0->unk8 = func_8001E850(D_800F22E0, 0) & 0xFF;
        arg0->mode = arg0->mode + 3;
    }
    saturn_stage_commit_video();
    func_8001E980(0);
    saturn_title_upload_window();
    func_800129A4(8);
}
#endif

#ifndef VERSION_SATURN_PROTO
void func_8001ED44(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        if (saturn_pad_pressed & SATURN_PAD_CONFIRM) {
            func_8001540C(0, SATURN_SE_CONFIRM, 0);
            if (main_bss_state.transition.selection != 1) {
                func_800129F0(8);
            }
            arg0->mode++;
        } else if (saturn_pad_pressed & SATURN_PAD_CANCEL) {
            func_800129F0(8);
            main_bss_state.transition.selection = 2;
            arg0->mode++;
        } else {
            func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        }
    }
}

void func_8001EE08(struct GameInfo* arg0)
{
    s32 state;

    if (main_bss_state.transition.active != 0) {
        return;
    }
    if (main_bss_state.transition.selection != 1) {
        func_8001E980(1);
    }
    state = main_bss_state.transition.selection;
    if (state == 0) {
        saturn_save_load(&D_800F1D90.save, 0);
        if (engine_obj.cur_character != 0) {
            saturn_archive_load_blocking("PL01.ARC");
        } else if (engine_obj.unk37 != 0) {
            saturn_archive_load_blocking("PL02.ARC");
        } else {
            saturn_archive_load_blocking("PL00.ARC");
        }
        engine_obj.state = 1;
        engine_obj.unk1 = 6;
        engine_obj.unk2 = 0;
        engine_obj.unk3 = 0;
        func_80012740(1, &func_8001FB50);
        func_800127FC();
        return;
    }
    if (state == 1) {
        arg0->unk0 = 9;
        engine_obj.unk1 = 0;
        engine_obj.unk2 = 0;
        engine_obj.unk3 = 0;
        return;
    }
    saturn_menu_restore_backgrounds(arg0);
}

void func_8001EF48(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active != 0) {
        return;
    }

    if (saturn_pad_pressed & SATURN_PAD_CONFIRM) {
        func_8001540C(0, SATURN_SE_CONFIRM, 0);
        if (main_bss_state.transition.selection != 0) {
            func_800129F0(8);
        }
    } else if (saturn_pad_pressed & SATURN_PAD_CANCEL) {
        func_800129F0(8);
        main_bss_state.transition.selection = 2;
    } else {
        return;
    }

    arg0->mode++;
}

void func_8001EFF0(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        if (main_bss_state.transition.selection != 0) {
            func_8001E980(1);
        }
        if (main_bss_state.transition.selection == 0) {
            arg0->unk0 = 9;
            engine_obj.unk1 = 0;
            engine_obj.unk2 = 0;
            engine_obj.unk3 = 0;
        } else {
            saturn_menu_restore_backgrounds(arg0);
        }
    }
}

void func_8001F0BC(struct GameInfo* arg0)
{
    D_800F239C[arg0->mode](arg0);
    saturn_sprite_reset_queues();
    update_misc_objects();
    func_8002A484();
    func_80023D68();
}
#endif
#else
#ifndef VERSION_DEMO
void func_8001E980(u8 arg0)
{
    if (arg0 == 0) {
        LoadImage(&D_800F2388,
            (u_long*)(WINDOW_ARCHIVE_DATA + ((s32*)WINDOW_ARCHIVE_DATA)[1]));
#ifdef MMX4_GAMECUBE
        fn_4_DABD0(1);
#endif
    } else {
        need_palette_load |= 1;
    }
}
#endif

void func_8001E9E0(struct GameInfo* arg0)
{
    struct MiscObj* obj;

#ifdef VERSION_DEMO
    func_8001D134();
#else
    reset_objects();
#endif
    obj = find_free_misc_obj();
    if (obj != 0) {
        obj->active = 1;
        obj->id = 0x1F;
        obj->unk2 = 0x56;
        obj->y_pos.i.hi = 0x80;
    }
    main_bss_state.transition.selection = 0;
#ifdef VERSION_DEMO
    arg0->unk8 = func_8001E850(D_800F22F0) & 0xFF;
#else
    arg0->unk8 = func_8001E850(D_800F22F0, 0) & 0xFF;
#endif
    background_objects[0].unk3 = 0;
    background_objects[1].unk3 = 0;
    background_objects[2].unk3 = 0;
#ifndef VERSION_DEMO
    func_8001E980(0);
#endif
    func_800129A4(8);
    arg0->mode++;
}

void func_8001EA90(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        if (controller_input.pressed & DEMO_ALT((PADstart | PAD_SELECTION_ALT), PADstart)) {
            func_800129F0(8);
            main_bss_state.transition.selection = 2;
            arg0->mode++;
            return;
        }
        if ((controller_input.pressed & PAD_CONFIRM) && main_bss_state.transition.selection != 1) {
#ifndef VERSION_DEMO
            func_8001540C(0, 0x22, 0);
#endif
            func_800129F0(8);
            arg0->mode++;
            return;
        }
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
#ifdef VERSION_DEMO
        if ((controller_input.pressed & (PADLleft | PADLright)) && main_bss_state.transition.selection == 1) {
            D_8013A4F4_demo ^= 1;
        }
#else
        if ((controller_input.pressed & (PADLleft | PADLright | PAD_CONFIRM)) && main_bss_state.transition.selection == 1) {
            func_8001540C(0, 0xC, 0);
            D_80171EA9 ^= 1;
            func_800153D4(D_80171EA9);
        }
#endif
    }
}

void func_8001EBA0(struct GameInfo* info)
{
    if (main_bss_state.transition.active != 0) {
        return;
    }
#ifdef VERSION_DEMO
    background_objects[1].unk3 = 1;
    background_objects[2].unk3 = 1;
    background_objects[2].unk4C = 1;
    background_objects[0].unk3 = 0;
    background_objects[2].x_pos.i.hi = 0;
#else
    if (main_bss_state.transition.selection == 0) {
        info->unk0 = 0xA;
        info->mode = 0;
        info->unk2 = 0;
        info->unk3 = 0;
        return;
    }

    func_8001E980(1);
    background_objects[2].x_pos.i.hi = 0;
    background_objects[0].unk4C = 1;
    background_objects[1].unk4C = 1;
    background_objects[2].unk4C = 1;
    background_objects[1].unk3 = 1;
    background_objects[2].unk3 = 1;
#endif
    info->unk0 = 6;
    info->mode = 0;
    info->unk2 = 0;
    info->unk3 = 0;
}
void func_8001EC34(struct GameInfo* arg0)
{
    D_800F2390[arg0->mode](arg0);
    update_misc_objects();
    func_8002A484();
#ifndef VERSION_DEMO
    func_80016124();
#endif
    func_80023D68();
}

void func_8001EC90(struct GameInfo* arg0)
{
#ifdef VERSION_DEMO
    func_8001D134();
    arg0->unk8 = func_8001E850(D_800F22D0) & 0xFF;
#else
    reset_objects();
    main_bss_state.transition.selection = 0;
    if (D_800F1D90.save.character != 0xFF) {
        arg0->unk8 = func_8001E850(D_800F22D0, 0) & 0xFF;
        arg0->mode = arg0->mode + 1;
    } else {
        arg0->unk8 = func_8001E850(D_800F22E0, 0) & 0xFF;
        arg0->mode = arg0->mode + 3;
    }
#endif
    background_objects[0].unk3 = 0;
    background_objects[1].unk3 = 0;
    background_objects[2].unk3 = 0;
#ifndef VERSION_DEMO
    func_8001E980(0);
#endif
    func_800129A4(8);
#ifdef VERSION_DEMO
    arg0->mode++;
#endif
}

#ifndef VERSION_DEMO
void func_8001ED44(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
#ifdef MMX4_GAMECUBE
        if (controller_input.pressed & (PADstart | PADRup)) {
            func_800129F0(8);
            main_bss_state.transition.selection = 1;
            arg0->mode++;
        } else if (controller_input.pressed & PADRdown) {
            func_8001540C(0, 0x22, 0);
            func_800129F0(8);
            arg0->mode++;
        } else {
#else
        if (controller_input.pressed & PAD_CONFIRM) {
            func_8001540C(0, 0x22, 0);
            if (main_bss_state.transition.selection != 1) {
                func_800129F0(8);
            }
            arg0->mode++;
        } else if (controller_input.pressed & PAD_SELECTION_ALT) {
            func_800129F0(8);
            main_bss_state.transition.selection = 2;
            arg0->mode++;
        } else {
#endif
            func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        }
    }
}
#endif

#ifndef VERSION_DEMO
void func_8001EE08(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active == 0) {
        if (main_bss_state.transition.selection != 1) {
            func_8001E980(1);
        }
        {
            s32 state = main_bss_state.transition.selection;

            if (state != 1) {
                if (state < 2) {
                    if (state == 0) {
                        func_8001C30C(&D_800F1D90.save);
                        engine_obj.state = 1;
                        engine_obj.unk1 = 6;
                        engine_obj.unk2 = 0;
                        engine_obj.unk3 = 0;
                        func_80012740(1, &func_8001FB50);
                        func_800127FC();
                        return;
                    }
                }
            } else {
                arg0->unk0 = 9;
                engine_obj.unk1 = 0;
                engine_obj.unk2 = 0;
                engine_obj.unk3 = 0;
                return;
            }
            background_objects[2].x_pos.i.hi = 0;
            background_objects[0].unk4C = 1;
            background_objects[1].unk4C = 1;
            background_objects[2].unk4C = 1;
            background_objects[1].unk3 = 1;
            background_objects[2].unk3 = 1;
            arg0->unk0 = 6;
            arg0->mode = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
        }
    }
}
#endif

#ifndef VERSION_DEMO
void func_8001EF48(struct GameInfo* arg0)
{
    if (main_bss_state.transition.active != 0) {
        return;
    }

    if (controller_input.pressed & PAD_CONFIRM) {
        func_8001540C(0, 0x22, 0);
        if (main_bss_state.transition.selection != 0) {
            func_800129F0(8);
        }
    } else if (controller_input.pressed & PAD_SELECTION_ALT) {
        func_800129F0(8);
        main_bss_state.transition.selection = 2;
    } else {
        return;
    }

    arg0->mode++;
}
#endif

#ifndef VERSION_DEMO
void func_8001EFF0(struct GameInfo* arg0)
{
    struct MainBssState* state;

    state = &main_bss_state;
    if (state->transition.active == 0) {
        switch (state->transition.selection) {
        case 0:
            break;
        default:
            func_8001E980(1);
            break;
        }
        if (state->transition.selection == 0) {
            arg0->unk0 = 9;
            engine_obj.unk1 = 0;
            engine_obj.unk2 = 0;
            engine_obj.unk3 = 0;
        } else {
            background_objects[2].x_pos.i.hi = 0;
            background_objects[0].unk4C = 1;
            background_objects[1].unk4C = 1;
            background_objects[2].unk4C = 1;
            background_objects[1].unk3 = 1;
            background_objects[2].unk3 = 1;
            arg0->unk0 = 6;
            arg0->mode = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
        }
    }
}
#endif

#ifndef VERSION_DEMO
void func_8001F0BC(struct GameInfo* arg0)
{
    D_800F239C[arg0->mode](arg0);
    update_misc_objects();
    func_8002A484();
    func_80016124();
    func_80023D68();
}
#endif
#endif

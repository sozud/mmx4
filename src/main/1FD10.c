#include "common.h"
#include "main/1EC20.h"
#include "main/1FD10.h"
#include "main/objects.h"
#include "main/144A4.h"
#include "main/128C4.h"
#include "main/1AC84.h"
#include "main/2824.h"
#include "main/323C.h"
#include "main/55C4.h"
#include "main/background.h"
#include "main/game_info.h"
#include "main/object_motion.h"
#include "main/object_update.h"
#include "main/stage_objects.h"
#include "main/xa_sequence_data.h"
#ifdef MMX4_SATURN
#include "saturn/menu.h"
#endif

// D_800F486C
extern void (*D_800F486C[])(struct EngineObj*);
void func_8002F510(struct EngineObj*);
void func_8002F524(struct EngineObj*);
void func_8002F584(struct EngineObj*);

// D_800F487C
extern void (*D_800F487C[])(struct EngineObj*);
void func_8002F6E4(struct EngineObj*);
void func_8002F7A8(struct EngineObj*);
void func_8002F828(struct EngineObj*);
void func_8002F87C(struct EngineObj*);
void func_8002F8F8(struct EngineObj*);
void func_8002F92C(struct EngineObj*);
void func_8002F9EC(struct EngineObj*);
void func_8002FAB0(struct EngineObj*);
void func_8002FAE4(struct EngineObj*);
void func_8002FB54(struct EngineObj*);

// engine_state_3_update_func
extern void (*engine_state_3_update_funcs[])(struct EngineObj*);

void func_8002F698(struct EngineObj* arg0);
void func_8002FBDC(struct EngineObj* arg0);

#ifndef VERSION_DEMO
void func_8002F510(struct EngineObj* arg0)
{
    arg0->unk2++;
    arg0->unk3 = 0;
}
#endif

#ifndef VERSION_DEMO
void func_8002F524(struct EngineObj* arg0)
{
    struct QuadObj* quad = find_free_quad_obj();
    if (quad != NULL) {
        quad->active = -0x7F;
        quad->id = 1;
        quad->unk2 = arg0->unk3 + 0x10;
        arg0->unk2++;
        arg0->unk3C = quad;
    }
}
#endif

void func_8002F584(struct EngineObj* arg0)
{
#ifdef VERSION_DEMO
    func_800129F0(8);
    arg0->unk1++;
#else
    if (arg0->unk3C->state == 2) {
        func_8002217C((u16)arg0->unk3, 0xFF, 0);
        arg0->unk2++;
    }
#endif
}

#ifndef VERSION_DEMO
#ifdef MMX4_PC
// --skip-dialogue: a skipped boss introduction ends the whole sequence. The
// remaining panels fly in staggered, as on later visits to stage select.
static void skip_boss_introductions(struct EngineObj* arg0)
{
    struct QuadObj* quad;

    if (!mmx4_pc_dialogue_skip_pending)
        return;
    mmx4_pc_dialogue_skip_pending = 0;
    while (arg0->unk3 < 7) {
        arg0->unk3++;
        quad = find_free_quad_obj();
        if (quad != NULL) {
            quad->active = -0x7F;
            quad->id = 1;
            quad->unk2 = arg0->unk3;
        }
    }
}
#define SKIP_BOSS_INTRODUCTIONS(engine) skip_boss_introductions(engine)
#else
#define SKIP_BOSS_INTRODUCTIONS(engine)
#endif

void func_8002F5E8(struct EngineObj* arg0)
{
    struct BaseObj* obj;

    if (abc_object.unkC == 0) {
        SKIP_BOSS_INTRODUCTIONS(arg0);
        if (++arg0->unk3 < 8) {
            arg0->unk2 = 1;
            return;
        }
        arg0->unk5F = 3;
        arg0->unk1 = 4;
        arg0->unk2 = 0;
        arg0->unk3 = 0;
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xF;
            obj->unk2 = 0;
        }
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0xF;
            obj->unk2 = 1;
        }
    }
}
#endif

// engine_state_3_update_funcs state 10
#ifndef VERSION_DEMO
void func_8002F698(struct EngineObj* arg0)
{
    D_800F486C[arg0->unk2](arg0);
    func_80022730(&abc_object);
}
#endif

#ifndef VERSION_DEMO
void func_8002F6E4(struct EngineObj* arg0)
{
    D_8013B810 = arg0->stage;
    D_8013B814 = arg0->substage;
    arg0->stage = 0xD;
    arg0->substage = 1;
    arg0->unk40 = D_8013B810;
    func_80013014();
    reset_objects();
    func_8002AB20();
    func_80028BF0();
    func_8002771C();
#ifdef MMX4_SATURN
    func_800160AC();
#endif
    func_80023CE0();
    background_objects[1].x_pos.val = FIXED((D_8013B810 - 1) << 9);
    background_objects[1].unk4C = 1;
    background_objects[2].x_pos.val = FIXED((D_8013B810 - 1) << 9);
    arg0->unk2++;
}
#endif

#ifndef VERSION_DEMO
void func_8002F7A8(struct EngineObj* arg0)
{
    struct BaseObj* obj = (struct BaseObj*)find_free_misc_obj();
    if (obj != NULL) {
        obj->active = 0x41;
        obj->id = 0x32;
        obj->unk2 = D_8013B810;
        obj->x_pos.i.hi = 0x100;
        obj->y_pos.i.hi = 0x70;
    }
    background_objects[2].unk4C = 1;
    func_800129A4(8);
    arg0->unk2++;
}
#endif

#ifndef VERSION_DEMO
void func_8002F828(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        arg0->unk2++;
        arg0->unk4 = 0x10;
#ifdef MMX4_SATURN
        func_8001663C(D_8013B810 + 0x47, 0);
#else
        func_8001663C(D_8013B810 + (MUSIC_BOSS_INTRO_WEB_SPIDER - 1), 0x7F);
#endif
    }
}
#endif

#ifndef VERSION_DEMO
#ifdef MMX4_SATURN
void func_8002F87C(struct EngineObj* arg0)
{
    if (arg0->unk4 != 0) {
        arg0->unk4--;
        return;
    }
    background_objects[1].y_pos.val -= FIXED(5);
    background_objects[2].y_pos.val += FIXED(5);
    if (background_objects[1].y_pos.val < 0) {
        background_objects[1].y_pos.val = 0;
        background_objects[2].y_pos.val = FIXED(256);
        arg0->unk4 = 0x1E;
        arg0->unk2++;
    }
}
#else
void func_8002F87C(struct EngineObj* arg0)
{
    if (2 == D_80173C84) {
        background_objects[1].y_pos.val -= FIXED(8 + 1.0 / 16);
        background_objects[2].y_pos.val += FIXED(8 + 1.0 / 16);
        if (background_objects[1].y_pos.val < 0) {
            background_objects[1].y_pos.val = 0;
            background_objects[2].y_pos.val = FIXED(256);
            arg0->unk4 = 0x1E;
            arg0->unk2++;
        }
    }
}
#endif
#endif

#ifndef VERSION_DEMO
void func_8002F8F8(struct EngineObj* arg0)
{
    if (--arg0->unk4 == 0) {
#ifdef VERSION_EU
        arg0->unk4 = 0x69;
#else
        arg0->unk4 = 0x96;
#endif
        arg0->unk2++;
    }
}
#endif

#ifndef VERSION_DEMO
void func_8002F92C(struct EngineObj* arg0)
{
    struct BaseObj* obj;
    if (--arg0->unk4 != 0) {
        if (!(get_random_nonzero() % 2)) {
            obj = (struct BaseObj*)find_free_quad_obj();
            if (obj != NULL) {
                obj->active = 1;
                obj->id = 6;
                obj->x_pos.i.hi = 0x9C0;
                obj->y_pos.i.hi = 0x70;
            }
        }
    } else {
        obj = (struct BaseObj*)find_free_effect_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 2;
            obj->unk2 = 0xC;
        }
        arg0->unk2++;
    }
}
#endif

#ifndef VERSION_DEMO
void func_8002F9EC(struct EngineObj* arg0)
{
    struct BaseObj* obj;
    u32 var_a0;

    if (g_FilterAmountR == 0x1F) {
        func_8002B560(2, 0xC);
#ifdef MMX4_SATURN
        D_8013E188[0] = 0;
        g_FilterAmountR = 0;
        g_FilterAmountG = 0;
        g_FilterAmountB = 0;
#else
        for (var_a0 = 0; var_a0 < 4; var_a0++) {
            D_8013E188[var_a0] = 0;
        }
        g_FilterAmountR = 0;
        g_FilterAmountG = 0;
        g_FilterAmountB = 0;
        need_palette_load |= 1;
#endif
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 0x41;
            obj->id = 0x32;
            obj->unk2 = 0;
        }
        arg0->unk4 = 0x78;
        arg0->unk2++;
    }
}
#endif

#ifndef VERSION_DEMO
void func_8002FAB0(struct EngineObj* arg0)
{
    if (--arg0->unk4 == 0) {
        arg0->unk4 = 0x12C;
        arg0->unk2++;
    }
}
#endif

#ifndef VERSION_DEMO
void func_8002FAE4(struct EngineObj* arg0)
{
    if (--arg0->unk4 == 0) {
        func_800129F0(8);
        arg0->unk2++;
    }
    background_objects[0].x_pos.val += FIXED(-6);
}
#endif

#ifdef VERSION_SATURN_PROTO
extern s32 demo_palette_backup[];
extern u16* saturn_player_palette_destination;
void saturn_text_layers_clear(u32 layers);
void DMA_CpuMemCopy4(void* destination, void* source, u32 count);
u32 DMA_CpuResult(void);

void func_8002FB54(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        saturn_music_stop();
        saturn_text_layers_clear(8);
        arg0->state++;
        arg0->unk1 = 0;
        DMA_CpuMemCopy4(saturn_player_palette_destination, demo_palette_backup, 0xC0);
        while (DMA_CpuResult() == 2) {
        }
    }
}
#elif defined(VERSION_DEMO)
extern union TitleScratch D_80169498;

void func_8002FB54(struct EngineObj* arg0)
{
    u32 i;
    s32* src;
    s32* dst;

    if (main_bss_state.transition.active == 0) {
        func_8001D134();
        arg0->state++;
        arg0->unk1 = 0;
        src = D_80169498.sector;
        dst = SP_PALETTE_WORDS;
        for (i = 0; i < 0xC0; i += 4) {
            *dst++ = *src++;
        }
    }
}
#else
void func_8002FB54(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
#ifdef MMX4_SATURN
        saturn_vram_clear_alternate(0xF);
        saturn_sound_stop_all();
#else
        func_8001D134();
#endif
        arg0->stage = D_8013B810;
        arg0->substage = D_8013B814;
        arg0->state++;
        arg0->unk1 = 0;
        arg0->unk2 = 0;
        arg0->unk3 = 0;
    } else {
        background_objects[0].x_pos.val += FIXED(-6);
    }
}
#endif

// engine_state_3_update_funcs state 11
#ifndef VERSION_DEMO
void func_8002FBDC(struct EngineObj* arg0)
{
    background_objects[0].unk14.val = background_objects[0].x_pos.val;
    background_objects[0].unk18.val = background_objects[0].y_pos.val;
    D_800F487C[arg0->unk2](arg0);
}
#endif

// videos / loading / briefing room
void engine_state_3(struct EngineObj* arg0)
{
#ifdef MMX4_SATURN
    saturn_sprite_reset_queues();
#else
    func_8002B460();
#endif
    engine_state_3_update_funcs[arg0->unk1](arg0);
    update_effect_objects();
    update_misc_objects();
    update_quad_objects();
    func_8002A484();
    func_80023D68();
}

#ifdef VERSION_DEMO
void func_8003C198_demo(struct EngineObj*);

void (*engine_state_3_update_funcs[])(struct EngineObj*) = {
    func_8003C198_demo,
    func_8002E698,
    func_8002E7BC,
    func_8002E994,
    func_8002ED98,
    func_8002F584,
    func_8002FB54,
};
#else
void (*D_800F486C[])(struct EngineObj*) = {
    func_8002F510,
    func_8002F524,
    func_8002F584,
    func_8002F5E8,
};

void (*D_800F487C[])(struct EngineObj*) = {
    func_8002F6E4,
    func_8002F7A8,
    func_8002F828,
    func_8002F87C,
    func_8002F8F8,
    func_8002F92C,
    func_8002F9EC,
    func_8002FAB0,
    func_8002FAE4,
    func_8002FB54,
};

void (*engine_state_3_update_funcs[])(struct EngineObj*) = {
    func_8002E420,
    func_8002E698,
    func_8002E7BC,
    func_8002E8D4,
    func_8002E994,
    func_8002ED80,
    func_8002ED98,
    func_8002EDD4,
    func_8002EF14,
    func_8002F4C4,
    func_8002F698,
    func_8002FBDC,
};
#endif

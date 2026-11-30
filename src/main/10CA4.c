// 800204A4..80020984
#include "common.h"
#include "main/102FC.h"
#include "main/10CA4.h"
#include "main/2824.h"
#include "main/engine.h"
#include "main/55C4.h"
#include "main/menu.h"
#include "main/323C.h"
#include "main/E47C.h"
#include "main/E47C_menu_data.h"
#include "main/game_info.h"
#ifdef MMX4_SATURN
#include "saturn/menu.h"
#include "saturn/player_resources.h"
#endif

void func_800193D8(struct EngineObj* arg0);

void func_80016F0C();

void func_8001F118(void);

struct MiscObj* func_8001F150(struct EngineObj* arg0, u8 arg1);

void func_8001F398(struct EngineObj* arg0);

void func_8001F3D4(struct MainObj* obj);

void func_8001F5D8(struct EngineObj* arg0);

void func_8001F798(struct EngineObj* arg0);

void func_8001F850(struct EngineObj* arg0);

void func_8001F8DC(void);

s32 func_8001F8FC(struct GameInfo* arg0);

void func_8001F93C(struct EngineObj* arg0);

void func_8001F968(struct EngineObj* arg0);

void func_8001F9A0(struct EngineObj* arg0);

void func_8001F9DC(struct EngineObj* arg0);

void func_8001FAC0(struct EngineObj* arg0);

void func_8001FAFC(struct EngineObj* arg0);

void func_8001FB50(void);

void engine_state_0(struct EngineObj* arg0);

void engine_state_2(struct EngineObj* arg0);

void engine_state_4(struct EngineObj* arg0);

void func_8001FC20(struct EngineObj* arg0);

s32 func_8001FD7C(struct EngineObj* arg0);

void func_8001FDBC(void);

extern void func_800164D8(void);

void func_8001FEC0(void);

// in a stage
void engine_state_6(struct EngineObj* arg0);

// D_800F241C state 0
void func_8001FF8C(struct EngineObj* arg0);

// D_800F241C state 1
void func_80020060(struct EngineObj* arg0);

// D_800F241C state 2
void func_80020368(struct EngineObj* arg0);

void func_80020390(struct EngineObj* arg0);

void func_8002044C(struct EngineObj* arg0);

void func_80020464(struct EngineObj* arg0);

void func_800204A4(void)
{
}

#ifdef VERSION_DEMO
void func_80031130_demo(struct EngineObj* arg0)
{
}
#endif

#ifdef VERSION_DEMO
void func_800204AC(struct EngineObj* arg0)
{
    arg0->unk1 = 3;
    arg0->state = arg0->unk4;
    func_800129A4(8);
}
#elif !defined(MMX4_SATURN)
void func_800204AC(struct EngineObj* arg0)
{
    func_800193D8(arg0);
}
#else
void func_8001A9EC(struct EngineObj* arg0);

void func_800204AC(struct EngineObj* arg0)
{
    func_8001A9EC(arg0);
}
#endif

#ifdef MMX4_SATURN
void func_800204CC(s8* arg0, u32 arg1)
{
    if (saturn_pad_pressed & SATURN_PAD_UP) {
        func_8001540C(0, SATURN_SE_CURSOR, 0);
        if (*arg0 == 0) {
            *arg0 = arg1;
        } else {
            *arg0 = *arg0 - 1;
        }
    }
    if (saturn_pad_pressed & SATURN_PAD_DOWN) {
        func_8001540C(0, SATURN_SE_CURSOR, 0);
        if (*arg0 == arg1) {
            *arg0 = 0;
            return;
        }
        *arg0 = *arg0 + 1;
    }
}
#else
void func_800204CC(s8* arg0, u32 arg1)
{
    if (controller_input.pressed & PADLup) {
#ifndef VERSION_DEMO
        func_8001540C(0, 0xC, 0);
#endif
        if (*arg0 == 0) {
            *arg0 = arg1;
        } else {
            *arg0 = *arg0 - 1;
        }
    }
    if (controller_input.pressed & PADLdown) {
#ifndef VERSION_DEMO
        func_8001540C(0, 0xC, 0);
#endif
        if (*arg0 == arg1) {
            *arg0 = 0;
            return;
        }
        *arg0 = *arg0 + 1;
    }
}
#endif

#ifdef VERSION_SATURN_PROTO
void saturn_debug_set_cursor(u16 column, u16 row);
void saturn_debug_printf(const char* format, ...);

static const char* const saturn_proto_menu_0[] = { "CONTINUE    ", "STAGE SELECT", "SAVE SURU   ", "EXIT" };
static const char* const saturn_proto_menu_1[] = { "CONTINUE    ", "STAGE SELECT", "YAMERU      " };
static const char* const saturn_proto_menu_2[] = { "SAVE SURU   ", "SAVE SINAI  ", "EXIT        " };
static const char* const saturn_proto_menu_3[] = { "TSUZUKERU   ", "YAMERU      " };
static const char* const saturn_proto_menu_4[] = { "CONTINUE    ", "YAMERU      " };
const char* const* const saturn_proto_menu_labels[] = {
    saturn_proto_menu_0,
    saturn_proto_menu_1,
    saturn_proto_menu_2,
    saturn_proto_menu_3,
    saturn_proto_menu_4,
};

void func_800311E4_demo(s8 selection, s8 menu)
{
    saturn_debug_set_cursor(4, 3);
    saturn_debug_printf("%d\n", selection);
    saturn_debug_printf("%s", saturn_proto_menu_labels[menu][selection]);
}
#elif defined(VERSION_DEMO)
void func_800311E4_demo(s8 selection, s8 menu)
{
}
#endif

#ifdef VERSION_SATURN_PROTO
void func_80020580(struct EngineObj* arg0)
{
    struct BaseObj* obj;
    u8 i;

    func_8001D134();
    arg0->unk1F = 0;
    arg0->enable_boss = 0;
    for (i = 0; i < 4; i++) {
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 0x13;
            obj->unk2 = i;
        }
    }
    arg0->unk4 = 0x78;
    func_800129A4(8);
    if (arg0->stage == 0) {
        arg0->unk1 += 5;
    } else if (saturn_backup_cart_status == SATURN_BACKUP_UNAVAILABLE) {
        arg0->unk1 += 3;
    } else {
        arg0->unk1++;
    }
}
#elif defined(MMX4_SATURN)
void func_80020580(struct EngineObj* arg0)
{
    func_8001D134();
    main_bss_state.transition.selection = 0;
    arg0->unk1F = 0;
    arg0->enable_boss = 0;
    func_8001E980(0);
    if (arg0->stage != 0) {
        func_8001C3E8();
    }
    saturn_title_upload_window();
    arg0->unk4 = 0x78;
    func_800129A4(8);
    if (arg0->stage == 0) {
        arg0->unk8 = func_8001E850(D_800F231C, 1);
        arg0->unk1 += 5;
    } else if ((saturn_backup_cart_status & SATURN_BACKUP_UNAVAILABLE) == SATURN_BACKUP_UNAVAILABLE) {
        arg0->unk8 = func_8001E850(D_800F2338, 1);
        arg0->unk1 += 3;
    } else {
        arg0->unk8 = func_8001E850(D_800F2328, 1);
        arg0->unk1++;
    }
}
#elif defined(VERSION_DEMO)
void func_80020580(struct EngineObj* arg0)
{
    struct BaseObj* obj;
    u8 i;

    func_8001D134();
    arg0->unk1F = 0;
    arg0->enable_boss = 0;
    for (i = 0; i < 4; i++) {
        obj = (struct BaseObj*)find_free_misc_obj();
        if (obj != NULL) {
            obj->active = 1;
            obj->id = 0x13;
            obj->unk2 = i;
        }
    }
    arg0->unk4 = 0x78;
    func_800129A4(8);
    if (arg0->stage == 0) {
        arg0->unk1 += 5;
    } else {
        arg0->unk1++;
    }
}
#else
void func_80020580(struct EngineObj* arg0)
{
    s8 next_state;

    func_8001D134();
    main_bss_state.transition.selection = 0;
    arg0->unk1F = 0;
    arg0->enable_boss = 0;
    func_8001E980(0);
    if (arg0->stage != 0) {
        func_8001C3E8();
    }
    arg0->unk4 = 0x78;
    func_800129A4(8);
    if (arg0->stage == 0) {
        arg0->unk8 = func_8001E850(D_800F231C, 1);
        next_state = arg0->unk1 + 5;
        arg0->unk1 = next_state;
        return;
    }
    arg0->unk8 = func_8001E850(D_800F2328, 1);
    next_state = arg0->unk1 + 1;
    arg0->unk1 = next_state;
}
#endif

#ifdef VERSION_DEMO
void func_80020638(struct EngineObj* arg0)
{
    DEMO_MENU_SELECT(arg0, 3, 0);
}
#else
#ifdef MMX4_SATURN
void func_80020638(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        if (saturn_pad_pressed & SATURN_PAD_CONFIRM) {
            func_8001540C(0, SATURN_SE_CONFIRM, 0);
            if ((s8)main_bss_state.transition.selection != 2U) {
                func_800129F0(8);
            }
            arg0->unk1++;
        }
    }
}
#else
void func_80020638(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        if (controller_input.pressed & PAD_CONFIRM) {
            func_8001540C(0, 0x22, 0);
            if ((s8)main_bss_state.transition.selection != 2U) {
                func_800129F0(8);
            }
            arg0->unk1++;
        }
    }
}
#endif
#endif

#if defined(MMX4_SATURN) && !defined(VERSION_SATURN_PROTO)
void func_800206D0(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        switch (main_bss_state.transition.selection) {
        case 0:
            saturn_display_mode = 15;
            func_8001E980(1);
            if (D_80171EA8 != 0) {
                func_800127C8(1);
                func_80013014();
                D_80171EA8 = 0;
            }
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
            arg0->checkpoint = 0;
            arg0->unk1E = 0;
            arg0->state = 5;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 1:
            saturn_display_mode = 15;
            func_8001E980(1);
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
            arg0->state = 3;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 2:
            arg0->unk4 = arg0->state;
            arg0->state = 0xC;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        default:
            saturn_soft_reset_mode = 0;
            saturn_controller_refresh = 1;
            saturn_display_mode = 15;
            func_8001E980(1);
            func_80012740(0, &func_8001DAF8);
            func_800127FC();
        }
    }
}
#else
void func_800206D0(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        switch (DEMO_ALT(main_bss_state.transition.selection, arg0->unk2)) {
        case 0:
            if (D_80171EA8 != 0) {
#ifndef VERSION_DEMO
                func_800127C8(1);
#endif
                func_80013014();
                D_80171EA8 = 0;
            }
#ifdef VERSION_DEMO
            arg0->player_lives = 2;
#else
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
#endif
            arg0->checkpoint = 0;
            arg0->unk1E = 0;
            arg0->state = 5;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 1:
#ifdef VERSION_DEMO
            arg0->player_lives = 2;
#else
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
#endif
            arg0->state = 3;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 2:
            arg0->unk4 = arg0->state;
            arg0->state = 0xC;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        default:
#ifdef VERSION_DEMO
#ifdef VERSION_SATURN_PROTO
            saturn_soft_reset_mode = 0;
#endif
            func_80012740(0, &func_8001DAF8);
#else
            func_8001DC30();
#endif
            func_800127FC();
            break;
        }
    }
}
#endif

#ifdef VERSION_DEMO
void func_80020808(struct EngineObj* arg0)
{
    DEMO_MENU_SELECT(arg0, 2, 1);
}
#else
#ifdef MMX4_SATURN
void func_80020808(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        if (saturn_pad_pressed & SATURN_PAD_CONFIRM) {
            func_8001540C(0, SATURN_SE_CONFIRM, 0);
            func_800129F0(8);
            arg0->unk1++;
        }
    }
}
#else
void func_80020808(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        func_800204CC((s8*)&main_bss_state.transition.selection, arg0->unk8);
        if (controller_input.pressed & PAD_CONFIRM) {
            func_8001540C(0, 0x22, 0);
            func_800129F0(8);
            arg0->unk1++;
        }
    }
}
#endif
#endif

#if defined(MMX4_SATURN) && !defined(VERSION_SATURN_PROTO)
void func_8002088C(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        saturn_display_mode = 15;
        func_8001E980(1);
        switch (main_bss_state.transition.selection) {
        case 0:
            if (D_80171EA8 != 0) {
                func_800127C8(1);
                func_80013014();
                D_80171EA8 = 0;
            }
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
            arg0->checkpoint = 0;
            arg0->unk1E = 0;
            arg0->state = 5;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 1:
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
            arg0->state = 3;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 2:
        default:
            saturn_soft_reset_mode = 0;
            saturn_controller_refresh = 1;
            func_80012740(0, &func_8001DAF8);
            func_800127FC();
        }
    }
}
#else
void func_8002088C(struct EngineObj* arg0)
{
    if (main_bss_state.transition.active == 0) {
        switch (DEMO_ALT(main_bss_state.transition.selection, arg0->unk2)) {
        case 0:
            if (D_80171EA8 != 0) {
#ifndef VERSION_DEMO
                func_800127C8(1);
#endif
                func_80013014();
                D_80171EA8 = 0;
            }

#ifdef VERSION_DEMO
            arg0->player_lives = 2;
#else
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
#endif
            arg0->checkpoint = 0;
            arg0->unk1E = 0;
            arg0->state = 5;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 1:
#ifndef VERSION_DEMO
            if (engine_obj.collected_upgrades & 0x8000) {
                arg0->player_lives = 4;
            } else {
                arg0->player_lives = 2;
            }
#endif
            arg0->state = 3;
            arg0->unk1 = 0;
            arg0->unk2 = 0;
            arg0->unk3 = 0;
            break;
        case 2:
        default:
#ifdef VERSION_DEMO
#ifdef VERSION_SATURN_PROTO
            saturn_soft_reset_mode = 0;
#endif
            func_80012740(0, &func_8001DAF8);
#else
            func_8001DC30();
#endif
            func_800127FC();
            break;
        }
    }
}
#endif

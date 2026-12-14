#include "ps2/ps2_port.h"

void func_00714A10(void)
{
    func_00715170();
    func_00111040(0);
}


s32 func_00714D10(s32 index)
{
    s32 result;

    func_0016B150(0);
    if (func_0012CBC8(1) == 6) {
        return 0;
    }
    result = func_00126420(D_0074C520[index], D_00764D00);
    D_00764CF8 = result;
    return result;
}

void func_00714D80(void)
{
    func_00714D90();
}


s32 func_00715050(void)
{
    if (func_0012C3B0(1) != 0) {
        return 0;
    }
    switch (func_0012D078()) {
    case 0:
        D_801406AC = 2;
        return 1;
    case -1:
    case 1:
    case 19:
    case 20:
    case 32:
    case 33:
    case 48:
    case 49:
    case 56:
    case 253:
        D_00764CF8 = 0;
    default:
        return -1;
    }
}

void func_00715120(void)
{
    switch (D_00864E80) {
    case 0:
        func_00715170();
        break;
    case 1:
        func_00715190();
        break;
    }
}

void func_00715170(void)
{
    func_00167208(D_00864D48, D_00764D40, D_00864EA8);
}


void func_00715650(void)
{
    func_00715190();
    func_00111040(0);
}

extern u32 D_00864D40;
extern u8 D_00864D50;
extern u8 D_00864D58;
extern u8 D_00864D60;
extern s32 func_0012CFC8(void);
extern void func_00152DD8(s32);
void func_00714950(u8, s32);
void func_00714A40(u8, u8, s32);

void func_00715680(s32 index, u8 quiet)
{
    u8 status;

    D_00864D60 = 0;
    D_8013BD44 = 0;
    while (D_801406AC != 2) {
        while (func_0012C3B0(1) == 1) {
            if (D_00864D60 == 0 && quiet == 0 && main_bss_state.transition.active == 0) {
                func_800129A4(8);
                D_00864D60++;
            }
            func_80013404(index);
            if (!(D_801406AC & 0xC0)) {
                if (++D_00864D40 >= 0x709) {
                    D_801406AC = 0xC0;
                }
            } else {
                func_0012CFC8();
                func_0012C3B0(0);
                func_0012CBC8(0);
                if (D_00864E80 == 0) {
                    func_00714950(D_00864D58, D_00864D48);
                } else {
                    func_00714A40(D_00864D58, D_00864D50, D_00864D48);
                }
            }
            func_80012600(1);
            func_00152DD8(10000);
        }
        status = 0x80;
        switch (func_0012D078()) {
        case 253:
            break;
        case 0:
            status = 2;
            break;
        case -1:
        case 1:
        case 19:
        case 20:
        case 32:
        case 33:
        case 48:
        case 49:
        case 56:
        default:
            status = 0x80;
            break;
        }
        D_801406AC = status;
    }
    D_8013BD44 = 1;
    D_80141BD2 = 0x78;
    if (quiet != 0) {
        func_006F6560();
    }
    func_0016B150(1);
}


s32 func_00715A90(void)
{
    s32 result;

    result = -1;
    D_008656C8 = 0;
    switch (D_008656C0) {
    case 0:
        func_00715F60();
        func_0016D070(func_00131270() & 0xFFFF, (func_00131280() - 0x20) & 0xFFFF);
        func_0016D010(1);
        D_008656C0++;
        break;
    case 1:
        if (func_0016D090() == 1) {
            D_008656C0++;
        }
        break;
    case 2:
        func_8001213C();
        D_008656C0++;
    case 3:
        D_008656D0 = func_00101F20(0);
        func_006F6730();
        func_00715BD0();
        break;
    }
    if (D_008656C8 != 0) {
        func_00715D30();
        result = 0;
    }
    return result;
}

void func_00715BD0(void)
{
    u8* lib;

    load_vram_rect_ptrs();
    load_palette();
    func_00131600();
    func_0010CCE0(0);
    func_00126C20();
    func_00106CD0();
    PutDispEnv(&cur_draw_info->dispenv);
    PutDrawEnv(&cur_draw_info->drawenv);
    DrawOTag(&cur_draw_info->ordering_table.end);
    func_0016B380(0);
    func_0016B4E0();
    func_00106CE0();
    SP_DRAW_BUFFER ^= 1;
    cur_draw_info = &draw_infos[SP_DRAW_BUFFER];
    ClearOTagR(&cur_draw_info->ordering_table.start, 0xC);
    func_00716090();
    lib = func_0012AC00();
    func_00167208((s32)(lib + 4), &controller_input, 0xC);
    func_00167208((s32)(lib + 0x10), &D_0098C8F0, 0xC);
    if (func_0016B160() == 1) {
        D_008656C8 = 1;
    }
    func_006FD100();
    func_006FD1B0();
    clear_vram_rect_ptrs();
    main_bss_state.frame_counter++;
}

void func_00715D30(void)
{
    func_006FCE40();
    func_00110E20();
    D_008656C0 = 0;
    func_0012B898(0);
}

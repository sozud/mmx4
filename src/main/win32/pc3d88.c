#include "common.h"
#include "main/2824.h"
#include "main/3D88.h"
#include "main/game_info.h"
#include "scratchpad.h"

#ifdef MMX4_WIN32
extern struct Unk5 D_800F0E18[];
extern void* pc_3d88_app;
extern void* pc_3d88_buffer;
extern char pc_3d88_path[];
extern char* pc_3d88_retry_address;
extern s32 D_80137DD8;
extern s8 pc_cd_read_mode;
extern u8* D_80137DE0;
extern void** pc_archive_slots[22];
extern char pc_cd_file_names[][64];
extern char* win32_sound_wait_flag;
extern u8 D_80137DD4;
extern u8 D_80141BDC;
extern u8 pc_render_flag_a;
extern s8 pc_render_flag_b;
extern s8 pc_render_flag_c;
extern u8 pc_frame_wait_a;
extern u8 pc_frame_wait_b;
extern u8 pc_archive_ram_a[];
extern u8 pc_archive_ram_b[];
extern u8 pc_archive_ram_c[];
extern char* scratchpad_base;
extern RECT D_800EE450;
extern u8 pad_port1_packet[0x22];

void* malloc(unsigned int size);
void free(void* p);
char* strchr(const char* s, int c);
char* strcpy(char* d, const char* s);
char* strcat(char* d, const char* s);
char* pc_get_data_path(void);
s32 PCopen(char* name, s32 flags, s32 perms);
s32 PClseek(s32 fd, s32 offset, s32 whence);
s32 PCread(s32 fd, void* buf, s32 n);
s32 PCclose(s32 fd);
void sub_403F30(char* path, void* buf);
void sub_403FC0(s32 a0, u8 a1, u8* a2, u8 a3, s32 a4, s32 a5);
void sub_4044F0(s32 a, s32 b);
void sub_404500(s32 arg, s32 flag);
void sub_404770(void);
void func_80016334(void);

s32 sub_403CF0(void* app)
{
    pc_3d88_app = app;
    pc_3d88_buffer = malloc(0x3000);
    return pc_3d88_buffer != NULL;
}

void sub_403D20(void)
{
    free(pc_3d88_buffer);
    pc_3d88_buffer = NULL;
}

char* sub_403D40(char* name)
{
    char* p;

    p = strchr(name, '\\');
    if (p != NULL) {
        p++;
    } else {
        p = name;
    }
    strcpy(pc_3d88_path, pc_get_data_path());
    strcat(pc_3d88_path, p);
    return pc_3d88_path;
}

void* sub_403D90(void)
{
    return pc_3d88_buffer;
}

s32 sub_403DA0(void)
{
    pc_archive_slots[0] = (void**)(scratchpad_base + 0x08);
    pc_archive_slots[1] = (void**)(scratchpad_base + 0x0C);
    pc_archive_slots[2] = (void**)(scratchpad_base + 0x14);
    pc_archive_slots[3] = (void**)(scratchpad_base + 0x1C);
    pc_archive_slots[4] = (void**)pc_archive_ram_a;
    pc_archive_slots[5] = (void**)(scratchpad_base + 0x28);
    pc_archive_slots[6] = (void**)pc_archive_ram_a;
    pc_archive_slots[7] = (void**)pc_archive_ram_a;
    pc_archive_slots[8] = (void**)pc_archive_ram_a;
    pc_archive_slots[9] = (void**)(scratchpad_base + 0x24);
    pc_archive_slots[10] = (void**)(scratchpad_base + 0x20);
    pc_archive_slots[11] = (void**)(scratchpad_base + 0x2C);
    pc_archive_slots[12] = (void**)&D_801406A8;
    pc_archive_slots[13] = (void**)(scratchpad_base + 0x30);
    pc_archive_slots[14] = (void**)pc_archive_ram_b;
    pc_archive_slots[15] = (void**)pc_archive_ram_c;
    pc_archive_slots[16] = (void**)(scratchpad_base + 0x34);
    pc_archive_slots[17] = (void**)(scratchpad_base + 0x38);
    pc_archive_slots[18] = (void**)(scratchpad_base + 0x3C);
    pc_archive_slots[19] = (void**)(scratchpad_base + 0x40);
    pc_archive_slots[20] = (void**)(scratchpad_base + 0x44);
    pc_archive_slots[21] = (void**)(scratchpad_base + 0x48);
    return 1;
}

void func_80013588(void)
{
    D_80137CE4 = 0;
    D_801406AC = 0;
    D_8013BD40 = 0;
    D_801374B8 = 0;
    D_801374B4 = 0;
    D_80137CF0 = 0;
    D_80137CF4 = 0;
    func_80016334();
}

s32 func_80013614(s32 arg0, s32* arg1)
{
    struct Unk5* temp_v0;

    temp_v0 = &D_800F0E18[arg0];
    *arg1 = temp_v0->unk4;
    D_80137CC0 = temp_v0->unk8;
    return temp_v0->unk0;
}

void func_80013890(u32 arg0, u8* arg1)
{
    pc_cd_read_mode = 1;
    D_801406AC = 0;
    D_80137DD8 = arg0;
    D_80137DDC = 0;
    pc_3d88_retry_address = (char*)arg1;
}

void sub_403F00(s32 file, void* buf)
{
    char* path;

    path = sub_403D40(pc_cd_file_names[file]);
    sub_403F30(path, buf);
    D_801406AC = 2;
}

void sub_403F30(char* path, void* buf)
{
    s32 fd;
    s32 size;

    fd = PCopen(path, 0, 0);
    if (fd != -1) {
        size = PClseek(fd, 0, 2);
        PClseek(fd, 0, 0);
        PCread(fd, buf, size);
        PCclose(fd);
    }
}

void func_80013AD8(s32 arg0, u8 arg1, CdLoadAddress arg2)
{
    D_80137DDC = arg1;
    D_801406AC = 0;
    pc_cd_read_mode = 0;
    D_80137DE0 = (u8*)arg2;
    D_80137DD8 = arg0;
}

void sub_4044F0(s32 a, s32 b)
{
    D_80137DD4 = 0;
    D_8013BD44 = 0;
}

void sub_404500(s32 arg, s32 flag)
{
    while (D_80141BDC != 0) {
        func_80013404(arg);
        func_800127C8(1);
    }
    D_8013BD44 = 1;
    D_80141BD2 = 0x78;
    if ((u8)flag) {
        func_80012944();
    }
}

void sub_404550(s32 a, s32 b)
{
    sub_4044F0(a, b);
    if (pc_cd_read_mode == 0) {
        sub_403FC0(D_80137DD8, D_80137DDC, D_80137DE0, 1, a, b);
    } else if (pc_cd_read_mode == 1) {
        sub_403F00(D_80137DD8, pc_3d88_retry_address);
    }
    sub_404500(a, b);
}

void func_80014C70(void)
{
    if (pc_cd_read_mode == 0) {
        sub_403FC0(D_80137DD8, D_80137DDC, D_80137DE0, 0, 0, 0);
    } else if (pc_cd_read_mode == 1) {
        sub_403F00(D_80137DD8, pc_3d88_retry_address);
    }
}

s32 sub_404610(void)
{
    win32_sound_wait_flag = (char*)&D_80141BDC;
    sub_404770();
    flicker_enabled = 1;
    blink_timer.unk0 = 0;
    pc_render_flag_a = 0;
    pc_render_flag_b = -1;
    pc_render_flag_c = -1;
    return 1;
}

void sub_404650(void)
{
    VSync(0);
    sub_488BD0(&cur_draw_info->drawenv);
    DrawOTag(&cur_draw_info->ordering_table.end);
    SP_DRAW_BUFFER ^= 1;
    cur_draw_info = &draw_infos[SP_DRAW_BUFFER];
    sub_488B50(cur_draw_info);
    blink_timer.unk0++;
    flicker_enabled = 1;
}

void sub_4046C0(void)
{
    ClearOTagR(&cur_draw_info->ordering_table.start, 0xC);
    func_800168D8();
    func_800169D8();
    func_80012328();
    clear_vram_rect_ptrs();
    main_bss_state.frame_counter++;
    func_80012600();
    DrawSync(0);
    load_vram_rect_ptrs();
    load_palette();
    DrawSync(0);
    func_80012454();
    flicker_enabled = 0;
}

void sub_404720(void)
{
    if (pc_frame_wait_a != 0 && pc_frame_wait_b >= 3) {
        func_8001C3E8();
    }
    SetDispMask(0);
    D_80141BD2 = 0x78;
    func_8001D134();
    func_80015284();
    reset_game_engine();
    func_8001DC30();
    blink_timer.unk0 = 0;
    flicker_enabled = 1;
}

void sub_404770(void)
{
    ResetGraph(0);
    sub_4898E0();
    sub_489F80(0xA0, 0x78);
    sub_489FA0(0x200);
    InitPAD(pad_port1_packet, 0x22, &D_8012F46C, 0x22);
    StartPAD();
    sub_406E90();
    func_80013588();
    ChangeClearPAD(0);
    ClearImage(&D_800EE450, 0U, 0U, 0U);
    DrawSync(0);
    SetDefDrawEnv(&draw_infos[0].drawenv, 0, 0, 0x140, 0xF0);
    SetDefDispEnv(&draw_infos[0].dispenv, 0, 0xF0, 0x140, 0xF0);
    SetDefDrawEnv(&draw_infos[1].drawenv, 0, 0xF0, 0x140, 0xF0);
    SetDefDispEnv(&draw_infos[1].dispenv, 0, 0, 0x140, 0xF0);
    func_800122E0(&draw_infos[0]);
    func_800122E0(&draw_infos[1]);
    sub_404E40();
    SP_DRAW_BUFFER = 0;
    cur_draw_info = &draw_infos[0];
    cur_random = 0xD37;
    D_8013BD44 = 0;
    D_80141BD2 = 0x78;
    func_80012740(0, &func_8001D064);
}
#endif

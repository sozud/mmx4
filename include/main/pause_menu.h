#ifndef MAIN_PAUSE_MENU_H
#define MAIN_PAUSE_MENU_H

void func_8002FD70(struct BarObj*);
void func_800300AC(struct BarObj*);

void func_800301BC(struct BarObj*);
void func_800304E4(struct BarObj*);
void func_80030728(struct BarObj*);
void func_80030A2C(struct BarObj*);
void func_80030C54(struct BarObj*);

void func_80031064(struct BarObj*);

#ifdef MMX4_PC
extern void func_8002FCAC (void);
extern s8 mmx4_pc_pause_fade_speed;
#define PAUSE_FADE_SPEED mmx4_pc_pause_fade_speed
extern int mmx4_pc_always_exit;
#define ALWAYS_EXIT mmx4_pc_always_exit
#else
#define PAUSE_FADE_SPEED 8
#define ALWAYS_EXIT 0
#endif

#endif

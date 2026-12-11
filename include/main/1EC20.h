#ifndef MAIN_1EC20_H
#define MAIN_1EC20_H

void func_8002E420(struct EngineObj* arg0);
void func_8002E698(struct EngineObj* arg0);
void func_8002E7BC(struct EngineObj* arg0);
void func_8002E8D4(struct EngineObj* arg0);
void func_8002E994(struct EngineObj* arg0);
void func_8002ED80(struct EngineObj* arg0);
void func_8002ED98(struct EngineObj* arg0);
void func_8002EDD4(struct EngineObj* arg0);
void func_8002EF14(struct EngineObj* arg0);
void func_8002F4C4(struct EngineObj* arg0);

void func_8002F048();

#ifdef MMX4_PC
extern int mmx4_pc_skip_boss_intro;
#define SKIP_BOSS_INTRO mmx4_pc_skip_boss_intro
#else
#define SKIP_BOSS_INTRO 0
#endif

#endif

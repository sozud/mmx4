#ifndef MAIN_1E1BC_H
#define MAIN_1E1BC_H

ret_s8 func_8002DD04(struct MainObj*);

ret_u8 func_8002D9BC(void*);

void collide_with_players(struct PlayerObj* arg0);

#ifdef MMX4_PC
extern int mmx4_pc_no_hit_lag;
#endif

#endif

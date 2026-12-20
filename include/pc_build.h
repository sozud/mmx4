#ifndef MMX4_PC_BUILD_H
#define MMX4_PC_BUILD_H

#include "pc_bg_tile_cache.h"
#include "pc_keymap.h"
#include "pc_options_menu.h"
#include "pc_saturn_extras.h"

struct UnkObj* find_free_unk_obj(void);
void func_80012024(void);
void update_misc_objects(void);
s32 func_8002D1F8(struct PlayerObj*, u8, s32);
s32 player_set_charge_flash(struct PlayerObj*, s8);
u8 func_8001E850(u8*, u8);

void _SsNoteOn(s16, s16, u8, u8);
void _SsSetProgramChange(s16, s16, u8);
void _SsSetControlChange(s16, s16, u8);
void _SsContMainVol(s16, s16, u8);
void _SsContRpn1(s16, s16, u8);

void mmx4_pc_input_update(u8* pad_buffer);
u16 mmx4_pc_player_poke_input(void);
// Weapon key pressed this frame: (weapon + 1) << PC_WEAPON_KEY_SHIFT, in bits of pressed_input no button uses.
#define PC_WEAPON_KEY_SHIFT 12
extern u16 mmx4_pc_weapon_key;
// Weapon arrange (src/pc/weapon_order.c): pause slots 2..9 hold weapons 1..8.
extern u8 mmx4_pc_weapon_slots[8];
extern s8 mmx4_pc_weapon_mark;
void mmx4_pc_weapon_order_reset(void);
s32 mmx4_pc_weapon_in_slot(s32 slot);
s32 mmx4_pc_weapon_slot(s32 weapon);
s8 mmx4_pc_cycle_weapon(s8 weapon, u8 boss_flags, int forward);
int mmx4_pc_weapon_arrange_press(s8 cursor);
extern int mmx4_pc_hide_background;
unsigned long mmx4_pc_frame_number(void);
int mmx4_pc_write_state_screenshot(unsigned long transition,
    unsigned long frame_number, u32 game_state, u32 engine_state);
void mmx4_pc_threads_init(void);
struct GameThread* mmx4_pc_thread_slot(s32 slot);
void mmx4_pc_thread_create(s32 slot, void (*entry)(void));
void mmx4_pc_thread_run(s32 slot);
void mmx4_pc_thread_yield(void);
void mmx4_pc_thread_close(void);
void mmx4_pc_thread_replace(void (*entry)(void));

extern const char* mmx4_pc_replay_path;
int mmx4_pc_replay_active(void);
long mmx4_pc_replay_frame(void);
void mmx4_pc_render_log_dump(void);
int mmx4_pc_replay_complete(void);
int mmx4_pc_replay_exit_requested(void);
int mmx4_pc_replay_cd_load_due(int input_phase);
int mmx4_pc_replay_cd_load_scheduled(void);
unsigned long mmx4_pc_replay_consumed(void);
void mmx4_pc_replay_cd_load_consume(void);
int mmx4_pc_replay_cd_load_pending(void);
int mmx4_pc_replay_xa_stop_due(void);
void mmx4_pc_replay_xa_stop_consume(void);
int mmx4_pc_replay_xa_start_ready(void);
void mmx4_pc_replay_xa_start_done(void);
void mmx4_pc_complete_scheduled_cd_load(int input_phase);

int mmx4_pc_debug_menu_engine(struct EngineObj* engine);
int mmx4_pc_debug_menu_stage_exit(struct EngineObj* engine);
void mmx4_pc_debug_menu_stage_load(struct EngineObj* engine);
int mmx4_pc_debug_menu_title(void);
int mmx4_pc_boss_hp_one(void);

extern DR_MODE D_80139250[2];
extern SPRT D_80139268[2][17];

#endif

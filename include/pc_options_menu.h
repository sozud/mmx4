#ifndef MMX4_PC_OPTIONS_MENU_H
#define MMX4_PC_OPTIONS_MENU_H

// Replaces the OPTION screens of the title screen and the pause menu.

struct BarObj;

// Off for replays and unit tests, which use the retail screens.
extern int mmx4_pc_options_enabled;
extern int mmx4_pc_options_boot;

enum Setting {
    SETTING_MOVIES,
    SETTING_BOSS_INTROS,
    SETTING_SKIP_DIALOGUE,
    SETTING_FAST_LOADING,
    SETTING_FAST_PAUSE,
    SETTING_INSTANT_HEAL,
    SETTING_ALWAYS_EXIT,
    SETTING_HEAT_HAZE,
    SETTING_DOUBLE_TAP_DASH,
    SETTING_FAST_TELEPORT,
    SETTING_STEREO,
    SETTING_STAGE_MUSIC,
    SETTING_SATURN_MUSIC,
    SETTING_HOVER,
    SETTING_HIT_LAG,
    SETTING_COUNT
};

void mmx4_pc_options_set(int setting, int on);
// Also saves options.ini.
void mmx4_pc_options_toggle_hover(void);
void mmx4_pc_options_load(void);
// NULL opens the disc saved in options.ini, if any.
int mmx4_pc_options_saturn_disc(const char* path);
// These run one frame and return 0 when the menu is not open.
int mmx4_pc_options_menu_title(void);
int mmx4_pc_options_menu_pause(struct BarObj* bar);

#endif

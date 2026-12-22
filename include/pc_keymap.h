#ifndef MMX4_PC_KEYMAP_H
#define MMX4_PC_KEYMAP_H

#ifdef __cplusplus
extern "C" {
#endif

enum PcAction {
    PC_ACTION_START,
    PC_ACTION_SELECT,
    PC_ACTION_UP,
    PC_ACTION_DOWN,
    PC_ACTION_LEFT,
    PC_ACTION_RIGHT,
    PC_ACTION_CROSS,
    PC_ACTION_CIRCLE,
    PC_ACTION_SQUARE,
    PC_ACTION_TRIANGLE,
    PC_ACTION_L1,
    PC_ACTION_L2,
    PC_ACTION_R1,
    PC_ACTION_R2,
    PC_ACTION_PAD_COUNT,
    // X-Buster, then weapons 1-8.
    PC_ACTION_WEAPON_0 = PC_ACTION_PAD_COUNT,
    PC_ACTION_WEAPON_8 = PC_ACTION_WEAPON_0 + 8,
    PC_ACTION_DEBUG_MENU,
    PC_ACTION_WEAPON_ARRANGE,
    PC_ACTION_EDITOR_TOGGLE,
    PC_ACTION_HOVER_TOGGLE,
    PC_ACTION_COUNT
};

int mmx4_pc_keymap_load(const char* path, int required);
int mmx4_pc_keymap_parse_line(const char* line, char* error, unsigned long error_size);
void mmx4_pc_keymap_reset(void);
void mmx4_pc_keymap_print(void* file);

// Returns the PSX buttons held. keyboard is 0 while the editor owns it.
unsigned short mmx4_pc_keymap_poll(int keyboard);
void mmx4_pc_keymap_clear_actions(void);
// Also true when a PSX button bound to the action is in pad_pressed.
int mmx4_pc_action_pressed(int action, unsigned short pad_pressed);
int mmx4_pc_keymap_event(int action, const void* event);

enum PcCapture {
    PC_CAPTURE_WAITING,
    PC_CAPTURE_IN_USE,
    PC_CAPTURE_BUTTON,
    PC_CAPTURE_BOUND
};

void mmx4_pc_keymap_capture_begin(void);
// PC_CAPTURE_BUTTON: the input belongs to another action button, owner; nothing is bound.
int mmx4_pc_keymap_capture(int action, int* owner);
int mmx4_pc_keymap_capture_held(void);
unsigned short mmx4_pc_keymap_mask(int action);
void mmx4_pc_keymap_label(int action, int pad, char* text, unsigned long size);
int mmx4_pc_keymap_save(void);

#ifdef __cplusplus
}
#endif

#endif

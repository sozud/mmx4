#include "common.h"

#ifdef MMX4_WIN32
s32 win32_input_ready = 0;
u8 win32_input_buttons[0x20] = { 0 };
u8 win32_key_state[0x100] = { 0 };
s32 win32_input_value_a = 0;
s32 win32_input_value_b = 0;
u8 win32_prev_key_state[0x100] = { 0 };
#endif

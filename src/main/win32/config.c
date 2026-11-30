#include "common.h"

#ifdef MMX4_WIN32
struct Win32ButtonState {
    void* vtable;
    u32 current;
    u32 previous;
    u32 pressed;
    u32 released;
};

struct Win32ButtonState win32_config_keys_a;
char win32_config_path_a[260];
u8 win32_config_keys_guard;
char win32_config_path_b[260];
char win32_config_path_c[260];
char win32_config_path_d[260];
struct Win32ButtonState win32_config_keys_b;
char win32_config_drive[260];
char win32_config_error_a[4];
char win32_config_error_b[4];
s32 win32_config_values[6];
char win32_config_error_c[4];
char win32_config_error_d[4];
char win32_config_name[4];
struct Win32ButtonState win32_config_keys_c;
u8 win32_config_keys_c_guard;
s32 win32_config_selection;
u16 win32_config_bindings_a[16];
u16 win32_config_bindings_b[16];
#endif

#include "common.h"

#ifdef MMX4_WIN32
struct Win32CriticalSection {
    void* debug_info;
    s32 lock_count;
    s32 recursion_count;
    void* owning_thread;
    void* lock_semaphore;
    u32 reserved;
};

struct Win32ButtonState {
    void* vtable;
    u32 current;
    u32 previous;
    u32 pressed;
    u32 released;
};

void* win32_instance;
void* win32_app;
void* win32_app_host;
void* win32_cursor;
void* win32_cursor_hidden;
u8 win32_button_state_guard;
struct Win32CriticalSection win32_app_lock;
struct Win32ButtonState win32_button_state_b;
struct Win32CriticalSection win32_app_event_lock;
struct Win32ButtonState win32_button_state_c;
struct Win32ButtonState win32_button_state_a;
char win32_app_error_a[4];
char win32_app_error_b[4];
#endif

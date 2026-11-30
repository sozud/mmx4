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

struct Win32Thread {
    s32 id;
    s32 active;
    void* handle;
    u32 thread_id;
    void* event;
    long (*func)();
    s32 exit_requested;
};

struct Win32Thread win32_threads[64] = { 0 };
struct Win32CriticalSection win32_thread_lock = { 0 };
struct Win32Thread win32_main_thread = { 0 };
struct Win32CriticalSection win32_critical_section = { 0 };
s32 win32_critical_section_entered = 0;
#endif

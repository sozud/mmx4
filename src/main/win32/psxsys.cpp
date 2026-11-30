
typedef void* HANDLE;
typedef unsigned long DWORD;

struct CRITICAL_SECTION {
    void* debug_info;
    long lock_count;
    long recursion_count;
    HANDLE owning_thread;
    HANDLE lock_semaphore;
    DWORD spin_count;
};

struct Thread {
    int id;
    int active;
    HANDLE thread;
    unsigned tid;
    HANDLE event;
    void (*func)(void);
    int quit;
};

extern "C" {
__declspec(dllimport) int __stdcall CloseHandle(HANDLE h);
__declspec(dllimport) HANDLE __stdcall CreateEventA(void* sa, int manual, int initial, const char* name);
__declspec(dllimport) int __stdcall ResetEvent(HANDLE h);
__declspec(dllimport) int __stdcall SetEvent(HANDLE h);
__declspec(dllimport) DWORD __stdcall ResumeThread(HANDLE h);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(HANDLE h, DWORD ms);
__declspec(dllimport) HANDLE __stdcall GetCurrentThread(void);
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void __stdcall DeleteCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void __stdcall W32EnterCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* cs);
__declspec(dllimport) int __cdecl wsprintfA(char* buf, const char* fmt, ...);
__declspec(dllimport) HANDLE __stdcall CreateFileA(const char* name, DWORD access, DWORD share, void* sa, DWORD disp,
                                                   DWORD flags, HANDLE templ);
__declspec(dllimport) DWORD __stdcall SetFilePointer(HANDLE h, long dist, long* high, DWORD method);
__declspec(dllimport) int __stdcall ReadFile(HANDLE h, void* buf, DWORD n, DWORD* done, void* ov);
__declspec(dllimport) int __stdcall WriteFile(HANDLE h, const void* buf, DWORD n, DWORD* done, void* ov);

unsigned long __cdecl _beginthreadex(void* sec, unsigned stack, unsigned(__stdcall* proc)(void*), void* arg,
                                     unsigned flags, unsigned* tid);
void __cdecl _endthreadex(unsigned code);
void* __cdecl memset(void* p, int c, unsigned n);
void* __cdecl malloc(unsigned n);
void __cdecl free(void* p);

extern Thread win32_threads[64];
extern CRITICAL_SECTION win32_thread_lock;
extern Thread win32_main_thread;
extern CRITICAL_SECTION win32_critical_section;
extern int win32_critical_section_entered;
extern unsigned char* scratchpad_base;
extern unsigned char* win32_main_ram;
extern unsigned char* win32_reserved_memory;
extern unsigned char* win32_pad_buffer_a;
extern long win32_pad_length_a;
extern unsigned char* win32_pad_buffer_b;
extern long win32_pad_length_b;
extern __declspec(thread) Thread* win32_current_thread;
}

static inline void CheckQuit()
{
    if (win32_current_thread->quit) {
        win32_current_thread->active = 0;
        _endthreadex(0);
    }
}

static unsigned __stdcall ThreadProc(void* arg);

extern "C" int OpenTh(void (*func)(void), unsigned long sp, unsigned long gp)
{
    char name[0x100];
    Thread* t;
    int i;

    for (i = 0; i < 64; i++) {
        if (win32_threads[i].active == 0) {
            if (win32_threads[i].thread) {
                CloseHandle(win32_threads[i].thread);
                win32_threads[i].thread = 0;
            }
            if (win32_threads[i].event) {
                CloseHandle(win32_threads[i].event);
                win32_threads[i].event = 0;
            }
            break;
        }
    }
    if (i >= 64) {
        return -1;
    }
    t = &win32_threads[i];
    t->id = i;
    t->quit = 0;
    t->func = func;
    t->thread = (HANDLE)_beginthreadex(0, 0, ThreadProc, t, 4, &t->tid);
    if (t->thread == 0) {
        return -1;
    }
    wsprintfA(name, "PsxThread%02d", i);
    t->event = CreateEventA(0, 0, 0, name);
    ResetEvent(t->event);
    t->active = 1;
    ResumeThread(t->thread);
    return i;
}

extern "C" int CloseTh(int id)
{
    if (id == win32_current_thread->id) {
        win32_current_thread->quit = 1;
        return 1;
    }
    if (win32_threads[id].thread && win32_threads[id].active) {
        win32_threads[id].quit = 1;
        SetEvent(win32_threads[id].event);
        WaitForSingleObject(win32_threads[id].thread, -1);
        return 1;
    }
    return 0;
}

extern "C" int ChangeTh(int id)
{
    if (id == 0xFF000000) {
        if (!win32_main_thread.thread) {
            return 0;
        }
        SetEvent(win32_main_thread.event);
    } else {
        if (!win32_threads[id].thread) {
            return 0;
        }
        SetEvent(win32_threads[id].event);
    }
    CheckQuit();
    WaitForSingleObject(win32_current_thread->event, -1);
    ResetEvent(win32_current_thread->event);
    CheckQuit();
    return 1;
}

extern "C" int pc_thread_init(HANDLE thread)
{
    char name[0x100];

    InitializeCriticalSection(&win32_thread_lock);
    memset(win32_threads, 0, sizeof(win32_threads));
    if (thread == 0) {
        thread = GetCurrentThread();
    }
    win32_main_thread.thread = thread;
    win32_main_thread.id = 0xFF000000;
    win32_main_thread.func = 0;
    win32_main_thread.tid = 0;
    wsprintfA(name, "PsxThread%02d", 99);
    win32_main_thread.event = CreateEventA(0, 0, 0, name);
    ResetEvent(win32_main_thread.event);
    win32_current_thread = &win32_main_thread;
    return 1;
}

extern "C" void pc_thread_shutdown(void)
{
    int i;

    for (i = 0; i < 64; i++) {
        if (win32_threads[i].active) {
            CloseTh(i);
            WaitForSingleObject(win32_threads[i].thread, -1);
        }
        if (win32_threads[i].thread) {
            CloseHandle(win32_threads[i].thread);
            win32_threads[i].thread = 0;
        }
        if (win32_threads[i].event) {
            CloseHandle(win32_threads[i].event);
            win32_threads[i].event = 0;
        }
    }
    if (win32_main_thread.event) {
        CloseHandle(win32_main_thread.event);
        win32_main_thread.event = 0;
    }
    DeleteCriticalSection(&win32_thread_lock);
}

static unsigned __stdcall ThreadProc(void* arg)
{
    win32_current_thread = (Thread*)arg;
    WaitForSingleObject(win32_current_thread->event, -1);
    ResetEvent(win32_current_thread->event);
    CheckQuit();
    win32_current_thread->func();
    return 1;
}

extern "C" int EnterCriticalSection(void)
{
    if (win32_critical_section_entered) {
        return 0;
    }
    W32EnterCriticalSection(&win32_critical_section);
    win32_critical_section_entered = 1;
    return 1;
}

extern "C" void ExitCriticalSection(void)
{
    if (win32_critical_section_entered) {
        LeaveCriticalSection(&win32_critical_section);
        win32_critical_section_entered = 0;
    }
}

extern "C" int pc_cs_init(void)
{
    win32_critical_section_entered = 0;
    InitializeCriticalSection(&win32_critical_section);
    return 1;
}

extern "C" void pc_cs_delete(void)
{
    DeleteCriticalSection(&win32_critical_section);
}

extern "C" int pc_mem_init(void)
{
    scratchpad_base = (unsigned char*)malloc(0x400);
    win32_main_ram = (unsigned char*)malloc(0x200000);
    win32_reserved_memory = (unsigned char*)malloc(0x100);
    if (scratchpad_base == 0 || win32_main_ram == 0 || win32_reserved_memory == 0) {
        return 0;
    }
    memset(scratchpad_base, 0, 0x400);
    memset(win32_main_ram, 0, 0x200000);
    memset(win32_reserved_memory, 0, 0x100);
    return 1;
}

extern "C" void pc_mem_free(void)
{
    if (scratchpad_base) {
        free(scratchpad_base);
        scratchpad_base = 0;
    }
    if (win32_main_ram) {
        free(win32_main_ram);
        win32_main_ram = 0;
    }
    if (win32_reserved_memory) {
        free(win32_reserved_memory);
        win32_reserved_memory = 0;
    }
}

extern "C" int InitPAD(unsigned char* bufA, long lenA, unsigned char* bufB, long lenB)
{
    win32_pad_buffer_a = bufA;
    win32_pad_length_a = lenA;
    win32_pad_buffer_b = bufB;
    win32_pad_length_b = lenB;
    memset(win32_pad_buffer_a, 0, win32_pad_length_a);
    win32_pad_buffer_a[0] = 0;
    win32_pad_buffer_a[1] = 0x41;
    *(unsigned short*)(win32_pad_buffer_a + 2) = 0;
    memset(win32_pad_buffer_b, 0, win32_pad_length_b);
    win32_pad_buffer_b[0] = 0;
    win32_pad_buffer_b[1] = 0x41;
    *(unsigned short*)(win32_pad_buffer_b + 2) = 0;
    return 1;
}

extern "C" void ChangeClearPAD(int mode);

extern "C" int StartPAD(void)
{
    ChangeClearPAD(1);
    return 1;
}

extern "C" int StopPAD(void)
{
    ChangeClearPAD(1);
    return 1;
}

extern "C" void ChangeClearPAD(int mode)
{
}

static unsigned short pad_bits_12[16] = { 0x0000, 0x0800, 0x0100, 0x0900, 0x0000, 0x0800, 0x0100, 0x0900, 0x0000, 0x0800, 0x0100, 0x0900, 0x0000, 0x0800, 0x0100, 0x0900 };
static unsigned short pad_bits_8[16] = { 0x0000, 0x0001, 0x0002, 0x0003, 0x0004, 0x0005, 0x0006, 0x0007, 0x0008, 0x0009, 0x000A, 0x000B, 0x000C, 0x000D, 0x000E, 0x000F };
static unsigned short pad_bits_4[16] = { 0x0000, 0x0080, 0x0040, 0x00C0, 0x0020, 0x00A0, 0x0060, 0x00E0, 0x0010, 0x0090, 0x0050, 0x00D0, 0x0030, 0x00B0, 0x0070, 0x00F0 };
static unsigned short pad_bits_0[16] = { 0x0000, 0x1000, 0x4000, 0x5000, 0x8000, 0x9000, 0xC000, 0xD000, 0x2000, 0x3000, 0x6000, 0x7000, 0xA000, 0xB000, 0xE000, 0xF000 };

extern "C" int pc_pad_update(DWORD a, DWORD b)
{
    unsigned short v;

    if (win32_pad_buffer_a == 0 || win32_pad_buffer_b == 0) {
        return 0;
    }
    v = ~(pad_bits_0[a & 0xF] | pad_bits_12[(a >> 12) & 0xF] | pad_bits_4[(a >> 4) & 0xF] | pad_bits_8[(a >> 8) & 0xF]);
    *(unsigned short*)(win32_pad_buffer_a + 2) = (v << 8) | (v >> 8);
    v = ~(pad_bits_0[b & 0xF] | pad_bits_12[(b >> 12) & 0xF] | pad_bits_4[(b >> 4) & 0xF] | pad_bits_8[(b >> 8) & 0xF]);
    *(unsigned short*)(win32_pad_buffer_b + 2) = (v << 8) | (v >> 8);
    return 1;
}

extern "C" int PCinit(void)
{
    return 0;
}

static char* PCpath(char* name);

extern "C" int PCopen(char* name, int flags, int perms)
{
    DWORD access[3];
    HANDLE h;

    access[0] = 0x80000000;
    access[1] = 0x40000000;
    access[2] = 0xC0000000;
    h = CreateFileA(PCpath(name), access[flags], 1, 0, 3, 0x80, 0);
    if (h == (HANDLE)-1) {
        return -1;
    }
    return (int)h;
}

extern "C" int PCcreat(char* name, int perms)
{
    HANDLE h;

    h = CreateFileA(PCpath(name), 0x40000000, 0, 0, 2, 0x80, 0);
    if (h == (HANDLE)-1) {
        return -1;
    }
    return (int)h;
}

static DWORD seek_modes[3] = { 0, 1, 2 };

extern "C" int PClseek(int fd, int offset, int mode)
{
    return SetFilePointer((HANDLE)fd, offset, 0, seek_modes[mode]);
}

extern "C" int PCread(int fd, char* buf, int len)
{
    ReadFile((HANDLE)fd, buf, len, (DWORD*)&len, 0);
    return len;
}

extern "C" int PCwrite(int fd, char* buf, int len)
{
    WriteFile((HANDLE)fd, buf, len, (DWORD*)&len, 0);
    return len;
}

extern "C" int PCclose(int fd)
{
    return CloseHandle((HANDLE)fd);
}

static char* PCpath(char* name)
{
    return name;
}

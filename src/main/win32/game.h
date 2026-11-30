#ifndef GAME_H
#define GAME_H
#include "appwin.h"
#include "screen.h"
#include <string.h>
#include <vfw.h>

extern "C" {
extern int win32_sound_user_count;
HIMC __stdcall ImmGetContext(HWND hwnd);
HIMC __stdcall ImmAssociateContext(HWND hwnd, HIMC himc);
extern CRITICAL_SECTION win32_app_lock;
extern char win32_app_error_a[];
extern char win32_app_error_b[];
extern CRITICAL_SECTION win32_app_event_lock;
int snd_update_stream(int ch);
void snd_pause(void);
void snd_resume(void);
}

struct PadState;
class MovieHost;
class Timer;
typedef void (*TimerCallback)(Timer* timer);

class Timer {
public:
    Timer();
    ~Timer();
    void Set(int interval, int sleep, void* context, TimerCallback callback);
    int Start();
    void Pause();

    int paused;
    int busy;
    int running;
    unsigned long thread;
    int field_10;
    int alive;
    TimerCallback callback;
    void* context;
    int interval;
    int sleep;

    void* GetContext() { return context; }
};

class Pad {
public:
    Pad(int a, int b, int slot);
    Pad(int a, int b);
    ~Pad();
    int Read(PadState* out);
    void Alloc();
    int Bind(int button, int key);
    int SetDevice(int device);
    int index;
    void* slot;
};

struct AppWindowRef {
    void* vtable;
    int created;
    HWND hwnd;
};

class SoundObject {
public:
    SoundObject();
    ~SoundObject();
    static int Startup(int a, int b);
    static void Shutdown(int unused);
    static int Active() { return win32_sound_user_count > 0; }

    virtual int IsEnabled();
    virtual void Enable();
    virtual void Disable();
    virtual int IsLoaded();
    virtual int IsPlaying(int a);
    virtual void GetDuration();
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b, int c);
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b);
    virtual int LoadFile(int a, int b, int c);
    virtual int LoadFile(int a, int b);
    virtual int LoadResource(int a, int b);
    virtual int LoadLooped(int a, int b);
    virtual void Release();
    virtual int Play(int a);
    virtual void Stop(int voice);
    virtual void SetVolume(int volume, int voice);
    virtual void SetPan(int pan, int voice);
    virtual void SetFrequency(int voice, int frequency);

    int channel;
    int loaded;
    int enabled;
    int field_10;
};

class SoundStream : public SoundObject {
public:
    SoundStream();
    virtual ~SoundStream();
    int Open(int a, int b, char* name);
    int Open(char* name)
    {
        HWND hwnd;
        AppWindowRef* wnd0;
        HINSTANCE inst;

        wnd0 = (AppWindowRef*)win32_app->window;
        hwnd = wnd0->hwnd;
        inst = win32_app->instance;
        return Open((int)inst, (int)hwnd, name);
    }
    void Update()
    {
        if (enabled != 0 && loaded != 0) {
            snd_update_stream(channel);
        }
    }
    virtual int Play(int loop);
    virtual void SetVolume(int volume, int voice);
    virtual void SetPan(int pan, int voice);
    virtual void SetFrequency(int voice, int frequency);
    virtual int Replay();

    int loop;
};

class Movie {
public:
    Movie();
    ~Movie();
    int Init(HWND parent, HINSTANCE instance, MovieHost* host);
    void Close();
    int Open(char* path, LONG start);
    void Stop();
    int Update(int unused);
    void OnNotify(WPARAM device);
    void Play();
    void SetRepeat(int repeat);
    void Pause();
    void Resume();
    void OnMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    int IsShowing() { return open != 0 || (open == 0 && state == 6); }
    void SetWindow(int x, int y, int width, int height, int scale)
    {
        this->x = x;
        this->y = y;
        window_width = width;
        window_height = height;
        this->scale = scale;
    }
    LONG GetMode() { return SendMessageA(hwnd, MCIWNDM_GETMODEA, sizeof(mode_buf), (LPARAM)mode_buf); }

    int state;
    HINSTANCE instance;
    HWND parent;
    WORD device;
    int open;
    char path[MAX_PATH];
    HWND hwnd;
    int repeat;
    void* host;
    int scale;
    int width;
    int height;
    int window_width;
    int window_height;
    int x;
    int y;
    LONG position;
    int error;
    char mode_buf[0x100];
};

struct PadButton {
    DWORD buttons;
    BYTE data[0x24];
    PadButton() { memset(this, 0, sizeof(*this)); }
};

struct PadConfig {
    PadButton buttons[8];
    WORD count;
    WORD flags;

    PadConfig()
        : count(7)
        , flags(0)
    {
    }

    int IsEmpty() { return count == flags; }
    PadButton* Pop()
    {
        PadButton* p;

        p = 0;
        if (count != flags) {
            p = &buttons[count];
            count = (count + 1) & 7;
        }
        return p;
    }
    void Poll(Pad* pad)
    {
        PadButton* b;

        flags = (flags + 1) & 7;
        b = &buttons[flags];
        pad->Read((PadState*)b);
        if (flags == ((count + 8) & 7)) {
            count = (count + 1) & 7;
        }
    }
};

struct ScreenModeInfo {
    int width;
    int height;
    int bpp;
    int extra;
};

class ButtonState {
public:
    ButtonState()
        : current(0)
        , previous(0)
        , pressed(0)
    {
    }
    virtual void Update(DWORD value)
    {
        DWORD old;

        old = current;
        previous = old;
        current = value;
        pressed = current & ~old;
        released = old & ~current;
    }
    virtual DWORD GetPressed() { return pressed; }
    virtual DWORD GetReleased() { return released; }
    void Set(DWORD value)
    {
        previous = current;
        current = value;
        pressed = current & ~previous;
        released = previous & ~current;
    }

    DWORD current;
    DWORD previous;
    DWORD pressed;
    DWORD released;
};

inline HCURSOR GetCursorFor(int show)
{
    return show ? win32_cursor : win32_cursor_hidden;
}

inline void SetCursors(HCURSOR cursor, HCURSOR hidden)
{
    win32_cursor = cursor;
    win32_cursor_hidden = hidden;
}

inline void SetRectSize(RECT* rc, int width, int height)
{
    rc->left = 0;
    rc->top = 0;
    rc->right = width;
    rc->bottom = height;
}

class Game : public GameWindow {
public:
    Game(LPCSTR title, LPCSTR cls, int x, int y, HWND parent);
    ~Game();
    virtual void OnDestroy();
    virtual LRESULT OnSysCommand(WPARAM cmd, LPARAM lParam);
    virtual LRESULT OnCommand(WORD notify, WORD id, LPARAM ctl);
    virtual void OnActivateApp(BOOL active);
    virtual void OnPaint(HDC hdc);
    virtual LRESULT OnSize();
    virtual LRESULT OnMove();
    virtual void OnKeyDown(WPARAM key, LPARAM flags);
    virtual void OnKeyUp(WPARAM key, LPARAM flags);
    virtual LRESULT OnQueryNewPalette();
    virtual LRESULT WndProc();
    virtual void OnPauseChanged(int old);
    virtual int Frame(int arg);

    virtual int CreateInput();
    virtual int LoadConfig();
    virtual int SaveConfig();
    virtual int V45() { return 1; }
    virtual int GetFrameRate() { return 17; }
    virtual int GetTimerRate() { return 50; }
    virtual int SetDisplayMode(int fullscreen, int scale);
    virtual int InitScreen(int fullscreen, int* mode);
    virtual int SoundStartup();
    virtual int SoundShutdown();
    virtual Movie* GetMovie() { return &movie; }
    virtual int IsMoviePlaying() { return movie_active; }
    virtual int SetMovie(char* name, SIZE size);
    virtual int PlayMovie(char* name, SIZE size);
    virtual void CloseMovie() { movie.Close(); }
    virtual void OnDisplayChange(int changed);
    virtual void OnDisplayChanged();
    virtual int PlayStream(char* name, int loop);
    virtual void StopStream() { stream.IsPlaying(-1); }
    virtual void ReleaseStream()
    {
        SoundStream* s = &stream;
        s->Stop(-1);
        s->Release();
    }
    virtual void SetStreamVolume(int volume)
    {
        stream_volume = volume;
        stream.SetVolume(volume, 0);
    }
    virtual int StartTimers();
    virtual void StopTimers();
    virtual int ResumeTimers();
    virtual void PauseTimers();
    virtual int ReadInput();
    virtual void UpdateStream();
    static int TimerProc(Timer* timer);
    static int StreamTimerProc(Timer* timer);
    static BOOL CALLBACK AboutProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    virtual int GameFrame(DWORD b1, DWORD b2, DWORD b3) = 0;
    virtual int Render() = 0;
    virtual int MovieInput(DWORD k1, DWORD k2, DWORD k3);
    virtual int MovieFrame();
    void ClearScreen()
    {
        screen.Clear();
        screen.Flip();
        screen.Clear();
        screen.Flip();
        screen.Clear();
    }

    int fullscreen;
    int scale;
    SIZE size;
    int window_width;
    int window_height;
    int field_68;
    int field_6c;
    ScreenModeInfo mode;
    Screen screen;
    int sound_refs;
    Timer timer;
    Pad* pad2;
    int field_b4;
    Pad* pad1;
    PadConfig pads[3];
    int field_488;
    int field_48c;
    int field_490;
    int field_494;
    int field_498;
    int fkeys[12];
    int field_4cc;
    int field_4d0;
    Timer timer2;
    SoundStream stream;
    Movie movie;
    int movie_pending;
    char movie_name[0x104];
    SIZE movie_size;
    int movie_active;
    PALETTEENTRY palette_entries[256];
    int stream_volume;
};

#endif

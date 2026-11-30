#ifndef APPWIN_H
#define APPWIN_H
#include <windows.h>

struct IdleProc {
    void(__stdcall* func)(void* arg);
    void* arg;
};

class Window;
class App;

extern "C" {
extern char win32_config_name[];
extern App* win32_app;
extern HINSTANCE win32_app_host;
extern Window* win32_instance;
}

class App {
public:
    App(HINSTANCE instance, HINSTANCE prev, LPSTR cmdline, int show);
    ~App();
    virtual LPCSTR GetCompany() = 0;
    virtual LPCSTR GetTitle() = 0;
    virtual void Quit();

    static int MessageLoop(HWND hwnd, HACCEL accel, int* idle, IdleProc* proc);
    int Run();
    int PumpMessage(MSG* msg);
    int SetIdle(void(__stdcall* func)(void*), void* arg);
    int ClearIdle(void(__stdcall* func)(void*), void* arg);
    void Message(LPCSTR text, UINT type);
    void ShowMessage(int id, UINT type);
    HINSTANCE GetInstance() { return instance; }
    Window* GetWindow() { return window; }
    void SetWindow(Window* w) { window = w; }

    int active;
    HINSTANCE instance;
    HINSTANCE prev;
    HACCEL accel;
    int result;
    Window* window;
    HANDLE thread;
    DWORD thread_id;
    int idle;
    IdleProc idle_proc;
    char path[0x104];
};

class Window {
public:
    Window(LPCSTR cls, int x, int y, HWND parent)
        : created(0)
        , hwnd(0)
        , palette(0)
        , sizing(0)
    {
        win32_instance = this;
        hwnd = CreateWindowExA(WS_EX_APPWINDOW, cls, win32_config_name, WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX, x, y,
            CW_USEDEFAULT, 0, parent, 0, GetModuleHandleA(NULL), 0);
        if (hwnd != 0) {
            created = 1;
        }
        if (win32_app != 0 && win32_app->GetWindow() == 0) {
            win32_app->SetWindow(this);
        }
    }
    virtual void OnCreate();
    virtual void OnDestroy();
    virtual LRESULT OnSysCommand(WPARAM cmd, LPARAM lParam);
    virtual LRESULT OnCommand(WORD notify, WORD id, LPARAM ctl);
    virtual void OnActivateApp(BOOL active);
    virtual void OnEnable(BOOL enable);
    virtual void OnPaint(HDC hdc);
    virtual LRESULT OnSize();
    virtual LRESULT OnMove();
    virtual void OnMaximize();
    virtual void OnMinimize();
    virtual void OnRestoreSize();
    virtual void OnRestore();
    virtual void OnGetMinMaxInfo(MINMAXINFO* info);
    virtual void OnKeyDown(WPARAM key, LPARAM flags);
    virtual void OnKeyUp(WPARAM key, LPARAM flags);
    virtual int OnSysKeyDown(WPARAM key, LPARAM flags);
    virtual int OnSysKeyUp(WPARAM key, LPARAM flags);
    virtual void OnSetCursorClient();
    virtual void OnMenuClose();
    virtual void OnSetCursor();
    virtual void OnIdle();
    virtual void OnPaletteChanged(HWND hwnd);
    virtual LRESULT OnQueryNewPalette();
    virtual void OnLButtonDown(WPARAM keys, WORD x, WORD y);
    virtual void OnLButtonUp(WPARAM keys, WORD x, WORD y);
    virtual void OnMButtonDown(WPARAM keys, WORD x, WORD y);
    virtual void OnMButtonUp(WPARAM keys, WORD x, WORD y);
    virtual void OnRButtonDown(WPARAM keys, WORD x, WORD y);
    virtual void OnRButtonUp(WPARAM keys, WORD x, WORD y);
    virtual void OnMouseMove(WPARAM keys, WORD x, WORD y);
    virtual void OnEnterSizeMove();
    virtual void OnExitSizeMove();
    virtual LRESULT OnMciAborted(WORD device);
    virtual LRESULT OnMciSuccessful(WORD device);
    virtual LRESULT OnMciSuperseded(WORD device);
    virtual LRESULT OnMciFailure(WORD device);
    virtual LRESULT WndProc();

    static LRESULT CALLBACK StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
    static BOOL Register(LPCSTR name, HCURSOR cursor, HICON icon, LPCSTR menu, HBRUSH brush, WORD style);
    int Resize(UINT width, UINT height, BOOL repaint, int center, int force);
    static Window* FromHandle(HWND hwnd);
    void Message(LPCSTR text, UINT type);
    void ShowMessage(int id, UINT type);
    void Focus();
    HWND GetHwnd() { return hwnd; }
    int IsCreated() { return created; }
    void HideCaption()
    {
        LONG style;

        style = GetWindowLongA(hwnd, GWL_STYLE);
        SetWindowLongA(hwnd, GWL_STYLE, style & ~WS_CAPTION);
        SetWindowPos(hwnd, 0, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOCOPYBITS);
    }
    void ShowCaption()
    {
        LONG style;

        style = GetWindowLongA(hwnd, GWL_STYLE);
        SetWindowLongA(hwnd, GWL_STYLE, style | WS_CAPTION);
        SetWindowPos(hwnd, 0, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOZORDER | SWP_FRAMECHANGED | SWP_NOCOPYBITS);
    }

    int created;
    HWND hwnd;
    HPALETTE palette;
    UINT msg;
    WPARAM wParam;
    LPARAM lParam;
    int sizing;
};

#endif

#ifndef GAMEWINDOW_H
#define GAMEWINDOW_H
class GameWindow : public Window {
public:
    GameWindow(LPCSTR title, LPCSTR cls, int x, int y, HWND parent)
        : Window(cls, x, y, parent)
        , paused_a(0)
        , paused_b(1)
        , loop_func(0)
        , minimized(0)
        , title(title)
    {
        if (IsCreated()) {
            SetPause(0, 1);
        }
    }
    virtual void OnDestroy();
    virtual void OnActivateApp(BOOL active);
    virtual void OnEnable(BOOL enable);
    virtual LRESULT OnSize();
    virtual void OnRestore();
    virtual void OnSetCursorClient();
    virtual void OnMenuClose();
    virtual void OnSetCursor();
    virtual void V38() { }
    virtual int V39() { return 1; }
    virtual void OnPauseChanged(int old);
    virtual int Frame(int arg);

    void UpdateTitle();
    void SetPause(int value, int which);
    static void __stdcall IdleCallback(void* arg);
    int StartLoop(int func);
    int StopLoop();

    int paused_a;
    int paused_b;
    int loop_func;
    DWORD time_start;
    int field_30;
    DWORD time_34;
    DWORD time_38;
    int field_3c;
    int field_40;
    int field_44;
    int minimized;
    LPCSTR title;
};

extern "C" {
extern HCURSOR win32_cursor;
extern HCURSOR win32_cursor_hidden;
}
#endif

#include "appwin.h"
#include <string.h>

App::App(HINSTANCE instance, HINSTANCE prev, LPSTR cmdline, int show)
    : active(1), instance(instance), prev(prev), accel(0), window(0), idle(0)
{
    int i;
    int n;

    win32_app = this;
    win32_app_host = instance;
    DuplicateHandle(GetCurrentProcess(), GetCurrentThread(), GetCurrentProcess(), &thread, 0, FALSE, DUPLICATE_SAME_ACCESS);
    thread_id = GetCurrentThreadId();
    n = GetModuleFileNameA(this->instance, path, sizeof(path) - 1);
    if (n != 0) {
        strcpy(path, path);
        i = lstrlenA(path) - 1;
        while (i >= 0 && path[i] != '\\') {
            path[i] = 0;
            i--;
        }
    }
}

App::~App()
{
    if (thread != 0) {
        CloseHandle(thread);
        thread = 0;
    }
}

int App::MessageLoop(HWND hwnd, HACCEL accel, int* idle, IdleProc* proc)
{
    MSG msg;

    while (1) {
        if (PeekMessageA(&msg, 0, 0, 0, PM_REMOVE) && (accel == 0 || !TranslateAcceleratorA(hwnd, accel, &msg))) {
            TranslateMessage(&msg);
            DispatchMessageA(&msg);
            if (msg.message == WM_QUIT) {
                break;
            }
        }
        if (*idle == 0) {
            WaitMessage();
        } else {
            proc->func(proc->arg);
        }
    }
    return msg.wParam;
}

int App::Run()
{
    HWND hwnd;

    hwnd = window->hwnd;
    result = MessageLoop(hwnd, accel, &idle, &idle_proc);
    return result;
}

int App::PumpMessage(MSG* msg)
{
    HWND hwnd;

    hwnd = window->hwnd;
    if (PeekMessageA(msg, 0, 0, 0, PM_NOREMOVE)) {
        if (msg->message == WM_QUIT || msg->message == WM_DESTROY || msg->message == WM_CLOSE) {
            return 1;
        }
        PeekMessageA(msg, 0, 0, 0, PM_REMOVE);
        if (accel == 0 || !TranslateAcceleratorA(hwnd, accel, msg)) {
            TranslateMessage(msg);
            DispatchMessageA(msg);
        }
    }
    return 0;
}

int App::SetIdle(void(__stdcall* func)(void*), void* arg)
{
    if (idle == 0) {
        idle_proc.func = func;
        idle_proc.arg = arg;
        idle = 1;
        return 1;
    }
    return 0;
}

int App::ClearIdle(void(__stdcall* func)(void*), void* arg)
{
    if (idle != 0 && idle_proc.func == func && idle_proc.arg == arg) {
        idle_proc.func = 0;
        idle = 0;
        return 1;
    }
    return 0;
}

void App::Quit()
{
    PostQuitMessage(0);
}

void App::Message(LPCSTR text, UINT type)
{
    if (window != 0) {
        window->Message(text, type);
    } else {
        MessageBoxA(0, text, GetTitle(), type);
    }
}

void App::ShowMessage(int id, UINT type)
{
    char buf[0x200];

    if (window != 0) {
        window->ShowMessage(id, type);
    } else {
        LoadStringA(instance, id, buf, sizeof(buf) - 1);
        MessageBoxA(0, buf, GetTitle(), type);
    }
}

LRESULT CALLBACK Window::StaticWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    Window* w;

    w = FromHandle(hwnd);
    if (w == 0) {
        w = win32_instance;
        win32_instance = 0;
        w->hwnd = hwnd;
        SetWindowLongA(hwnd, 0, (LONG)w);
    }
    w->msg = msg;
    w->wParam = wParam;
    w->lParam = lParam;
    return w->WndProc();
}

BOOL Window::Register(LPCSTR name, HCURSOR cursor, HICON icon, LPCSTR menu, HBRUSH brush, WORD style)
{
    WNDCLASSA wc;

    wc.hCursor = cursor;
    wc.hIcon = icon;
    wc.lpszMenuName = menu;
    wc.hbrBackground = brush;
    wc.hInstance = GetModuleHandleA(NULL);
    wc.style = style;
    wc.lpszClassName = name;
    wc.cbWndExtra = 4;
    wc.cbClsExtra = 0;
    wc.lpfnWndProc = StaticWndProc;
    return RegisterClassA(&wc) != 0;
}

int Window::Resize(UINT width, UINT height, BOOL repaint, int center, int force)
{
    int sh2;
    RECT rw;
    int sw;
    RECT rc2;
    int fits;

    GetWindowRect(hwnd, &rw);
    GetClientRect(hwnd, &rc2);
    if (width != 0) {
        width += rw.right - rw.left - rc2.right;
    } else {
        width = rw.right - rw.left;
    }
    if (height != 0) {
        height += rw.bottom - rw.top - rc2.bottom;
    } else {
        height = rw.bottom - rw.top;
    }
    sw = GetSystemMetrics(SM_CXFULLSCREEN);
    sh2 = GetSystemMetrics(SM_CYFULLSCREEN);
    if (center != 0) {
        if (width != 0) {
            rw.left = (sw - width) / 2;
        }
        if (height != 0) {
            rw.top = (sh2 - height) / 2;
        }
    }
    if (rw.left + width > sw) {
        rw.left = sw - width;
        if (rw.left < 0) {
            rw.left = 0;
        }
    }
    if (rw.top + height > sh2) {
        rw.top = sh2 - height;
        if (rw.top < 0) {
            rw.top = 0;
        }
    }
    fits = (rw.left + width <= sw && rw.top + height <= sh2) ? 1 : 0;
    if (force != 0 || fits != 0) {
        MoveWindow(hwnd, rw.left, rw.top, width, height, repaint);
    }
    return fits;
}

Window* Window::FromHandle(HWND hwnd)
{
    return (Window*)GetWindowLongA(hwnd, 0);
}

void Window::Message(LPCSTR text, UINT type)
{
    LPCSTR title;

    title = win32_app->GetTitle();
    MessageBoxA(hwnd, text, title, type);
}

void Window::ShowMessage(int id, UINT type)
{
    char buf[0x200];
    App* app;
    LPCSTR title;

    app = win32_app;
    LoadStringA(app->instance, id, buf, sizeof(buf) - 1);
    title = win32_app->GetTitle();
    MessageBoxA(hwnd, buf, title, type);
}

LRESULT Window::WndProc()
{
    LRESULT r;
    PAINTSTRUCT ps;
    HDC hdc;
    Window* wnd;
    LPARAM menu6;
    UINT itemn;

    switch (msg) {
    case WM_CREATE:
        OnCreate();
        return 0;
    case WM_DESTROY:
        OnDestroy();
        if (win32_app != 0) {
            wnd = win32_app->window;
            if (wnd == this) {
                win32_app->Quit();
            }
        }
        return 0;
    case WM_NCDESTROY:
        r = DefWindowProcA(hwnd, msg, wParam, lParam);
        hwnd = 0;
        return r;
    case WM_ACTIVATEAPP:
        OnActivateApp(wParam);
        return 0;
    case WM_ENABLE:
        OnEnable(wParam);
        return 0;
    case WM_GETMINMAXINFO:
        OnGetMinMaxInfo((MINMAXINFO*)lParam);
        return 0;
    case WM_SIZE:
        return OnSize();
    case WM_MOVE:
        return OnMove();
    case WM_ENTERSIZEMOVE:
        OnEnterSizeMove();
        return 0;
    case WM_EXITSIZEMOVE:
        OnExitSizeMove();
        return 0;
    case WM_SYSCOMMAND:
        if (wParam == SC_RESTORE) {
            OnRestore();
            break;
        }
        return OnSysCommand(wParam, lParam);
    case WM_COMMAND:
        return OnCommand(HIWORD(wParam), LOWORD(wParam), lParam);
    case WM_KEYDOWN:
        OnKeyDown(wParam, lParam);
        return 0;
    case WM_KEYUP:
        OnKeyUp(wParam, lParam);
        return 0;
    case WM_SYSKEYDOWN:
        if (OnSysKeyDown(wParam, lParam)) {
            return 0;
        }
        break;
    case WM_SYSKEYUP:
        if (OnSysKeyUp(wParam, lParam)) {
            return 0;
        }
        break;
    case WM_PALETTECHANGED:
        OnPaletteChanged((HWND)wParam);
        return 0;
    case WM_QUERYNEWPALETTE:
        return OnQueryNewPalette();
    case WM_PAINT:
        hdc = BeginPaint(hwnd, &ps);
        OnPaint(hdc);
        EndPaint(hwnd, &ps);
        return 0;
    case WM_ERASEBKGND:
        return 1;
    case WM_SETCURSOR:
        if (HIWORD(lParam) == 0) {
            OnSetCursorClient();
        }
        OnSetCursor();
        break;
    case WM_MENUSELECT:
        itemn = HIWORD(wParam);
        menu6 = lParam;
        if (itemn == 0xFFFF && menu6 == 0) {
            OnMenuClose();
            InvalidateRect(hwnd, 0, FALSE);
        }
        break;
    case WM_LBUTTONDOWN:
        OnLButtonDown(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_LBUTTONUP:
        OnLButtonUp(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MBUTTONDOWN:
        OnMButtonDown(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MBUTTONUP:
        OnMButtonUp(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_RBUTTONDOWN:
        OnRButtonDown(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_RBUTTONUP:
        OnRButtonUp(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case WM_MOUSEMOVE:
        OnMouseMove(wParam, LOWORD(lParam), HIWORD(lParam));
        return 0;
    case MM_MCINOTIFY:
        switch (wParam) {
        case MCI_NOTIFY_ABORTED:
            return OnMciAborted(LOWORD(lParam));
        case MCI_NOTIFY_SUCCESSFUL:
            return OnMciSuccessful(LOWORD(lParam));
        case MCI_NOTIFY_SUPERSEDED:
            return OnMciSuperseded(LOWORD(lParam));
        case MCI_NOTIFY_FAILURE:
            return OnMciFailure(LOWORD(lParam));
        }
        break;
    }
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

void Window::OnRestore()
{
}

void Window::OnCreate()
{
}

void Window::OnDestroy()
{
}

LRESULT Window::OnSysCommand(WPARAM cmd, LPARAM lParam)
{
    return DefWindowProcA(hwnd, msg, wParam, this->lParam);
}

LRESULT Window::OnCommand(WORD notify, WORD id, LPARAM ctl)
{
    return DefWindowProcA(hwnd, msg, wParam, lParam);
}

void Window::OnPaint(HDC hdc)
{
}

void Window::OnMaximize()
{
}

void Window::OnMinimize()
{
}

void Window::OnRestoreSize()
{
}

void Window::OnGetMinMaxInfo(MINMAXINFO* info)
{
}

void Window::OnActivateApp(BOOL active)
{
}

void Window::OnEnable(BOOL enable)
{
}

void Window::OnMenuClose()
{
}

void Window::OnSetCursorClient()
{
}

void Window::OnKeyDown(WPARAM key, LPARAM flags)
{
}

void Window::OnKeyUp(WPARAM key, LPARAM flags)
{
}

int Window::OnSysKeyDown(WPARAM key, LPARAM flags)
{
    return 0;
}

int Window::OnSysKeyUp(WPARAM key, LPARAM flags)
{
    return 0;
}

void Window::OnLButtonDown(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnLButtonUp(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnMButtonDown(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnMButtonUp(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnRButtonDown(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnRButtonUp(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnMouseMove(WPARAM keys, WORD x, WORD y)
{
}

void Window::OnSetCursor()
{
    DefWindowProcA(hwnd, msg, wParam, lParam);
}

void Window::OnIdle()
{
}

LRESULT Window::OnMove()
{
    return 0;
}

LRESULT Window::OnSize()
{
    switch (wParam) {
    case SIZE_MAXIMIZED:
        OnMaximize();
        return 0;
    case SIZE_MINIMIZED:
        OnMinimize();
        return 0;
    case SIZE_RESTORED:
        OnRestoreSize();
        return 0;
    }
    return 0;
}

void Window::OnPaletteChanged(HWND hwnd)
{
    if (hwnd == this->hwnd) {
        return;
    }
    OnQueryNewPalette();
}

LRESULT Window::OnQueryNewPalette()
{
    HDC hdc8;
    UINT n;

    hdc8 = GetDC(hwnd);
    if (palette != 0) {
        SelectPalette(hdc8, palette, FALSE);
    }
    n = RealizePalette(hdc8);
    ReleaseDC(hwnd, hdc8);
    if (n != 0) {
        InvalidateRect(hwnd, 0, TRUE);
    }
    return n;
}

void Window::OnEnterSizeMove()
{
    sizing = 1;
}

void Window::OnExitSizeMove()
{
    sizing = 0;
}

LRESULT Window::OnMciAborted(WORD device)
{
    return 0;
}

LRESULT Window::OnMciSuccessful(WORD device)
{
    return 0;
}

LRESULT Window::OnMciSuperseded(WORD device)
{
    return 0;
}

LRESULT Window::OnMciFailure(WORD device)
{
    return 0;
}

void Window::Focus()
{
    SetFocus(hwnd);
}

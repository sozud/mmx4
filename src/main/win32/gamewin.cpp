#include "appwin.h"
#include <mmsystem.h>

void GameWindow::UpdateTitle()
{
    char buf[0x100];

    if (paused_b != 0) {
        wsprintfA(buf, "%s (Pause)", title);
    } else if (paused_a != 0) {
        wsprintfA(buf, "%s (Sleep)", title);
    } else {
        wsprintfA(buf, "%s", title);
    }
    SetWindowTextA(hwnd, buf);
}

void GameWindow::SetPause(int value, int which)
{
    int a;
    int b;
    HCURSOR cursork;
    int old;

    b = paused_b;
    a = paused_a;
    if (which != 0) {
        b = value;
    } else {
        a = value;
    }
    if (b != paused_b || a != paused_a) {
        old = paused_a + paused_b * 2;
        paused_a = a;
        paused_b = b;
        field_44 = 0;
        time_38 = timeGetTime();
        field_3c = 0;
        UpdateTitle();
        if (b != 0 || a != 0) {
            cursork = win32_cursor;
        } else {
            cursork = win32_cursor_hidden;
        }
        if (SetCursor(cursork) != cursork) {
            OnIdle();
        }
        OnPauseChanged(old);
    }
}

void __stdcall GameWindow::IdleCallback(void* arg)
{
    GameWindow* w;

    w = (GameWindow*)arg;
    if (w->paused_a + w->paused_b * 2 == 0) {
        w->Frame(0);
    } else {
        w->field_44 = 1;
    }
}

int GameWindow::StartLoop(int func)
{
    StopLoop();
    if (func != 0) {
        loop_func = func;
        field_44 = 1;
        field_40 = 0;
        field_3c = 0;
        field_30 = 0;
        time_start = timeGetTime();
        time_34 = time_start;
        time_38 = time_34;
        if (win32_app->SetIdle(IdleCallback, this)) {
            return 1;
        }
    }
    return 0;
}

int GameWindow::StopLoop()
{
    if (win32_app != 0) {
        win32_app->ClearIdle(IdleCallback, this);
    }
    return loop_func;
}

void GameWindow::OnSetCursor()
{
    POINT pt2;
    HCURSOR cursor;
    HWND h;

    GetCursorPos(&pt2);
    h = hwnd;
    ScreenToClient(h, &pt2);
    if (paused_a + paused_b * 2 != 0 || pt2.y < 0) {
        cursor = win32_cursor;
    } else {
        cursor = win32_cursor_hidden;
    }
    if (SetCursor(cursor) != cursor) {
        OnIdle();
    }
}

void GameWindow::OnActivateApp(BOOL active)
{
    if (minimized == 0 || active == 0) {
        SetPause(active == 0, 0);
    }
}

void GameWindow::OnEnable(BOOL enable)
{
    SetPause(enable == 0, 0);
}

void GameWindow::OnSetCursorClient()
{
    SetPause(1, 0);
}

void GameWindow::OnMenuClose()
{
    if (minimized == 0) {
        SetPause(0, 0);
    }
}

void GameWindow::OnRestore()
{
}

LRESULT GameWindow::OnSize()
{
    if (wParam == SIZE_MINIMIZED) {
        minimized = 1;
        SetPause(1, 0);
    } else if (minimized != 0) {
        sizing = 0;
        minimized = 0;
        SetPause(0, 0);
    }
    return Window::OnSize();
}

void GameWindow::OnPauseChanged(int old)
{
}

void GameWindow::OnDestroy()
{
    StopLoop();
}

int GameWindow::Frame(int arg)
{
    return 1;
}

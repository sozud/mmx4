#include "game.h"
#include "registry.h"
#include <stdio.h>

static const SIZE default_size = { 320, 240 };

Game::Game(LPCSTR title, LPCSTR cls, int x, int y, HWND parent)
    : GameWindow(title, cls, x, y, parent), size(default_size), sound_refs(0), pad2(0), field_b4(0), pad1(0),
      field_488(0), field_48c(0), field_490(0), field_494(0), movie_pending(0), movie_active(0), stream_volume(0)
{
    HIMC himc;

    InitializeCriticalSection(&win32_app_lock);
    InitializeCriticalSection(&win32_app_event_lock);
    if (IsCreated()) {
        himc = ImmGetContext(hwnd);
        if (himc != 0) {
            ImmAssociateContext(hwnd, 0);
        }
    }
}

Game::~Game()
{
    DeleteCriticalSection(&win32_app_lock);
    DeleteCriticalSection(&win32_app_event_lock);
}

int Game::CreateInput()
{
    if (!LoadConfig()) {
        goto fail;
    }
    pad1 = new Pad((int)win32_app->GetInstance(), (int)GetHwnd());
    pad2 = new Pad((int)win32_app->GetInstance(), (int)GetHwnd());
    if (pad1 == 0 || pad2 == 0) {
        goto fail;
    }
    memset(&field_498, 0, 0x3C);
    movie.Init(hwnd, win32_app_host, (MovieHost*)&screen);
    SoundObject::Startup((int)win32_app->GetInstance(), (int)GetHwnd());
    if (!StartTimers()) {
        goto fail;
    }
    return 1;
fail:
    return 0;
}

void Game::OnDestroy()
{
    GameWindow::OnDestroy();
    delete pad1;
    delete pad2;
    SaveConfig();
    StopTimers();
    movie.Close();
    while (SoundObject::Active()) {
        SoundObject::Shutdown(0);
    }
    screen.Release(1);
}

int Game::LoadConfig()
{
    Registry reg3(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), win32_app_error_a);
    char buf[0x104];
    reg3.GetString("ScreenMode", buf, sizeof(buf) - 1, "640,480,16");
    sscanf(buf, "%d,%d,%d", &mode.width, &mode.height, &mode.bpp);
    fullscreen = reg3.GetInt("FullScreen", 1);
    scale = reg3.GetInt("DoubleView", 1);
    return 1;
}

int Game::SaveConfig()
{
    Registry reg(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), win32_app_error_b);
    char buf[0x104];
    wsprintfA(buf, "%d,%d,%d", mode.width, mode.height, mode.bpp);
    reg.SetString("ScreenMode", buf);
    reg.SetInt("FullScreen", fullscreen);
    reg.SetInt("DoubleView", scale);
    return 1;
}

int Game::SetDisplayMode(int fs, int sc)
{
    RECT rc;
    ScreenModeInfo wm8;
    int ok;
    int div0;

    ok = 1;
    OnDisplayChange(fullscreen != fs);
    snd_pause();
    screen.Release(fullscreen != fs);
    scale = sc;
    field_490 = field_48c + 2000 / GetFrameRate();
    if (fs != 0) {
        fullscreen = 1;
        if (mode.bpp == 0) {
            mode.bpp = 16;
        }
        if (InitScreen(fullscreen, (int*)&mode)) {
            mode = *(ScreenModeInfo*)screen.GetMode();
            window_width = mode.width;
            window_height = mode.height;
            if (window_width < size.cx * 2 || window_height < size.cy * 2) {
                scale = 0;
            }
            HideCaption();
            SetCursors(GetCursorFor(1), 0);
            OnSetCursor();
            SetRectSize(&rc, GetSystemMetrics(SM_CXSCREEN), GetSystemMetrics(SM_CYSCREEN));
            screen.SetRect(&rc);
            screen.GetPalette(palette_entries, 0, 256);
            ClearScreen();
            snd_resume();
            div0 = scale ? 2 : 1;
            movie.SetWindow(mode.width / 2 - div0 * 160, mode.height / 2 - div0 * 120, 320, 240, div0);
            OnDisplayChanged();
            goto done;
        }
        screen.Release(1);
    }
    fullscreen = 0;
    window_width = size.cx << scale;
    window_height = size.cy << scale;
    wm8.width = window_width;
    wm8.height = window_height;
    wm8.bpp = 0;
    if (!InitScreen(fullscreen, (int*)&wm8)) {
        ok = 0;
        goto done;
    }
    ShowCaption();
    SetCursors(GetCursorFor(1), GetCursorFor(1));
    OnSetCursor();
    Resize(window_width, window_height, 1, 1, 1);
    GetClientRect(hwnd, &rc);
    ClientToScreen(hwnd, (POINT*)&rc.left);
    ClientToScreen(hwnd, (POINT*)&rc.right);
    screen.SetRect(&rc);
    screen.GetPalette(palette_entries, 0, 256);
    snd_resume();
    div0 = scale ? 2 : 1;
    movie.SetWindow(0, 0, window_width / div0, window_height / div0, div0);
    OnDisplayChanged();
done:
    return ok;
}

int Game::InitScreen(int fullscreen, int* mode)
{
    return screen.Init(hwnd, fullscreen, mode);
}

int Game::SetMovie(char* name, SIZE size)
{
    movie_pending = 1;
    strcpy(movie_name, name);
    movie_size = size;
    return 1;
}

int Game::PlayMovie(char* name, SIZE size)
{
    DWORD b3;
    DWORD b22;
    MSG msg8;
    DWORD b1;

    movie_active = 1;
    field_490 = field_48c;
    screen.GetPalette(palette_entries, 0, 256);
    PauseTimers();
    SoundShutdown();
    movie.Init(hwnd, win32_app_host, (MovieHost*)&screen);
    if (!movie.Open(name, 0)) {
        goto cleanup;
    }
    while (movie.IsShowing()) {
        Sleep(50);
        if (win32_app->PumpMessage(&msg8)) {
            break;
        }
        ReadInput();
        EnterCriticalSection(&win32_app_lock);
        if (!pads[0].IsEmpty()) {
            b1 = pads[0].Pop()->buttons;
            b22 = pads[1].Pop()->buttons;
        }
        LeaveCriticalSection(&win32_app_lock);
        MovieInput(b1, b22, 0);
        MovieFrame();
        if (movie.state == 2 && movie.GetMode() == MCI_MODE_STOP) {
            break;
        }
    }
    movie.Close();
cleanup:
    movie.Close();
    movie_active = 0;
    SoundStartup();
    ResumeTimers();
    ClearScreen();
    screen.SetPalette(palette_entries, 0, 256);
    if (movie.error != 0) {
        return 0;
    }
    return 1;
}

void Game::OnDisplayChange(int changed)
{
}

void Game::OnDisplayChanged()
{
}

int Game::SoundStartup()
{
    sound_refs++;
    if (sound_refs == 0) {
        SoundObject::Startup((int)win32_app->GetInstance(), (int)GetHwnd());
    }
    return sound_refs;
}

int Game::SoundShutdown()
{
    if (sound_refs == 0) {
        ReleaseStream();
        while (SoundObject::Active()) {
            SoundObject::Shutdown(0);
        }
    }
    sound_refs--;
    return sound_refs;
}

int Game::PlayStream(char* name, int loop)
{
    if (stream.IsLoaded()) {
        stream.Release();
    }
    if (!stream.Open(name)) {
        return 0;
    }
    stream.SetVolume(stream_volume, 0);
    stream.Play(loop);
    return 1;
}

int Game::StartTimers()
{
    timer.Set(GetFrameRate(), 1, this, (TimerCallback)TimerProc);
    timer2.Set(GetTimerRate(), 10, this, (TimerCallback)StreamTimerProc);
    return 1;
}

void Game::StopTimers()
{
    PauseTimers();
    timer2.Set(1000, 10, 0, 0);
    timer.Set(1000, 10, 0, 0);
}

int Game::ResumeTimers()
{
    return timer.Start() && timer2.Start();
}

void Game::PauseTimers()
{
    timer2.Pause();
    timer.Pause();
}

void Game::OnPaint(HDC hdc)
{
    RECT rc;

    if (paused_a + paused_b * 2 != 0) {
        GetClientRect(hwnd, &rc);
        FillRect(hdc, &rc, (HBRUSH)GetStockObject(BLACK_BRUSH));
    }
}

LRESULT Game::OnQueryNewPalette()
{
    if (movie.IsShowing()) {
        movie.Play();
    } else {
        screen.RestorePalette();
    }
    return 0;
}

LRESULT Game::WndProc()
{
    switch (msg) {
    case MCIWNDM_NOTIFYMODE:
    case MCIWNDM_NOTIFYERROR:
        movie.OnMessage(msg, wParam, lParam);
        break;
    case 0x464:
        break;
    }
    return Window::WndProc();
}

int Game::ReadInput()
{
    if (paused_a + paused_b * 2 != 0 || sizing != 0) {
        return 0;
    }
    EnterCriticalSection(&win32_app_lock);
    pads[0].Poll(pad1);
    pads[1].Poll(pad2);
    LeaveCriticalSection(&win32_app_lock);
    return 1;
}

int Game::TimerProc(Timer* timer)
{
    Game* g;
    Timer* t2;
    void* ctx2;

    t2 = timer;
    ctx2 = t2->context;
    g = (Game*)ctx2;
    g->ReadInput();
    return 0;
}

void Game::UpdateStream()
{
    EnterCriticalSection(&win32_app_event_lock);
    stream.Update();
    LeaveCriticalSection(&win32_app_event_lock);
}

int Game::StreamTimerProc(Timer* timer)
{
    Game* g;
    Timer* t2;
    void* ctx2;

    t2 = timer;
    ctx2 = t2->context;
    g = (Game*)ctx2;
    g->UpdateStream();
    return 0;
}

int Game::Frame(int arg)
{
    DWORD b25;
    DWORD b3;
    int got0;
    int empty1;
    int frames0;
    int tries8;
    int idle;
    int r;
    DWORD b1k;
    char text[0x40];
    HDC hdc;

    frames0 = 0;
    tries8 = 0;
    idle = 0;
    empty1 = 1;
    got0 = 0;
retry:
    if (IsMoviePlaying()) {
        Sleep(50);
        if (frames0 < 1) {
            ReadInput();
        }
        frames0++;
    }
    EnterCriticalSection(&win32_app_lock);
    empty1 = pads[0].IsEmpty();
    if (!empty1) {
        got0 = 1;
        b1k = pads[0].Pop()->buttons;
        b25 = pads[1].Pop()->buttons;
    }
    LeaveCriticalSection(&win32_app_lock);
    if (empty1) {
        if (!got0) {
            Sleep(1);
            tries8 = -1;
            idle++;
            if (idle < 60) {
                return 1;
            }
            goto next;
        }
        goto render;
    }
    field_48c++;
    if (movie_active == 0) {
        r = GameFrame(b1k, b25, 0);
    } else {
        r = MovieInput(b1k, b25, 0);
    }
    switch (r) {
    case 0:
        break;
    case 1:
        goto render;
    case 2:
        goto done;
    }
next:
    tries8++;
    if (tries8 < 5) {
        goto retry;
    }
    goto render;
render:
    field_488++;
    if (movie_active == 0) {
        if (field_494 > 0 && field_490 <= field_48c) {
            field_494--;
            screen.Clear();
        }
        Render();
    } else {
        if (movie.IsShowing()) {
            MovieFrame();
        }
        goto done;
    }
    if (field_490 > field_48c) {
        field_494 = 2;
        wsprintfA(text, "[%3dx%3d -%2dbit]", window_width, window_height, screen.GetMode()[2]);
        if (screen.GetSurface()->GetDC(&hdc) == DD_OK) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, 0x482020);
            TextOutA(hdc, 0, 1, text, lstrlenA(text));
            TextOutA(hdc, 2, 1, text, lstrlenA(text));
            TextOutA(hdc, 1, 0, text, lstrlenA(text));
            TextOutA(hdc, 1, 2, text, lstrlenA(text));
            SetTextColor(hdc, 0xFFB0B0);
            TextOutA(hdc, 1, 1, text, lstrlenA(text));
            screen.GetSurface()->ReleaseDC(hdc);
        }
    }
    screen.Flip();
done:
    return 1;
}

int Game::MovieInput(DWORD k1, DWORD k2, DWORD k3)
{
    static ButtonState a;
    static ButtonState b;
    static ButtonState c;
    DWORD p1;
    DWORD p2;
    DWORD p3;

    a.Set(k1);
    b.Set(k2);
    c.Set(k3);
    p1 = a.pressed;
    p2 = b.pressed;
    p3 = c.pressed;
    if ((p1 | p2 | p3) & 0xFFF0) {
        movie.Stop();
    }
    if (!movie.IsShowing()) {
        movie.Close();
        SoundStartup();
        ResumeTimers();
        ClearScreen();
        screen.SetPalette(palette_entries, 0, 256);
        movie_active = 0;
        return 2;
    }
    return 2;
}

int Game::MovieFrame()
{
    movie.Update(0);
    return 0;
}

LRESULT Game::OnSize()
{
    GameWindow::OnSize();
    return OnMove();
}

LRESULT Game::OnMove()
{
    RECT rc;
    int w;
    int h;

    Window::OnMove();
    if (screen.IsFullscreen()) {
        h = GetSystemMetrics(SM_CYSCREEN);
        w = GetSystemMetrics(SM_CXSCREEN);
        rc.left = 0;
        rc.top = 0;
        rc.right = w;
        rc.bottom = h;
    } else {
        GetClientRect(hwnd, &rc);
        ClientToScreen(hwnd, (POINT*)&rc.left);
        ClientToScreen(hwnd, (POINT*)&rc.right);
    }
    screen.SetRect(&rc);
    return 0;
}

void Game::OnPauseChanged(int old)
{
    if (old == 0) {
        snd_pause();
    } else {
        snd_resume();
    }
    movie.SetRepeat(old == 0);
}

void Game::OnActivateApp(BOOL active)
{
    int loop;
    HWND fg2;
    BOOL act;

    act = active;
    if (((paused_a + paused_b * 2) & 1) && act) {
        if (!screen.Restore()) {
            fg2 = GetForegroundWindow();
            if (fg2 == hwnd) {
                loop = StopLoop();
                PauseTimers();
                if (!SetDisplayMode(fullscreen, scale)) {
                    goto close;
                }
                StartLoop(loop);
                if (!ResumeTimers()) {
                    PauseTimers();
                    ShowMessage(0x2106, 0);
                    goto close;
                }
            }
        }
        ClearScreen();
        GameWindow::OnActivateApp(act);
        return;
    }
    if (act) {
        ClearScreen();
    }
    GameWindow::OnActivateApp(act);
    return;
close:
    SendMessageA(hwnd, WM_CLOSE, 0, 0);
}

void Game::OnKeyDown(WPARAM key, LPARAM flags)
{
    switch (key) {
    case VK_F4:
        if (fkeys[3] == 0) {
            fkeys[3] = 1;
            OnCommand(0, 0x2010, (LPARAM)hwnd);
        }
        break;
    case VK_F5:
        if (fkeys[4] == 0) {
            fkeys[4] = 1;
            OnCommand(0, 0x2013, (LPARAM)hwnd);
        }
        break;
    case VK_F6:
        if (fkeys[5] == 0) {
            fkeys[5] = 1;
            OnCommand(0, 0x2014, (LPARAM)hwnd);
        }
        break;
    case VK_F7:
        if (fkeys[6] == 0) {
            fkeys[6] = 1;
            OnCommand(0, 0x2011, (LPARAM)hwnd);
        }
        break;
    case VK_F9:
        if (fkeys[8] == 0) {
            fkeys[8] = 1;
        }
        break;
    }
}

void Game::OnKeyUp(WPARAM key, LPARAM flags)
{
    switch (key) {
    case VK_F1:
        fkeys[0] = 0;
        break;
    case VK_F2:
        fkeys[1] = 0;
        break;
    case VK_F3:
        fkeys[2] = 0;
        break;
    case VK_F4:
        fkeys[3] = 0;
        break;
    case VK_F5:
        fkeys[4] = 0;
        break;
    case VK_F6:
        fkeys[5] = 0;
        break;
    case VK_F7:
        fkeys[6] = 0;
        break;
    case VK_F8:
        fkeys[7] = 0;
        break;
    case VK_F9:
        fkeys[8] = 0;
        break;
    case VK_F10:
        fkeys[9] = 0;
        break;
    case VK_F11:
        fkeys[10] = 0;
        break;
    case VK_F12:
        fkeys[11] = 0;
        break;
    }
}

LRESULT Game::OnSysCommand(WPARAM cmd, LPARAM lParam)
{
    switch (cmd & 0xFFF0) {
    case SC_SCREENSAVE:
    case SC_MONITORPOWER:
        return 1;
    }
    return Window::OnSysCommand(cmd, lParam);
}

LRESULT Game::OnCommand(WORD notify, WORD id, LPARAM ctl)
{
    int sc;
    int fs2;
    ScreenModeInfo m1;
    ScreenModeInfo m2;
    int loopn;

    fs2 = fullscreen;
    sc = scale;
    switch ((short)id) {
    case 0x2010:
        if (movie.IsShowing()) {
            break;
        }
        fs2 = !fs2;
        goto change;
    case 0x2011:
        if (movie.IsShowing()) {
            break;
        }
        sc = !sc;
        goto change;
    case 0x2013:
        if (movie.IsShowing()) {
            break;
        }
        if (fs2 == 0 || screen.FindMode(0, (int*)&m1) < 0) {
            break;
        }
        sc = 1;
        mode = m1;
        goto change;
    case 0x2014:
        if (movie.IsShowing()) {
            break;
        }
        if (fs2 == 0 || screen.FindMode(1, (int*)&m2) < 0) {
            break;
        }
        mode = m2;
        goto change;
    change:
        PauseTimers();
        loopn = StopLoop();
        ClearScreen();
        if (!SetDisplayMode(fs2, sc)) {
            goto fail;
        }
        StartLoop(loopn);
        if (!ResumeTimers()) {
            PauseTimers();
            ShowMessage(0x2106, 0);
            goto fail;
        }
        break;
    fail:
        SendMessageA(hwnd, WM_CLOSE, 0, 0);
        break;
    case 0x2015:
        PostMessageA(hwnd, WM_CLOSE, 0, 0);
    }
    return 0;
}

BOOL CALLBACK Game::AboutProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            EndDialog(hwnd, 1);
        }
        break;
    case WM_INITDIALOG:
        return TRUE;
    }
    return FALSE;
}

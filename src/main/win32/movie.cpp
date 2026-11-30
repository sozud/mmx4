#include <windows.h>
#include <vfw.h>

class MovieHost {
public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void Refresh();
    virtual void v2C();
    virtual void Redraw();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void Release();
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

    int state;
    HINSTANCE instance;
    HWND parent;
    WORD device;
    int open;
    char path[MAX_PATH];
    HWND hwnd;
    int repeat;
    MovieHost* host;
    int scale;
    int width;
    int height;
    int window_width;
    int window_height;
    int x;
    int y;
    LONG position;
    int error;
};

Movie::Movie()
{
    instance = 0;
    parent = 0;
    host = 0;
    hwnd = 0;
    open = 0;
    state = 7;
    scale = 1;
    device = 0;
    width = 320;
    height = 240;
    window_width = 320;
    window_height = 240;
    y = 0;
    x = 0;
}

Movie::~Movie()
{
    Close();
}

int Movie::Init(HWND parent, HINSTANCE instance, MovieHost* host)
{
    this->instance = instance;
    this->parent = parent;
    this->host = host;
    repeat = 0;
    error = 0;
    return 1;
}

void Movie::Close()
{
    if (open != 0) {
        SendMessageA(hwnd, MCI_CLOSE, 0, 0);
        SendMessageA(hwnd, WM_CLOSE, 0, 0);
        open = 0;
        state = 7;
    }
}

int Movie::Open(char* path, LONG start)
{
    OFSTRUCT of;

    Stop();
    lstrcpyA(this->path, path);
    if (OpenFile(path, &of, OF_EXIST) == HFILE_ERROR) {
        error = 1;
        return 0;
    }
    position = start;
    open = 1;
    state = 0;
    error = 0;
    return 1;
}

void Movie::Stop()
{
    if (open != 0) {
        Close();
        open = 0;
        state = 6;
    }
}

int Movie::Update(int unused)
{
    RECT rect;

    switch (state) {
    case 0:
        host->Refresh();
        host->Redraw();
        host->Refresh();
        state = 1;
        break;
    case 1:
    case 5:
        host->Release();
        hwnd = MCIWndCreateA(parent, instance, 0x5000510F, path);
        if (hwnd == 0 || open == 0) {
            error = 2;
            open = 0;
            break;
        }
        SetClassLongA(hwnd, GCL_HCURSOR, 0);
        device = (WORD)SendMessageA(hwnd, MCIWNDM_GETDEVICEID, 0, 0);
        if (width >= window_width) {
            rect.left = 0;
            rect.right = window_width * scale;
        } else {
            rect.left = (window_width - width) / 2 * scale;
            rect.right = window_width * scale - rect.left;
        }
        if (height >= window_height) {
            rect.top = 0;
            rect.bottom = window_height * scale;
        } else {
            rect.top = (window_height - height) / 2 * scale;
            rect.bottom = window_height * scale - rect.top;
        }
        MoveWindow(hwnd, x, y, window_width * scale, window_height * scale, FALSE);
        SendMessageA(hwnd, MCIWNDM_PUT_DEST, 0, (LPARAM)&rect);
        if (state == 5) {
            SendMessageA(hwnd, MCI_SEEK, 0, position);
        }
        SendMessageA(hwnd, MCIWNDM_VALIDATEMEDIA, 0, 0);
        SendMessageA(hwnd, MCIWNDM_REALIZE, 0, 0);
        if (repeat == 0 && SendMessageA(hwnd, MCI_PLAY, 0, 0) != 0) {
            error = 3;
            open = 0;
            break;
        }
        state = 2;
        break;
    case 6:
        state = 7;
        break;
    case 4:
        host->Refresh();
        host->Redraw();
        host->Refresh();
        state = 5;
        break;
    }
    return 1;
}

void Movie::OnNotify(WPARAM device)
{
    if ((device & 0xFFFF) != this->device) {
        return;
    }
    if (open != 0) {
        SendMessageA(hwnd, WM_CLOSE, 0, 0);
        open = 0;
        state = 6;
    }
}

void Movie::Play()
{
    if (hwnd != 0) {
        SendMessageA(hwnd, MCIWNDM_REALIZE, 0, 0);
    }
}

void Movie::SetRepeat(int repeat)
{
    this->repeat = repeat;
    if (open != 0) {
        if (this->repeat != 0) {
            SendMessageA(hwnd, MCI_PAUSE, 0, 0);
        } else {
            SendMessageA(hwnd, MCI_PLAY, 0, 0);
            SendMessageA(hwnd, MCIWNDM_REALIZE, 0, 0);
        }
    }
}

void Movie::Pause()
{
    LONG mode;

    if (open != 0 && state != 3) {
        mode = SendMessageA(hwnd, MCIWNDM_GETMODEA, 0, 0);
        if (state == 2 && mode != MCI_MODE_PLAY) {
            return;
        }
        SendMessageA(hwnd, MCI_PAUSE, 0, 0);
        if (state != 4 && state != 5 && state != 0 && state != 1) {
            position = SendMessageA(hwnd, MCIWNDM_GETPOSITIONA, 0, 0);
        }
        SendMessageA(hwnd, WM_CLOSE, 0, 0);
        state = 3;
        if (host != 0) {
            host->Refresh();
            host->Redraw();
            host->Refresh();
        }
    }
}

void Movie::Resume()
{
    if (open != 0 && state == 3) {
        state = 4;
    }
}

void Movie::OnMessage(UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case MCIWNDM_NOTIFYERROR:
        error = 4;
        Stop();
        break;
    case MCIWNDM_NOTIFYMODE:
        if ((HWND)wParam == hwnd && lParam == MCI_MODE_STOP && state != 4 && state != 3 && state != 5) {
            Stop();
        }
        break;
    }
}

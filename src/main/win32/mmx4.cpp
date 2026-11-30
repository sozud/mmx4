#include "mmx4.h"

extern "C" {
int sub_403DA0(void);
void sub_403CF0(MMX4Game* game);
void sub_404610(void);
void sub_403400(void);
void sub_404720(void);
void sub_403D20(void);
void sub_487E30(void);
int sub_487DF0(void);
void sub_487E50(LPDIRECTDRAWSURFACE surface);
void sub_487F80(LPDIRECTDRAWSURFACE surface, int width, int height, int scale);
void sub_499930(void);
void sub_499A90(void);
void sub_499B40(void);
int sub_499AA0(void);
int sub_499A70(void);
int sub_499880(HANDLE thread);
void sub_499C60(DWORD keys, DWORD b3);
void sub_403C80(void);
void sub_404650(void);
char sub_404AA0(void);
void sub_403980(int a, int b, int c, int d, int e, int f, int g, int h, int i, int j);
void sub_404D00(int id);
void sub_4046C0(void);
void sub_404B20(int a);
void func_80012560(void);
extern char D_8013BD44;
extern char D_552B61;
extern char D_556EE0;
}

inline LPCSTR AppTitle()
{
    return win32_app->GetTitle();
}

int sub_401000(void)
{
    return sub_403DA0() != 0;
}

MMX4App::MMX4App(HINSTANCE instance, HINSTANCE prev, LPSTR cmdline, int show) : App(instance, prev, cmdline, show)
{
    HICON icon;

    win32_app = this;
    active = 0;
    if (prev == 0) {
        icon = LoadIconA(win32_app->instance, MAKEINTRESOURCE(0x66));
        SetCursors(LoadCursorA(0, IDC_ARROW), 0);
        if (!Window::Register("MEGAMAN_X4_CLASS", 0, icon, 0, 0, 0)) {
            return;
        }
    }
    active = 1;
}

extern "C" char* pc_get_data_path(void)
{
    return win32_config_path_d;
}

extern "C" char* pc_get_movie_path(void)
{
    return win32_config_path_a;
}

extern "C" char* pc_get_bgm_path(void)
{
    return win32_config_path_c;
}

extern "C" char* pc_get_se_path(void)
{
    return win32_config_path_b;
}

extern "C" char* pc_get_cd_drive(void)
{
    return win32_config_drive;
}

MMX4Game::MMX4Game(int x, int y, HWND parent)
    : Game(AppTitle(), "MEGAMAN_X4_CLASS", x, y, parent), state(0)
{
}

MMX4Game::~MMX4Game()
{
}

int MMX4Game::CreateInput()
{
    if (Game::CreateInput()) {
        keys.Poll(pad1, pad2);
        if (sub_499AA0() && sub_499A70() && sub_499880(win32_app->thread) && sub_487DF0()) {
            sub_403CF0(this);
            sub_401000();
            sub_404610();
            sub_403400();
            D_556EE0 = 0;
            return 1;
        }
    }
    return 0;
}

void MMX4Game::OnDestroy()
{
    sub_404720();
    sub_403D20();
    sub_487E30();
    sub_499930();
    sub_499A90();
    sub_499B40();
    Game::OnDestroy();
}

int MMX4Game::LoadConfig()
{
    char buf[0x104];

    if (!Game::LoadConfig()) {
        return 0;
    }
    Registry reg1(2, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), "");
    Registry reg2(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), "");

    reg1.GetString("CD Drive", buf, 0x103, "");
    strcpy(win32_config_drive, strlen(buf) > 0 ? buf : "D:\\");
    if (!FindFile(win32_config_drive, "", "X4.ID") && 0) {
        do {
            if (DialogBoxParamA(win32_app->instance, MAKEINTRESOURCE(0x6B), hwnd, (DLGPROC)DriveProc, 0) == IDCANCEL) {
                ShowMessage(0x3E8, 0);
                return 0;
            }
        } while (!FindFile(win32_config_drive, "", "X4.ID"));
    }

    reg1.GetString("DataPath", buf, 0x103, "");
    if (strlen(buf) > 0) {
        strcpy(win32_config_path_d, buf);
    } else {
        strcpy(win32_config_path_d, win32_app->path);
        strcat(win32_config_path_d, "ARC\\");
    }
    if (!FindFile(win32_config_path_d, "ARC\\", "CAPCOM.ARC")) {
        goto fail;
    }
    reg1.GetString("MoviePath", buf, 0x103, "");
    if (strlen(buf) > 0) {
        strcpy(win32_config_path_a, buf);
    } else {
        strcpy(win32_config_path_a, win32_app->path);
        strcat(win32_config_path_a, "STR\\");
    }
    if (!FindFile(win32_config_path_a, "STR\\", "CAPCOM.AVI")) {
        goto fail;
    }
    reg1.GetString("BgmPath", buf, 0x103, "");
    if (strlen(buf) > 0) {
        strcpy(win32_config_path_c, buf);
    } else {
        strcpy(win32_config_path_c, win32_app->path);
        strcat(win32_config_path_c, "BGM\\");
    }
    if (!FindFile(win32_config_path_c, "BGM\\", "BGM29.SE")) {
        goto fail;
    }
    reg1.GetString("SePath", buf, 0x103, "");
    if (strlen(buf) > 0) {
        strcpy(win32_config_path_b, buf);
    } else {
        strcpy(win32_config_path_b, win32_app->path);
        strcat(win32_config_path_b, "SE\\");
    }
    if (!FindFile(win32_config_path_b, "SE\\", "SE_COM.SEZ")) {
        goto fail;
    }
    easy_mode = reg2.GetInt("EasyMode", 0);
    keys.Load();
    return 1;
fail:
    ShowMessage(0x3EF, 0);
    return 0;
}

int MMX4Game::SaveConfig()
{
    if (!Game::SaveConfig()) {
        return 0;
    }
    Registry reg1(2, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), "");
    reg1.SetString("CD Drive", win32_config_drive);
    reg1.SetString("DataPath", win32_config_path_d);
    reg1.SetString("MoviePath", win32_config_path_a);
    reg1.SetString("BgmPath", win32_config_path_c);
    reg1.SetString("SePath", win32_config_path_b);
    Registry reg2(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), "");
    reg2.SetInt("EasyMode", easy_mode);
    keys.Save();
    return 1;
}

int MMX4Game::InitScreen(int fullscreen, int* mode)
{
    if (!Game::InitScreen(fullscreen, mode)) {
        return 0;
    }
    sub_487E50(screen.GetSurface());
    return 1;
}

int MMX4Game::SoundStartup()
{
    return Game::SoundStartup();
}

int MMX4Game::SoundShutdown()
{
    return Game::SoundShutdown();
}

int MMX4Game::ReadInput()
{
    if (!Game::ReadInput()) {
        return 0;
    }
    sub_403C80();
    return 1;
}

int MMX4Game::SetMovie(char* name, SIZE size)
{
    int r;

    r = Game::SetMovie(name, size);
    if (r) {
        state = 4;
    }
    return r;
}

void MMX4Game::OnKeyDown(WPARAM key, LPARAM flags)
{
    Game::OnKeyDown(key, flags);
}

int MMX4Game::OnSysKeyDown(WPARAM key, LPARAM flags)
{
    if (key == VK_F4 && (flags & 0x20000000)) {
        PostMessageA(hwnd, WM_CLOSE, 0, 0);
    }
    return 1;
}

int MMX4Game::GameFrame(DWORD b1, DWORD b2, DWORD b3)
{
    int result;
    DWORD k;

    result = 0;
    keys.Poll(pad1, pad2);
    k = keys.Translate(b1, b2);
    sub_499C60(k, b3);
    static ButtonState fkey;
    static ButtonState pad;
    pad.Update(k);
    fkey.Update(fkeys[8]);
    switch (state) {
    case 0:
        if (fkey.pressed && D_8013BD44 != 1 && !sub_404AA0()) {
            sub_403980(0, 0x22, 0, 0, 1, 0, 0, 0, 0, 0);
            result = 1;
            if (D_552B61) {
                state = 2;
                sub_404D00(0xA4);
            } else {
                state = 1;
                sub_404D00(0xA3);
            }
        }
        sub_4046C0();
        if (fkey.pressed) {
            stream.Stop(-1);
            if (D_552B61) {
                sub_404B20(0);
            } else {
                sub_404B20(1);
            }
        }
        break;
    case 1:
        PlayMovie(movie_name, movie_size);
        result = 2;
        state = 0;
        break;
    case 2:
        D_556EE0 = 1;
        if (fkey.pressed) {
            state = 0;
            D_556EE0 = 0;
            func_80012560();
            break;
        }
        if (pad.pressed) {
            state = 3;
        }
        break;
    case 3:
        D_556EE0 = 1;
        if (fkey.pressed) {
            PostMessageA(hwnd, WM_CLOSE, 0, 0);
            return 0;
        }
        if (pad.pressed) {
            state = 3;
        }
        break;
    case 4:
        if (k == 0) {
            state = 0;
            D_556EE0 = 0;
            dd_clear();
            dd_flip();
            dd_clear();
            stream.Replay();
        }
        break;
    }
    return result;
}

int MMX4Game::Render()
{
    if (D_556EE0 != 1) {
        sub_404650();
    }
    sub_487F80(screen.GetSurface(), window_width, window_height, scale);
    return 0;
}

int MMX4Game::FindFile(char* path, char* dir, char* file)
{
    char name[0x104];
    OFSTRUCT of;

    if (path[strlen(path) - 1] != '\\') {
        strcat(path, "\\");
    }
    wsprintfA(name, "%s%s", path, file);
    if (OpenFile(name, &of, OF_EXIST) != HFILE_ERROR) {
        return 1;
    }
    strcpy(path, win32_app->path);
    strcat(path, dir);
    if (path[strlen(path) - 1] != '\\') {
        strcat(path, "\\");
    }
    wsprintfA(name, "%s%s", path, file);
    if (OpenFile(name, &of, OF_EXIST) != HFILE_ERROR) {
        return 1;
    }
    strcpy(path, pc_get_cd_drive());
    strcat(path, dir);
    if (path[strlen(path) - 1] != '\\') {
        strcat(path, "\\");
    }
    wsprintfA(name, "%s%s", path, file);
    return OpenFile(name, &of, OF_EXIST) != HFILE_ERROR;
}

BOOL CALLBACK MMX4Game::DriveProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    char root[4] = "A:";
    int count;
    int items[32];
    char text[0x104];
    HWND combo;
    UINT type;
    int sel;

    switch (msg) {
    case WM_INITDIALOG:
        combo = GetDlgItem(hwnd, 0x3F0);
        count = 0;
        for (; root[0] <= 'Z' && count < 32; root[0]++) {
            type = GetDriveTypeA(root);
            if (type != 0 && type == DRIVE_CDROM) {
                items[count] = SendMessageA(combo, CB_ADDSTRING, 0, (LPARAM)root);
                if (items[count] != CB_ERR) {
                    if (root[0] == toupper(win32_config_drive[0])) {
                        SendMessageA(combo, CB_SETCURSEL, items[count], 0);
                    }
                    count++;
                }
            }
        }
        return TRUE;
    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK) {
            combo = GetDlgItem(hwnd, 0x3F0);
            sel = SendMessageA(combo, CB_GETCURSEL, 0, 0);
            SendMessageA(combo, CB_GETLBTEXT, sel, (LPARAM)text);
            win32_config_drive[0] = text[0];
            win32_config_drive[1] = ':';
            win32_config_drive[2] = '\\';
            win32_config_drive[3] = 0;
            EndDialog(hwnd, 1);
            return FALSE;
        }
        if (LOWORD(wParam) == IDCANCEL) {
            EndDialog(hwnd, 2);
        }
        break;
    }
    return FALSE;
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE prev, LPSTR cmdline, int show)
{
    int result;
    HANDLE mutex;
    MMX4Game* game;
    MMX4App* app;
    char text[0x200];

    app = 0;
    result = 0;
    mutex = 0;
    game = 0;
    if (strstr(cmdline, "-Version")) {
        wsprintfA(text, "%s\n%s - %s", "Version 1.0", __DATE__, __TIME__);
        MessageBoxA(0, text, "MEGAMAN X4", 0);
        goto done;
    }
    mutex = CreateMutexA(0, 0, "MEGAMAN X4");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        goto done;
    }
    app = new MMX4App(instance, prev, cmdline, show);
    if (app == 0 || !app->active) {
        LoadStringA(instance, 0x2101, text, 0x200);
        MessageBoxA(0, text, "MEGAMAN X4", 0);
        goto done;
    }
    game = new MMX4Game(CW_USEDEFAULT, 0, 0);
    if (game == 0) {
        LoadStringA(instance, 0x2101, text, 0x200);
        MessageBoxA(0, text, "MEGAMAN X4", 0);
        goto done;
    }
    if (!game->IsCreated() || !game->CreateInput()) {
        goto done;
    }
    if (!game->SetDisplayMode(game->fullscreen, game->scale)) {
        SendMessageA(game->GetHwnd(), WM_CLOSE, 0, 0);
        goto done;
    }
    ShowWindow(game->GetHwnd(), show);
    game->StartLoop(game->V45());
    if (!game->ResumeTimers()) {
        game->PauseTimers();
        game->ShowMessage(0x2106, 0);
        goto done;
    }
    result = app->Run();
done:
    if (mutex) {
        CloseHandle(mutex);
    }
    if (game) {
        delete game;
    }
    if (app) {
        delete app;
    }
    return result;
}

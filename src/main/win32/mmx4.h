#ifndef MMX4_H
#define MMX4_H
#include "game.h"
#include "registry.h"

extern "C" {
extern char win32_config_path_a[];
extern char win32_config_path_b[];
extern char win32_config_path_c[];
extern char win32_config_path_d[];
extern char win32_config_drive[];
extern char easy_mode;
}

struct KeyBind {
    WORD mask;
    int key;
};

struct PadKeyValue {
    BYTE key;
    int value;
    int extra;
};

struct PadKey {
    int id;
    PadKeyValue v;
};

class Pad;

class KeyConfig {
public:
    KeyConfig();
    virtual int Load();
    virtual int Save();
    virtual int Poll(Pad* pad1, Pad* pad2);
    virtual int BuildBindings();
    virtual DWORD Translate(DWORD b2, DWORD b1);
    virtual int IsSideWinder();
    virtual int HasJoystick();
    virtual int GetButtonCount();
    virtual DWORD GetButtons();
    virtual WORD GetKeyMask(int i);
    virtual void ResetKeys();
    virtual int FindKey(int key);
    virtual void SetKey(int key, int index);
    virtual void ResetPads();
    virtual BYTE GetPadKey(int i);
    virtual void SetPadKey(int i, BYTE key);
    virtual char Learn(char type, int index);
    virtual BYTE GetLabel(char type, int index);
    virtual char AnyPressed(char type);

    int dirty;
    KeyBind key_table[14];
    KeyBind key_table2[14];
    PadKey pad_table[14];
    KeyBind* keys;
    PadKey* pads;
    int joystick;
    int sidewinder;
    int buttons;
    DWORD current;
    DWORD extra;
};

class MMX4App : public App {
public:
    MMX4App(HINSTANCE instance, HINSTANCE prev, LPSTR cmdline, int show);
    virtual LPCSTR GetCompany() { return "CAPCOM"; }
    virtual LPCSTR GetTitle() { return "MEGAMAN X4"; }
};

class MMX4Game : public Game {
public:
    MMX4Game(int x, int y, HWND parent);
    ~MMX4Game();
    virtual void OnDestroy();
    virtual void OnKeyDown(WPARAM key, LPARAM flags);
    virtual int OnSysKeyDown(WPARAM key, LPARAM flags);
    virtual int CreateInput();
    virtual int LoadConfig();
    virtual int SaveConfig();
    virtual int InitScreen(int fullscreen, int* mode);
    virtual int SoundStartup();
    virtual int SoundShutdown();
    virtual int SetMovie(char* name, SIZE size);
    virtual int ReadInput();
    virtual int GameFrame(DWORD b1, DWORD b2, DWORD b3);
    virtual int Render();
    virtual int FindFile(char* path, char* dir, char* file);
    static BOOL CALLBACK DriveProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    int state;
    KeyConfig keys;
};

#endif

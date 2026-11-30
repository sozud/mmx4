#include "appwin.h"
#include <string.h>

void snd_set_pan(int ch, int pan, int voice);
void snd_set_volume(int ch, int volume, int voice);

extern "C" {
int snd_get_duration(int ch);
void snd_stop(int ch, int voice);
int snd_is_playing(int ch, int voice);
}

struct AppWindowRef {
    void* vtable;
    int created;
    HWND hwnd;
};

class SoundObject {
public:
    SoundObject();
    ~SoundObject();

    virtual int IsEnabled();
    virtual void Enable();
    virtual void Disable();
    virtual int IsLoaded();
    virtual int IsPlaying(int a) { return loaded && snd_is_playing(channel, a) ? 1 : 0; }
    virtual int GetDuration() { return snd_get_duration(channel); }
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b, int c);
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b);
    virtual int LoadFile(int a, int b, int c);
    virtual int LoadFile(int a, int b);
    virtual int LoadResource(int a, int b);
    virtual int LoadLooped(int a, int b);
    virtual void Release();
    virtual int Play(int a);
    virtual void Stop(int voice) { snd_stop(channel, voice); }
    virtual void SetVolume(int volume, int voice) { snd_set_volume(channel, volume, voice); }
    virtual void SetPan(int pan, int voice) { snd_set_pan(channel, pan, voice); }
    virtual void SetFrequency(int voice, int frequency);

    int channel;
    int loaded;
    int enabled;
    int field_10;
};

struct SoundDef {
    int sound;
    BYTE type;
    WORD param;
};

struct SoundBank {
    int loaded;
    int id;
};

struct SoundChannel {
    int sound;
    int voice;
};

struct SoundCue {
    int timer;
    BYTE bank;
    WORD id;
    BYTE pan;
    BYTE mode;
};

struct BankEntry {
    WORD id;
    BYTE type;
    char* name;
    WORD param;
};

struct BankFile {
    BankEntry* entries;
    char* name;
};

extern "C" {
extern int win32_bank_sound_count;
extern SoundDef win32_sound_definitions[6][512];
extern SoundBank win32_sound_banks[6];
extern SoundChannel win32_sound_channels[26];
extern SoundCue win32_sound_cue_timers[26];
extern BankFile win32_bank_files[];
extern char* win32_sound_wait_flag;
char* pc_get_se_path(void);
int wave_open(char* name, int mode);
void wave_close(void);
void* wave_find(char* name);
void wave_release(void* w);
int wave_read(void* w, void* buf, int size);
int wave_seek(void* w, int offset, int whence);
int wave_tell(void* w);
void func_80013404(int arg);
void func_800127C8(int n);
void func_800129A4(int n);
void sub_4044F0(int a, int b);
void sub_404500(int a, int b);
int sub_403CD0(void);
void sub_403BA0(BYTE ch);
char sub_403550(short id, WORD slot, char wait, int arg);
void sub_403830(WORD slot);
}

extern "C" {
SoundObject win32_bank_sounds[0x80];
}

extern "C" void sub_403400(void)
{
    int i;

    win32_bank_sound_count = 0;
    for (i = 0; i < 26; i++) {
        win32_sound_cue_timers[i].timer = -1;
    }
    memset(win32_sound_banks, 0, sizeof(win32_sound_banks));
    memset(win32_sound_definitions, 0, sizeof(win32_sound_definitions));
    memset(win32_sound_channels, 0, sizeof(win32_sound_channels));
}

extern "C" void sub_403460(void)
{
    int i;

    for (i = 0; i < 0x80; i++) {
        win32_bank_sounds[i].Release();
    }
    win32_bank_sound_count = 0;
    for (i = 0; i < 26; i++) {
        win32_sound_cue_timers[i].timer = -1;
    }
    memset(win32_sound_banks, 0, sizeof(win32_sound_banks));
    memset(win32_sound_definitions, 0, sizeof(win32_sound_definitions));
    memset(win32_sound_channels, 0, sizeof(win32_sound_channels));
}

extern "C" void sub_4034E0(void)
{
    int i;

    for (i = 0; i < 0x80; i++) {
        win32_bank_sounds[i].Release();
    }
    for (i = 0; i < 26; i++) {
        win32_sound_cue_timers[i].timer = -1;
    }
    memset(win32_sound_banks, 0, sizeof(win32_sound_banks));
    memset(win32_sound_definitions, 0, sizeof(win32_sound_definitions));
    memset(win32_sound_channels, 0, sizeof(win32_sound_channels));
}

extern "C" char sub_403550(short id, WORD slot, char wait, int arg)
{
    char path[0x104];
    BankEntry* p;
    BankEntry* e;
    SoundObject* s;
    void* w;
    void* buf;
    int idx;
    int size;
    int n;

    sub_403830(slot);
    win32_sound_banks[slot].loaded = 1;
    win32_sound_banks[slot].id = id;
    n = id;
    if (id >= 0x3F) {
        return -1;
    }
    strcpy(path, pc_get_se_path());
    if (win32_bank_files[n].entries == 0) {
        return -1;
    }
    strcat(path, win32_bank_files[n].name);
    if (!wave_open(path, 1)) {
        return -1;
    }
    if (wait == 1) {
        func_80013404(arg);
        func_800127C8(1);
    }
    e = win32_bank_files[n].entries;
    for (p = e; p->name != 0; e = ++p) {
        if (e->type & 1) {
            win32_sound_definitions[slot][e->id].sound = 0;
            win32_sound_definitions[slot][e->id].type = e->type;
            win32_sound_definitions[slot][e->id].param = e->param;
        } else {
            idx = sub_403CD0();
            if (idx == -1) {
                wave_close();
                return -1;
            }
            w = wave_find(e->name);
            if (w == 0) {
                continue;
            }
            wave_seek(w, 0, 2);
            size = wave_tell(w);
            wave_seek(w, 0, 0);
            size -= wave_tell(w);
            buf = GlobalLock(GlobalAlloc(0, size));
            if (buf != 0 && wave_read(w, buf, size)) {
                s = &win32_bank_sounds[idx];
                if (s->Load(win32_app->instance, ((AppWindowRef*)win32_app->window)->hwnd, (int)buf, 0x1A)) {
                    win32_bank_sound_count++;
                    win32_sound_definitions[slot][e->id].sound = idx + 1;
                    win32_sound_definitions[slot][e->id].type = e->type;
                    win32_sound_definitions[slot][e->id].param = e->param;
                }
            }
            if (buf != 0) {
                GlobalUnlock(GlobalHandle(buf));
                GlobalFree(GlobalHandle(buf));
            }
            wave_release(w);
        }
        if (wait == 1) {
            func_80013404(arg);
            func_800127C8(1);
        }
    }
    wave_close();
    return 0;
}

extern "C" void sub_403830(WORD slot)
{
    int i;

    if (win32_sound_banks[slot].loaded == 0) {
        return;
    }
    for (i = 0; i < 512; i++) {
        if (win32_sound_definitions[slot][i].sound != 0) {
            win32_bank_sounds[win32_sound_definitions[slot][i].sound - 1].Release();
            win32_sound_definitions[slot][i].sound = 0;
            win32_bank_sound_count--;
        }
        win32_sound_definitions[slot][i].type = 0;
        win32_sound_definitions[slot][i].param = 0;
    }
    win32_sound_banks[slot].loaded = 0;
}

extern "C" void sub_4038A0(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (win32_sound_banks[i].loaded != 0) {
            sub_403830(i);
            win32_sound_banks[i].loaded = 1;
        }
    }
}

extern "C" void sub_4038D0(void)
{
    int i;

    for (i = 0; i < 6; i++) {
        if (win32_sound_banks[i].loaded != 0) {
            goto reload;
        }
    }
    return;
reload:
    sub_4044F0(0, 0);
    if (*win32_sound_wait_flag == 0) {
        func_800129A4(8);
    }
    for (i = 0; i < 6; i++) {
        if (win32_sound_banks[i].loaded != 0) {
            win32_sound_banks[i].loaded = 0;
            sub_403550(win32_sound_banks[i].id, i, 1, 0);
        }
    }
    while (*win32_sound_wait_flag != 0) {
        func_80013404(0);
        func_800127C8(1);
    }
    sub_404500(0, 0);
}

extern "C" char sub_403980(BYTE bank, WORD id, int a3, char pan, char mode, int a6, int a7, int a8, int a9, BYTE ch)
{
    SoundDef* d;

    if (ch >= 26 || bank >= 6 || id >= 0x200) {
        return -1;
    }
    d = &win32_sound_definitions[bank][id];
    if (d->sound == 0 && d->type == 0) {
        return -1;
    }
    if (d->type == 1) {
        sub_403BA0(ch);
        return 0;
    }
    if (mode == 0) {
        win32_bank_sounds[d->sound - 1].SetPan((pan - 0x10) * 100, -1);
    } else {
        win32_bank_sounds[d->sound - 1].SetPan(0, -1);
    }
    win32_bank_sounds[d->sound - 1].SetVolume(0, -1);
    win32_sound_channels[ch].sound = d->sound;
    win32_sound_channels[ch].voice = win32_bank_sounds[d->sound - 1].Play(d->type == 2);
    if (d->type == 4) {
        win32_sound_cue_timers[ch].timer = (unsigned)win32_bank_sounds[d->sound - 1].GetDuration() / 17;
        win32_sound_cue_timers[ch].bank = bank;
        win32_sound_cue_timers[ch].id = d->param;
        win32_sound_cue_timers[ch].pan = pan;
        win32_sound_cue_timers[ch].mode = mode;
    }
    return 0;
}

extern "C" char sub_403B00(BYTE bank, WORD id)
{
    SoundDef* d;

    if (bank >= 6 || id >= 0x200) {
        return -1;
    }
    d = &win32_sound_definitions[bank][id];
    if (d->sound == 0 && d->type == 0) {
        return -1;
    }
    win32_bank_sounds[d->sound - 1].SetPan(0, -1);
    win32_bank_sounds[d->sound - 1].SetVolume(0, -1);
    win32_bank_sounds[d->sound - 1].Play(0);
    return 0;
}

extern "C" void sub_403BA0(BYTE ch)
{
    if (ch >= 26) {
        return;
    }
    SoundChannel* c;

    win32_sound_cue_timers[ch].timer = -1;
    c = &win32_sound_channels[ch];
    if (c->sound != 0 && c->voice != -1) {
        snd_stop(win32_bank_sounds[c->sound - 1].channel, c->voice);
        c->sound = 0;
        c->voice = -1;
    }
}

extern "C" char pc_spu_key_status(BYTE ch)
{
    if (ch >= 26) {
        return 0;
    }
    if (win32_sound_cue_timers[ch].timer >= 0) {
        return 1;
    }
    if (win32_sound_channels[ch].sound != 0 && win32_sound_channels[ch].voice != -1
        && win32_bank_sounds[win32_sound_channels[ch].sound - 1].IsPlaying(win32_sound_channels[ch].voice)) {
        return 1;
    }
    return 0;
}

extern "C" void sub_403C80(void)
{
    int i;

    for (i = 0; i < 26; i++) {
        if (win32_sound_cue_timers[i].timer >= 0 && --win32_sound_cue_timers[i].timer == -1) {
            sub_403980(win32_sound_cue_timers[i].bank, win32_sound_cue_timers[i].id, 0, win32_sound_cue_timers[i].pan,
                       win32_sound_cue_timers[i].mode, 0, 0, 0, 0, i);
        }
    }
}

extern "C" int sub_403CD0(void)
{
    int i;

    for (i = 0; i < 0x80; i++) {
        if (win32_bank_sounds[i].loaded == 0) {
            return i;
        }
    }
    return -1;
}

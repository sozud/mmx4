#include <windows.h>

struct AppWindow {
    void* vtable;
    int field_4;
    HWND hwnd;
};

struct App {
    void* vtable;
    int field_4;
    HINSTANCE instance;
    int field_c;
    int field_10;
    int field_14;
    AppWindow* window;
};

extern "C" {
extern int win32_sound_user_count;
extern App* win32_app;

int snd_init(int a, int b);
void snd_shutdown(void);
int snd_channel_used(int channel);
int snd_get_duration(int channel);
int snd_load(int a, int b, int channel, int c);
int snd_load_resource(int a, int channel, int b);
void snd_stop(int channel, int voice);
void snd_set_volume(int channel, int volume, int voice);
void snd_set_pan(int channel, int pan, int voice);
void snd_release(int channel);
void snd_set_frequency(int channel, int voice, int frequency);
int snd_is_playing(int channel, int a);
int snd_play(int channel, int a, int b);
}

class SoundObject {
public:
    SoundObject();
    ~SoundObject();
    static int Startup(int a, int b);
    static void Shutdown();

    virtual int IsEnabled() { return enabled; }
    virtual void Enable() { enabled = 1; }
    virtual void Disable() { Stop(-1); enabled = 0; }
    virtual int IsLoaded() { return loaded; }
    virtual int IsPlaying(int a) { return loaded && snd_is_playing(channel, a) ? 1 : 0; }
    virtual void GetDuration() { snd_get_duration(channel); }
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b, int c);
    virtual int Load(HINSTANCE instance, HWND hwnd, int a, int b);
    virtual int LoadFile(int a, int b, int c)
    {
        AppWindow* wnd;
        HWND hwnd_;

        wnd = win32_app->window;
        hwnd_ = wnd->hwnd;
        return Load((HINSTANCE)a, hwnd_, b, 0, c);
    }
    virtual int LoadFile(int a, int b)
    {
        HWND hwnd;
        AppWindow* wnd0;
        HINSTANCE inst;

        wnd0 = win32_app->window;
        hwnd = wnd0->hwnd;
        inst = win32_app->instance;
        return Load(inst, hwnd, a, 0, b);
    }
    virtual int LoadResource(int a, int b)
    {
        HWND hwnd;
        AppWindow* wnd0;
        HINSTANCE inst;

        wnd0 = win32_app->window;
        hwnd = wnd0->hwnd;
        inst = win32_app->instance;
        return Load(inst, hwnd, a, b);
    }
    virtual int LoadLooped(int a, int b)
    {
        HWND hwnd;
        AppWindow* wnd0;
        HINSTANCE inst;

        wnd0 = win32_app->window;
        hwnd = wnd0->hwnd;
        inst = win32_app->instance;
        return Load(inst, hwnd, a, 1, b);
    }
    virtual void Release();
    virtual int Play(int a);
    virtual void Stop(int voice) { snd_stop(channel, voice); }
    virtual void SetVolume(int volume, int voice) { snd_set_volume(channel, volume, voice); }
    virtual void SetPan(int pan, int voice) { snd_set_pan(channel, pan, voice); }
    virtual void SetFrequency(int voice, int frequency) { snd_set_frequency(channel, voice, frequency); }

    int channel;
    int loaded;
    int enabled;
};

SoundObject::SoundObject() : channel(-1), loaded(0), enabled(1)
{
}

SoundObject::~SoundObject()
{
    Release();
}

int SoundObject::Load(HINSTANCE instance, HWND hwnd, int a, int b, int c)
{
    if (loaded == 0) {
        channel = 0;
        if (win32_sound_user_count == 0) {
            if (snd_init((int)instance, (int)hwnd) == -1) {
                enabled = 0;
            }
        } else {
            for (channel = 0; channel < 256; channel++) {
                if (!snd_channel_used(channel)) {
                    break;
                }
            }
        }
        if (enabled != 0 && snd_load(a, b, channel, c)) {
            win32_sound_user_count++;
            loaded = 1;
        }
        return loaded;
    }
    return 0;
}

int SoundObject::Load(HINSTANCE instance, HWND hwnd, int a, int b)
{
    if (loaded == 0) {
        channel = 0;
        if (win32_sound_user_count == 0) {
            if (snd_init((int)instance, (int)hwnd) == -1) {
                enabled = 0;
            }
        } else {
            for (channel = 0; channel < 256; channel++) {
                if (!snd_channel_used(channel)) {
                    break;
                }
            }
        }
        if (enabled != 0 && snd_load_resource(a, channel, b)) {
            win32_sound_user_count++;
            loaded = 1;
        }
        return loaded;
    }
    return 0;
}

void SoundObject::Release()
{
    if (loaded != 0) {
        snd_release(channel);
        loaded = 0;
        win32_sound_user_count--;
        if (win32_sound_user_count == 0) {
            snd_shutdown();
        }
    }
}

int SoundObject::Play(int a)
{
    if (enabled != 0 && loaded != 0) {
        return snd_play(channel, a, -1);
    }
    return -1;
}

int SoundObject::Startup(int a, int b)
{
    int ret;

    ret = 1;
    if (win32_sound_user_count == 0) {
        ret = snd_init(a, b) != -1;
    }
    win32_sound_user_count++;
    return 1;
}

void SoundObject::Shutdown()
{
    win32_sound_user_count--;
    if (win32_sound_user_count == 0) {
        snd_shutdown();
    }
}

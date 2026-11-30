#include <windows.h>

extern "C" {
extern int win32_sound_user_count;
extern int win32_sound_object_count;
}

int snd_init(int a, int b);
int snd_channel_used(int channel);
int snd_open_stream(char* name, int channel);
int snd_play(int channel, int loop, int voice);
void snd_set_volume(int channel, int volume, int voice);
void snd_set_pan(int channel, int pan, int voice);
void snd_set_frequency(int channel, int voice, int frequency);
int snd_lock_init(void);
void snd_lock_free(void);

class SoundObject {
public:
    SoundObject();
    ~SoundObject();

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
};

class SoundStream : public SoundObject {
public:
    SoundStream();
    virtual ~SoundStream();
    int Open(int a, int b, char* name);
    virtual int Play(int loop);
    virtual void SetVolume(int volume, int voice) { snd_set_volume(channel, volume, 0); }
    virtual void SetPan(int pan, int voice) { snd_set_pan(channel, pan, 0); }
    virtual void SetFrequency(int voice, int frequency) { snd_set_frequency(channel, 0, frequency); }
    virtual int Replay();

    int field_10;
    int loop;
};

SoundStream::SoundStream() : loop(0)
{
    if (win32_sound_object_count == 0) {
        snd_lock_init();
    }
    win32_sound_object_count++;
}

SoundStream::~SoundStream()
{
    win32_sound_object_count--;
    if (win32_sound_object_count == 0) {
        snd_lock_free();
    }
}

int SoundStream::Open(int a, int b, char* name)
{
    if (loaded == 0) {
        channel = 0;
        if (win32_sound_user_count == 0) {
            if (snd_init(a, b) == -1) {
                enabled = 0;
            }
        } else {
            for (channel = 0; channel < 256; channel++) {
                if (!snd_channel_used(channel)) {
                    break;
                }
            }
        }
        if (enabled != 0 && snd_open_stream(name, channel)) {
            win32_sound_user_count++;
            loaded = 1;
        }
        return loaded;
    }
    return 0;
}

int SoundStream::Play(int loop)
{
    int r;

    this->loop = loop;
    if (enabled != 0 && loaded != 0 && (r = snd_play(channel, loop, -1)) > -1) {
        return -1;
    }
    return 0;
}

int SoundStream::Replay()
{
    int r;

    if (enabled != 0 && loaded != 0 && (r = snd_play(channel, loop, -1)) > -1) {
        return -1;
    }
    return 0;
}

#include <windows.h>
#include <mmsystem.h>
#include <dsound.h>
#include <string.h>

struct SoundStream {
    BYTE pad0[4];
    BYTE file[0x2C];
    LPDIRECTSOUNDBUFFER buffer;
    BYTE pad1[0x10];
    int finished;
    int loop;
    BYTE pad2[0x50 - 0x4C];
};

struct SoundSlot {
    int count;
    HGLOBAL hres;
    BYTE* data;
    int from_file;
    char name[MAX_PATH];
    int duration;
    int pan;
    int volume;
    int frequency;
    int max_buffers;
    int next;
    int loop;
    LPDIRECTSOUNDBUFFER buffers[28];
    int paused[28];
    int streaming;
    SoundStream* stream;
};

struct AppInfo {
    void* vtable;
    int field_4;
    HINSTANCE instance;
};

extern "C" {
extern int win32_sound_backend;
extern HINSTANCE win32_sound_context;
extern HWND win32_sound_window;
extern int win32_sound_active;
extern LPDIRECTSOUND win32_direct_sound;
extern int win32_sound_paused;
extern int win32_sound_next_stream;
extern CRITICAL_SECTION win32_sound_lock;
extern SoundSlot win32_sound_slots[256];
extern SoundStream win32_sound_streams[4];
extern AppInfo* win32_app;

int snd_init(HINSTANCE instance, HWND hwnd);
void snd_shutdown(void);
int snd_lock_init(void);
void snd_lock_free(void);
void snd_nop(void);
int snd_channel_used(int ch);
int snd_get_duration(int ch);
int snd_load_file(char* name, int ch, int max);
int snd_load_file_pack(char* name, int ch, int max);
int snd_load(char* name, int from_file, int ch, int max);
int snd_load_resource(BYTE* data, int ch, int max);
void snd_stop_all(int ch);
void snd_stop(int ch, int voice);
void snd_release(int ch);
void snd_release_all(void);
void snd_set_pan_all(int ch, int pan);
void snd_set_pan(int ch, int pan, int voice);
void snd_set_volume_all(int ch, int volume);
void snd_set_volume(int ch, int volume, int voice);
void snd_set_frequency(int ch, int voice, int frequency);
int snd_is_playing(int ch, int voice);
int snd_any_playing(int ch);
int snd_play_once(int ch);
int snd_play(int ch, int loop, int voice);
void snd_pause(void);
void snd_resume(void);
int snd_create_device(HWND hwnd);
void snd_free_buffers(int ch);
int snd_create_buffers(int ch);
int snd_parse_wave(BYTE* data, WAVEFORMATEX** format, BYTE** samples, DWORD* size);
int snd_fill_buffer(LPDIRECTSOUNDBUFFER buffer, BYTE* samples, DWORD size);
LPDIRECTSOUND snd_get_device(void);
int snd_open_stream(char* name, int ch);
void snd_release_stream(int ch);
int snd_update_stream(int ch);
int snd_start_stream(int ch);
void snd_close_stream(int ch);
BYTE* snd_read_file(char* name, DWORD* size);
void snd_free_file(BYTE* data);

void stream_update(SoundStream* stream);
int stream_open(LPDIRECTSOUND ds, SoundStream* stream, char* name);
void stream_close(void* file, SoundStream* stream);
}

int snd_init(HINSTANCE instance, HWND hwnd)
{
    if (win32_sound_backend != 0) {
        return win32_sound_backend;
    }
    if (win32_sound_context == 0) {
        win32_sound_context = instance;
    }
    win32_sound_window = hwnd;
    win32_sound_backend = -1;
    if (hwnd != 0 && snd_create_device(hwnd)) {
        win32_sound_backend = 2;
    }
    memset(win32_sound_slots, 0, sizeof(win32_sound_slots));
    return win32_sound_backend;
}

void snd_shutdown(void)
{
    if (win32_sound_active != 0) {
        snd_release_all();
    }
    if (win32_sound_backend == 2 && win32_direct_sound != 0) {
        win32_direct_sound->Release();
        win32_direct_sound = 0;
    }
    win32_sound_backend = 0;
}

int snd_lock_init(void)
{
    InitializeCriticalSection(&win32_sound_lock);
    return 1;
}

void snd_lock_free(void)
{
    DeleteCriticalSection(&win32_sound_lock);
}

void snd_nop(void)
{
}

int snd_channel_used(int ch)
{
    if (ch < 0 || ch >= 256) {
        return 0;
    }
    return win32_sound_slots[ch].count;
}

int snd_get_duration(int ch)
{
    if (ch < 0 || ch >= 256) {
        return 0;
    }
    return win32_sound_slots[ch].duration;
}

int snd_load_file(char* name, int ch, int max)
{
    return snd_load(name, 0, ch, max);
}

int snd_load_file_pack(char* name, int ch, int max)
{
    return snd_load(name, 1, ch, max);
}

int snd_load(char* name, int from_file, int ch, int max)
{
    HINSTANCE inst;
    int i;
    HRSRC res1;

    inst = win32_app->instance;
    if (win32_sound_backend == -1 || win32_sound_backend == 0) {
        return 0;
    }
    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count != 0) {
        return 0;
    }
    win32_sound_slots[ch].pan = 0;
    win32_sound_slots[ch].frequency = 0;
    win32_sound_slots[ch].volume = 0;
    win32_sound_slots[ch].from_file = from_file;
    win32_sound_slots[ch].hres = 0;
    win32_sound_slots[ch].max_buffers = max;
    win32_sound_slots[ch].loop = 0;
    win32_sound_slots[ch].streaming = 0;
    win32_sound_slots[ch].stream = 0;
    strcpy(win32_sound_slots[ch].name, name);
    if (win32_sound_slots[ch].max_buffers > 28) {
        win32_sound_slots[ch].max_buffers = 28;
    }
    for (i = 0; i < 28; i++) {
        win32_sound_slots[ch].paused[i] = 0;
    }
    switch (win32_sound_backend) {
    case 2:
        if (win32_sound_slots[ch].from_file != 0) {
            win32_sound_slots[ch].hres = 0;
            win32_sound_slots[ch].data = snd_read_file(win32_sound_slots[ch].name, 0);
            if (win32_sound_slots[ch].data == 0) {
                return 0;
            }
        } else {
            res1 = FindResourceA(inst, win32_sound_slots[ch].name, "WAVE");
            if (res1 == 0) {
                return 0;
            }
            win32_sound_slots[ch].hres = LoadResource(inst, res1);
            win32_sound_slots[ch].data = (BYTE*)LockResource(win32_sound_slots[ch].hres);
            if (win32_sound_slots[ch].data == 0) {
                return 0;
            }
        }
        win32_sound_slots[ch].count = snd_create_buffers(ch);
        if (win32_sound_slots[ch].count <= 0) {
            if (win32_sound_slots[ch].hres != 0) {
                FreeResource(win32_sound_slots[ch].hres);
                win32_sound_slots[ch].hres = 0;
            }
            if (win32_sound_slots[ch].from_file != 0) {
                snd_free_file(win32_sound_slots[ch].data);
            }
            return 0;
        }
        if (win32_sound_slots[ch].hres != 0) {
            FreeResource(win32_sound_slots[ch].hres);
            win32_sound_slots[ch].hres = 0;
        }
        if (win32_sound_slots[ch].from_file != 0) {
            snd_free_file(win32_sound_slots[ch].data);
        }
        break;
    }
    win32_sound_active = 1;
    return 1;
}

int snd_load_resource(BYTE* data, int ch, int max)
{
    int i;

    if (win32_sound_backend == -1 || win32_sound_backend == 0) {
        return 0;
    }
    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count != 0) {
        return 0;
    }
    win32_sound_slots[ch].pan = 0;
    win32_sound_slots[ch].frequency = 0;
    win32_sound_slots[ch].volume = 0;
    win32_sound_slots[ch].from_file = 0;
    win32_sound_slots[ch].hres = 0;
    win32_sound_slots[ch].max_buffers = max;
    win32_sound_slots[ch].loop = 0;
    win32_sound_slots[ch].streaming = 0;
    win32_sound_slots[ch].stream = 0;
    strcpy(win32_sound_slots[ch].name, "");
    for (i = 0; i < 28; i++) {
        win32_sound_slots[ch].paused[i] = 0;
    }
    switch (win32_sound_backend) {
    case 2:
        win32_sound_slots[ch].data = data;
        if (win32_sound_slots[ch].data == 0) {
            return 0;
        }
        win32_sound_slots[ch].count = snd_create_buffers(ch);
        if (win32_sound_slots[ch].count <= 0) {
            return 0;
        }
        break;
    }
    win32_sound_active = 1;
    return 1;
}

void snd_stop_all(int ch)
{
    int i;

    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count == 0) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        for (i = 0; i < win32_sound_slots[ch].count && i < 28; i++) {
            win32_sound_slots[ch].buffers[i]->Stop();
            win32_sound_slots[ch].buffers[i]->SetCurrentPosition(0);
        }
        break;
    }
}

void snd_stop(int ch, int voice)
{
    if (voice == -1) {
        snd_stop_all(ch);
        return;
    }
    if (ch < 0 || ch >= 256 || voice >= 28 || win32_sound_slots[ch].count == 0) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        if (voice < win32_sound_slots[ch].count) {
            win32_sound_slots[ch].buffers[voice]->Stop();
            win32_sound_slots[ch].buffers[voice]->SetCurrentPosition(0);
        }
        break;
    }
}

void snd_release(int ch)
{
    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count == 0) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        if (win32_sound_slots[ch].streaming == 0) {
            snd_free_buffers(ch);
        } else {
            snd_close_stream(ch);
        }
        break;
    }
    for (ch = 0; ch < 256; ch++) {
        if (win32_sound_slots[ch].count != 0) {
            return;
        }
    }
    win32_sound_active = 0;
}

void snd_release_all(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        snd_release(i);
    }
    win32_sound_active = 0;
}

void snd_set_pan_all(int ch, int pan)
{
    snd_set_pan(ch, pan, -1);
}

void snd_set_pan(int ch, int pan, int voice)
{
    LPDIRECTSOUNDBUFFER buf;
    DWORD status;

    if (ch < 0 || ch >= 256) {
        return;
    }
    win32_sound_slots[ch].pan = pan;
    if (voice >= 28 || win32_sound_slots[ch].count == 0) {
        return;
    }
    if (voice == -1) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        if (voice < win32_sound_slots[ch].count) {
            buf = win32_sound_slots[ch].buffers[voice];
            if (buf->GetStatus(&status) == DS_OK) {
                buf->SetPan(pan);
            }
        }
        break;
    }
}

void snd_set_volume_all(int ch, int volume)
{
    snd_set_volume(ch, volume, -1);
}

void snd_set_volume(int ch, int volume, int voice)
{
    LPDIRECTSOUNDBUFFER buf;
    DWORD status;

    if (ch < 0 || ch >= 256) {
        return;
    }
    win32_sound_slots[ch].volume = volume;
    if (voice >= 28 || win32_sound_slots[ch].count == 0) {
        return;
    }
    if (voice == -1) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        if (voice < win32_sound_slots[ch].count) {
            buf = win32_sound_slots[ch].buffers[voice];
            if (buf->GetStatus(&status) == DS_OK) {
                buf->SetVolume(volume);
            }
        }
        break;
    }
}

void snd_set_frequency(int ch, int voice, int frequency)
{
    LPDIRECTSOUNDBUFFER buf;
    DWORD status;

    if (ch < 0 || ch >= 256) {
        return;
    }
    win32_sound_slots[ch].frequency = frequency;
    if (voice >= 28 || win32_sound_slots[ch].count == 0) {
        return;
    }
    switch (win32_sound_backend) {
    case 2:
        if (voice < win32_sound_slots[ch].count) {
            buf = win32_sound_slots[ch].buffers[voice];
            if (buf->GetStatus(&status) == DS_OK) {
                buf->SetFrequency(frequency);
            }
        }
        break;
    }
}

int snd_is_playing(int ch, int voice)
{
    LPDIRECTSOUNDBUFFER buf4;
    int count;
    DWORD status;

    if (voice == -1) {
        return snd_any_playing(ch);
    }
    if (ch < 0 || ch >= 256 || voice >= 28 || win32_sound_slots[ch].count == 0) {
        return 0;
    }
    switch (win32_sound_backend) {
    case 2:
        count = win32_sound_slots[ch].count;
        if (count != 0) {
            buf4 = win32_sound_slots[ch].buffers[voice];
            if (buf4 != 0 && buf4->GetStatus(&status) == DS_OK && (status & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

int snd_any_playing(int ch)
{
    int count;
    LPDIRECTSOUNDBUFFER buf8;
    int i;
    int voice0;
    DWORD status;

    switch (win32_sound_backend) {
    case 2:
        count = win32_sound_slots[ch].count;
        if (count != 0) {
            voice0 = win32_sound_slots[ch].next;
            for (i = 0; i < count; i++) {
                voice0--;
                if (voice0 < 0) {
                    voice0 = count - 1;
                }
                buf8 = win32_sound_slots[ch].buffers[voice0];
                if (buf8->GetStatus(&status) == DS_OK && (status & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING) {
                    return 1;
                }
            }
        }
        break;
    }
    return 0;
}

int snd_play_once(int ch)
{
    return snd_play(ch, 0, -1);
}

int snd_play(int ch, int loop, int voice)
{
    LPDIRECTSOUNDBUFFER buf;
    DWORD status;
    HRESULT hrn;

    if (win32_sound_slots[ch].count == 0) {
        return -1;
    }
    win32_sound_slots[ch].loop = loop;
    switch (win32_sound_backend) {
    case 2:
        if (voice != -1) {
            win32_sound_slots[ch].next = voice;
        }
        if (win32_sound_slots[ch].next >= win32_sound_slots[ch].count) {
            win32_sound_slots[ch].next = 0;
        }
        if (win32_sound_slots[ch].streaming != 0) {
            win32_sound_slots[ch].stream->loop = loop;
            loop = 1;
        }
        buf = win32_sound_slots[ch].buffers[win32_sound_slots[ch].next];
        win32_sound_slots[ch].next++;
        if (buf->GetStatus(&status) == DS_OK) {
            if ((status & DSBSTATUS_PLAYING) == DSBSTATUS_PLAYING || (status & DSBSTATUS_LOOPING) == DSBSTATUS_LOOPING) {
                buf->Stop();
                buf->SetCurrentPosition(0);
            }
            buf->SetPan(win32_sound_slots[ch].pan);
            buf->SetVolume(win32_sound_slots[ch].volume);
            buf->SetFrequency(win32_sound_slots[ch].frequency);
            hrn = buf->Play(0, 0, loop != 0);
            if (hrn != DS_OK) {
                return -1;
            }
            return win32_sound_slots[ch].next - 1;
        }
        break;
    }
    return -1;
}

void snd_pause(void)
{
    int ch;
    int voice2;

    if (win32_sound_paused != 0) {
        return;
    }
    win32_sound_paused = 1;
    if (win32_sound_backend != 2) {
        return;
    }
    {
        for (ch = 0; ch < 256; ch++) {
            if (win32_sound_slots[ch].count == 0) {
                continue;
            }
            for (voice2 = 0; voice2 < 28; voice2++) {
                win32_sound_slots[ch].paused[voice2] = snd_is_playing(ch, voice2);
                snd_stop(ch, voice2);
            }
        }
    }
}

void snd_resume(void)
{
    int ch;
    int voice2;

    if (win32_sound_paused == 0) {
        return;
    }
    win32_sound_paused = 0;
    if (win32_sound_backend != 2) {
        return;
    }
    {
        for (ch = 0; ch < 256; ch++) {
            if (win32_sound_slots[ch].count == 0) {
                continue;
            }
            if (win32_sound_slots[ch].loop != 0 || win32_sound_slots[ch].streaming != 0) {
                for (voice2 = 0; voice2 < 28; voice2++) {
                    if (win32_sound_slots[ch].paused[voice2] != 0) {
                        snd_play(ch, win32_sound_slots[ch].loop, voice2);
                    }
                }
            }
        }
    }
}

int snd_create_device(HWND hwnd)
{
    DSBUFFERDESC desc;
    WAVEFORMATEX format7;
    LPDIRECTSOUNDBUFFER primary;

    if (win32_direct_sound != 0) {
        return 1;
    }
    {
        memset(&desc, 0, sizeof(desc));
        if (DirectSoundCreate(0, &win32_direct_sound, 0) == DS_OK) {
            memset(&format7, 0, sizeof(format7));
            format7.wFormatTag = WAVE_FORMAT_PCM;
            format7.nChannels = 2;
            format7.nSamplesPerSec = 22050;
            format7.nBlockAlign = 2;
            format7.nAvgBytesPerSec = format7.nSamplesPerSec * format7.nBlockAlign;
            format7.wBitsPerSample = 8;
            win32_direct_sound->SetCooperativeLevel(hwnd, DSSCL_PRIORITY);
            desc.dwSize = sizeof(desc);
            desc.dwFlags = DSBCAPS_PRIMARYBUFFER;
            desc.lpwfxFormat = 0;
            win32_direct_sound->CreateSoundBuffer(&desc, &primary, 0);
            primary->SetFormat(&format7);
            return 1;
        }
        return 0;
    }
}

void snd_free_buffers(int ch)
{
    int i;

    for (i = 0; i < win32_sound_slots[ch].count && i < 28; i++) {
        if (win32_sound_slots[ch].buffers[i] != 0) {
            win32_sound_slots[ch].buffers[i]->Stop();
            win32_sound_slots[ch].buffers[i]->Release();
            win32_sound_slots[ch].buffers[i] = 0;
        }
    }
    win32_sound_slots[ch].count = 0;
}

int snd_create_buffers(int ch)
{
    int created;
    LPDIRECTSOUNDBUFFER buf;
    DSBUFFERDESC desc;
    int i;
    int j;
    BYTE* samples2;

    created = 0;
    buf = 0;
    for (i = 0; i < 28; i++) {
        win32_sound_slots[ch].buffers[i] = 0;
    }
    memset(&desc, 0, sizeof(desc));
    if (snd_parse_wave(win32_sound_slots[ch].data, &desc.lpwfxFormat, &samples2, &desc.dwBufferBytes)) {
        desc.dwSize = sizeof(desc);
        desc.dwFlags = DSBCAPS_CTRLDEFAULT | DSBCAPS_STATIC;
        if (win32_direct_sound->CreateSoundBuffer(&desc, &buf, 0) == DS_OK
            && snd_fill_buffer(buf, samples2, desc.dwBufferBytes)) {
            win32_sound_slots[ch].buffers[0] = buf;
            created++;
            for (j = 1; j < win32_sound_slots[ch].max_buffers; j++) {
                if (win32_direct_sound->DuplicateSoundBuffer(buf, &win32_sound_slots[ch].buffers[j]) == DS_OK) {
                    created++;
                }
            }
            win32_sound_slots[ch].duration = desc.dwBufferBytes * 1000 / desc.lpwfxFormat->nAvgBytesPerSec;
        }
        return created;
    }
    return created;
}

int snd_parse_wave(BYTE* data, WAVEFORMATEX** format, BYTE** samples, DWORD* size)
{
    DWORD* p3;
    DWORD tag;
    DWORD len;
    DWORD* end2;

    if (format != 0) {
        *format = 0;
    }
    if (samples != 0) {
        *samples = 0;
    }
    if (size != 0) {
        *size = 0;
    }
    p3 = (DWORD*)data;
    if (*p3 != mmioFOURCC('R', 'I', 'F', 'F')) {
        return 0;
    }
    p3++;
    len = *p3;
    p3++;
    tag = *p3;
    p3++;
    if (tag != mmioFOURCC('W', 'A', 'V', 'E')) {
        return 0;
    }
    end2 = (DWORD*)((BYTE*)p3 + len - 4);
    while (p3 < end2) {
        tag = *p3;
        p3++;
        len = *p3;
        p3++;
        switch (tag) {
        case mmioFOURCC('f', 'm', 't', ' '):
            if (format != 0 && *format == 0) {
                if (len < sizeof(WAVEFORMAT)) {
                    return 0;
                }
                *format = (WAVEFORMATEX*)p3;
                if ((samples == 0 || *samples != 0) && (size == 0 || *size != 0)) {
                    return 1;
                }
            }
            break;
        case mmioFOURCC('d', 'a', 't', 'a'):
            if ((samples != 0 && *samples == 0) || (size != 0 && *size == 0)) {
                if (samples != 0) {
                    *samples = (BYTE*)p3;
                }
                if (size != 0) {
                    *size = len;
                }
                if (format == 0 || *format != 0) {
                    return 1;
                }
            }
            break;
        }
        p3 = (DWORD*)((BYTE*)p3 + ((len + 1) & ~1));
    }
    return 0;
}

int snd_fill_buffer(LPDIRECTSOUNDBUFFER buffer, BYTE* samples, DWORD size)
{
    void* ptr1;
    DWORD len1;
    void* ptr2;
    DWORD len2;

    if (buffer != 0 && samples != 0 && size != 0
        && buffer->Lock(0, size, &ptr1, &len1, &ptr2, &len2, 0) == DS_OK) {
        memcpy(ptr1, samples, len1);
        if (len2 != 0) {
            memcpy(ptr2, samples + len1, len2);
        }
        buffer->Unlock(ptr1, len1, ptr2, len2);
        return 1;
    }
    return 0;
}

LPDIRECTSOUND snd_get_device(void)
{
    return win32_direct_sound;
}

int snd_open_stream(char* name, int ch)
{
    HINSTANCE inst;
    int i;

    inst = win32_app->instance;
    if (win32_sound_backend != 2) {
        return 0;
    }
    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count != 0) {
        return 0;
    }
    win32_sound_slots[ch].pan = 0;
    win32_sound_slots[ch].from_file = 1;
    win32_sound_slots[ch].hres = 0;
    win32_sound_slots[ch].max_buffers = 1;
    win32_sound_slots[ch].loop = 0;
    win32_sound_slots[ch].streaming = 1;
    strcpy(win32_sound_slots[ch].name, name);
    for (i = 0; i < 28; i++) {
        win32_sound_slots[ch].paused[i] = 0;
    }
    win32_sound_slots[ch].hres = 0;
    win32_sound_slots[ch].data = 0;
    win32_sound_slots[ch].stream = &win32_sound_streams[win32_sound_next_stream++];
    win32_sound_next_stream = (win32_sound_next_stream + 1) % 4;
    win32_sound_slots[ch].count = snd_start_stream(ch);
    if (win32_sound_slots[ch].count == 0) {
        return 0;
    }
    win32_sound_active = 1;
    return 1;
}

void snd_release_stream(int ch)
{
    int i;

    if (win32_sound_backend != 2) {
        return;
    }
    if (ch < 0 || ch >= 256 || win32_sound_slots[ch].count == 0) {
        return;
    }
    snd_close_stream(ch);
    win32_sound_slots[ch].count = 0;
    for (i = 0; i < 256; i++) {
        if (win32_sound_slots[i].count != 0) {
            return;
        }
    }
    win32_sound_active = 0;
}

int snd_update_stream(int ch)
{
    SoundStream* stream5;
    int ret;

    ret = 0;
    EnterCriticalSection(&win32_sound_lock);
    if (win32_sound_backend != 2 || ch < 0 || ch >= 256 || win32_sound_slots[ch].count == 0) {
        goto done;
    }
    if (win32_sound_slots[ch].stream != 0) {
        stream5 = win32_sound_slots[ch].stream;
        stream_update(win32_sound_slots[ch].stream);
        if (win32_sound_slots[ch].stream->finished != 0) {
            snd_stop(ch, -1);
        }
    }
    ret = 1;
done:
    LeaveCriticalSection(&win32_sound_lock);
    return ret;
}

int snd_start_stream(int ch)
{
    int ok;
    SoundStream* st_;

    ok = 1;
    EnterCriticalSection(&win32_sound_lock);
    if (stream_open(win32_direct_sound, win32_sound_slots[ch].stream, win32_sound_slots[ch].name) == 0) {
        st_ = win32_sound_slots[ch].stream;
        win32_sound_slots[ch].buffers[0] = st_->buffer;
        goto done;
    }
    ok = 0;
done:
    LeaveCriticalSection(&win32_sound_lock);
    return ok;
}

void snd_close_stream(int ch)
{
    SoundStream* stream;

    EnterCriticalSection(&win32_sound_lock);
    stream = win32_sound_slots[ch].stream;
    stream->buffer = 0;
    snd_free_buffers(ch);
    stream_close(stream->file, stream);
    LeaveCriticalSection(&win32_sound_lock);
}

BYTE* snd_read_file(char* name, DWORD* size)
{
    LONG length;
    OFSTRUCT of;
    HFILE file4;
    BYTE* data2;

    file4 = OpenFile(name, &of, OF_SHARE_DENY_WRITE);
    if (file4 == HFILE_ERROR) {
        return 0;
    }
    length = _llseek(file4, 0, 2);
    _llseek(file4, 0, 0);
    data2 = (BYTE*)GlobalLock(GlobalAlloc(GMEM_FIXED, length));
    if (data2 == 0) {
        _lclose(file4);
        return 0;
    }
    if (_hread(file4, data2, length) < length) {
        GlobalUnlock(GlobalHandle(data2));
        GlobalFree(GlobalHandle(data2));
        _lclose(file4);
        return 0;
    }
    _lclose(file4);
    if (size != 0) {
        *size = length;
    }
    return data2;
}

void snd_free_file(BYTE* data)
{
    GlobalUnlock(GlobalHandle(data));
    GlobalFree(GlobalHandle(data));
}

#include "common.h"

#ifdef MMX4_WIN32
struct IDirectSoundBuffer;
struct IDirectSound;
struct Win32WaveFormat;

struct Win32SoundCriticalSection {
    void* debug_info;
    s32 lock_count;
    s32 recursion_count;
    void* owning_thread;
    void* lock_semaphore;
    u32 reserved;
};

struct Win32WaveChunk {
    u32 id;
    u32 size;
    u32 type;
    u32 data_offset;
    u32 flags;
};

struct Win32WaveStream {
    struct Win32WaveFormat* format;
    void* file;
    struct Win32WaveChunk data_chunk;
    struct Win32WaveChunk riff_chunk;
    struct IDirectSoundBuffer* buffer;
    u32 buffer_size;
    u32 next_write_offset;
    u32 played_bytes;
    u32 bytes_until_silence;
    s32 stopped;
    s32 looping;
    s32 end_of_file;
};

struct Win32SoundSlot {
    s32 buffer_count;
    void* resource_handle;
    u8* wave_data;
    s32 from_file;
    char filename[260];
    u32 duration_ms;
    s32 pan;
    s32 volume;
    u32 frequency;
    s32 max_buffers;
    s32 next_buffer;
    s32 looping;
    struct IDirectSoundBuffer* buffers[28];
    s32 was_playing[28];
    s32 streaming;
    struct Win32WaveStream* stream;
};

struct Win32SoundCriticalSection win32_sound_lock = { 0 };
struct Win32WaveStream win32_sound_streams[4] = { 0 };

struct Win32SoundSlot win32_sound_slots[256] = { 0 };

s32 win32_sound_backend = 0;
void* win32_sound_context = 0;
void* win32_sound_window = 0;
s32 win32_sound_active = 0;
struct IDirectSound* win32_direct_sound = 0;
s32 win32_sound_paused = 0;
s32 win32_sound_unused = 0;
s32 win32_sound_next_stream = 0;
#endif

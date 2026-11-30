#include "common.h"

#ifdef MMX4_WIN32
struct Win32SoundDefinition {
    s32 sound_index;
    u8 type;
    u16 value;
};

struct Win32SoundBank {
    s32 loaded;
    s32 table_index;
};

struct Win32SoundChannel {
    s32 sound_index;
    s32 buffer_index;
};

struct Win32BankSound {
    void* vtable;
    s32 slot;
    s32 loaded;
    s32 initialized;
    s32 unk10;
};

struct Win32SoundCueTimer {
    s32 frames_remaining;
    u8 bank;
    u16 sound_id;
    u8 volume;
    u8 mode;
};

struct Win32SoundDefinition win32_sound_definitions[6][512] = { 0 };
struct Win32SoundBank win32_sound_banks[6] = { 0 };
struct Win32SoundChannel win32_sound_channels[26] = { 0 };

struct Win32BankSound win32_bank_sounds[128] = { 0 };
struct Win32SoundCueTimer win32_sound_cue_timers[26] = { 0 };
s32 win32_bank_sound_count;
#endif

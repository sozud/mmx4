#include "test_runtime.h"
#ifdef VERSION_SATURN_PROTO
#include "saturn/platform.h"

#define QUEUE_BYTES 0x200
#define SEQUENCE_TABLE_OFFSET 0x80

enum {
    S_SEQ_START,
    S_SEQ_PAUSE,
    S_SEQ_CONTINUE,
    S_SEQ_VOLUME,
    S_SEQ_TEMPO,
    S_SEQ_CONTROL,
    S_MIX_PARAM,
    S_SET_EFFECT,
    S_PCM_CHANGE_NOW,
    S_MIX_PARAMS,
    S_STREAM_RESET,
    S_STREAM_READY,
    S_STREAM_VOLUME,
    S_SEQ_STATE,
    S_PAUSE_PLAYING,
    S_CONTINUE_PAUSED,
    S_MUTE_PLAYING,
    S_PLAYING_VOLUME,
    S_SET_MIX,
    S_CDDA_LEVEL,
};

struct SoundRow {
    u8 routine;
    u8 lock;
    u8 busy;
    u8 mode;
    u8 a, b, c, d;
};

static const u16 sequence_statuses[8] = { 0x0105, 0x0307, 0x0000, 0x0111, 0x0200, 0x0322, 0x01FF, 0x0300 };

static const struct SoundRow sound_rows[] = {
    { S_SEQ_START, 0, 0, 0, 3, 0x21, 0x42, 9 },
    { S_SEQ_START, 1, 0, 0, 3, 0x21, 0x42, 9 },
    { S_SEQ_START, 0, 1, 0, 3, 0x21, 0x42, 9 },
    { S_SEQ_PAUSE, 0, 0, 0, 5 },
    { S_SEQ_PAUSE, 1, 0, 0, 5 },
    { S_SEQ_PAUSE, 0, 1, 0, 5 },
    { S_SEQ_CONTINUE, 0, 0, 0, 6 },
    { S_SEQ_CONTINUE, 1, 0, 0, 6 },
    { S_SEQ_CONTINUE, 0, 1, 0, 6 },
    { S_SEQ_VOLUME, 0, 0, 0, 2, 0x64, 0x13 },
    { S_SEQ_VOLUME, 1, 0, 0, 2, 0x64, 0x13 },
    { S_SEQ_VOLUME, 0, 1, 0, 2, 0x64, 0x13 },
    { S_SEQ_TEMPO, 0, 0, 0, 4, 0xFE, 0x80 },
    { S_SEQ_TEMPO, 1, 0, 0, 4, 0xFE, 0x80 },
    { S_SEQ_TEMPO, 0, 1, 0, 4, 0xFE, 0x80 },
    { S_SEQ_CONTROL, 0, 0, 0, 1, 0x50, 0x07 },
    { S_SEQ_CONTROL, 1, 0, 0, 1, 0x50, 0x07 },
    { S_SEQ_CONTROL, 0, 1, 0, 1, 0x50, 0x07 },
    { S_MIX_PARAM, 0, 0, 0, 7, 5, 0x1B },
    { S_MIX_PARAM, 1, 0, 0, 7, 5, 0x1B },
    { S_MIX_PARAM, 0, 1, 0, 7, 5, 0x1B },
    { S_SET_EFFECT, 0, 0, 0, 0x0C },
    { S_SET_EFFECT, 1, 0, 0, 0x0C },
    { S_PCM_CHANGE_NOW, 0, 0, 0 },
    { S_PCM_CHANGE_NOW, 1, 0, 0 },
    { S_MIX_PARAMS, 0, 0, 0, 3, 5, 0x1C, 1 },
    { S_MIX_PARAMS, 0, 0, 0x80, 3, 5, 0x1C, 1 },
    { S_MIX_PARAMS, 0, 0, 0, 2, 5, 0x1C, 0 },
    { S_MIX_PARAMS, 0, 0, 0, 17, 5, 0x1C, 1 },
    { S_MIX_PARAMS, 0, 0, 0, 0, 5, 0x1C, 1 },
    { S_STREAM_RESET, 0, 0, 0 },
    { S_STREAM_READY, 0, 0, 0, 1 },
    { S_STREAM_READY, 0, 0, 0, 0 },
    { S_STREAM_VOLUME, 0, 0, 0, 0x5A },
    { S_SEQ_STATE, 0, 0, 0, 5 },
    { S_PAUSE_PLAYING, 0, 0, 0 },
    { S_CONTINUE_PAUSED, 0, 0, 0 },
    { S_MUTE_PLAYING, 0, 0, 0 },
    { S_PLAYING_VOLUME, 0, 0, 0, 0x33 },
    { S_SET_MIX, 0, 0, 0, 0x0E, 6 },
    { S_SET_MIX, 1, 0, 0, 0x0E, 6 },
    { S_SET_MIX, 0, 1, 0, 0x0E, 6 },
    { S_CDDA_LEVEL, 0, 0, 0, 3, 5 },
    { S_CDDA_LEVEL, 1, 0, 0, 3, 5 },
    { S_CDDA_LEVEL, 0, 1, 0, 3, 5 },
};

static const u32 sound_expected[][8] = {
#include "saturn_sound_proto_expected.inc"
};

static u8 sound_queue[QUEUE_BYTES] __attribute__((aligned(4)));

static u32 sound_hash(const volatile u8* data, u32 bytes)
{
    u32 h = 2166136261u, i;
    for (i = 0; i < bytes; i++)
        h = (h ^ data[i]) * 16777619u;
    return h;
}

static u32 sound_call(const struct SoundRow* r)
{
    static const struct SaturnSoundPcmParam param = { 2, 6, { 0, 0 }, 0x1234, 3, 5, 1, 7 };
    switch (r->routine) {
    case S_SEQ_START:
        return saturn_sound_seq_start(r->a, r->b, r->c, r->d);
    case S_SEQ_PAUSE:
        return saturn_sound_seq_pause(r->a);
    case S_SEQ_CONTINUE:
        return saturn_sound_seq_continue(r->a);
    case S_SEQ_VOLUME:
        return saturn_sound_seq_volume(r->a, r->b, r->c);
    case S_SEQ_TEMPO:
        return saturn_sound_seq_tempo(r->a, (s16)(r->b << 8 | r->c));
    case S_SEQ_CONTROL:
        return saturn_sound_seq_control(r->a, r->b, r->c);
    case S_MIX_PARAM:
        return saturn_sound_set_mix_param(r->a, r->b, r->c);
    case S_SET_EFFECT:
        return saturn_sound_set_effect(r->a);
    case S_PCM_CHANGE_NOW:
        return saturn_sound_pcm_change_now((struct SaturnSoundPcmParam*)&param);
    case S_MIX_PARAMS:
        saturn_sound_set_mix_params(r->a, r->b, r->c, r->d);
        return 0xEE;
    case S_STREAM_RESET:
        saturn_stream_reset();
        return 0xEE;
    case S_STREAM_READY:
        saturn_stream_status = r->a;
        return saturn_stream_ready();
    case S_STREAM_VOLUME:
        return saturn_stream_set_volume(r->a);
    case S_SEQ_STATE:
        return (u16)saturn_sound_seq_state(r->a);
    case S_PAUSE_PLAYING:
        saturn_sound_pause_playing();
        return 0xEE;
    case S_CONTINUE_PAUSED:
        saturn_sound_continue_paused();
        return 0xEE;
    case S_MUTE_PLAYING:
        saturn_sound_mute_playing();
        return 0xEE;
    case S_PLAYING_VOLUME:
        saturn_sound_set_playing_volume(r->a);
        return 0xEE;
    case S_SET_MIX:
        return saturn_sound_set_mix(r->a, r->b);
    case S_CDDA_LEVEL:
        return saturn_sound_cdda_level(r->a, r->b);
    }
    return 0xFFFF;
}

static u32 proto_sound(u32 row)
{
    const struct SoundRow* r = &sound_rows[row];
    volatile u8* table = saturn_sound_command_queue + SEQUENCE_TABLE_OFFSET;
    u8 saved[16];
    u32 seen[8], i;
    for (i = 0; i < 16; i++)
        saved[i] = table[i];
    for (i = 0; i < 8; i++) {
        table[i * 2] = (u8)(sequence_statuses[i] >> 8);
        table[i * 2 + 1] = (u8)sequence_statuses[i];
    }
    for (i = 0; i < QUEUE_BYTES; i++)
        sound_queue[i] = (i & 15) < 2 ? 0 : (u8)(0xA0 + i * 3);
    saturn_sound_command_queue = sound_queue;
    saturn_sound_command_slot = sound_queue;
    saturn_sound_command_lock = r->lock;
    saturn_sound_driver_busy = r->busy;
    saturn_sound_mode = r->mode;
    saturn_sound_total_volume = 0x0F;
    saturn_sound_pending_word = 0x1357;
    saturn_sound_fade.stream_level = 0x2468;
    saturn_stream_pitch = 0x0ABC;
    seen[0] = sound_call(r);
    seen[1] = (u32)(saturn_sound_command_slot - (volatile u8*)sound_queue);
    for (i = 0; i < 4; i++)
        seen[2 + i] = ((u32*)sound_queue)[i];
    seen[6] = sound_hash(sound_queue + 16, QUEUE_BYTES - 16);
    seen[7] = (u32)(u8)saturn_sound_command_lock | (u32)saturn_sound_driver_busy << 4 | (u32)saturn_sound_total_volume << 8
        | (u32)saturn_sound_pending_word << 16;
    seen[7] ^= (u32)saturn_sound_fade.stream_level << 13;
    for (i = 0; i < 16; i++)
        table[i] = saved[i];
    return c_test_observe(0, row, seen, sound_expected[row], 8);
}
#define PROTO_SOUND_CASES COUNT(sound_rows)
#else
#define PROTO_SOUND_CASES 0
#define proto_sound NULL
#endif

const struct CTestGroup c_test_groups[] = {
    { "proto_saturn_sound", 0, 0, PROTO_SOUND_CASES, proto_sound },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SOUND_CASES;

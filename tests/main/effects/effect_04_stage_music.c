#include "test_runtime.h"

#include "support/state_cases.h"
#ifndef VERSION_DEMO
void stage_music_load(struct EffectObj*);

#define MUSIC(step, stage_id, sub, loading, played, setup)                                                                                          \
    do {                                                                                                                                            \
        u8 stage = engine_obj.stage, substage = engine_obj.substage, busy = D_80173C84, seen = D_80171EA8, mode = D_801406AC, pending = D_8013BD40; \
        state_reset(step, 0, 0);                                                                                                                    \
        state_room.effect.active = 1;                                                                                                               \
        state_room.effect.state = 1;                                                                                                                \
        engine_obj.stage = stage_id;                                                                                                                \
        engine_obj.substage = sub;                                                                                                                  \
        D_80173C84 = loading;                                                                                                                       \
        D_80171EA8 = played;                                                                                                                        \
        setup;                                                                                                                                      \
        stage_music_load(&state_room.effect);                                                                                                       \
        engine_obj.stage = stage;                                                                                                                   \
        engine_obj.substage = substage;                                                                                                             \
        D_80173C84 = busy;                                                                                                                          \
        D_80171EA8 = seen;                                                                                                                          \
        D_801406AC = mode;                                                                                                                          \
        D_8013BD40 = pending;                                                                                                                       \
    } while (0)
#ifdef MMX4_SATURN
#include "saturn/platform.h"
#define SATURN_ONLY(statement) statement
#define BUSY_STEP 0x101u
#define PENDING_STEP 0x301u
#define DONE_STEP 0x2u
#else
#define SATURN_ONLY(statement)
#define BUSY_STEP 1u
#define PENDING_STEP 0x201u
#define DONE_STEP 0x302u
#endif
static void smu_busy(void)
{
    SATURN_ONLY(saturn_sound_command_lock = 1);
    MUSIC(0, 3, 1, 1, 0, 0);
    SATURN_ONLY(saturn_sound_command_lock = 0);
}
static void smu_highway_first(void) { MUSIC(0, 0xA, 0, 0, 0, 0); }
static void smu_highway_again(void) { MUSIC(0, 0xA, 0, 0, 1, 0); }
static void smu_fortress(void) { MUSIC(0, 0xC, 1, 0, 0, 0); }
static void smu_highway_second(void) { MUSIC(0, 0xA, 1, 0, 0, 0); }
static void smu_fortress_first(void) { MUSIC(0, 0xC, 0, 0, 0, 0); }
static void smu_played(void) { MUSIC(0, 3, 0, 0, 1, 0); }
static void smu_stage(void) { MUSIC(0, 3, 1, 0, 0, 0); }
static void smu_intro(void) { MUSIC(0, 3, 0, 0, 0, 0); }
static void smu_wait(void)
{
    SATURN_ONLY(saturn_archive_queue_busy = 1);
    MUSIC(2, 3, 1, 0, 0, (D_801406AC = 1, D_8013BD40 = 0));
    SATURN_ONLY(saturn_archive_queue_busy = 0);
}
static void smu_ready(void) { MUSIC(2, 3, 1, 0, 0, (D_801406AC = 2, D_8013BD40 = 0)); }
static void smu_pending(void) { MUSIC(2, 3, 1, 0, 0, (D_801406AC = 2, D_8013BD40 = 1)); }
static void smu_done(void) { MUSIC(3, 3, 1, 0, 0, 0); }

static void (*const stage_music_load_states_cases[])(void) = {
    smu_busy,
    smu_highway_first,
    smu_highway_again,
    smu_fortress,
    smu_played,
    smu_stage,
    smu_intro,
    smu_wait,
    smu_ready,
    smu_pending,
    smu_done,
    smu_highway_second,
    smu_fortress_first,
};
static const u32 stage_music_load_states_expected[] = {
    BUSY_STEP,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x101u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x101u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x201u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    PENDING_STEP,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    DONE_STEP,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x101u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x301u,
    1u,
    0u,
    0u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
};

static u32 test_stage_music_load_states(u32 row)
{
    return object_run(stage_music_load_states_cases[row], row, &stage_music_load_states_expected[row * 10]);
}

#define STAGE_MUSIC_LOAD_CASES COUNT(stage_music_load_states_cases)
#else
#define STAGE_MUSIC_LOAD_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_8009AC6C_demo(struct EffectObj*);
#define SM_FADING ((volatile s16*)0x060641C6)
#define SM_RUN(arg) (void (*)(void)) func_8009AC6C_demo, PP_VOID, (arg)
#define SM_STEP(n) PS(struct EffectObj, unk5, n)
static const struct ProtoPoke proto_music_base[] = { PS(struct EffectObj, id, 4), PS(struct EffectObj, state, 1) };
static const struct ProtoObjectRow proto_music_rows[] = {
    { SM_RUN(0), { SM_STEP(0) } },
    { SM_RUN(0), { SM_STEP(1), PP_ENG(stage, 1) } },
    { SM_RUN(0), { SM_STEP(2) } },
    { SM_RUN(0), { SM_STEP(3), PP_ENG(stage, 0) } },
    { SM_RUN(0), { SM_STEP(3), PP_ENG(stage, 1) } },
    { SM_RUN(0), { SM_STEP(4) } },
};
static const u32 proto_music_expected[][8] = {
#include "effect_04_stage_music_proto_expected.inc"
};
static void proto_music_setup(void* object, u32 row)
{
    u32 arg = (u32)proto_music_rows[row].arg;
    (void)object;
    *SM_FADING = arg & 1;
    saturn_archive_queue_busy = (arg & 2) != 0;
    D_80171EA8 = (arg & 4) != 0;
}
static u32 proto_music_extra(u32 result)
{
    return result ^ (u32)D_80171EA8 << 8 ^ (u32)saturn_archive_queue_busy << 16;
}
static u32 proto_music(u32 row)
{
    proto_object_extra = proto_music_extra;
    return proto_object_case_at(1, row, proto_music_rows, proto_music_expected, proto_music_base,
        COUNT(proto_music_base), NULL, proto_music_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
}
#define SM_PLAYING ((volatile u16*)0x06064208)
#define SM_QUEUE ((char* const*)0x060566AC)
#define SM_QUEUE_WRITE (*(volatile u8*)0x060566ED)
static u8 proto_music_queue_write;
static const struct ProtoObjectRow proto_music_more_rows[] = {
    { SM_RUN(4), { SM_STEP(0) } },
    { SM_RUN(0), { SM_STEP(1), PP_ENG(stage, 10) } },
};
static const u32 proto_music_more_expected[][8] = {
#include "effect_04_stage_music_more_proto_expected.inc"
};
static void proto_music_more_setup(void* object, u32 row)
{
    u32 arg = (u32)proto_music_more_rows[row].arg;
    (void)object;
    *SM_FADING = 0;
    *SM_PLAYING = 0;
    saturn_archive_queue_busy = 0;
    D_80171EA8 = (arg & 4) != 0;
    proto_music_queue_write = SM_QUEUE_WRITE;
}
static u32 proto_music_more_extra(u32 result)
{
    const char* name;
    if (SM_QUEUE_WRITE == proto_music_queue_write)
        return proto_music_extra(result);
    name = SM_QUEUE[(SM_QUEUE_WRITE - 1) & 15];
    return proto_music_extra(result) ^ (u32)(u8)name[2] << 24;
}
static u32 proto_music_more(u32 row)
{
    u32 seen;
    proto_object_extra = proto_music_more_extra;
    seen = proto_object_case_at(2, row, proto_music_more_rows, proto_music_more_expected, proto_music_base,
        COUNT(proto_music_base), NULL, proto_music_more_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_MUSIC_CASES COUNT(proto_music_rows)
#define PROTO_MUSIC_MORE_CASES COUNT(proto_music_more_rows)
#else
#define PROTO_MUSIC_CASES 0
#define PROTO_MUSIC_MORE_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_stage_music", 0, 0, PROTO_MUSIC_CASES, proto_music },
    { "proto_stage_music_more", 0, 0, PROTO_MUSIC_MORE_CASES, proto_music_more },
#endif
#ifndef VERSION_DEMO
    { "stage_music_load_states", 0, 0, COUNT(stage_music_load_states_cases), test_stage_music_load_states },
#endif
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_MUSIC_CASES + PROTO_MUSIC_MORE_CASES + STAGE_MUSIC_LOAD_CASES;

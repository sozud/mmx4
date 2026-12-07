#include "common.h"
#include "main/13A8C.h"
#include "main/144A4.h"
#include "main/1263C.h"
#include "main/14A60.h"
#include "main/128C4.h"
#include "main/1AC84.h"
#include "main/55C4.h"
#include "main/hud_origins.h"
#include "main/player_weapon.h"

extern u8 x_ready_text_flags[];

void func_80024F5C(struct PlayerObj* arg0);
void func_8002509C(struct PlayerObj* arg0);

#ifdef MMX4_SATURN
#include "saturn/game_low.h"
#endif
#ifdef MMX4_PC
#include <psyz/audio.h>
#include <psyz/spu.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#endif
void func_80016F0C();
extern u8 D_800F2B5C[DEMO_ALT(21, 16)][12];
extern u8 D_800F2C58[];
extern u8 D_800F2D18[];
extern u32 D_800F2F08[12];
extern u32 D_800F2F38[2];
extern union AnimationStep D_800F2F60[];
extern union AnimationStep D_800F3000[10];
extern union AnimationStep D_800F3028[11];
extern union AnimationStep D_800F3054[10];
extern union AnimationStep* D_800F307C[3];
extern s16 D_800F3088[16];
extern s16 D_800F30A8[16];
extern struct HudSpriteOrigin D_800F30F4[8];
extern struct PlayerGaugePosition D_800F3124[2];

void func_80021DBC(s16* arg0, s16* arg1, s32 arg2);

void func_80021E3C(void);

#ifdef MMX4_PC
struct SerializedEngineObj {
    s8 state, unk1, unk2, unk3;
    s16 unk4;
    s8 unk6, unk7;
    s16 unk8, unkA;
    s8 stage, substage, unkE, unkF;
    s8 unk10, unk11, unk12, unk13;
    s8 unk14, unk15, unk16, unk17;
    s8 unk18, unk19, unk1A, unk1B;
    s8 gameplay_locked, checkpoint, unk1E, unk1F;
    u32 boss_ptr;
    s8 enable_boss, unk25;
    union EngineCharacterState character_state;
    s8 unk36, unk37;
    u32 unk38, unk3C;
    u8 unk40;
    s8 unk41;
    u8 unk42;
    s8 cur_character, player_lives;
    u8 checkpoint_hp;
    s8 max_hp, armor_parts, arm_type;
    s8 player_initial_data[0x10];
    s8 palette_flags;
    u16 collected_upgrades;
    s8 sub_tanks[3];
    u8 unk5F, unk60;
    u8 pad61[3];
};

_Static_assert(sizeof(struct SerializedEngineObj) == 0x64,
    "replay engine state must use the PSX layout");

struct ReplayData {
    u32 frame;
    s32 flags;
    u16 random;
    u16 padA;
    struct SerializedEngineObj initial_engine;
    struct SerializedEngineObj saved_engine;
    u16 inputs[0xE10];
};

#define PSX_MAIN_OBJECTS_ADDRESS 0x8013BED0
#define PSX_MAIN_OBJ_SIZE 0x9C

struct MainObj* restore_replay_main_object(u32 address);

u32 save_replay_main_object(struct MainObj* object);

void restore_replay_engine(const struct SerializedEngineObj* source);

void save_replay_engine(struct SerializedEngineObj* target);
#else
struct ReplayData {
    u32 frame;
    s32 flags;
    u16 random;
    u16 padA;
    struct EngineObj initial_engine;
    struct EngineObj saved_engine;
    u16 inputs[0xE10];
};
#define REPLAY_SAVED_ENGINE (((struct ReplayData*)REPLAY_DATA)->saved_engine)
#endif

void func_80021E74(void);

void func_80022074(void);

void func_800220C4(void);

void func_80022138(void);

// start_dialogue

void func_8002328C(struct AbcObj*);

#define CONFIG D_801397DC

void func_80022730(struct AbcObj* arg0);

#undef CONFIG

extern u32 D_800F2F38[];

extern struct DialogueGlyphData D_801396C8;

extern struct MiscObj* D_801397C0;

extern struct MiscObj* D_801397C4;

extern u8 D_801397D8;

extern s16 D_801397E0;

void func_8002328C(struct AbcObj* arg0);

void func_80023624(struct EngineObj* arg0);

void func_80023684(struct EngineObj* arg0);

void func_80023698(struct EngineObj* arg0);

void func_800237E4(struct EngineObj* arg0);

void func_80023870(struct EngineObj* arg0);

void func_800238F0(struct EngineObj* arg0);

void func_80023970(struct EngineObj* arg0);

void func_800239E0(struct EngineObj* arg0);

void func_80023A54(struct EngineObj* arg0);

void func_80023B98(struct MiscObj* arg0);

void func_80023C0C(struct MiscObj* arg0);

void ending_sparkle_update(struct MiscObj* arg0);

void func_80023CE0(void);

void func_80023D30(void);

void func_80023D68(void);

void func_80023D90(void);

// some kind of init?
void init_objects(void);

void func_800241E8(void);

#ifndef VERSION_DEMO
u8 D_800F2C58[] = {
    0x0A,
    0x0B,
    0xFF,
    0x09,
    0x00,
    0x01,
    0x03,
    0x04,
    0x93,
    0x09,
    0x01,
    0x00,
    0x03,
    0x03,
    0xFF,
    0x09,
    0x01,
    0x01,
    0x01,
    0x02,
    0x93,
    0x01,
    0x01,
    0x00,
    0x01,
    0x02,
    0x93,
    0x06,
    0x01,
    0x00,
    0x06,
    0x07,
    0x94,
    0x06,
    0x00,
    0x00,
    0x02,
    0x03,
    0x95,
    0x09,
    0x01,
    0x00,
    0x02,
    0x06,
    0x96,
    0x08,
    0x01,
    0x00,
    0x02,
    0x03,
    0x95,
    0x07,
    0x01,
    0x00,
    0x09,
    0x0A,
    0xFF,
    0x08,
    0x00,
    0x01,
};

#ifdef VERSION_JP
u8 x_ready_text_flags[] = {
    0,
    0,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    0,
    1,
    1,
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    1,
    0,
    1,
    1,
    0,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    0,
    1,
    0,
    0,
    0,
    1,
    0,
    1,
    1,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
};

static u8* x_ready_text[] = {
    x_ready_text_flags + 0,
    x_ready_text_flags + 4,
    x_ready_text_flags + 20,
    x_ready_text_flags + 24,
    x_ready_text_flags + 28,
    x_ready_text_flags + 36,
    x_ready_text_flags + 48,
    x_ready_text_flags + 56,
    x_ready_text_flags + 64,
    x_ready_text_flags + 72,
};
#else
#ifdef MMX4_WIN32
u8 x_ready_text_flags[] = { 0, 0, 0, 0 };
u8 x_ready_text_flags_4[] = { 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0, 0, 0 };
u8 x_ready_text_flags_28[] = { 0, 0, 0, 0 };
u8 x_ready_text_flags_32[] = { 1, 1, 0, 0 };
u8 x_ready_text_flags_36[] = { 1, 0, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0 };
u8 x_ready_text_flags_48[] = { 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0, 0, 0 };
u8 x_ready_text_flags_64[] = { 0, 1, 1, 0, 1, 1, 1, 0 };
u8 x_ready_text_flags_72[] = { 1, 0, 1, 1, 1, 0, 1, 0 };
u8 x_ready_text_flags_80[] = { 0, 1, 1, 0, 1, 1, 1, 0 };
u8 x_ready_text_flags_88[] = { 0, 0, 0, 0 };

static u8* x_ready_text[] = {
    x_ready_text_flags,
    x_ready_text_flags_4,
    x_ready_text_flags_28,
    x_ready_text_flags_32,
    x_ready_text_flags_36,
    x_ready_text_flags_48,
    x_ready_text_flags_64,
    x_ready_text_flags_72,
    x_ready_text_flags_80,
    x_ready_text_flags_88,
};
#else
#ifdef MMX4_SATURN
u8 x_ready_text_flags[] = { 0, 0, 0, 0 };
u8 x_ready_text_flags_4[] = { 0, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 0 };
u8 x_ready_text_flags_28[] = { 0, 0, 0, 0 };
u8 x_ready_text_flags_32[] = { 1, 1, 0 };
u8 x_ready_text_flags_36[] = { 1, 0, 1, 1, 1, 1, 1, 1, 0 };
u8 x_ready_text_flags_48[] = { 0, 1, 1, 0, 1, 1, 1, 1, 0, 1, 1, 1, 1, 0 };
u8 x_ready_text_flags_64[] = { 0, 1, 1, 0, 1, 1, 1, 0 };
u8 x_ready_text_flags_72[] = { 1, 0, 1, 1, 1, 0, 1 };
u8 x_ready_text_flags_80[] = { 0, 1, 1, 0, 1, 1, 1, 0 };
u8 x_ready_text_flags_88[] = { 0, 0, 0, 0 };

static u8* x_ready_text[] = {
    x_ready_text_flags,
    x_ready_text_flags_4,
    x_ready_text_flags_28,
    x_ready_text_flags_32,
    x_ready_text_flags_36,
    x_ready_text_flags_48,
    x_ready_text_flags_64,
    x_ready_text_flags_72,
    x_ready_text_flags_80,
    x_ready_text_flags_88,
};
#else
u8 x_ready_text_flags[] = {
    0,
    0,
    0,
    0,
    0,
    1,
    0,
    0,
    1,
    1,
    1,
    1,
    0,
    0,
    1,
    1,
    1,
    1,
    0,
    0,
    1,
    1,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    0,
    0,
    0,
    1,
    1,
    0,
    0,
    1,
    0,
    1,
    1,
    1,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    0,
    1,
    1,
    0,
    1,
    1,
    1,
    1,
    0,
    1,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    1,
    1,
    0,
    1,
    1,
    1,
    0,
    1,
    0,
    1,
    1,
    1,
    0,
    1,
    0,
    0,
    1,
    1,
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
    0,
};

static u8* x_ready_text[] = {
    x_ready_text_flags + 0,
    x_ready_text_flags + 4,
    x_ready_text_flags + 28,
    x_ready_text_flags + 32,
    x_ready_text_flags + 36,
    x_ready_text_flags + 48,
    x_ready_text_flags + 64,
    x_ready_text_flags + 72,
    x_ready_text_flags + 80,
    x_ready_text_flags + 88,
};
#endif
#endif
#endif

u8 D_800F2D18[] = {
    0x0A,
    0x0B,
    0xFF,
    0x09,
    0x00,
    0x01,
    0x09,
    0x0A,
    0x98,
    0x08,
    0x00,
    0x00,
    0x09,
    0x0A,
    0xFF,
    0x08,
    0x00,
    0x01,
    0x03,
    0x04,
    0x93,
    0x09,
    0x01,
    0x00,
    0x03,
    0x04,
    0xFF,
    0x09,
    0x01,
    0x01,
    0x01,
    0x02,
    0x93,
    0x06,
    0x01,
    0x00,
    0x02,
    0x03,
    0x95,
    0x09,
    0x01,
    0x00,
    0x02,
    0x06,
    0x96,
    0x08,
    0x01,
    0x00,
    0x02,
    0x03,
    0x95,
    0x07,
    0x01,
    0x00,
    0x09,
    0x0A,
    0xFF,
    0x08,
    0x00,
    0x01,
};

#ifdef MMX4_SATURN
static u8 zero_ready_text_flags[] = { 0, 0, 0 };

static u8 zero_ready_text_flags_1[] = { 0, 0, 1, 0, 1, 0 };

static u8 zero_ready_text_flags_2[] = { 0, 0, 0 };

static u8 zero_ready_text_flags_3[] = {
    1,
    0,
    1,
    1,
    0,
    1,
    0,
    0,
    1,
    1,
    1,
    0,
    1,
    0,
    1,
    1,
#ifdef VERSION_JP
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
#else
    1,
    0,
    1,
    1,
    1,
    0,
#endif
};

static u8 zero_ready_text_flags_4[] = { 0, 0, 0 };

static u8 zero_ready_text_flags_5[] = { 1, 0, 1, 1, 0, 1, 1, 1, 0 };

static u8 zero_ready_text_flags_6[] = { 0, 1, 0, 1, 0, 0 };

static u8 zero_ready_text_flags_7[] = { 1, 0, 1, 1, 0, 1 };

static u8 zero_ready_text_flags_8[] = { 0, 1, 1, 0, 1, 0, 1, 0 };

static u8 zero_ready_text_flags_9[] = { 0, 0 };

static u8* zero_ready_text[] = {
    &zero_ready_text_flags[0],
    &zero_ready_text_flags_1[0],
    &zero_ready_text_flags_2[0],
    &zero_ready_text_flags_3[0],
    &zero_ready_text_flags_4[0],
    &zero_ready_text_flags_5[0],
    &zero_ready_text_flags_6[0],
    &zero_ready_text_flags_7[0],
    &zero_ready_text_flags_8[0],
    &zero_ready_text_flags_9[0],
};
#else
static u8 zero_ready_text_flags[] = {
    0,
    0,
    0,
    0,
};

static u8 zero_ready_text_flags_1[] = { 0, 0, 1, 0, 1, 0, 0, 0 };

static u8 zero_ready_text_flags_2[] = { 0, 0, 0, 0 };

static u8 zero_ready_text_flags_3[] = {
    1,
    0,
    1,
    1,
    0,
    1,
    0,
    0,
    1,
    1,
    1,
    0,
    1,
    0,
    1,
    1,
#ifdef VERSION_JP
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
#else
    1,
    0,
    1,
    1,
    1,
    0,
    0,
    0,
#endif
};

static u8 zero_ready_text_flags_4[] = { 0, 0, 0, 0 };

static u8 zero_ready_text_flags_5[] = {
    1,
    0,
    1,
    1,
    0,
    1,
    1,
    1,
    0,
    0,
    0,
    0,
};

static u8 zero_ready_text_flags_6[] = { 0, 1, 0, 1, 0, 0, 0, 0 };

static u8 zero_ready_text_flags_7[] = { 1, 0, 1, 1, 0, 1, 0, 0 };

static u8 zero_ready_text_flags_8[] = { 0, 1, 1, 0, 1, 0, 1, 0 };

static u8 zero_ready_text_flags_9[] = { 0, 0, 0, 0 };

static u8* zero_ready_text[] = {
    &zero_ready_text_flags[0],
    &zero_ready_text_flags_1[0],
    &zero_ready_text_flags_2[0],
    &zero_ready_text_flags_3[0],
    &zero_ready_text_flags_4[0],
    &zero_ready_text_flags_5[0],
    &zero_ready_text_flags_6[0],
    &zero_ready_text_flags_7[0],
    &zero_ready_text_flags_8[0],
    &zero_ready_text_flags_9[0],
};
#endif

const u8* D_800F2DD0[] = { D_800F2C58, D_800F2D18 };

u8* const* D_800F2DD8[] = {
    x_ready_text,
    zero_ready_text,
};

static union AnimationStep anim_91_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_91_1[] = { { 7, 0, 1, 0x00 }, { 6, 0, 1, 0x04 }, { 1, 1, 0, 0x04 } };

static union AnimationStep anim_91_2[] = { { 1, 1, 0, 0x01 } };

static union AnimationStep anim_91_3[] = { { 7, 0, 1, 0x01 }, { 6, 0, 1, 0x05 }, { 1, 1, 0, 0x05 } };

static union AnimationStep anim_91_4[] = { { 1, 1, 0, 0x02 } };

static union AnimationStep anim_91_5[] = { { 7, 0, 1, 0x02 }, { 6, 0, 1, 0x06 }, { 1, 1, 0, 0x06 } };

static union AnimationStep anim_91_6[] = { { 1, 1, 0, 0x03 } };

static union AnimationStep anim_91_7[] = { { 7, 0, 1, 0x03 }, { 6, 0, 1, 0x07 }, { 1, 1, 0, 0x07 } };

static const union AnimationStep* animation_91[] = {
    anim_91_0,
    anim_91_1,
    anim_91_2,
    anim_91_3,
    anim_91_4,
    anim_91_5,
    anim_91_6,
    anim_91_7,
};

static union AnimationStep anim_92_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_92_1[] = { { 7, 0, 1, 0x01 }, { 6, 0, 1, 0x02 }, { 1, 1, 0, 0x02 } };

static const union AnimationStep* animation_92[] = { anim_92_0, anim_92_1 };

static union AnimationStep anim_93_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_93_1[] = { { 7, 0, 1, 0x01 }, { 6, 0, 1, 0x02 }, { 1, 1, 0, 0x02 } };

static const union AnimationStep* animation_93[] = { anim_93_0, anim_93_1 };

static union AnimationStep anim_94_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_94_1[] = { { 7, 0, 1, 0x00 }, { 6, 0, 1, 0x01 }, { 1, 1, 0, 0x01 } };

static const union AnimationStep* animation_94[] = { anim_94_0, anim_94_1 };

static union AnimationStep anim_95_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_95_1[] = { { 7, 0, 1, 0x00 }, { 6, 0, 1, 0x01 }, { 1, 1, 0, 0x01 } };

static const union AnimationStep* animation_95[] = { anim_95_0, anim_95_1 };

static union AnimationStep anim_96_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_96_1[] = { { 7, 0, 1, 0x00 }, { 6, 0, 1, 0x01 }, { 1, 1, 0, 0x01 } };

static const union AnimationStep* animation_96[] = { anim_96_0, anim_96_1 };

static union AnimationStep anim_97_0[] = {
    { 3, 0, 1, 0x00 },
    { 3, 0, 1, 0x01 },
    { 3, 0, 1, 0x02 },
    { 3, 0, 1, 0x03 },
    { 3, 0, -4, 0x04 },
};

static const union AnimationStep* animation_97[] = { anim_97_0 };

static union AnimationStep anim_98_0[] = { { 1, 1, 0, 0x00 } };

static union AnimationStep anim_98_1[] = { { 7, 0, 1, 0x00 }, { 6, 0, 1, 0x01 }, { 1, 1, 0, 0x01 } };

static const union AnimationStep* animation_98[] = { anim_98_0, anim_98_1 };

const union AnimationStep* const* D_800F2EE8[] = {
    animation_91,
    animation_92,
    animation_93,
    animation_94,
    animation_95,
    animation_96,
    animation_97,
    animation_98
};

#ifdef MMX4_SATURN
u8 saturn_dialogue_tracks[SATURN_DIALOGUE_X_TRACKS + SATURN_DIALOGUE_ZERO_TRACKS] = {
    0xFE,
    0x20,
    0xFE,
    0xFE,
    0xFF,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0x20,
    0xFE,
    0x1F,
    0x1E,
    0xFF,
    0xFF,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0x20,
    0xFE,
    0xFE,
    0xFE,
    0x20,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0x1F,
    0x1E,
    0x1E,
    0xFF,
    0xFF,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0xFE,
    0x20,
    0xFE,
    0xFF,
};
#else
u32 D_800F2F08[12] = {
    0xFEFE19FE,
    0xFEFEFEFF,
    0xFE19FEFE,
    0xFFFF181A,
    0xFEFEFEFE,
    0xFEFE19FE,
    0xFEFE19FE,
    0xFEFEFEFE,
    0x18181AFE,
    0xFEFEFFFF,
    0xFEFEFEFE,
    0x00FE19FE,
};
#endif
#else
u8 D_800F2C58[] = { 0x01, 0x02, 0x93, 0x03, 0x01, 0x02, 0x94, 0x03, 0x01, 0x02, 0x95, 0x03, 0x01, 0x02, 0x96, 0x03 };

u8 x_ready_text_flags[] = { 1, 0, 0, 0 };
static u8 x_ready_text_flags_4[] = { 0, 1, 0, 1, 1, 0, 1, 1, 0, 0, 0, 0 };
static u8 x_ready_text_flags_16[] = { 0, 1, 0, 1, 1, 0, 0, 0 };
static u8 x_ready_text_flags_24[] = { 1, 0, 1, 1, 0, 1, 0, 0 };

static u8* x_ready_text[] = {
    x_ready_text_flags,
    x_ready_text_flags_4,
    x_ready_text_flags_16,
    x_ready_text_flags_24,
};

u8 D_800F2D18[] = { 0x01, 0x02, 0x95, 0x03, 0x01, 0x02, 0x96, 0x03 };

static u8 zero_ready_text_flags[] = { 0, 1, 0, 1, 1, 0, 0, 0 };
static u8 zero_ready_text_flags_1[] = { 1, 0, 1, 1, 0, 1, 0, 0 };

static u8* zero_ready_text[] = { zero_ready_text_flags, zero_ready_text_flags_1 };

const u8* D_800F2DD0[] = { D_800F2C58, D_800F2D18 };

u8* const* D_800F2DD8[] = { x_ready_text, zero_ready_text };

static union AnimationStep anim_91_0[] = { { 1, 0, 1, 0x00 }, { 1, 1, -1, 0x01 } };

static union AnimationStep anim_91_1[] = { { 1, 0, 1, 0x02 }, { 1, 1, -1, 0x03 } };

static const union AnimationStep* animation_91[] = { anim_91_0, anim_91_1 };

const union AnimationStep* const* D_800F2EE8[] = {
    animation_91,
    animation_91,
    animation_91,
    animation_91,
    animation_91,
    animation_91,
    animation_91,
};
#endif

u32 D_800F2F38[2] = { 0x00010001, 0 };

#ifndef VERSION_DEMO
u16 D_800F2F40[16] = {
    0x0000,
    0xEDE1,
    0xCC40,
    0x8C41,
    0xD35F,
    0xF6C9,
    0xD543,
    0xFFB3,
    0xB639,
    0xFFFF,
    0x904F,
    0x807D,
    0xB56B,
    0xCE32,
    0xC2BB,
    0x8E40,
};
#endif

union AnimationStep D_800F2F60[] = {
    { 4, 0, 1, 0x28 },
    { 3, 0, 1, 0x27 },
    { 2, 0, 1, 0x26 },
    { 2, 0, 1, 0x25 },
    { 2, 0, 1, 0x24 },
    { 2, 0, 1, 0x23 },
    { 2, 0, 1, 0x22 },
    { 2, 0, 1, 0x21 },
    { 2, 0, 1, 0x20 },
    { 2, 0, 1, 0x1F },
    { 2, 0, 1, 0x1E },
    { 2, 0, 1, 0x1D },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1B },
    { 16, 0, 1, 0x1A },
    { 2, 0, 1, 0x1B },
    { 2, 0, 1, 0x1C },
    { 2, 0, 1, 0x1D },
    { 2, 0, 1, 0x1E },
    { 2, 0, 1, 0x1F },
    { 2, 0, 1, 0x20 },
    { 2, 0, 1, 0x21 },
    { 2, 0, 1, 0x22 },
    { 2, 0, 1, 0x23 },
    { 2, 0, 1, 0x24 },
    { 2, 0, 1, 0x25 },
    { 2, 0, 1, 0x26 },
    { 3, 0, 1, 0x27 },
    { 4, 1, 0, 0x28 },
};

#ifdef MMX4_SATURN
u32* saturn_dialogue_window_animations[] = { (u32*)D_800F2F60 };
#endif

#if defined(VERSION_JP) || defined(MMX4_WIN32)
const u32* D_800F2FD4[1] = { D_800F2F60 };
#else
const u32* D_800F2FD4[2] = { D_800F2F60, NULL };
#endif

#ifndef MMX4_SATURN
void func_80024260(void)
{
    u32 buffer;
    u32 i;
    u32 j;
    OT_TYPE* otag;

    buffer = SP_DRAW_BUFFER;

    for (i = 0; i < 4; i++) {
        otag = &cur_draw_info->ordering_table.start + D_80173C6C[i];

        for (j = 0; j < 8; j++) {
            if (D_8013E1E8[buffer][i][j] != NULL) {
                setaddr(D_8013BC40[buffer][i][j], getaddr(otag));
                setaddr(otag, D_8013E1E8[buffer][i][j]);
            }
        }
    }

#ifdef MMX4_PC
    mmx4_pc_render_log_dump();
#endif
}
#endif

#ifndef MMX4_SATURN
#if defined(VERSION_EU) || defined(MMX4_PC)
INCLUDE_ASM("main/nonmatchings/14A60", func_80024334);
#else
#ifdef MMX4_GAMECUBE
void gc_set_primitive_enabled(unsigned long* tag, unsigned char enabled);
void gc_set_primitive_next(unsigned long* tag, unsigned long next);
#undef setlen
#define setlen(p, _len) gc_set_primitive_enabled((unsigned long*)(p), (_len))
#undef setaddr
#define setaddr(p, _addr) gc_set_primitive_next((unsigned long*)(p), (unsigned long)(_addr))
#endif
#ifdef MMX4_PS2
#undef setlen
#define setlen(p, _len) (*(u32*)(p) |= 1)
#endif
#ifdef MMX4_PS2
#undef setaddr
#define setaddr(p, _addr) \
    (*(u32*)(p) = (*(u32*)(p) != -1) ? ((*(u32*)(p)&1) | (u32)(_addr)) : (u32)(_addr))
#endif
#if defined(MMX4_GAMECUBE) || defined(MMX4_PS2)
#undef BG_DRAW_TPAGE
#define BG_DRAW_TPAGE(p, tpage) SetDrawTPage((DR_TPAGE*)(p), 0, 0, (u16)(tpage))
#endif
#ifdef MMX4_PS2
#define TEXTURE_PAGE(x) ((x) >> 8)
#else
#define TEXTURE_PAGE(x) ((u16)(x) >> 8)
#endif
void func_80024334(struct VisualObj* arg0)
{
    u8* frame_data;
    POLY_FT4* primitive;
    DR_TPAGE* draw_mode;
    u8 flipped;
#ifdef MMX4_PS2
    s32 texture;
#else
    u16 texture;
#endif
    u16 clut;
    s16 origin_x;
    s16 origin_y;
    u32 frame_count;
    u16* frame_header;

#ifndef VERSION_DEMO
    if (SP_SPRITE_COUNT >= 1000)
        return;
#endif

    if (arg0->bg_offset < 0) {
        origin_x = arg0->x_pos.i.hi;
        origin_y = arg0->y_pos.i.hi;
    } else {
        origin_x = arg0->x_pos.i.hi - background_objects[arg0->bg_offset].x_pos.i.hi;
        origin_y = arg0->y_pos.i.hi - background_objects[arg0->bg_offset].y_pos.i.hi;
    }

    frame_header = (u16*)((u8*)arg0->unk3C + arg0->animation_step.fields.frame_index * 4);
    frame_count = frame_header[0];
    frame_data = (u8*)arg0->unk3C + frame_header[1] * 4;
    flipped = arg0->unk15;
    texture = arg0->unk40;
    clut = arg0->unk42;
    primitive = SP_PRIM_CURSOR;
    draw_mode = SP_DRAW_MODE_CURSOR;

    for (; frame_count > 0; primitive++, draw_mode++, frame_data += 4, frame_count--) {
        u8 u0;
        u8 flags;
        s8 active;
        s16 x0;
        s16 x1;
        s16 y0;
        s16 y1;
#if defined(MMX4_WIN32) || defined(MMX4_GAMECUBE) || defined(MMX4_COLLECTION)
        u16 texture_index;
#else
        u32 texture_index;
        u32 scratch;
#endif
        u16 primitive_clut;
        u8 u1;
        u8 v0;
        u8 v1;

#ifndef VERSION_DEMO
        if (SP_SPRITE_COUNT >= 1000)
            return;
        SP_SPRITE_COUNT++;
#endif

        flags = frame_data[0];
        x0 = (s8)frame_data[2];
        if (flipped == 0) {
            x1 = x0 + 16;
        } else {
            x1 = -x0;
            x0 = -(x0 + 16);
        }
        active = arg0->active;
        x0 += origin_x;
        x1 += origin_x;
        y0 = origin_y + (s8)frame_data[3];
        y1 = y0 + 16;
        texture_index = texture + (u16)(frame_data[1] | ((flags & 3) << 8));
        if (active & 0x40) {
#if defined(MMX4_WIN32) || defined(MMX4_GAMECUBE) || defined(MMX4_COLLECTION)
            texture_index = (texture_index & 0xFFFF) % 176 + ((u16)texture_index / 176 << 8) + 0x600;
#else
            scratch = texture_index & 0xFFFF;
            texture_index = ((u16)(scratch / 176) << 8) + scratch % 176 + 0x600;
#endif
        }
        if (active & 0x20) {
#if defined(MMX4_WIN32) || defined(MMX4_GAMECUBE) || defined(MMX4_COLLECTION)
            texture_index = (texture_index & 0xFFFF) % 80 + ((u16)texture_index / 80 << 8) + 0x5B0;
#else
            scratch = texture_index;
            texture_index = ((u16)((scratch & 0xFFFF) / 80) << 8) + (scratch & 0xFFFF) % 80 + 0x5B0;
#endif
        }
        if (clut & 0x8000) {
            primitive_clut = 0x7840;
        } else {
            u16 base = clut + ((flags & 0xC) >> 2);

            primitive_clut = base;
            if (base & 0x30) {
                primitive_clut += 0x30;
            }
        }

        if (!(flags & 0x80)) {
            v0 = texture_index & 0xF0;
            if (((flags & 0x40) ^ flipped) == 0) {
                SPRT_16* sprite = (SPRT_16*)primitive;

                setSprt16(sprite);
                setShadeTex(sprite, 1);
                setSemiTrans(sprite, arg0->active & 0x10);
                sprite->clut = primitive_clut;
                sprite->x0 = x0;
                sprite->y0 = y0;
                u1 = texture_index * 16;
#ifdef MMX4_GAMECUBE
                if (flags & 0x10) {
                    setUV0(sprite, u1 + 8, v0);
                } else {
                    setUV0(sprite, u1, v0);
                }
#else
                sprite->u0 = u1;
                sprite->v0 = v0;
#endif
                BG_DRAW_TPAGE(draw_mode, TEXTURE_PAGE(texture_index) | 0x20);
                setaddr(draw_mode, sprite);
                setaddr(sprite, draw_mode + 1);
                continue;
            }
            setPolyFT4(primitive);
            setShadeTex(primitive, 1);
            setSemiTrans(primitive, arg0->active & 0x10);
            primitive->tpage = TEXTURE_PAGE(texture_index) | 0x20;
            primitive->clut = primitive_clut;
            u0 = (u8)(texture_index * 16) - 1;
            u1 = u0 + 16;
            if (u0 == 0xFF) {
                u0++;
#ifndef MMX4_PS2
                x1--;
#endif
            }
            v1 = v0 + 16;
            if (v1 == 0) {
                v1--;
#ifndef MMX4_PS2
                y1--;
#endif
            }
            setXY4(primitive, x0, y0, x1, y0, x0, y1, x1, y1);
            setUV4(primitive, u1, v0, u0, v0, u1, v1, u0, v1);
            BG_DRAW_TPAGE(draw_mode, 0x20);
            setaddr(draw_mode, primitive);
            setaddr(primitive, draw_mode + 1);
        } else {
            u16 tile;

            setPolyFT4(primitive);
            setShadeTex(primitive, 1);
            setSemiTrans(primitive, arg0->active & 0x10);
            primitive->tpage = TEXTURE_PAGE(texture_index) | 0x20;
            primitive->clut = primitive_clut;
            tile = texture_index;
            v1 = (u8)(tile & 0xF0) - 1;
            v0 = v1 + 16;
            if (v1 == 0xFF) {
                v1++;
#ifndef MMX4_PS2
                y1--;
#endif
            }
            if (((flags & 0x40) ^ flipped) == 0) {
                u1 = tile << 4;
                u0 = u1 + 16;
                if (u0 == 0) {
                    u0--;
#ifndef MMX4_PS2
                    x1--;
#endif
                }
            } else {
                u0 = (u8)(tile << 4) - 1;
                u1 = u0 + 16;
                if (u0 == 0xFF) {
                    u0++;
#ifndef MMX4_PS2
                    x1--;
#endif
                }
            }
            setXY4(primitive, x0, y0, x1, y0, x0, y1, x1, y1);
            setUV4(primitive, u1, v0, u0, v0, u1, v1, u0, v1);
            BG_DRAW_TPAGE(draw_mode, 0x20);
            setaddr(draw_mode, primitive);
            setaddr(primitive, draw_mode + 1);
        }
    }

    {
        u8 ordering = arg0->unk16;
        s8 layer = ordering >> 4;
        s8 slot = ordering & 0xF;

        setaddr(D_8013BC40[SP_DRAW_BUFFER][layer][slot], SP_DRAW_MODE_CURSOR);
        D_8013BC40[SP_DRAW_BUFFER][layer][slot] = (P_TAG*)(primitive - 1);
        SP_PRIM_CURSOR = primitive;
        SP_DRAW_MODE_CURSOR = draw_mode;
    }
}
#endif
#endif

#ifndef MMX4_SATURN
void func_80024920(struct QuadObj* quad)
{
    POLY_F4* primitive;
    DR_TPAGE* draw_mode;
    u16 x;
    u16 y;
    u32 red;
    u32 green;
    u32 blue;
    u8 ordering;
    u32 buffer;

#ifndef VERSION_DEMO
    if (SP_SPRITE_COUNT >= 1000) {
        return;
    }
    SP_SPRITE_COUNT++;
#endif

    if (quad->bg_offset < 0) {
        x = quad->x_pos.i.hi;
        y = quad->y_pos.i.hi;
    } else {
        x = quad->x_pos.i.hi - background_objects[quad->bg_offset].x_pos.i.hi;
        y = quad->y_pos.i.hi - background_objects[quad->bg_offset].y_pos.i.hi;
    }

    draw_mode = SP_DRAW_MODE_CURSOR;
    primitive = SP_PRIM_CURSOR;

    setPolyF4(primitive);
    setSemiTrans(primitive, quad->active & 0x10);

    primitive->x0 = x + quad->vertices[0].x.i.hi;
    primitive->y0 = y + quad->vertices[0].y.i.hi;
    primitive->x1 = x + quad->vertices[1].x.i.hi;
    primitive->y1 = y + quad->vertices[1].y.i.hi;
    primitive->x2 = x + quad->vertices[3].x.i.hi;
    primitive->y2 = y + quad->vertices[3].y.i.hi;
    primitive->x3 = x + quad->vertices[2].x.i.hi;
    primitive->y3 = y + quad->vertices[2].y.i.hi;

    red = (u8)quad->unk34 & 0x1F;
    primitive->r0 = (red * 8) + (red >> 2);
    green = (quad->unk34 >> 5) & 0x1F;
    primitive->g0 = (green * 8) + (green >> 2);
    blue = quad->unk34 >> 10;
    primitive->b0 = (blue * 8) + (blue >> 2);

    BG_DRAW_TPAGE(draw_mode, 0);

    ordering = quad->unk36;
    buffer = SP_DRAW_BUFFER;

    setaddr(D_8013BC40[buffer][ordering >> 4][ordering & 0xF], draw_mode);
    setaddr(draw_mode, primitive);
    D_8013BC40[buffer][ordering >> 4][ordering & 0xF] = (P_TAG*)primitive;

    SP_PRIM_CURSOR = (u8*)SP_PRIM_CURSOR + sizeof(POLY_FT4);
    SP_DRAW_MODE_CURSOR = (u8*)SP_DRAW_MODE_CURSOR + sizeof(DR_TPAGE);
}
#endif

#ifndef MMX4_SATURN
void func_80024B9C(struct QuadObj* quad)
{
    u32 buffer;
    u8 ordering;
    u16 y;
    u16 x;
    u8* color;
    DR_TPAGE* draw_mode;
    POLY_G4* primitive;

#ifndef VERSION_DEMO
    if (SP_SPRITE_COUNT >= 1000) {
        return;
    }
    SP_SPRITE_COUNT++;
#endif

    if (quad->bg_offset < 0) {
        x = quad->x_pos.i.hi;
        y = quad->y_pos.i.hi;
    } else {
        x = quad->x_pos.i.hi - background_objects[quad->bg_offset].x_pos.i.hi;
        y = quad->y_pos.i.hi - background_objects[quad->bg_offset].y_pos.i.hi;
    }

    draw_mode = SP_DRAW_MODE_CURSOR;
    primitive = SP_PRIM_CURSOR;

    setPolyG4(primitive);
    setSemiTrans(primitive, quad->active & 0x10);

    primitive->x0 = x + quad->vertices[0].x.i.hi;
    primitive->y0 = y + quad->vertices[0].y.i.hi;
    primitive->x1 = x + quad->vertices[1].x.i.hi;
    primitive->y1 = y + quad->vertices[1].y.i.hi;
    primitive->x2 = x + quad->vertices[3].x.i.hi;
    primitive->y2 = y + quad->vertices[3].y.i.hi;
    primitive->x3 = x + quad->vertices[2].x.i.hi;
    primitive->y3 = y + quad->vertices[2].y.i.hi;

    color = D_800F2B5C[quad->unk34];
    primitive->r0 = *color++;
    primitive->g0 = *color++;
    primitive->b0 = *color++;
    primitive->r1 = *color++;
    primitive->g1 = *color++;
    primitive->b1 = *color++;
    primitive->r3 = *color++;
    primitive->g3 = *color++;
    primitive->b3 = *color++;
    primitive->r2 = *color++;
    primitive->g2 = *color++;
    primitive->b2 = *color;

    BG_DRAW_TPAGE(draw_mode, 0);

    ordering = quad->unk36;
    buffer = SP_DRAW_BUFFER;

    setaddr(D_8013BC40[buffer][ordering >> 4][ordering & 0xF], draw_mode);
    setaddr(draw_mode, primitive);
    D_8013BC40[buffer][ordering >> 4][ordering & 0xF] = (P_TAG*)primitive;

    SP_PRIM_CURSOR = (u8*)SP_PRIM_CURSOR + sizeof(POLY_FT4);
    SP_DRAW_MODE_CURSOR = (u8*)SP_DRAW_MODE_CURSOR + sizeof(DR_TPAGE);
}
#endif

#ifndef MMX4_SATURN
#ifdef VERSION_DEMO
void func_80024E70(void)
{
    struct PlayerObj* player = &g_Player;
    struct EngineObj* ptr = &engine_obj;
    s8 divisor;
    s8 energy;
    s8 temp;

    if (engine_obj.unk1F != 0) {
        func_800253F0(MAIN_OBJECT(player), 0);
        func_80025188(1, engine_obj.player_lives + 0x3B);
        func_80025188(0, (engine_obj.max_hp - 0x20) / 2 + 0x45);
    }
    if (player->weapon != 0) {
        energy = player->weapon_energy[player->weapon];
        func_80025588(0x24, 0x29, 0x4F - energy, 0x4F, 0);
        divisor = player_weapon_energy.hud.health_divisors[player->shot_types[0]];
        temp = energy / divisor;
        func_80025188(3, (temp / 10) + 0x3B);
        func_80025188(4, (temp % 10) + 0x3B);
        if (player->weapon == 3) {
            func_80025188(6, player->weapon + 0x4E);
        } else {
            func_80025188(5, player->weapon + 0x4E);
        }
        func_80025188(2, 0x4E);
    }
    if (ptr->enable_boss) {
        func_800253F0(ptr->boss_ptr, 1);
        func_80025188(7, ptr->unk25 + 0x57);
    }
}
#else
void func_80024E70(void)
{
    struct PlayerObj* player = &g_Player;
    struct EngineObj* ptr = &engine_obj;

    if (engine_obj.unk1F != 0) {
        func_800253F0(MAIN_OBJECT(player), 0);
        func_80025188(1, engine_obj.player_lives + 0x3B);
        func_80025188(0, (engine_obj.max_hp - 0x20) / 2 + 0x45);
        if (player->unk2 == 0) {
            func_80024F5C(player);
        } else {
            func_8002509C(player);
        }
        if (ptr->enable_boss) {
            func_800253F0(ptr->boss_ptr, 1);
            func_80025188(7, ptr->unk25 + 0x57);
        }
    }
}
#endif
#endif
#ifndef MMX4_SATURN
#ifndef VERSION_DEMO
void func_80024F5C(struct PlayerObj* arg0)
{
    s8 temp_v0_2;
    s8 temp_s0;
    s8 temp;

    if (arg0->weapon != 0) {
        temp_s0 = arg0->weapon_energy[arg0->weapon];
        func_80025588(0x24, 0x29, 0x4F - temp_s0, 0x4F, 0);
        temp_v0_2 = player_weapon_energy.hud.health_divisors[arg0->shot_types[0]];
        temp = temp_s0 / temp_v0_2;
        func_80025188(3, (temp / 10) + 0x3B);
        func_80025188(4, (temp % 10) + 0x3B);

        if (arg0->weapon == 3) {
            func_80025188(6, arg0->weapon + 0x4E);
        } else {
            func_80025188(5, arg0->weapon + 0x4E);
        }

        func_80025188(2, 0x4E);
    }
}
#endif
#endif
#ifndef MMX4_SATURN
#ifndef VERSION_DEMO
void func_8002509C(struct PlayerObj* arg0)
{
    s8 temp_s0;
    s8 temp_s1;

    if (arg0->boss_flags & 0x20) {
        temp_s0 = arg0->weapon_energy[0];
        func_80025588(0x24, 0x29, 0x4F - temp_s0, 0x4F, 0);
        temp_s1 = temp_s0 / 12;
        func_80025188(3, (temp_s1 / 10) + 0x3B);
        func_80025188(4, (temp_s1 % 10) + 0x3B);
        func_80025188(2, 0x4E);
    }
}
#endif
#endif

#ifndef MMX4_SATURN
#if defined(VERSION_EU) || defined(MMX4_PC)
INCLUDE_ASM("main/nonmatchings/14A60", func_80025188);
#else
void func_80025188(s32 slot, u8 index)
{
    u8* archive;
    SPRT_16* sprite;
    DR_TPAGE* mode;
    u8* table;
    u8* entry;
    u8* pieces;
    s32 count;
    u16 clut;
    u8 flags;
    s16 x;
    s16 y;
    u8 low;
    u32 texture;
    s32 texture_index;
    u16 tpage;
    u8 u;

    archive = (u8*)SP_SPRITE_FRAMES;
    sprite = SP_BG_PRIM_CURSOR;
    mode = SP_OT_CURSOR;
    table = archive + *(s32*)(archive + 4);
    entry = table + index * 4;
    count = *(u16*)entry;
    pieces = table + *(u16*)(entry + 2) * 4;
    clut = D_800F30F4[slot].clut;
    while (count != 0) {
        flags = pieces[0];
        x = D_800F30F4[slot].x + (s8)pieces[2];
        y = D_800F30F4[slot].y + (s8)pieces[3];
        low = pieces[1];
        setlen(sprite, 3);
        sprite->code = 0x7D;
        sprite->x0 = x;
        sprite->y0 = y;
        texture = low | ((flags & 3) << 8);
        texture_index = ((u16)(texture / 80) << 8) + texture % 80;
        tpage = texture_index + 0x5B0;
        u = tpage << 4;
        sprite->v0 = tpage & 0xF0;
        sprite->u0 = u;
        sprite->clut = clut + ((flags & 0xC) >> 2);
        BG_DRAW_TPAGE(mode, (u16)tpage >> 8);
        setaddr(mode, sprite);
        setaddr(sprite, mode + 1);
        mode++;
        sprite++;
        pieces += 4;
        count--;
    }
    SP_BG_PRIM_CURSOR = sprite;
    addPrims(&cur_draw_info->ordering_table.unk3, SP_OT_CURSOR, sprite - 1);
    SP_OT_CURSOR = mode;
}
#endif
#endif

#ifndef MMX4_SATURN
#ifdef MMX4_PC
INCLUDE_ASM("main/nonmatchings/14A60", func_800253F0);
#else
void func_800253F0(struct MainObj* arg0, s32 gauge)
{
    struct MainObj* player = arg0;
    s8 value = HP_VALUE(player->hp);
    s8 target = gauge == 0 ? engine_obj.max_hp : 0x30;
    s32 low = value < target / 3;
    s16 x = D_800F3124[gauge].x;
    u16 bottom = D_800F3124[gauge].bottom;

    func_80025588(x, x + 5, bottom - value, bottom, low);
    if (value == player->unk5D)
        return;
    if (player->unk5D < value) {
        player->unk5D = value;
        return;
    }
    if (HP_DAMAGE_FLAG(player->hp))
        player->drain_hold_timer = 0x10;
    func_80025588(x, x + 5, bottom - (s8)player->unk5D, bottom - value, 2);
    if (player->drain_hold_timer != 0) {
        player->drain_hold_timer--;
        return;
    }
    if (!(main_bss_state.frame_counter & 3))
        player->unk5D--;
}
#endif
#endif
#ifndef MMX4_SATURN
void func_80025588(s16 arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4)
{
    u32 color;
    u32 temp_r;
    s8 temp_g;
    u32 temp_b;
    u32 temp_v1;
    u32 var_r;
    u32 var_g;
    u32 var_b;
    POLY_F4* prim;

    prim = SP_AUX_POLY_F4_CURSOR;
    setPolyF4(prim);
    prim->x0 = prim->x2 = arg0;
    prim->x1 = prim->x3 = arg1;
    prim->y0 = prim->y1 = arg2;
    prim->y2 = prim->y3 = arg3;
    color = D_800F312C[arg4];

    if ((g_FilterAmountR | g_FilterAmountG | g_FilterAmountB) != 0) {
        if ((engine_obj.stage != 0x2 || engine_obj.substage != 0) && g_FilterAmountR == ((u16)g_FilterAmountG >> 5) && g_FilterAmountR == ((u16)g_FilterAmountB >> 10)) {
            if ((u8)g_FilterModeR != 0) {
                var_r = g_FilterAmountR <= (color & 0x1F) ? (color & 0x1F) - g_FilterAmountR : 0;
            } else {
                temp_v1 = (color & 0x1F) + g_FilterAmountR;
                var_r = 0x1F;
                if (temp_v1 < 0x20U) {
                    var_r = temp_v1;
                }
            }

            if ((u8)g_FilterModeG != 0) {
                var_g = (u16)g_FilterAmountG <= (color & 0x3E0) ? (color & 0x3E0) - (u16)g_FilterAmountG : 0;
            } else {
                temp_v1 = (color & 0x3E0) + (u16)g_FilterAmountG;
                var_g = 0x3E0;
                if (temp_v1 < 0x3E1U) {
                    var_g = temp_v1;
                }
            }

            if ((u8)g_FilterModeB != 0) {
                var_b = (u16)g_FilterAmountB <= (color & 0x7C00) ? (color & 0x7C00) - (u16)g_FilterAmountB : 0;
            } else {
                temp_v1 = (color & 0x7C00) + (u16)g_FilterAmountB;
                var_b = 0x7C00;
                if (temp_v1 < 0x7C01U) {
                    var_b = temp_v1;
                }
            }

            color = var_r | var_g | var_b | (color & 0x8000);
        }
    }

    temp_r = color & 0x1F;
    temp_g = (color >> 5) & 0x1F;
    temp_b = color >> 10;
    prim->r0 = temp_r * 8 + ((temp_r & 0xFF) >> 2);
    prim->g0 = temp_g * 8 + ((temp_g & 0xFF) >> 2);
    prim->b0 = temp_b * 8 + ((temp_b & 0xFF) >> 2);

    addPrim(&cur_draw_info->ordering_table.unk3, prim);
    SP_AUX_CURSOR = SP_AUX_POLY_F4_CURSOR + 1;
}
#endif
#ifndef MMX4_SATURN
void func_8002588C();

void func_800257BC(struct PlayerObj* arg0)
{
    struct PlayerObj* target = arg0;
    struct PlayerObj* player = &g_Player;

    if (player->armor_parts & 8) {
        func_8002588C(target, 3, 0x7843);
    }
    if (player->armor_parts & 1) {
        func_8002588C(target, 0, 0x7843);
    }
    if (player->armor_parts & 4) {
        func_8002588C(target, 2, (player->arm_type == 2 ? 0x7844 : 0x7843));
    }
    if (player->armor_parts & 2) {
        func_8002588C(target, 1, 0x7843);
    }
}
#endif

#ifndef MMX4_SATURN
#if defined(MMX4_PC) || defined(VERSION_EU) || defined(MMX4_WIN32)
INCLUDE_ASM("main/nonmatchings/14A60", func_8002588C);
#else
// clang-format off
void func_8002588C(arg0, part, clut)
    struct PlayerObj* arg0;
    s32 part;
    u16 clut;
// clang-format on
{
    POLY_FT4* primitive;
    DR_TPAGE* draw_mode;
    SPRT_16* sprite;
    P_TAG** tail;
    u8* table;
    u16* frame_header;
    u8* frame_data;
    u8 flipped;
    u16 texture;
    u16 origin_x;
    u16 origin_y;
    s32 frame_count;

    if (arg0->bg_offset < 0) {
        origin_x = arg0->x_pos.i.hi;
        origin_y = arg0->y_pos.i.hi;
    } else {
        origin_x = arg0->x_pos.i.hi - background_objects[arg0->bg_offset].x_pos.i.hi;
        origin_y = arg0->y_pos.i.hi - background_objects[arg0->bg_offset].y_pos.i.hi;
    }

    primitive = SP_PRIM_CURSOR;
    draw_mode = SP_DRAW_MODE_CURSOR;
    table = (u8*)SP_ARCHIVE_ENTRY(SP_SPRITE_FRAMES, part + 5);
    frame_header = (u16*)(table + arg0->animation_step.fields.frame_index * 4);
    frame_count = frame_header[0];
    frame_data = table + frame_header[1] * 4;
    flipped = arg0->unk15;
    texture = arg0->unk40;

    for (; frame_count != 0; frame_count--) {
        u8 flags = frame_data[0];
        s8 dx = frame_data[2];
        s8 dy;
        u16 x0 = dx;
        u16 x1;
        u16 y0;
        u16 y1;
        u32 texture_index;
        u16 primitive_clut;
        u8 v0;
        u8 u1;

        if (flipped == 0) {
            x1 = x0 + 16;
        } else {
            x1 = -x0;
            x0 = -(x0 + 16);
        }
        x0 += origin_x;
        x1 += origin_x;
        dy = frame_data[3];
        y0 = origin_y + dy;
        y1 = y0 + 16;
        primitive_clut = clut + ((flags & 0xC) >> 2);
        texture_index = (frame_data[1] | ((flags & 3) << 8)) + texture;
        v0 = texture_index & 0xF0;

        if (((flags & 0x40) ^ flipped) == 0) {
            sprite = (SPRT_16*)primitive;
            setSprt16(sprite);
            setShadeTex(sprite, 1);
            setSemiTrans(sprite, arg0->active & 0x10);
            sprite->clut = primitive_clut;
            sprite->x0 = x0;
            sprite->y0 = y0;
            u1 = texture_index * 16;
            sprite->u0 = u1;
            sprite->v0 = v0;
            BG_DRAW_TPAGE(draw_mode, ((texture_index & 0xFFFF) >> 8) | 0x20);
            setaddr(draw_mode, sprite);
            setaddr(sprite, draw_mode + 1);
        } else {
            u8 u0;
            u8 v1;

            setPolyFT4(primitive);
            setShadeTex(primitive, 1);
            setSemiTrans(primitive, arg0->active & 0x10);
            u0 = texture_index * 16 - 1;
            u1 = texture_index * 16 | 0xF;
            primitive->tpage = ((texture_index & 0xFFFF) >> 8) | 0x20;
            primitive->clut = primitive_clut;
            if ((u8)u0 == 0xFF) {
                u0 = texture_index * 16;
                x1--;
            }
            v1 = v0 + 16;
            if ((u8)v1 == 0) {
                v1 = v0 | 0xF;
                y1--;
            }
            setXY4(primitive, x0, y0, x1, y0, x0, y1, x1, y1);
            setUV4(primitive, u1, v0, u0, v0, u1, v1, u0, v1);
            BG_DRAW_TPAGE(draw_mode, 0x20);
            setaddr(draw_mode, primitive);
            setaddr(primitive, draw_mode + 1);
        }
        primitive++;
        draw_mode++;
        frame_data += 4;
    }

    {
        u32 buffer = SP_DRAW_BUFFER;
        u8 ordering = arg0->unk16;

        SP_PRIM_CURSOR = primitive;
        setaddr(D_8013BC40[buffer][ordering >> 4][ordering & 0xF], SP_DRAW_MODE_CURSOR);
        D_8013BC40[buffer][ordering >> 4][ordering & 0xF] = (P_TAG*)(primitive - 1);
        SP_DRAW_MODE_CURSOR = draw_mode;
    }
}
#endif
#endif
#ifndef MMX4_SATURN
#ifndef VERSION_DEMO
void func_80025CDC(void)
{
    struct UnkObj* var_s0;

    SP_SPRITE_COUNT = 0;
    SP_PRIM_CURSOR = temp1[SP_DRAW_BUFFER].data;
    SP_DRAW_MODE_CURSOR = temp2[SP_DRAW_BUFFER].data;
    func_800241E8();
    for (var_s0 = &unk_objects[0]; var_s0 < &unk_objects[COUNT(unk_objects)]; var_s0++) {
        if (var_s0->on_screen != 0) {
            func_80024334(var_s0);
        }
    }
    func_80024260();
}
#endif
#endif

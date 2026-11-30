#include "test_runtime.h"
#include "main/visuals/visual_24_frost_walrus_fx.h"
#include "support/state_cases.h"
void frost_walrus_fx_blizzard(struct VisualObj*);
void frost_walrus_fx_breath_start(struct VisualObj*);

#define sv state_room.visual
#define FX(sub, setup) (state_reset(0, sub, 0), sv.active = 1, sv.state = 1, sv.x_pos.i.hi = 0x80, sv.y_pos.i.hi = 0x60, cur_random = 0x1234, setup, frost_walrus_fx_blizzard(&sv))
static void fwf_blizzard_left(void)
{
    FX(0, 0);
}
static void fwf_blizzard_right(void) { FX(0, sv.unk15 = PLAYER_FACING_RIGHT); }
static void fwf_blizzard_drift(void) { FX(1, (sv.x_vel.val = 0x10000, sv.animation_step.fields.relative_step = 1)); }
static void fwf_blizzard_end(void) { FX(1, sv.animation_step.fields.relative_step = 0); }
static void fwf_breath_left(void)
{
    state_reset(0, 0, 0);
    cur_random = 0x1234;
    frost_walrus_fx_breath_start(&sv);
}
static void fwf_breath_right(void)
{
    state_reset(0, 0, 0);
    cur_random = 0x1234;
    sv.unk15 = PLAYER_FACING_RIGHT;
    frost_walrus_fx_breath_start(&sv);
}

static struct MainObj fwf_source;
#define UPD(mode, sub, setup) (state_reset(mode, sub, 0), memset(&fwf_source, 0, sizeof(fwf_source)), fwf_source.x_pos.i.hi = 0x90, fwf_source.y_pos.i.hi = 0x70, fwf_source.unk42 = (s16)0x8123, fwf_source.unk15 = PLAYER_FACING_RIGHT, fwf_source.animation_table = state_table, sv.active = 1, sv.state = 1, sv.unk50 = (struct PlayerObj*)&fwf_source, sv.x_pos.i.hi = 0x80, sv.y_pos.i.hi = 0x60, sv.x_vel.val = 0x10000, g_Player.update_delay = 0, setup, frost_walrus_fx_update(&sv), state_extra = sv.unk17)
#define LIVE (sv.animation_step.fields.relative_step = 1)
static void fwf_init_breath(void)
{
    UPD(0, 0, (sv.state = 0, sv.unk2 = 0x13));
}
static void fwf_burst_down(void) { UPD(0, 0, 0); }
static void fwf_burst_up(void) { UPD(0, 0, sv.unk2 = 1); }
static void fwf_burst_right(void) { UPD(0, 0, sv.unk2 = 2); }
static void fwf_burst_left(void) { UPD(0, 0, sv.unk2 = 3); }
static void fwf_burst_other(void) { UPD(0, 0, sv.unk2 = 4); }
static void fwf_burst_move(void) { UPD(0, 1, LIVE); }
static void fwf_burst_end(void) { UPD(0, 1, 0); }
static void fwf_breath_move(void) { UPD(1, 1, LIVE); }
static void fwf_breath_end(void) { UPD(1, 1, 0); }
static void fwf_regrow(void) { UPD(2, 0, LIVE); }
static void fwf_regrow_end(void) { UPD(2, 0, 0); }
static void fwf_sparkle_follow(void) { UPD(4, 1, sv.unk2 = 1); }
static void fwf_sparkle_end(void) { UPD(4, 1, (sv.unk2 = 2, fwf_source.unk6 = 2)); }
static void fwf_stagger_follow(void) { UPD(5, 1, LIVE); }
static void fwf_stagger_end(void) { UPD(5, 1, 0); }
static void (*const frost_walrus_fx_states_cases[])(void) = {
    fwf_blizzard_left,
    fwf_blizzard_right,
    fwf_blizzard_drift,
    fwf_blizzard_end,
    fwf_breath_left,
    fwf_breath_right,
    fwf_init_breath,
    fwf_burst_down,
    fwf_burst_up,
    fwf_burst_right,
    fwf_burst_left,
    fwf_burst_move,
    fwf_burst_end,
    fwf_breath_move,
    fwf_breath_end,
    fwf_regrow,
    fwf_regrow_end,
    fwf_sparkle_follow,
    fwf_sparkle_end,
    fwf_stagger_follow,
    fwf_stagger_end,
    fwf_burst_other,
};
static const u32 frost_walrus_fx_states_expected[] = {
    0x10001u,
    1u,
    0x800000u,
    0x600000u,
    0xFFFC4000u,
    0x28000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    0x400001u,
    0x800000u,
    0x600000u,
    0x3C000u,
    0x28000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    1u,
    0x810000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0x800000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10000u,
    0u,
    0u,
    0u,
    0xFFFC4000u,
    0xFFFD8000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10000u,
    0x400000u,
    0u,
    0u,
    0x3C000u,
    0xFFFD8000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x101u,
    0xFF000301u,
    0x800000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50123u,
    0x1Du,
    0u,
    0x10001u,
    0x1u,
    0x800000u,
    0x600000u,
    0u,
    0x14000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    0x101u,
    0x800000u,
    0x600000u,
    0u,
    0xFFFEC000u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    0x201u,
    0x800000u,
    0x600000u,
    0x14000u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    0x301u,
    0x800000u,
    0x600000u,
    0xFFFEC000u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0x10001u,
    0x1u,
    0x810000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0x810000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10101u,
    0x1u,
    0x810000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0x810000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x201u,
    0x1u,
    0x800000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x48123u,
    0u,
    0u,
    0u,
    0u,
    0x800000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x48123u,
    0u,
    0u,
    0x10401u,
    0x101u,
    0x6A0000u,
    0x5A0000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0u,
    0u,
    0xBB0000u,
    0x660000u,
    0x10000u,
    0u,
    0u,
    0x40000u,
    0u,
    0u,
    0x10501u,
    0x400001u,
    0x900000u,
    0x700000u,
    0x10000u,
    0u,
    0u,
    0x48123u,
    0u,
    0u,
    0u,
    0x400000u,
    0x900000u,
    0x700000u,
    0x10000u,
    0u,
    0u,
    0x48123u,
    0u,
    0u,
    0x10001u,
    0x401u,
    0x800000u,
    0x600000u,
    0x10000u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
};

static u32 test_frost_walrus_fx_states(u32 row)
{
    return object_run(frost_walrus_fx_states_cases[row], row, &frost_walrus_fx_states_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void frost_walrus_fx_regrow(struct VisualObj*);
#define FR(field, value) PS(struct VisualObj, field, value)
static const struct ProtoPoke proto_regrow_base[] = { FR(id, 0x18), FR(state, 1) };
static const struct ProtoObjectRow proto_regrow_rows[] = {
    { PP_CALL(frost_walrus_fx_regrow), { FR(animation_step.packed, 2u << 24 | 0u << 8) } },
    { PP_CALL(frost_walrus_fx_regrow), { FR(animation_step.packed, 2u << 24 | 1u << 8) } },
};
#undef FR
static const u32 proto_regrow_expected[][8] = {
#include "visual_24_frost_walrus_fx_regrow_proto_expected.inc"
};
static void proto_regrow_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_regrow(u32 row)
{
    return proto_object_case_at(1, row, proto_regrow_rows, proto_regrow_expected, proto_regrow_base,
        COUNT(proto_regrow_base), NULL, proto_regrow_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_REGROW_CASES COUNT(proto_regrow_rows)

void frost_walrus_fx_stagger_follow(struct VisualObj*);
#define FR(field, value) PS(struct VisualObj, field, value)
static const struct ProtoPoke proto_stagger_base[] = { FR(id, 0x18), PO_OWN(active, 1), PO_OWN(id, 0x39), PO_OWN(unk15, PLAYER_FACING_RIGHT), PO_OWN(unk42, 0x8123) };
static const struct ProtoObjectRow proto_stagger_rows[] = {
    { PP_CALL(frost_walrus_fx_update), { FR(state, 0), FR(unk2, 0x21) } },
    { PP_CALL(frost_walrus_fx_stagger_follow), { FR(state, 1), FR(unk5, 5), FR(animation_step.packed, 2u << 24 | 0u << 8) } },
    { PP_CALL(frost_walrus_fx_stagger_follow), { FR(state, 1), FR(unk5, 5), FR(animation_step.packed, 2u << 24 | 1u << 8) } },
};
#undef FR
static const u32 proto_stagger_expected[][8] = {
#include "visual_24_frost_walrus_fx_stagger_proto_expected.inc"
};
extern void* frost_walrus_animations[39];
static void proto_stagger_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    struct MainObj* owner = &main_objects[PO_SLOT];
    (void)row;
    owner->animation_table = (const u8* const*)frost_walrus_animations;
    owner->x_pos.i.hi = g_Player.x_pos.i.hi + 0x20;
    owner->y_pos = g_Player.y_pos;
    self->unk50 = (struct PlayerObj*)owner;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_stagger(u32 row)
{
    return proto_object_case_at(2, row, proto_stagger_rows, proto_stagger_expected, proto_stagger_base,
        COUNT(proto_stagger_base), NULL, proto_stagger_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_STAGGER_CASES COUNT(proto_stagger_rows)
#else
#define PROTO_REGROW_CASES 0
#define PROTO_STAGGER_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_walrus_fx_regrow", 0, 0, PROTO_REGROW_CASES, proto_regrow },
    { "proto_walrus_fx_stagger", 0, 0, PROTO_STAGGER_CASES, proto_stagger },
#endif
    { "frost_walrus_fx_states", 0, 0, COUNT(frost_walrus_fx_states_cases), test_frost_walrus_fx_states },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_REGROW_CASES + PROTO_STAGGER_CASES + COUNT(frost_walrus_fx_states_cases);

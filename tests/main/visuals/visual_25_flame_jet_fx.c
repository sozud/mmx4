#include "test_runtime.h"
#include "main/visuals/visual_25_flame_jet_fx.h"
#include "support/state_cases.h"
#include "weapon_resources.h"

static struct MainObj jet_owner;
#define sv state_room.visual
#define JET(st, kind) (state_reset(0, 0, 0), memset(&jet_owner, 0, sizeof(jet_owner)), jet_owner.animation_table = (void*)state_table, jet_owner.unk40 = 0x1234, jet_owner.unk42 = (s16)0x8456, jet_owner.unk15 = PLAYER_FACING_RIGHT, jet_owner.bg_offset = 1, sv.active = 1, sv.state = st, sv.unk2 = kind, sv.x_pos.i.hi = 0x80, sv.y_pos.i.hi = 0x60, sv.unk50 = (struct PlayerObj*)&jet_owner, flame_jet_fx_update(&sv), state_extra = sv.unk17 | (u32)(u8)sv.unk16 << 8 | (u32)(u8)sv.bg_offset << 16)
static void fj_start_behind(void)
{
    JET(0, 0);
}
static void fj_start_front(void) { JET(0, 1); }
static void (*const flame_jet_fx_steps_cases[])(void) = {
    fj_start_behind,
    fj_start_front,
};
static const u32 flame_jet_fx_steps_expected[] = {
    1u,
    0xFF400001u,
    0x800000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50456u,
    0x10000u | (u32)VISUAL_SATURN_LAYER(6) << 8,
    0u,
    1u,
    0xFF400101u,
    0x800000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50456u,
    0x10101u,
    0u,
};
static u32 test_flame_jet_fx_steps(u32 row)
{
    return object_run(flame_jet_fx_steps_cases[row], row, &flame_jet_fx_steps_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void flame_jet_fx_main(struct VisualObj*);
static const struct ProtoPoke proto_fx_base[] = { PS(struct VisualObj, id, 25), PS(struct VisualObj, state, 1) };
static const struct ProtoObjectRow proto_fx_exec_rows[] = {
    { PP_CALL(flame_jet_fx_main), { PS(struct VisualObj, animation_step.packed, 2u << 24 | 1u << 8), PS(struct VisualObj, on_screen, 0) } },
};
static const u32 proto_fx_exec_expected[][8] = {
#include "visual_25_flame_jet_fx_exec_proto_expected.inc"
};
static void proto_fx_exec_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    (void)row;
    self->bg_offset = g_Player.bg_offset;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_fx_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_fx_exec_rows, proto_fx_exec_expected, proto_fx_base,
        COUNT(proto_fx_base), NULL, proto_fx_exec_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_FX_CASES COUNT(proto_fx_exec_rows)
#else
#define PROTO_FX_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_flame_jet_fx_exec", 0, 0, PROTO_FX_CASES, proto_fx_exec },
#endif
    { "flame_jet_fx_steps", 0, 0, COUNT(flame_jet_fx_steps_cases), test_flame_jet_fx_steps },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_FX_CASES + COUNT(flame_jet_fx_steps_cases);

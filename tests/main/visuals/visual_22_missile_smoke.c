#include "test_runtime.h"

#include "support/state_cases.h"
#include "main/visuals/visual_22_missile_smoke.h"

static struct PlayerObj smoke_owner;
#define mv state_room.visual
#define SMOKE(st, kind, setup) (state_reset(0, 0, 0), memset(&smoke_owner, 0, sizeof(smoke_owner)), smoke_owner.active = 1, smoke_owner.shot_types[0] = 2, smoke_owner.last_shot_type = 0x40, smoke_owner.unk15 = PLAYER_FACING_RIGHT, smoke_owner.x_pos.i.hi = 0x90, smoke_owner.y_pos.i.hi = 0x70, mv.active = 1, mv.state = st, mv.unk2 = kind, mv.unk15 = PLAYER_FACING_RIGHT, mv.unk50 = &smoke_owner, mv.x_pos.i.hi = 0x80, mv.y_pos.i.hi = 0x60, setup, missile_smoke_update(&mv), state_extra = mv.unk17 | (u32)mv.on_screen << 8)
static void smoke_init_trail(void)
{
    SMOKE(0, 0x10, 0);
}
static void smoke_init_puff(void) { SMOKE(0, 0, 0); }
static void smoke_grows(void) { SMOKE(1, 3, 0); }
static void smoke_done(void) { SMOKE(1, 7, 0); }
static void smoke_trails(void) { SMOKE(1, 0x10, 0); }
static void smoke_other_shot(void) { SMOKE(1, 0x10, smoke_owner.shot_types[0] = 1); }
static void smoke_owner_gone(void) { SMOKE(1, 0x10, smoke_owner.active = 0); }
static void smoke_shot_ended(void) { SMOKE(1, 0x10, smoke_owner.last_shot_type = 0); }
static void smoke_despawn(void) { SMOKE(2, 7, 0); }
static void (*const smoke_cases[])(void) = {
    smoke_init_trail,
    smoke_init_puff,
    smoke_grows,
    smoke_done,
    smoke_trails,
    smoke_other_shot,
    smoke_owner_gone,
    smoke_shot_ended,
    smoke_despawn,
};
static const u32 smoke_expected[] = {
    0x1u,
    0xFF401001u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x125u,
    0x0u,
    0x1u,
    0xFF000101u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x121u,
    0x0u,
    0x1u,
    0xFF400401u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x122u,
    0x0u,
    0x2u,
    0x400701u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x1u,
    0x401001u,
    0x900000u,
    0x700000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x100u,
    0x0u,
    0x0u,
    0x400000u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x0u,
    0x400000u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x0u,
    0x400000u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x0u,
    0x400000u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
};
static u32 test_smoke(u32 row)
{
    return object_run(smoke_cases[row], row, &smoke_expected[row * 10]);
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void func_80099A5C_demo(struct VisualObj*);
extern const u8* D_800D444C_demo[];
#define SF(field, value) PS(struct VisualObj, field, value)
static const struct ProtoPoke proto_stingray_fx_base[] = { SF(id, 0x17), SF(state, 0), SF(unk5C.value, 5) };
static const struct ProtoObjectRow proto_stingray_fx_rows[] = {
    { PP_CALL(func_80099A5C_demo), { SF(unk2, 1), SF(unk15, PLAYER_FACING_RIGHT) } },
    { PP_CALL(func_80099A5C_demo), { SF(unk2, 0), SF(unk15, PLAYER_FACING_RIGHT) } },
    { PP_CALL(func_80099A5C_demo), { SF(unk2, 0), SF(unk15, 0) } },
};
#undef SF
static const u32 proto_stingray_fx_expected[][8] = {
#include "visual_22_stingray_fx_init_proto_expected.inc"
};
static void proto_stingray_fx_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    self->animation_table = (void*)D_800D444C_demo;
}
static u32 proto_stingray_fx(u32 row)
{
    return proto_object_case_at(1, row, proto_stingray_fx_rows, proto_stingray_fx_expected, proto_stingray_fx_base,
        COUNT(proto_stingray_fx_base), NULL, proto_stingray_fx_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_STINGRAY_FX_CASES COUNT(proto_stingray_fx_rows)
#else
#define PROTO_STINGRAY_FX_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_stingray_fx_init", 0, 0, PROTO_STINGRAY_FX_CASES, proto_stingray_fx },
#endif
    { "missile_smoke_states", 0, 0, COUNT(smoke_cases), test_smoke },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_STINGRAY_FX_CASES + COUNT(smoke_cases);

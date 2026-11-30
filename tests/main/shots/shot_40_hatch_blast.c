#include "test_runtime.h"

#include "support/tile_fixture.h"
#include "support/state_cases.h"
#include "main/shots/shot_40_hatch_blast.h"

void hatch_blast_despawn(struct ShotObj*);
static struct WeaponObj hatch_owner;
#define hs state_room.shot
#define HATCH(st, step) (state_reset(step, 0, 0), memset(&hatch_owner, 0, sizeof(hatch_owner)), memset(&engine_obj, 0, sizeof(engine_obj)), memset(misc_objects, 0, sizeof(misc_objects)), hatch_owner.active = 1, hatch_owner.id = 0x3F, hatch_owner.unk7 = 1, hs.active = 1, hs.state = st, hs.unk7C = &hatch_owner, hs.x_pos.i.hi = 0x80, hs.y_pos.i.hi = 0x60, hs.timer = 5, tile_fixture_begin_layout(0x10, 2), WEAPON_FRAME_COUNTER = 4)
#define DONE() (state_extra = (u8)hs.unk8A | (u8)hs.timer << 8 | (u32)(u8)hatch_owner.unk7 << 16 | (hs.unk50.data != NULL) << 24 | (u32)(u8)misc_objects[1].active << 28, hs.x_vel.val = tile_fixture_end())
static void hatch_opening(void)
{
    HATCH(1, 0), hs.animation_step.fields.relative_step = 1, hatch_blast_update(&hs), DONE();
}
static void hatch_opened(void) { HATCH(1, 0), hs.animation_step.fields.relative_step = 0, hatch_blast_update(&hs), DONE(); }
static void hatch_fire_ends(void) { HATCH(1, 1), hs.timer = 0, hatch_blast_update(&hs), DONE(); }
static void hatch_fire_elsewhere(void) { HATCH(1, 1), hs.unk70 = 1, hatch_blast_update(&hs), DONE(); }
static void hatch_fire_cracks_wall(void) { HATCH(1, 1), engine_obj.stage = 7, hs.unk70 = 1, hatch_blast_update(&hs), DONE(); }
static void hatch_fire_in_air(void) { HATCH(1, 1), engine_obj.stage = 7, hatch_blast_update(&hs), DONE(); }
static void hatch_fire_cracked(void) { HATCH(1, 1), engine_obj.stage = 7, hs.unk70 = 8, hs.unk7 = 1, hatch_blast_update(&hs), DONE(); }
static void hatch_crack_between(void) { HATCH(1, 2), hs.animation_step.fields.relative_step = 1, hs.unk8A = 5, WEAPON_FRAME_COUNTER = 5, hatch_blast_update(&hs), DONE(); }
static void hatch_wall_breaks(void) { HATCH(1, 2), hs.unk8A = 1, WEAPON_FRAME_COUNTER = 5, hatch_blast_update(&hs), DONE(); }
static void hatch_despawn(void) { HATCH(2, 0), hatch_blast_update(&hs), DONE(); }
static void (*const hatch_cases[])(void) = {
    hatch_opening,
    hatch_opened,
    hatch_fire_ends,
    hatch_fire_elsewhere,
    hatch_fire_cracks_wall,
    hatch_fire_in_air,
    hatch_fire_cracked,
    hatch_crack_between,
    hatch_wall_breaks,
    hatch_despawn,
};
static const u32 hatch_expected[] = {
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10500u,
    0x0u,
    0x101u,
    0xFF000001u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x101F000u,
    0x0u,
    0x201u,
    0xFF000001u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x10000u,
    0x0u,
    0x101u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10400u,
    0x0u,
    0x1000101u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10010413u,
    0x41002100u,
    0x101u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10400u,
    0x0u,
    0x1000101u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10400u,
    0x0u,
    0x201u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x10504u,
    0x0u,
    0x2u,
    0x1u,
    0x800000u,
    0x600000u,
    0x5E00100u,
    0x0u,
    0x0u,
    0x50000u,
    0x10010500u,
    0x41000000u,
    0x0u,
    0x0u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x500u,
    0x0u,
};
static u32 test_hatch(u32 row)
{
    return object_run(hatch_cases[row], row, &hatch_expected[row * 10]);
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
void hatch_blast_main(struct ShotObj*);
#define HB(field, value) PS(struct ShotObj, field, value)
static const struct ProtoPoke proto_hatch_base[] = { HB(id, 40), HB(state, 1), PO_OWN(active, 1), PO_OWN(id, 0x3F) };
static const struct ProtoObjectRow proto_hatch_rows[] = {
    { PP_CALL(hatch_blast_main), { PO_OWN(id, 0x3E) } },
    { PP_CALL(hatch_blast_main), { HB(unk5, 2), PO_STEP(2, 0, 0), HB(unk8A, 2) } },
};
#undef HB
static const u32 proto_hatch_expected[][8] = {
#include "shot_40_hatch_blast_main_proto_expected.inc"
};
static void proto_hatch_setup(void* object, u32 row)
{
    struct ShotObj* self = object;
    (void)row;
    self->unk7C = (struct WeaponObj*)&main_objects[PO_SLOT];
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    WEAPON_FRAME_COUNTER = 4;
}
static u32 proto_hatch(u32 row)
{
    return proto_object_case_at(1, row, proto_hatch_rows, proto_hatch_expected, proto_hatch_base,
        COUNT(proto_hatch_base), NULL, proto_hatch_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#ifdef VERSION_SATURN_PROTO
void hatch_blast_open(struct ShotObj*);
void hatch_blast_fire(struct ShotObj*);
extern void* hatch_turret_animations[];
#define HB(field, value) PS(struct ShotObj, field, value)
static const struct ProtoObjectRow proto_hatch_more_rows[] = {
    { PP_CALL(hatch_blast_main), { HB(unk5, 2), PO_STEP(2, 0, 1), HB(unk8A, 1), HB(unk2, 0) } },
    { PP_CALL(hatch_blast_fire), { HB(unk5, 1), HB(timer, 5), HB(unk70, 1), HB(unk8A, 0) } },
    { PP_CALL(hatch_blast_open), { HB(unk5, 0), HB(unk6, 1), PO_STEP(2, 0, 0), HB(timer, 0) } },
};
#undef HB
static const u32 proto_hatch_more_expected[][8] = {
#include "shot_40_hatch_blast_more_proto_expected.inc"
};
static void proto_hatch_more_setup(void* object, u32 row)
{
    struct ShotObj* self = object;
    proto_hatch_setup(object, row);
    WEAPON_FRAME_COUNTER = 1;
    if (proto_hatch_more_rows[row].routine == (void (*)(void))hatch_blast_open)
        self->animation_table = (void*)hatch_turret_animations;
}
static u32 proto_hatch_more(u32 row)
{
    return proto_object_case_at(2, row, proto_hatch_more_rows, proto_hatch_more_expected, proto_hatch_base,
        COUNT(proto_hatch_base), NULL, proto_hatch_more_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_HATCH_CASES (COUNT(proto_hatch_rows) + COUNT(proto_hatch_more_rows))
#else
#define PROTO_HATCH_CASES COUNT(proto_hatch_rows)
#endif
#else
#define PROTO_HATCH_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_hatch_blast_main", 0, 0, COUNT(proto_hatch_rows), proto_hatch },
#endif
#ifdef VERSION_SATURN_PROTO
    { "proto_hatch_blast_more", 0, 0, COUNT(proto_hatch_more_rows), proto_hatch_more },
#endif
    { "hatch_blast_states", 0, 0, COUNT(hatch_cases), test_hatch },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_HATCH_CASES + COUNT(hatch_cases);

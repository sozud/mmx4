#include "test_runtime.h"

#include "support/state_cases.h"
#include "main/misc/misc_11_blink_marker.h"

#define bm state_room.misc
#define BLINK(st, kind) (state_reset(0, 0, 0), bm.active = 1, bm.state = st, bm.unk2 = kind, bm.x_pos.i.hi = 0x80, bm.y_pos.i.hi = 0x60)
#define BX() (state_extra = bm.unk17 | (u32)bm.on_screen << 8 | (u32)(u8)bm.ext.misc_11.active << 16)
static void blink_init_plain(void) { BLINK(0, 0), bm.ext.misc_11.active = 1, blink_marker_update(&bm), BX(); }
static void blink_init_1(void) { BLINK(0, 1), blink_marker_update(&bm), BX(); }
static void blink_init_2(void) { BLINK(0, 2), blink_marker_update(&bm), BX(); }
static void blink_init_3(void) { BLINK(0, 3), blink_marker_update(&bm), BX(); }
static void blink_shows(void) { BLINK(1, 0), bm.ext.misc_11.active = 1, blink_marker_update(&bm), BX(); }
static void blink_hides(void) { BLINK(1, 0), bm.on_screen = 1, blink_marker_update(&bm), BX(); }
static void blink_animates(void) { BLINK(1, 2), blink_marker_update(&bm), BX(); }
static void blink_despawn(void) { BLINK(2, 0), bm.ext.misc_11.active = 1, blink_marker_update(&bm), BX(); }
static void (*const blink_cases[])(void) = {
    blink_init_plain,
    blink_init_1,
    blink_init_2,
    blink_init_3,
    blink_shows,
    blink_hides,
    blink_animates,
    blink_despawn,
};
static const u32 blink_expected[] = {
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x1u,
    0xFF000101u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x2u,
    0x0u,
    0x1u,
    0xFF000201u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x3u,
    0x0u,
    0x1u,
    0x301u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x100u,
    0x0u,
    0x2u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x10100u,
    0x0u,
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x1u,
    0x201u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x100u,
    0x0u,
    0x0u,
    0x0u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
};
static u32 test_blink(u32 row)
{
    return object_run(blink_cases[row], row, &blink_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
#define BM(field, value) PS(struct MiscObj, field, value)
static const struct ProtoPoke proto_blink_base[] = { BM(id, 11) };
static const struct ProtoObjectRow proto_blink_rows[] = {
    { PP_CALL(blink_marker_update), { BM(state, 0), BM(unk2, 0), BM(ext.misc_11.active, 1) } },
};
#undef BM
static const u32 proto_blink_expected[][8] = {
#include "misc_11_blink_marker_proto_expected.inc"
};
static void proto_blink_setup(void* object, u32 row)
{
    struct MiscObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_blink(u32 row)
{
    return proto_object_case_at(1, row, proto_blink_rows, proto_blink_expected, proto_blink_base,
        COUNT(proto_blink_base), NULL, proto_blink_setup, &misc_objects[COUNT(misc_objects) - 1],
        sizeof(struct MiscObj), COUNT(main_objects), 0);
}
#define PROTO_BLINK_CASES COUNT(proto_blink_rows)
#else
#define PROTO_BLINK_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_blink_marker_init", 0, 0, PROTO_BLINK_CASES, proto_blink },
#endif
    { "blink_marker_states", 0, 0, COUNT(blink_cases), test_blink },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_BLINK_CASES + COUNT(blink_cases);

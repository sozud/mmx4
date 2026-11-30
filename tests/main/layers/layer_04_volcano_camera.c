#include "test_runtime.h"
#include "main/layers/layer_04_volcano_camera.h"

static struct LayerObj vc;
static u32 volcano(u8 state, u8 section, u8 unk6, s16 player_x)
{
    memset(&vc, 0, sizeof(vc));
    memset(background_objects, 0, sizeof(background_objects));
    vc.active = 1;
    vc.id = 4;
    vc.state = state;
    vc.unk5 = section;
    vc.unk6 = unk6;
    vc.bg_offset = section;
    g_Player.x_pos.i.hi = player_x;
    volcano_camera_update(&vc);
    return vc.unk5 | (u32)vc.unk6 << 8 | (u32)(u8)vc.bg_offset << 16 | (u32)vc.state << 24;
}
static u32 vc_start(void)
{
    u32 seen = volcano(0, 0, 0, 0x8CF);
    assert(background_objects[0].unk2E == 0xA0 && background_objects[0].unk2C == 0x50);
    return seen;
}
static u32 vc_left_settled(void) { return volcano(1, 0, 1, 0x8CF); }
static u32 vc_right_enter(void) { return volcano(1, 0, 1, 0x8D0); }
static u32 vc_right_settled(void) { return volcano(1, 1, 1, 0x8D0); }
static const CTestCase volcano_camera_sections_cases[] = {
    vc_start,
    vc_left_settled,
    vc_right_enter,
    vc_right_settled,
};
static const u32 volcano_camera_sections_cases_expected[] = { 0x1000100u, 0x1000002u, 0x1010101u, 0x1010002u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_player_fixture.h"
void volcano_camera_section_1_done(struct LayerObj* arg0);
static const s16 proto_section_end_rows[][2] = { { 0x1425, 0x280 } };
static const u32 proto_section_end_expected[][2] = {
#include "layer_04_volcano_section_end_proto_expected.inc"
};
static u32 proto_volcano_section_end(u32 row)
{
    u32 seen[2];
    memset(&vc, 0, sizeof(vc));
    vc.active = 1;
    vc.id = 4;
    vc.state = 1;
    vc.unk5 = 1;
    vc.unk6 = 1;
    engine_obj.unkF = 0;
    g_Player.x_pos.i.hi = proto_section_end_rows[row][0];
    g_Player.y_pos.i.hi = proto_section_end_rows[row][1];
    volcano_camera_section_1_done(&vc);
    seen[0] = proto_hash(0, &vc, sizeof(vc));
    seen[1] = proto_hash(0, &engine_obj, sizeof(engine_obj));
    return c_test_observe(1, row, seen, proto_section_end_expected[row], 2);
}
#define PROTO_SECTION_END_CASES COUNT(proto_section_end_rows)
static u32 proto_volcano_settled(u32 row)
{
    static const u32 expected[][1] = {
#include "layer_04_volcano_settled_proto_expected.inc"
    };
    u32 seen = vc_right_settled();
    return c_test_observe(2, row, &seen, expected[row], 1);
}
#define PROTO_SETTLED_CASES 1
#else
#define PROTO_SECTION_END_CASES 0
#define PROTO_SETTLED_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_volcano_section_end", 0, 0, PROTO_SECTION_END_CASES, proto_volcano_section_end },
    { "proto_volcano_settled", 0, 0, PROTO_SETTLED_CASES, proto_volcano_settled },
#endif
    { "volcano_camera_sections", volcano_camera_sections_cases, volcano_camera_sections_cases_expected, COUNT(volcano_camera_sections_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SECTION_END_CASES + PROTO_SETTLED_CASES + COUNT(volcano_camera_sections_cases);

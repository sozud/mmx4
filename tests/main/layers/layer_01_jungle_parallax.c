#include "test_runtime.h"
#include "main/layers/layer_01_jungle_parallax.h"

static struct LayerObj jp;
static u32 parallax(u8 state, u8 section, u8 unk6, s16 player_x, s16 player_y)
{
    memset(&jp, 0, sizeof(jp));
    memset(background_objects, 0, sizeof(background_objects));
    jp.active = 1;
    jp.id = 1;
    jp.state = state;
    jp.unk5 = section;
    jp.unk6 = unk6;
    jp.bg_offset = section;
    g_Player.x_pos.i.hi = player_x;
    g_Player.y_pos.i.hi = player_y;
    background_objects[0].x_pos.i.hi = 0x500;
    background_objects[0].y_pos.i.hi = 0x480;
    background_objects[1].unk40 = 0x100;
    background_objects[1].unk42 = 8;
    jungle_parallax_update(&jp);
    return jp.unk5 | (u32)jp.unk6 << 8 | (u32)(u8)jp.bg_offset << 16 | (u32)background_objects[1].unk4 << 24;
}
#define LAYER_POS() ((u16)background_objects[1].x_pos.i.hi | (u32)(u16)background_objects[1].y_pos.i.hi << 16)
static u32 jp_start(void)
{
    u32 seen = parallax(0, 0, 0, 0x100, 0x100);
    assert(jp.state == 1 && background_objects[1].unk40 == 0x28);
    return seen;
}
static u32 jp_upper_scroll(void)
{
    parallax(1, 0, 1, 0x100, 0x100);
    assert(jp.unk6 == 1 && background_objects[1].unk40 == 0x100);
    return LAYER_POS();
}
static u32 jp_lower_enter(void)
{
    u32 seen = parallax(1, 0, 1, 0x9FF, 0x201);
    assert(background_objects[1].unk40 == 0x200);
    return seen;
}
static u32 jp_lower_stay(void) { return parallax(1, 1, 1, 0x9FF, 0x201); }
static u32 jp_far_enter(void)
{
    u32 seen = parallax(1, 1, 1, 0xA00, 0x201);
    assert(background_objects[1].unk40 == 0xB60);
    return seen;
}
static u32 jp_far_scroll(void)
{
    parallax(1, 2, 1, 0xA00, 0x201);
    return LAYER_POS();
}
static const CTestCase jungle_parallax_sections_cases[] = {
    jp_start,
    jp_upper_scroll,
    jp_lower_enter,
    jp_lower_stay,
    jp_far_enter,
    jp_far_scroll,
};
static const u32 jungle_parallax_sections_cases_expected[] = { 0x5000100u, 0x4800880u, 0x2010101u, 0x10003u, 0x5020102u, 0x4A8FDB8u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void jungle_parallax_update_section(struct LayerObj*);
#define JP(field, value) PS(struct LayerObj, field, value)
static const struct ProtoPoke proto_jungle_base[] = { JP(id, 1), JP(state, 1) };
static const struct ProtoObjectRow proto_jungle_rows[] = {
    { PP_CALL(jungle_parallax_update_section),
        { JP(unk5, 0), JP(unk6, 1), JP(unk15, 0), JP(bg_offset, 0), PP(x_pos.i.hi, 0x450), PP(y_pos.i.hi, 0x200) } },
};
#undef JP
static const u32 proto_jungle_expected[][8] = {
#include "layer_01_jungle_parallax_section_proto_expected.inc"
};
static u32 proto_jungle(u32 row)
{
    return proto_object_case_at(1, row, proto_jungle_rows, proto_jungle_expected, proto_jungle_base,
        COUNT(proto_jungle_base), NULL, NULL, &layer_objects[COUNT(layer_objects) - 1],
        sizeof(struct LayerObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_JUNGLE_CASES COUNT(proto_jungle_rows)
#else
#define PROTO_JUNGLE_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_jungle_section", 0, 0, PROTO_JUNGLE_CASES, proto_jungle },
#endif
    { "jungle_parallax_sections", jungle_parallax_sections_cases, jungle_parallax_sections_cases_expected, COUNT(jungle_parallax_sections_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_JUNGLE_CASES + COUNT(jungle_parallax_sections_cases);

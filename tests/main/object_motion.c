#include "test_runtime.h"
#include "main/object_motion.h"

static u32 minimum_x(void)
{
    return angle_from_delta((s32)0x80000000u, 0);
}
static u32 minimum_y(void)
{
    return angle_from_delta(0, (s32)0x80000000u);
}
static const CTestCase angle_minimum_axes_cases[] = {
    minimum_x,
    minimum_y,
};
static const u32 angle_minimum_axes_cases_expected[] = { 0x0u, 0x18u };

#define ANGLE_CASE(name, x, y)         \
    static u32 name(void)              \
    {                                  \
        return angle_from_delta(x, y); \
    }
ANGLE_CASE(negative_xy, -0x20000, -0x10000)
ANGLE_CASE(negative_x, -0x10000, 0x20000)
ANGLE_CASE(negative_y, 0x10000, -0x20000)
ANGLE_CASE(positive_xy, 0x20000, 0x10000)
ANGLE_CASE(small_y, -1, -1)
ANGLE_CASE(zero_delta, 0, 0)
#define ENTRY(name) name,
static const CTestCase angle_quadrants_cases[] = {
    ENTRY(negative_xy)
        ENTRY(negative_x)
            ENTRY(negative_y)
                ENTRY(positive_xy)
                    ENTRY(small_y)
                        ENTRY(zero_delta)
};
static const u32 angle_quadrants_cases_expected[] = { 0x1Eu, 0x6u, 0x16u, 0xEu, 0x0u, 0x10u };
#undef ANGLE_CASE
#undef ENTRY

#ifdef MMX4_SATURN
#include "scratchpad.h"
static u32 layout_wrap_negative(void)
{
    u8* tilemap = (u8*)&misc_objects[COUNT(misc_objects) - 1];
    u8* saved_tilemap = SP_BG_TILEMAP;
    u32 i, result;
    for (i = 0; i < 0x40; i++)
        tilemap[i] = (u8)i;
    SP_BG_TILEMAP = tilemap;
    layout_width = 8;
    background_objects[0].x_pos.i.hi = 0;
    background_objects[0].y_pos.i.hi = 0;
    background_objects[0].unk4D = 2;
    background_objects[0].unk4E = 3;
    background_objects[0].min_y = 2;
    background_objects[0].max_y = 3;
    result = (u16)get_layout_screen(0, -0x11, -0x11);
    SP_BG_TILEMAP = saved_tilemap;
    return result;
}
static const CTestCase layout_wrap_cases[] = { layout_wrap_negative };
static const u32 layout_wrap_cases_expected[] = { 27u };
#define LAYOUT_WRAP_CASES COUNT(layout_wrap_cases)
#else
#define LAYOUT_WRAP_CASES 0
#endif

#ifdef VERSION_SATURN_PROTO
static const u32 proto_heading_expected[1][2] = {
#include "object_motion_heading_proto_expected.inc"
};
static u32 proto_heading(u32 row)
{
    s32 velocity[2] = { 0x11111111, 0x22222222 };
    func_8002B9F0(&velocity[0], &velocity[1], 12);
    return c_test_observe(1, row, (const u32*)velocity, proto_heading_expected[row], 2);
}
#define PROTO_HEADING_CASES COUNT(proto_heading_expected)
#else
#define PROTO_HEADING_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_heading_velocity", 0, 0, PROTO_HEADING_CASES, proto_heading },
#endif
#ifdef MMX4_SATURN
    { "layout_wrap", layout_wrap_cases, layout_wrap_cases_expected, LAYOUT_WRAP_CASES, 0 },
#endif
    { "angle_minimum_axes", angle_minimum_axes_cases, angle_minimum_axes_cases_expected, COUNT(angle_minimum_axes_cases), 0 },
    { "angle_quadrants", angle_quadrants_cases, angle_quadrants_cases_expected, COUNT(angle_quadrants_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_HEADING_CASES + LAYOUT_WRAP_CASES + COUNT(angle_minimum_axes_cases) + COUNT(angle_quadrants_cases);

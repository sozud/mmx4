#include "test_runtime.h"
#ifndef VERSION_DEMO
#include "main/visuals/visual_05_object_afterimage.h"

static struct PlayerObj ai_owner;
static struct VisualObj ai;
static u32 afterimage(u8 step, s8 flag, u8 part)
{
    memset(&ai_owner, 0, sizeof(ai_owner));
    memset(&ai, 0, sizeof(ai));
    ai_owner.x_pos.i.hi = 0x90;
    ai_owner.y_pos.i.hi = 0x70;
    ai_owner.pad4B[0] = flag;
    ai.active = 1;
    ai.id = 5;
    ai.state = 1;
    ai.unk5 = step;
    ai.unk2 = part;
    ai.on_screen = 1;
    ai.x_pos.i.hi = 0x80;
    ai.y_pos.i.hi = 0x60;
    ai.unk50 = &ai_owner;
    ai.unk5C.owner = &ai_owner;
    object_afterimage_update(&ai);
    return ai.state | (u32)ai.unk5 << 8 | (u32)(u8)ai_owner.pad4B[0] << 16 | (u32)(u8)ai.x_pos.i.hi << 24;
}
static u32 ai_restart(void)
{
    u32 seen = afterimage(1, 1, 1);
    assert(ai.unk54 == 3 && ai.unk56 == 8 && ai.unk58 == 8 && ai.y_pos.i.hi == 0x70);
    return seen;
}
static u32 ai_last_done(void) { return afterimage(2, -1, 2); }
static const CTestCase object_afterimage_steps_cases[] = {
    ai_restart,
    ai_last_done,
};
static const u32 object_afterimage_steps_cases_expected[] = { 0x90010002u, 0x80000200u };

const struct CTestGroup c_test_groups[] = {
    { "object_afterimage_steps", object_afterimage_steps_cases, object_afterimage_steps_cases_expected, COUNT(object_afterimage_steps_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(object_afterimage_steps_cases);
#else
#include "support/proto_object_fixture.h"
void func_80096B88_demo(struct VisualObj*);
#define AI(field, value) PS(struct VisualObj, field, value)
#define AI_FLY(dx) (void (*)(void))(func_80096B88_demo), PP_VOID, (dx)
static const struct ProtoPoke proto_afterimage_base[] = { AI(id, 5), AI(state, 1), AI(y_vel.val, 0x10000) };
static const struct ProtoObjectRow proto_afterimage_rows[] = {
    { AI_FLY(0), { AI(on_screen, 1) } },
    { AI_FLY(0x400), { AI(on_screen, 1) } },
};
#undef AI
#undef AI_FLY
static const u32 proto_afterimage_expected[][8] = {
#include "visual_05_object_afterimage_fly_proto_expected.inc"
};
static void proto_afterimage_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    self->x_pos.val = g_Player.x_pos.val + (proto_afterimage_rows[row].arg << 16);
    self->y_pos = g_Player.y_pos;
}
static u32 proto_afterimage(u32 row)
{
    return proto_object_case_at(1, row, proto_afterimage_rows, proto_afterimage_expected, proto_afterimage_base,
        COUNT(proto_afterimage_base), NULL, proto_afterimage_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#ifdef VERSION_SATURN_PROTO
void object_afterimage_main(struct VisualObj*);
#define AI(field, value) PS(struct VisualObj, field, value)
static const struct ProtoObjectRow proto_afterimage_main_rows[] = {
    { PP_CALL(object_afterimage_main), { AI(state, 0), AI(unk56, 0), PO_SEED(0) } },
    { PP_CALL(object_afterimage_main), { AI(state, 1), AI(on_screen, 0) } },
};
#undef AI
static const u32 proto_afterimage_main_expected[][8] = {
#include "visual_05_object_afterimage_main_proto_expected.inc"
};
static void proto_afterimage_main_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    self->unk50 = &g_Player;
}
static u32 proto_afterimage_main(u32 row)
{
    return proto_object_case_at(2, row, proto_afterimage_main_rows, proto_afterimage_main_expected,
        proto_afterimage_base, COUNT(proto_afterimage_base), NULL,
        proto_afterimage_main_setup, &visual_objects[COUNT(visual_objects) - 1],
        sizeof(struct VisualObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_AFTERIMAGE_MAIN_CASES COUNT(proto_afterimage_main_rows)
#else
#define PROTO_AFTERIMAGE_MAIN_CASES 0
#endif
const struct CTestGroup c_test_groups[] = {
    { "proto_afterimage_fly", 0, 0, COUNT(proto_afterimage_rows), proto_afterimage },
#ifdef VERSION_SATURN_PROTO
    { "proto_afterimage_main", 0, 0, PROTO_AFTERIMAGE_MAIN_CASES, proto_afterimage_main },
#endif
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_afterimage_rows) + PROTO_AFTERIMAGE_MAIN_CASES;
#endif

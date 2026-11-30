#include "test_runtime.h"
#include "main/misc/misc_14_frame_ghost.h"

static u32 ghost(u8 count)
{
    struct MiscObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(background_objects, 0, sizeof(background_objects));
    obj.active = 1;
    obj.state = 1;
    obj.unk7 = count;
    obj.x_pos.i.hi = 0x80;
    obj.y_pos.i.hi = 0x60;
    frame_ghost_update(&obj);
    return (u8)obj.active | (u32)obj.unk7 << 8 | (u32)(u8)obj.on_screen << 16;
}
static u32 fg_showing(void) { return ghost(2); }
static u32 fg_gone(void) { return ghost(1); }
static const CTestCase frame_ghost_fade_cases[] = {
    fg_showing,
    fg_gone,
};
static const u32 frame_ghost_fade_cases_expected[] = { 0x10101u, 0u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void frame_ghost_init(struct MiscObj*);
void func_80046B80(struct MainObj*);
static const struct ProtoPoke proto_ghost_base[] = { PS(struct MiscObj, id, 14), PS(struct MiscObj, state, 0),
    PS(struct MiscObj, unk2, 1) };
static const struct ProtoObjectRow proto_ghost_exec_rows[] = {
    { PP_CALL(frame_ghost_init), { PS(struct MiscObj, unk15, PLAYER_FACING_RIGHT), PS(struct MiscObj, unk7, 0) } },
};
static const u32 proto_ghost_exec_expected[][8] = {
#include "misc_14_frame_ghost_exec_proto_expected.inc"
};
static void proto_ghost_exec_setup(void* object, u32 row)
{
    struct MiscObj* self = object;
    struct MainObj* source = &main_objects[PO_SLOT];
    (void)row;
    memset(source, 0, sizeof(*source));
    source->active = 1;
    source->id = 6;
    source->x_pos = g_Player.x_pos;
    source->y_pos = g_Player.y_pos;
    func_80046B80(source);
    source->unk42 |= 0x8000;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
    self->ext.pointer.unk50 = (struct MiscObj*)source;
}
static u32 proto_ghost_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_ghost_exec_rows, proto_ghost_exec_expected, proto_ghost_base,
        COUNT(proto_ghost_base), NULL, proto_ghost_exec_setup,
        &misc_objects[COUNT(misc_objects) - 1], sizeof(struct MiscObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_GHOST_CASES COUNT(proto_ghost_exec_rows)
#else
#define PROTO_GHOST_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_frame_ghost_exec", 0, 0, PROTO_GHOST_CASES, proto_ghost_exec },
#endif
    { "frame_ghost_fade", frame_ghost_fade_cases, frame_ghost_fade_cases_expected, COUNT(frame_ghost_fade_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_GHOST_CASES + COUNT(frame_ghost_fade_cases);

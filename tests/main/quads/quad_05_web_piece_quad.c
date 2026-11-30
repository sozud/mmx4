#include "test_runtime.h"
#include "main/quads/quad_05_web_piece_quad.h"

static u32 quad_case(u32 mode, u32 observation)
{
    struct QuadObj obj, before;
    struct BackgroundObj background_before[3];
    u32 i, index, scale;
    s32* frame;
    memset(&obj, 0, sizeof(obj));
    memset(background_objects, 0, sizeof(background_objects));
    obj.active = 0xC1;
    obj.id = 5;
    obj.state = 1;
    obj.unk5 = 0x27;
    obj.bg_offset = 0;
    obj.x_pos.i.hi = mode == 0 ? 2000 : 100;
    obj.y_pos.i.hi = mode == 1 ? 100 : 2000;
    obj.ext.quad_5.index = 7;
    obj.ext.quad_5.scale = mode != 1 ? 0x100 : 0x500;
    obj.ext.quad_5.update_timer = mode != 1 ? 0 : 2;
    before = obj;
    memcpy(background_before, background_objects, sizeof(background_before));
    web_piece_quad_main(&obj);
    index = mode != 1 ? 7 : 0;
    scale = 0x100;
    frame = web_piece_quad_frame_table[index];
    before.ext.quad_5.index = index;
    before.ext.quad_5.scale = scale;
    before.ext.quad_5.update_timer = mode != 1 ? 1 : 0;
    before.ext.quad_5.data = frame;
    for (i = 0; i < 4; i++) {
        before.vertices[i].x.val = frame[i * 2] * scale;
        before.vertices[i].y.val = frame[i * 2 + 1] * scale;
    }
    before.on_screen = mode == 1;
    if (mode != 1) {
        before.state = 2;
        before.unk5 = 0;
    }
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    for (i = 0; i < sizeof(background_before) / 4; i++)
        assert(((u32*)background_objects)[i] == ((u32*)background_before)[i]);
    return observation == 0 ? (u8)obj.state | ((u32)(u8)obj.on_screen << 8) | ((u32)obj.ext.quad_5.index << 16) : (u32)obj.vertices[1].x.val;
}
static const u32 web_piece_quad_visibility_context_cases_expected[] = { 0x70002u, 0x10000u, 0x101u, 0x80000u, 0x70002u };
static u32 web_piece_quad_visibility_context_cases_row(u32 row)
{
    return quad_case(row / 2, row % 2);
}

static u32 piece_grow(void)
{
    struct QuadObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(background_objects, 0, sizeof(background_objects));
    obj.active = 0xC1;
    obj.state = 1;
    obj.x_pos.i.hi = 100;
    obj.y_pos.i.hi = 100;
    obj.ext.quad_5.index = 7;
    obj.ext.quad_5.scale = 0x100;
    obj.ext.quad_5.update_timer = 2;
    web_piece_quad_main(&obj);
    assert(obj.ext.quad_5.data == web_piece_quad_frame_table[0] && obj.ext.quad_5.update_timer == 0);
    return obj.ext.quad_5.scale | (u32)obj.ext.quad_5.index << 16;
}
static const CTestCase web_piece_quad_grow_cases[] = { piece_grow };
static const u32 web_piece_quad_grow_cases_expected[] = { 0x140u };

#ifdef VERSION_SATURN_PROTO
static u32 proto_piece_mirrored(u32 row)
{
    static const u32 expected[][3] = {
#include "quad_05_web_piece_mirrored_proto_expected.inc"
    };
    struct QuadObj obj, before;
    u32 seen[3], i, hash = 0;
    memset(&obj, 0, sizeof(obj));
    memset(background_objects, 0, sizeof(background_objects));
    obj.active = 0xC1;
    obj.id = 5;
    obj.state = 1;
    obj.bg_offset = 0;
    obj.x_pos.i.hi = -8;
    obj.y_pos.i.hi = -8;
    obj.vertices[0].x.i.hi = 0x200;
    obj.vertices[0].y.i.hi = 0x10;
    obj.vertices[1].x.i.hi = 0x1F0;
    obj.vertices[3].y.i.hi = 0;
    before = obj;
    seen[0] = (u32)web_piece_quad_is_visible(&obj);
    for (i = 0; i < sizeof(obj); i++)
        hash = hash * 31 + (((u8*)&obj)[i] ^ ((u8*)&before)[i]);
    seen[1] = hash;
    seen[2] = (u16)obj.vertices[1].x.i.hi | (u32)(u16)obj.vertices[3].y.i.hi << 16;
    return c_test_observe(0, row, seen, expected[row], 3);
}
#define PROTO_PIECE_MIRRORED_CASES 1

#include "support/proto_object_fixture.h"
void web_piece_quad_init(struct QuadObj*);
#define WQ(field, value) PS(struct QuadObj, field, value)
static const struct ProtoPoke proto_piece_quad_base[] = { WQ(id, 5), WQ(state, 0) };
static const struct ProtoObjectRow proto_piece_quad_exec_rows[] = {
    { PP_CALL(web_piece_quad_init), { WQ(bg_offset, 1), WQ(ext.quad_5.scale, 0x300), WQ(ext.quad_5.index, 2), WQ(ext.quad_5.update_timer, 3) } },
};
#undef WQ
static const u32 proto_piece_quad_exec_expected[][8] = {
#include "quad_05_web_piece_quad_exec_proto_expected.inc"
};
static void proto_piece_quad_exec_setup(void* object, u32 row)
{
    struct QuadObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_piece_quad_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_piece_quad_exec_rows, proto_piece_quad_exec_expected,
        proto_piece_quad_base, COUNT(proto_piece_quad_base), NULL, proto_piece_quad_exec_setup,
        &g_QuadObjects[COUNT(g_QuadObjects) - 1], sizeof(struct QuadObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_PIECE_QUAD_EXEC_CASES COUNT(proto_piece_quad_exec_rows)
#else
#define PROTO_PIECE_MIRRORED_CASES 0
#define PROTO_PIECE_QUAD_EXEC_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_piece_mirrored", 0, 0, PROTO_PIECE_MIRRORED_CASES, proto_piece_mirrored },
    { "proto_web_piece_quad_exec", 0, 0, PROTO_PIECE_QUAD_EXEC_CASES, proto_piece_quad_exec },
#endif
    { "web_piece_quad_grow", web_piece_quad_grow_cases, web_piece_quad_grow_cases_expected, COUNT(web_piece_quad_grow_cases), 0 },
    { "web_piece_quad_visibility_context", NULL, web_piece_quad_visibility_context_cases_expected, COUNT(web_piece_quad_visibility_context_cases_expected), web_piece_quad_visibility_context_cases_row },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_PIECE_MIRRORED_CASES + PROTO_PIECE_QUAD_EXEC_CASES + COUNT(web_piece_quad_visibility_context_cases_expected) + COUNT(web_piece_quad_grow_cases);

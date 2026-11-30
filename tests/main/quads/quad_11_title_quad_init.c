#include "test_runtime.h"
#include "main/quads/quad_11_title_quad.h"

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void title_quad_init(struct QuadObj* arg0);
#define TI(field, value) PS(struct QuadObj, field, value)
#define TI_ROW(kind)                                                                       \
    {                                                                                      \
        PP_CALL(title_quad_init),                                                          \
        {                                                                                  \
            TI(unk2, kind), TI(ext.title_quad.unk38, 0x5A), TI(ext.title_quad.unk43, 0x5A) \
        }                                                                                  \
    }
static const struct ProtoPoke proto_init_base[] = { TI(id, 11), TI(state, 0), TI(x_pos.i.hi, 0x40), TI(y_pos.i.hi, 0x30) };
static const struct ProtoObjectRow proto_init_rows[] = {
    TI_ROW(4),
    TI_ROW(5),
    TI_ROW(9),
    TI_ROW(6),
};
#undef TI_ROW
#undef TI
static const u32 proto_init_expected[][8] = {
#include "quad_11_title_quad_init_proto_expected.inc"
};
static u32 proto_init(u32 row)
{
    return proto_object_case_at(1, row, proto_init_rows, proto_init_expected, proto_init_base, COUNT(proto_init_base),
        NULL, NULL, &g_QuadObjects[COUNT(g_QuadObjects) - 1], sizeof(struct QuadObj),
        COUNT(main_objects), PO_MORE);
}
const struct CTestGroup c_test_groups[] = {
    { "proto_title_quad_init", 0, 0, COUNT(proto_init_rows), proto_init },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_init_rows);
#else
const struct CTestGroup c_test_groups[] = {};
const u32 c_test_group_count = 0;
const u32 c_test_count = 0;
#endif

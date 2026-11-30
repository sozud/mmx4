#include "test_runtime.h"
#include "main/quads/quad_13_null.h"

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
#define QN(field, value) PS(struct QuadObj, field, value)
static const struct ProtoPoke proto_null_base[] = { QN(id, 13), PP_ENG(unk1F, 5) };
static const struct ProtoObjectRow proto_null_rows[] = {
    { PP_CALL(quad_null_update), { QN(state, 0) } },
};
#undef QN
static const u32 proto_null_expected[][8] = {
#include "quad_13_null_proto_expected.inc"
};
static u32 proto_null(u32 row)
{
    return proto_object_case_at(1, row, proto_null_rows, proto_null_expected, proto_null_base, COUNT(proto_null_base),
        NULL, NULL, &g_QuadObjects[COUNT(g_QuadObjects) - 1], sizeof(struct QuadObj),
        COUNT(main_objects), PO_MORE);
}
const struct CTestGroup c_test_groups[] = {
    { "proto_quad_null", 0, 0, COUNT(proto_null_rows), proto_null },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_null_rows);
#else
const struct CTestGroup c_test_groups[] = {};
const u32 c_test_group_count = 0;
const u32 c_test_count = 0;
#endif

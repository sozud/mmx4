#include "test_runtime.h"
#include "main/misc/misc_26_slash_beast_afterimage.h"

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void slash_beast_afterimage_despawn(struct MiscObj*);
#define SA(field, value) PS(struct MiscObj, field, value)
static const struct ProtoPoke proto_afterimage_base[] = { SA(id, 26), SA(state, 1) };
static const struct ProtoObjectRow proto_afterimage_rows[] = {
    { PP_CALL(slash_beast_afterimage_despawn), { SA(unk2, 1) } },
    { PP_CALL(slash_beast_afterimage_despawn), { SA(unk2, 0) } },
};
#undef SA
static const u32 proto_afterimage_expected[][8] = {
#include "misc_26_slash_beast_afterimage_proto_expected.inc"
};
static void proto_afterimage_setup(void* object, u32 row)
{
    struct MiscObj* self = object;
    u8* record = (u8*)&misc_objects[COUNT(misc_objects) - 2] + 0x20;
    (void)row;
    *record = 0xF5;
    self->backref = record;
}
static u32 proto_afterimage(u32 row)
{
    return proto_object_case_at(1, row, proto_afterimage_rows, proto_afterimage_expected, proto_afterimage_base,
        COUNT(proto_afterimage_base), NULL, proto_afterimage_setup,
        &misc_objects[COUNT(misc_objects) - 1], sizeof(struct MiscObj), COUNT(main_objects), 0);
}
const struct CTestGroup c_test_groups[] = {
    { "proto_slash_beast_afterimage_despawn", 0, 0, COUNT(proto_afterimage_rows), proto_afterimage },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_afterimage_rows);
#else
const struct CTestGroup c_test_groups[] = {};
const u32 c_test_group_count = 0;
const u32 c_test_count = 0;
#endif

#include "test_runtime.h"
#include "main/mains/main_05_robot_bee.h"

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_80044F88(struct MainObj*);
void robot_bee_glide_start(struct MainObj*);
static const struct ProtoPoke proto_glide_base[] = { PO(id, 5), PO(unk2, 1), PO(x_pos.i.hi, 0x100), PO(y_pos.i.hi, 0x80) };
static const struct ProtoObjectRow proto_glide_rows[] = {
    { PP_CALL(robot_bee_glide_start),
        { PO(unk5, 3), PO(unk6, 0), PO(unk15, PLAYER_FACING_RIGHT), PO(x_speed, 0), PO(y_speed, 0) } },
};
static const u32 proto_glide_expected[][8] = {
#include "main_05_robot_bee_glide_proto_expected.inc"
};
static u32 proto_glide(u32 row)
{
    return proto_object_case(1, row, proto_glide_rows, proto_glide_expected, proto_glide_base, COUNT(proto_glide_base),
        func_80044F88, NULL);
}
const struct CTestGroup c_test_groups[] = {
    { "proto_robot_bee_glide", 0, 0, COUNT(proto_glide_rows), proto_glide },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_glide_rows);
#else
const struct CTestGroup c_test_groups[] = {};
const u32 c_test_group_count = 0;
const u32 c_test_count = 0;
#endif

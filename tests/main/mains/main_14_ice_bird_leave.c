#include "test_runtime.h"
#include "main/mains/main_14_ice_bird.h"

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void ice_bird_init(struct MainObj*);
static const struct ProtoPoke proto_leave_base[] = {
    PO(id, 0x0E),
    PO(x_pos.i.hi, 0x100),
    PO(y_pos.i.hi, 0x80),
    PP(x_pos.i.hi, 0x180),
};
#define LEAVE(facing)                                                                                        \
    {                                                                                                        \
        PP_CALL(ice_bird_leave_start),                                                                       \
        {                                                                                                    \
            PO(unk5, 5), PO(unk6, 0), PO(unk15, facing), PO(x_speed, 0), PO(hurt_box, 0), PO(attack_box, 0), \
                PP_ENG(character_state.bytes[0], 7)                                                          \
        }                                                                                                    \
    }
static const struct ProtoObjectRow proto_leave_rows[] = {
    LEAVE(0),
    LEAVE(PLAYER_FACING_RIGHT),
};
#undef LEAVE
static const u32 proto_leave_expected[][8] = {
#include "main_14_ice_bird_leave_proto_expected.inc"
};
static u32 proto_leave(u32 row)
{
    return proto_object_case_at(1, row, proto_leave_rows, proto_leave_expected, proto_leave_base,
        COUNT(proto_leave_base), (void (*)(void*))ice_bird_init, NULL, &main_objects[PO_SLOT],
        sizeof(struct MainObj), PO_SLOT, PO_MORE);
}
const struct CTestGroup c_test_groups[] = {
    { "proto_ice_bird_leave", 0, 0, COUNT(proto_leave_rows), proto_leave },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = COUNT(proto_leave_rows);
#else
const struct CTestGroup c_test_groups[] = {};
const u32 c_test_group_count = 0;
const u32 c_test_count = 0;
#endif

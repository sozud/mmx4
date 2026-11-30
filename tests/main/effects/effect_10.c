#include "test_runtime.h"
#include "support/sound_probe.h"

void func_800B7EE8(struct EffectObj*);

static u32 zone_rows(u32 row)
{
    struct EffectObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(&g_Player, 0, sizeof(g_Player));
    sound_probe_begin_group(5);
    obj.active = 1;
    obj.id = 10;
    obj.state = row != 0;
    obj.ext.unk_effect.unk14 = row == 0 ? 0x55 : row == 2 ? 1
                                                          : 0;
    engine_obj.substage = row == 3;
    g_Player.x_pos.i.hi = row == 3 ? 0x300 : 0x100;
    g_Player.y_pos.i.hi = row == 3 ? 0x300 : 0x100;
    func_800B7EE8(&obj);
    assert(obj.state == 1);
    assert(obj.ext.unk_effect.unk14 == (row == 0 ? 0 : row == 3 ? 6
                                                                : 1));
    SOUND_CHECK(sound_probe_id() == (row == 1 ? 0 : row == 3 ? 1
                                                             : -1));
    return 1;
}

#ifdef VERSION_DEMO
#include "support/proto_object_fixture.h"
struct ProtoZone {
    s16 left, right, top, bottom;
    u8 sound_id, pad;
};
extern struct ProtoZone* sound_zone_lists[2];
#define ZN_RUN(zone) (void (*)(void)) func_800B7EE8, PP_VOID, (zone)
#define ZN_SUB(n) PP_ENG(substage, n)
#define ZN_ACTIVE(bits) PS(struct EffectObj, ext.unk_effect.unk14, bits)
static const struct ProtoPoke proto_zone_base[] = { PS(struct EffectObj, id, 10), PS(struct EffectObj, state, 1) };
static const struct ProtoObjectRow proto_zone_rows[] = {
    { ZN_RUN(0), { ZN_SUB(0), ZN_ACTIVE(0x2) } },
    { ZN_RUN(1), { ZN_SUB(0), ZN_ACTIVE(0x4) } },
    { ZN_RUN(2), { ZN_SUB(0), ZN_ACTIVE(0x8) } },
    { ZN_RUN(3), { ZN_SUB(0), ZN_ACTIVE(0x1) } },
    { ZN_RUN(0), { ZN_SUB(1), ZN_ACTIVE(0x0) } },
    { ZN_RUN(2), { ZN_SUB(1), ZN_ACTIVE(0x0) } },
    { ZN_RUN(2), { ZN_SUB(1), ZN_ACTIVE(0x8) } },
    { ZN_RUN(3), { ZN_SUB(1), ZN_ACTIVE(0x1) } },
    { ZN_RUN(4), { ZN_SUB(1), ZN_ACTIVE(0x3) } },
    { ZN_RUN(4), { ZN_SUB(1), ZN_ACTIVE(0x6) } },
};
static const u32 proto_zone_expected[][8] = {
#include "effect_10_proto_expected.inc"
};
static void proto_zone_setup(void* object, u32 row)
{
    u32 zone = (u32)proto_zone_rows[row].arg;
    const struct ProtoZone* z = &sound_zone_lists[(s8)engine_obj.substage][zone & 3];
    (void)object;
    g_Player.x_pos.i.hi = zone < 4 ? (z->left + z->right) / 2 : 0x7000;
    g_Player.y_pos.i.hi = zone < 4 ? (z->top + z->bottom) / 2 : 0x7000;
}
static u32 proto_zone(u32 row)
{
    return proto_object_case_at(1, row, proto_zone_rows, proto_zone_expected, proto_zone_base, COUNT(proto_zone_base),
        NULL, proto_zone_setup, &effect_objects[COUNT(effect_objects) - 1],
        sizeof(struct EffectObj), COUNT(main_objects), PO_MORE);
}
#define PROTO_ZONE_CASES COUNT(proto_zone_rows)
#else
#define PROTO_ZONE_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_DEMO
    { "proto_sound_zones", 0, 0, PROTO_ZONE_CASES, proto_zone },
#endif
    { "zone_rows", 0, 0, 4, zone_rows },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_ZONE_CASES + 4;

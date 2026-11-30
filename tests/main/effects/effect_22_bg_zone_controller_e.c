#include "test_runtime.h"
#include "main/effects/effect_20_bg_zone_controller_d.h"
#include "main/effects/effect_22_bg_zone_controller_e.h"

struct ZoneStep {
    s16 player_x;
    u8 zone, unk6;
    s8 camera_dx, unk16, unk17;
    u8 out_unk5, out_unk6;
    s8 out_unk16, out_unk17;
    u8 checkpoint, bg1_unk4, bg2_unk4;
};
static const struct ZoneStep zone_steps[] = {
    { 0x100, 5, 0, 0, 0, 0, 0, 1, 0, 0, 0xFF, 0, 0 },
    { 0x100, 0, 1, 3, 1, 0, 0, 1, 1, 3, 0xFF, 0, 0 },
    { 0x100, 0, 1, -3, 1, 0, 0, 1, 1, -3, 0xFF, 0, 0 },
    { 0x100, 0, 1, 10, 2, 0, 0, 1, 0, 0, 0xFF, 0, 0 },
    { 0x100, 0, 1, -10, 0, 0, 0, 1, 2, 0, 0xFF, 0, 0 },
    { 0x100, 0, 1, 8, 0, 0, 0, 1, 1, 0, 0xFF, 0, 0 },
    { 0x100, 0, 1, -8, 2, 0, 0, 1, 1, 0, 0xFF, 0, 0 },
    { 0x100, 0, 1, 0, 1, 5, 0, 1, 1, 5, 0xFF, 0, 0 },
    { 0x980, 1, 0, 0, 0, 0, 1, 1, 0, 0, 0xFF, 0, 0 },
    { 0x980, 1, 1, 0, 0, 0, 5, 0, 0, 0, 0xFF, 0, 0 },
    { 0xA10, 2, 0, 0, 0, 0, 2, 1, 0, 0, 0xFF, 1, 3 },
    { 0xFDF, 2, 1, 0, 0, 0, 2, 1, 0, 0, 0xFF, 0, 0 },
    { 0xFE0, 2, 1, 0, 0, 0, 2, 1, 0, 0, 2, 0, 0 },
    { 0x1800, 3, 0, 0, 0, 0, 3, 1, 0, 0, 0xFF, 1, 3 },
    { 0x1800, 3, 1, 0, 0, 0, 5, 0, 0, 0, 0xFF, 0, 0 },
};
static u32 zone_step(u32 row)
{
    const struct ZoneStep* c = &zone_steps[row];
    struct EffectObj obj;
    memset(&obj, 0, sizeof(obj));
    memset(&g_Player, 0, sizeof(g_Player));
    memset(&engine_obj, 0, sizeof(engine_obj));
    memset(background_objects, 0, sizeof(background_objects));
    engine_obj.checkpoint = 0xFF;
    g_Player.x_pos.i.hi = c->player_x;
    background_objects[0].unk14.i.hi = 0x200;
    background_objects[0].x_pos.i.hi = 0x200 + c->camera_dx;
    obj.active = 1;
    obj.id = 22;
    obj.state = row == 0 ? 0 : 1;
    obj.unk5 = c->zone;
    obj.unk6 = c->unk6;
    obj.ext.effect_22.unk14 = c->zone;
    obj.ext.effect_22.unk16 = c->unk16;
    obj.ext.effect_22.unk17 = c->unk17;
    bg_zone_controller_e_update(&obj);
    assert(obj.state == 1 && obj.unk5 == c->out_unk5 && obj.unk6 == c->out_unk6);
    assert(obj.ext.effect_22.unk14 == (row == 0 ? 0 : c->zone));
    assert((s8)obj.ext.effect_22.unk16 == c->out_unk16 && (s8)obj.ext.effect_22.unk17 == c->out_unk17);
    assert((u8)engine_obj.checkpoint == c->checkpoint && engine_obj.unkF == (c->checkpoint != 0xFF ? -0x40 : 0));
    assert(background_objects[1].unk4 == c->bg1_unk4 && background_objects[2].unk4 == c->bg2_unk4);
    assert(background_objects[0].unk4 == (row == 0 ? 2 : 0));
    if (row >= 3 && row <= 6) {
        assert(background_objects[1].unk4C == 1);
#ifdef MMX4_SATURN
        assert(background_objects[1].x_pos.val == (c->out_unk16 == 1 ? 0x2000000 : 0));
        assert(background_objects[1].y_pos.val == (c->out_unk16 == 2 ? 0x3000000 : 0x2000000));
#else
        assert(background_objects[1].x_pos.i.hi == c->out_unk16 << 9);
#endif
    } else {
        assert(background_objects[1].unk4C == 0 && background_objects[1].x_pos.val == 0);
    }
    return 1;
}

#include "support/background_zone.h"
ZONE_CASE(1, 0)
ZONE_CASE(1, 1)
static const CTestCase zone_e_dispatch_cases[] = { ZONE_ENTRY(1, 0) ZONE_ENTRY(1, 1) };

static const u32 zone_e_dispatch_cases_expected[] = { 0x77770124u, 0x77770005u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
#define ZE(field, value) PS(struct EffectObj, field, value)
static const struct ProtoPoke proto_zone_e_base[] = { ZE(id, 22), ZE(state, 1), ZE(unk6, 1) };
static const struct ProtoObjectRow proto_zone_e_rows[] = {
    { (void (*)(void))bg_zone_controller_e_zone_0_scroll, PP_VOID, 8,
        { ZE(ext.effect_22.unk16, 1), ZE(ext.effect_22.unk17, 0) } },
};
#undef ZE
static const u32 proto_zone_e_expected[][8] = {
#include "effect_22_bg_zone_controller_e_scroll_proto_expected.inc"
};
static void proto_zone_e_setup(void* object, u32 row)
{
    (void)object;
    memset(&background_objects[1], 0, sizeof(background_objects[1]));
    background_objects[0].unk14.val = 0x2000000;
    background_objects[0].x_pos.val = 0x2000000 + proto_zone_e_rows[row].arg * 0x10000;
}
static u32 proto_zone_e_extra(u32 result)
{
    return proto_hash(result, background_objects, 2 * sizeof(background_objects[0]));
}
static u32 proto_zone_e(u32 row)
{
    u32 seen;
    proto_object_extra = proto_zone_e_extra;
    seen = proto_object_case_at(1, row, proto_zone_e_rows, proto_zone_e_expected, proto_zone_e_base,
        COUNT(proto_zone_e_base), NULL, proto_zone_e_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
    proto_object_extra = NULL;
    return seen;
}
#define PROTO_ZONE_E_CASES COUNT(proto_zone_e_rows)
#else
#define PROTO_ZONE_E_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_zone_e_scroll", 0, 0, PROTO_ZONE_E_CASES, proto_zone_e },
#endif
    { "zone_step", 0, 0, COUNT(zone_steps), zone_step },
    { "zone_e_dispatch", zone_e_dispatch_cases, zone_e_dispatch_cases_expected, COUNT(zone_e_dispatch_cases), 0 },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_ZONE_E_CASES + COUNT(zone_steps) + COUNT(zone_e_dispatch_cases);

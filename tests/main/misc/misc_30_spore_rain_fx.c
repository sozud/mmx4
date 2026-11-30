#include "test_runtime.h"
#include "main/misc/misc_30_spore_rain_fx.h"

struct spore_rain_fx_animate_case {
    u32 state, unk2, unk54, x_pos;
    u32 expected[8];
};
static const struct spore_rain_fx_animate_case spore_rain_fx_animate_cases[] = {
    { 2, 0, 0, 0, { 0u, 0u, 0u, 0u, 0u, 0u, 0u, 0u } },
    { 0, -1, 1, 33554946, { 0u, 0u, 0u, 1u, 0x200u, 0x2000202u, 0u, 0u } },
    { 0, -1, 0, 0, { 0xFFFFFFFFu, 0u, 1u, 0u, 0u, 0u, 0u, 0u } },
};
static u32 test_spore_rain_fx_animate(u32 row)
{
    const struct spore_rain_fx_animate_case* c = &spore_rain_fx_animate_cases[row];
    u32 observed_values[8];
    struct MiscObj obj;
    struct MainObj child_0;
    memset(&obj, 0, sizeof(obj));
    memset(&child_0, 0, sizeof(child_0));
    memset(&background_objects, 0, sizeof(background_objects));
    child_0.state = c->state;
    obj.unk2 = c->unk2;
    obj.ext.misc_30.unk54 = c->unk54;
    child_0.x_pos.val = c->x_pos;
    obj.ext.misc_30.owner = &child_0;
    spore_rain_fx_animate(&obj);
    observed_values[0] = (u32)obj.ext.misc_30.unk54;
    observed_values[1] = (u32)obj.ext.misc_30.unk56;
    observed_values[2] = (u32)obj.on_screen;
    observed_values[3] = (u32)obj.state;
    observed_values[4] = (u32)obj.x_pos.i.hi;
    observed_values[5] = (u32)obj.x_pos.val;
    observed_values[6] = (u32)obj.y_pos.i.hi;
    observed_values[7] = (u32)obj.y_pos.val;
    return c_test_observe(0, row, observed_values, c->expected, 8);
}

#include "support/state_cases.h"
static struct MainObj spore_owner;
#define sm state_room.misc
#define SPORE(count, side) (state_reset(0, 0, 0), memset(&spore_owner, 0, sizeof(spore_owner)), spore_owner.state = 1, sm.active = 1, sm.x_pos.i.hi = 0x80, sm.y_pos.i.hi = 0x60, sm.ext.misc_30.owner = &spore_owner, sm.ext.misc_30.unk56 = count, sm.ext.misc_30.unk54 = side, spore_rain_fx_update(&sm), state_extra = (u8)sm.ext.misc_30.unk54 | (u32)(u16)sm.ext.misc_30.unk56 << 16)
static void sp_landed(void)
{
    SPORE(1, 0);
}
static void sp_zig(void) { SPORE(5, 0); }
static void sp_zag(void) { SPORE(5, 0x20); }

static void (*const sp_cases[])(void) = {
    sp_landed,
    sp_zig,
    sp_zag,
};
static const u32 sp_expected[] = {
    0x1u,
    0x1u,
    0x800000u,
    0x600000u,
    0u,
    0u,
    0u,
    0x50000u,
    0u,
    0u,
    0u,
    0x1u,
    0xA00000u,
    0x610000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x40020u,
    0u,
    0u,
    0x1u,
    0x600000u,
    0x610000u,
    0u,
    0u,
    0u,
    0x40000u,
    0x40000u,
    0u,
};
static u32 test_sp(u32 row)
{
    return object_run(sp_cases[row], row, &sp_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void func_800AE688_demo(struct MiscObj* self);
extern u8 saturn_sound_output;
extern union AnimationStep D_800DD354_demo[3];
#define SR(field, value) PS(struct MiscObj, field, value)
#define SR_INIT(output) (void (*)(void))(func_800AE688_demo), PP_VOID, (output)
static const struct ProtoPoke proto_menu_text_base[] = { SR(id, 30) };
static const struct ProtoObjectRow proto_menu_text_rows[] = {
    { SR_INIT(1), { SR(unk2, 0x56) } },
    { SR_INIT(0), { SR(unk2, 0x57) } },
    { SR_INIT(0), { SR(unk2, 0x10) } },
};
#undef SR_INIT
#undef SR
static const u32 proto_menu_text_expected[][8] = {
#include "misc_30_menu_text_proto_expected.inc"
};
static void proto_menu_text_setup(void* object, u32 row)
{
    (void)object;
    saturn_sound_output = (u8)proto_menu_text_rows[row].arg;
}
static u32 proto_menu_text_steps(u32 result)
{
    return proto_hash(result, D_800DD354_demo, sizeof(D_800DD354_demo));
}
static void proto_menu_text_after(void* object)
{
    *(u32*)((u8*)object + 0x44) = 0;
}
static u32 proto_menu_text(u32 row)
{
    u32 seen;
    proto_object_after = proto_menu_text_after;
    proto_object_extra = proto_menu_text_steps;
    seen = proto_object_case_at(1, row, proto_menu_text_rows, proto_menu_text_expected, proto_menu_text_base,
        COUNT(proto_menu_text_base), NULL, proto_menu_text_setup,
        &misc_objects[COUNT(misc_objects) - 1], sizeof(struct MiscObj), COUNT(main_objects), 0);
    proto_object_extra = NULL;
    proto_object_after = NULL;
    return seen;
}
#define PROTO_MENU_TEXT_CASES COUNT(proto_menu_text_rows)
#else
#define PROTO_MENU_TEXT_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_menu_text_init", 0, 0, PROTO_MENU_TEXT_CASES, proto_menu_text },
#endif
    { "spore_rain_steps", 0, 0, COUNT(sp_cases), test_sp },
    { "spore_rain_fx_animate", 0, 0, 3, test_spore_rain_fx_animate },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_MENU_TEXT_CASES + 3 + COUNT(sp_cases);

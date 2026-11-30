#include "test_runtime.h"
#include "main/visuals/visual_11_charge_ring.h"
#include "main/mains/main_14_ice_bird.h"

static u32 ring_case(u32 mode)
{
    struct VisualObj obj, expected;
    struct MainObj parent, parent_expected;
    struct PlayerObj player_before = g_Player;
    struct BackgroundObj backgrounds_before[3];
    u32 i, start = mode == 9 ? 6 : 3;
    s32 variant = mode == 5 || mode == 7 ? 0xFF : mode == 4 ? 7
        : mode >= 1 && mode <= 3 || mode == 9               ? 6
                                                            : 3;
    memset(&obj, 0, sizeof(obj));
    memset(&parent, 0, sizeof(parent));
    memcpy(backgrounds_before, background_objects, sizeof(backgrounds_before));
    parent.active = mode == 7 || mode == 8 ? 0 : 0x41;
    parent.id = 43;
    parent.state = mode == 6 ? 2 : 1;
    parent.unk5 = mode == 1 ? 1 : mode == 2 ? 2
        : mode == 3 || mode == 4            ? 3
                                            : 0;
    parent.ext.main_14.visual_variant = variant;
    parent.x_pos.val = 100 * 65536 + 0x1234;
    parent.y_pos.val = 100 * 65536 + 0x5678;
    obj.active = 0x41;
    obj.id = 11;
    obj.state = 1;
    obj.unk2 = start;
    obj.bg_offset = -1;
    obj.on_screen = 0;
    obj.unk50 = PLAYER_OBJECT(&parent);
    obj.x_pos.val = 50 * 65536 + 0xABCD;
    obj.y_pos.val = 60 * 65536 + 0xFEDC;
    obj.animation_table = (u32**)ice_bird_animations;
    ANIMATED_OBJECT(&obj)->animation_cursor = (u32*)ice_bird_animations[start];
    obj.animation_step = ice_bird_animations[start][0];
    obj.unk17 = start;
    obj.previous_animation_index = 0x27;
    expected = obj;
    parent_expected = parent;
    if (parent.active)
        parent_expected.id = 14;
    else
        expected.state++;
    if (mode == 5 || mode == 6 || mode == 7) {
        expected.state++;
    } else {
        if (mode == 3 || mode == 4) {
            expected.unk2 = variant;
            expected.unk17 = variant;
            expected.previous_animation_index = 0xFF;
            ANIMATED_OBJECT(&expected)->animation_cursor = (u32*)ice_bird_animations[variant];
            expected.animation_step = ice_bird_animations[variant][0];
        }
        if (mode == 3 || mode == 9) {
            ANIMATED_OBJECT(&expected)->animation_cursor = (u32*)(ice_bird_animations[6] + 1);
            expected.animation_step = ice_bird_animations[6][1];
        } else
            expected.animation_step.fields.duration--;
        expected.x_pos.i.hi = 100;
        expected.y_pos.i.hi = 100;
        if (mode == 1)
            expected.y_pos.i.hi = 95;
        else if (mode == 2 || mode == 3 || mode == 4) {
            expected.x_pos.i.hi = 98;
            expected.y_pos.i.hi = 90;
        }
        expected.on_screen = 1;
    }
    func_800B1864(&obj);
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&expected)[i]);
    for (i = 0; i < sizeof(parent) / 4; i++)
        assert(((u32*)&parent)[i] == ((u32*)&parent_expected)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    for (i = 0; i < sizeof(backgrounds_before) / 4; i++)
        assert(((u32*)background_objects)[i] == ((u32*)backgrounds_before)[i]);
    return obj.state | ((u32)(u8)obj.unk2 << 8) | ((u32)obj.animation_step.fields.duration << 16);
}
static const u32 charge_ring_parent_animation_context_cases_expected[] = { 0x50301u, 0x50301u, 0x50301u, 0x10601u, 0x20701u, 0x60302u, 0x60302u, 0x60303u, 0x50302u, 0x10601u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void charge_ring_init(struct VisualObj*);
void ice_bird_init(struct MainObj*);
static const struct ProtoPoke proto_ring_base[] = { PS(struct VisualObj, id, 11), PS(struct VisualObj, state, 0),
    PS(struct VisualObj, unk2, 3) };
static const struct ProtoObjectRow proto_ring_exec_rows[] = {
    { PP_CALL(charge_ring_init), { PS(struct VisualObj, unk15, 0), PS(struct VisualObj, on_screen, 0) } },
};
static const u32 proto_ring_exec_expected[][8] = {
#include "visual_11_charge_ring_exec_proto_expected.inc"
};
static void proto_ring_exec_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    struct MainObj* owner = &main_objects[PO_SLOT];
    (void)row;
    memset(owner, 0, sizeof(*owner));
    owner->active = 1;
    owner->id = 0x0E;
    owner->x_pos.i.hi = g_Player.x_pos.i.hi - 0x40;
    owner->y_pos.i.hi = g_Player.y_pos.i.hi - 0x20;
    ice_bird_init(owner);
    owner->unk15 = PLAYER_FACING_RIGHT;
    self->unk50 = PLAYER_OBJECT(owner);
    self->unk3C = ANIMATED_OBJECT(owner)->unk3C;
    self->animation_table = ANIMATED_OBJECT(owner)->animation_table;
    self->unk40 = owner->unk40;
    self->unk42 = owner->unk42;
    self->unk16 = VISUAL_SATURN_LAYER(4);
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_ring_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_ring_exec_rows, proto_ring_exec_expected, proto_ring_base,
        COUNT(proto_ring_base), NULL, proto_ring_exec_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_RING_CASES COUNT(proto_ring_exec_rows)
#else
#define PROTO_RING_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_charge_ring_exec", 0, 0, PROTO_RING_CASES, proto_ring_exec },
#endif
    { "charge_ring_parent_animation_context", NULL, charge_ring_parent_animation_context_cases_expected, COUNT(charge_ring_parent_animation_context_cases_expected), ring_case },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_RING_CASES + COUNT(charge_ring_parent_animation_context_cases_expected);

#include "test_runtime.h"
#include "main/effects/effect_14_item_scatter.h"
#include "main/effects/edge_spawner_data.h"

struct item_scatter_spawn_case {
    u32 id, pool_0_full;
    u32 expected[6];
};
static const struct item_scatter_spawn_case item_scatter_spawn_cases[] = {
    { 255, 0, { 0u, 0u, 0u, 0u, 0u, 1u } },
    { 0, 255, { 1u, 0u, 0u, 0u, 0u, 1u } },
    { 0, 0, { 0x41u, 7u, 0u, 0u, 0u, 1u } },
};
static u32 test_item_scatter_spawn(u32 row)
{
    const struct item_scatter_spawn_case* c = &item_scatter_spawn_cases[row];
    u32 observed_values[6];
    struct EffectObj obj;
    u8 pool_0_full;
    memset(&obj, 0, sizeof(obj));
    memset(&item_objects, 0, sizeof(item_objects));
    edge_spawner_items[0].id = c->id;
    pool_0_full = c->pool_0_full;
    edge_spawner_items[0].x = 0;
    edge_spawner_items[0].y = 0;
    obj.state = 0;
    {
        u32 slot;
        for (slot = 0; slot < 32; ++slot)
            item_objects[slot].active = pool_0_full ? 1 : 0;
    }
    item_scatter_spawn(&obj);
    observed_values[0] = (u32)item_objects[0].active;
    observed_values[1] = (u32)item_objects[0].id;
    observed_values[2] = (u32)item_objects[0].unk2;
    observed_values[3] = (u32)item_objects[0].x_pos.i.hi;
    observed_values[4] = (u32)item_objects[0].y_pos.i.hi;
    observed_values[5] = (u32)obj.state;
    return c_test_observe(0, row, observed_values, c->expected, 6);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void item_scatter_update(struct EffectObj*);
#define IS(field, value) PS(struct EffectObj, field, value)
static const struct ProtoPoke proto_scatter_base[] = { IS(id, 14) };
static const struct ProtoObjectRow proto_scatter_exec_rows[] = {
    { PP_CALL(item_scatter_update), { IS(state, 0), IS(ext.effect_14.unk14, 3), IS(ext.effect_14.unk16, 5) } },
};
#undef IS
static const u32 proto_scatter_exec_expected[][8] = {
#include "effect_14_item_scatter_exec_proto_expected.inc"
};
static void proto_scatter_exec_setup(void* object, u32 row)
{
    struct EffectObj* self = object;
    (void)row;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_scatter_exec(u32 row)
{
    return proto_object_case_at(1, row, proto_scatter_exec_rows, proto_scatter_exec_expected, proto_scatter_base,
        COUNT(proto_scatter_base), NULL, proto_scatter_exec_setup,
        &effect_objects[COUNT(effect_objects) - 1], sizeof(struct EffectObj),
        COUNT(main_objects), PO_MORE);
}
#define PROTO_SCATTER_CASES COUNT(proto_scatter_exec_rows)
#else
#define PROTO_SCATTER_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_item_scatter_exec", 0, 0, PROTO_SCATTER_CASES, proto_scatter_exec },
#endif
    { "item_scatter_spawn", 0, 0, 3, test_item_scatter_spawn },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SCATTER_CASES + 3;

#ifndef MMX4_TESTS_PROTO_OBJECT_FIXTURE_H
#define MMX4_TESTS_PROTO_OBJECT_FIXTURE_H
#ifdef VERSION_DEMO
#include "support/proto_player_fixture.h"

#define PP_SELF 0x40
#define PO_RANDOM 0x41
#define PO_SEED(value)                \
    {                                 \
        PO_RANDOM, 2, 0, (s32)(value) \
    }
#define PO(field, value)                                                                                 \
    {                                                                                                    \
        PP_SELF, PP_SIZE(struct MainObj, field), __builtin_offsetof(struct MainObj, field), (s32)(value) \
    }
#define PO_STEP(duration, event, step) PO(animation_step.packed, (u32)(u8)(duration) << 24 | (u32)(u8)(event) << 16 | (u32)(u8)(step) << 8)
#define PO_PLAYER_X(x) PP(x_pos.i.hi, x)
#define PO_OWNER 0x42
#define PO_OWN(field, value)                                                                              \
    {                                                                                                     \
        PO_OWNER, PP_SIZE(struct MainObj, field), __builtin_offsetof(struct MainObj, field), (s32)(value) \
    }
struct ProtoObjectRow {
    void (*routine)(void);
    u8 kind;
    s32 arg;
    struct ProtoPoke pokes[10];
    u8 pools;
};
enum { PO_FULL_SHOTS = 4,
    PO_FULL_EFFECTS = 8,
    PO_FULL_MISC = 16,
    PO_HIT = 32 };
#define PO_SLOT 0x2F

#define PO_REL(dx, dy, wdx, wdy) \
    ((u32)(u8)((dx) / 4) | (u32)(u8)((dy) / 4) << 8 | (u32)(u8)((wdx) / 4) << 16 | (u32)(u8)((wdy) / 4) << 24)
static void proto_object_place(struct MainObj* self, u32 arg)
{
    self->x_pos.i.hi = g_Player.x_pos.i.hi + (s8)arg * 4;
    self->y_pos.i.hi = g_Player.y_pos.i.hi + (s8)(arg >> 8) * 4;
    if (arg >> 16) {
        weapon_objects[0].active = 1;
        weapon_objects[0].x_pos.i.hi = self->x_pos.i.hi + (s8)(arg >> 16) * 4;
        weapon_objects[0].y_pos.i.hi = self->y_pos.i.hi + (s8)(arg >> 24) * 4;
    }
}

static void proto_object_poke(struct MainObj* self, const struct ProtoPoke* poke)
{
    u8* base;
    if (poke->target == PO_RANDOM) {
        cur_random = (u16)poke->value;
        return;
    }
    if (poke->target != PP_SELF && poke->target != PO_OWNER) {
        proto_poke(poke);
        return;
    }
    base = (poke->target == PO_OWNER ? (u8*)&main_objects[PO_SLOT] : (u8*)self) + poke->offset;
    if (poke->size == 1)
        *base = (u8)poke->value;
    else if (poke->size == 2)
        *(u16*)base = (u16)poke->value;
    else
        *(u32*)base = (u32)poke->value;
}

#define PS(type, field, value)                                                       \
    {                                                                                \
        PP_SELF, PP_SIZE(type, field), __builtin_offsetof(type, field), (s32)(value) \
    }
#define PO_MORE 1
static u32 (*proto_object_extra)(u32 result);
static void (*proto_object_after)(void* self);
static void (*proto_object_before)(void* self, u32 row);
#define PO_SOUND_QUEUE ((const u8*)0x060640EC)
#define PO_SOUND_QUEUE_SIZE 0xE8
static u32 proto_object_case_at(u32 group, u32 row, const struct ProtoObjectRow* rows, const u32 (*expected)[8],
    const struct ProtoPoke* base, u32 base_count, void (*init)(void* self),
    void (*setup)(void* self, u32 row), void* object, u32 size, u32 mains, u32 more);
static u32 proto_object_case(u32 group, u32 row, const struct ProtoObjectRow* rows, const u32 (*expected)[8],
    const struct ProtoPoke* base, u32 base_count, void (*init)(struct MainObj* self),
    void (*setup)(struct MainObj* self, u32 row))
{
    return proto_object_case_at(group, row, rows, expected, base, base_count, (void (*)(void*))init,
        (void (*)(void*, u32))setup, &main_objects[PO_SLOT], sizeof(struct MainObj), PO_SLOT, 0);
}

static u32 proto_object_case_at(u32 group, u32 row, const struct ProtoObjectRow* rows, const u32 (*expected)[8],
    const struct ProtoPoke* base, u32 base_count, void (*init)(void* self),
    void (*setup)(void* self, u32 row), void* object, u32 size, u32 mains, u32 more)
{
    const struct ProtoObjectRow* r = &rows[row];
    struct MainObj* self = object;
    u32 i, seen[8], result = 0, hash;
    const u8* bytes = (const u8*)self;
    memset(self, 0, size);
    self->active = 1;
    for (i = 0; i < base_count; i++)
        proto_object_poke(self, &base[i]);
    if (init)
        init(self);
    for (i = 0; i < COUNT(r->pokes) && r->pokes[i].size; i++)
        proto_object_poke(self, &r->pokes[i]);
    if (r->pools & PP_FULL_WEAPONS)
        FILL_ACTIVE(weapon_objects, COUNT(weapon_objects), 1);
    if (r->pools & PP_FULL_VISUALS)
        FILL_ACTIVE(visual_objects, COUNT(visual_objects), 1);
    if (r->pools & PO_FULL_SHOTS)
        FILL_ACTIVE(shot_objects, COUNT(shot_objects), 1);
    if (r->pools & PO_FULL_EFFECTS)
        FILL_ACTIVE(effect_objects, COUNT(effect_objects), 1);
    if (r->pools & PO_FULL_MISC)
        FILL_ACTIVE(misc_objects, COUNT(misc_objects), 1);
    if (setup)
        setup(self, row);
    if (r->pools & PO_HIT) {
        s8* box = (s8*)&misc_objects[COUNT(misc_objects) - 1];
        struct MainObj* shot = (struct MainObj*)&weapon_objects[0];
        box[0] = box[1] = -16;
        box[2] = box[3] = 32;
        memset(shot, 0, sizeof(weapon_objects[0]));
        shot->active = 1;
        shot->x_pos = self->x_pos;
        shot->y_pos = self->y_pos;
        shot->attack_box = box;
        if (self->hurt_box == NULL)
            self->hurt_box = box;
        if (self->collision_data == NULL) {
            u8* table = (u8*)&misc_objects[COUNT(misc_objects) - 2];
            table[0] = 0;
            table[1] = 1;
            self->collision_data = (const void*)table;
        }
    }
    if (proto_object_before)
        proto_object_before(self, row);
    switch (r->kind) {
    case PP_VOID:
        ((void (*)(struct MainObj*))r->routine)(self);
        break;
    case PP_RESULT:
        result = (u32)((s32(*)(struct MainObj*))r->routine)(self);
        break;
    case PP_VOID_ARG:
        ((void (*)(struct MainObj*, s32))r->routine)(self, r->arg);
        break;
    case PP_RESULT_ARG:
        result = (u32)((s32(*)(struct MainObj*, s32))r->routine)(self, r->arg);
        break;
    default:
        ((void (*)(void))r->routine)();
        break;
    }
    if (proto_object_after)
        proto_object_after(self);
    seen[0] = proto_hash(0, bytes, size < 0x30 ? size : 0x30);
    seen[1] = proto_hash(0, bytes + 0x30, size < 0x30 ? 0 : size < 0x60 ? size - 0x30
                                                                        : 0x30);
    seen[2] = proto_hash(0, bytes + 0x60, size < 0x60 ? 0 : size - 0x60);
    seen[3] = result;
    seen[4] = proto_hash(0, &g_Player, sizeof(g_Player));
    seen[5] = proto_hash(0, shot_objects, sizeof(shot_objects));
    seen[6] = proto_hash(0, main_objects, sizeof(struct MainObj) * mains);
    hash = proto_hash(0, misc_objects, sizeof(misc_objects));
    hash = proto_hash(hash, visual_objects, sizeof(visual_objects));
    hash = proto_hash(hash, effect_objects, sizeof(effect_objects));
    hash = proto_hash(hash, item_objects, sizeof(item_objects));
    hash = proto_hash(hash, weapon_objects, sizeof(weapon_objects));
    seen[7] = proto_hash(hash, &engine_obj, sizeof(engine_obj));
    if (more & PO_MORE)
        seen[7] = proto_hash(proto_hash(seen[7], g_QuadObjects, sizeof(g_QuadObjects)), PO_SOUND_QUEUE,
            PO_SOUND_QUEUE_SIZE);
    if (proto_object_extra)
        seen[3] = proto_object_extra(seen[3]);
    return c_test_observe(group, row, seen, expected[row], 8);
}

#endif
#endif

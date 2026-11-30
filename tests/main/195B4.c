#include "test_runtime.h"
#include "main/195B4.h"

static u32 record_case(u32 mode)
{
    struct StageObjectRecord records[] = { { 0, 0x27, 0x28, 0, 100, 200 }, { 0, 0, 0, 0xFF, 0, 0 } };
    struct StageObjectRecord records_before[2];
    struct MainObj pool_before[48];
    struct EngineObj engine_before;
    u32 i;
    memset(main_objects, 0, sizeof(main_objects));
    memset(&engine_obj, 0, sizeof(engine_obj));
    for (i = 0; i < 48; i++) {
        main_objects[i].active = 1;
        main_objects[i].id = 0x25;
        main_objects[i].state = 0x26;
    }
    if (mode == 0)
        records[0].flags = 1;
    if (mode == 2)
        main_objects[17].active = 0;
    memcpy(pool_before, main_objects, sizeof(pool_before));
    memcpy(records_before, records, sizeof(records_before));
    engine_before = engine_obj;
    func_800292D0(records);
    if (mode == 2) {
        pool_before[17].active = 1;
        pool_before[17].id = 0x27;
        pool_before[17].unk2 = 0x28;
        pool_before[17].x_pos.i.hi = 100;
        pool_before[17].y_pos.i.hi = 200;
        pool_before[17].backref = &records[0];
    }
    for (i = 0; i < sizeof(pool_before) / 4; i++)
        assert(((u32*)main_objects)[i] == ((u32*)pool_before)[i]);
    for (i = 0; i < sizeof(records) / 4; i++)
        assert(((u32*)records)[i] == ((u32*)records_before)[i]);
    for (i = 0; i < sizeof(engine_obj) / 4; i++)
        assert(((u32*)&engine_obj)[i] == ((u32*)&engine_before)[i]);
    return main_objects[17].id | ((u32)main_objects[17].unk2 << 8) | ((u32)(u16)main_objects[17].x_pos.i.hi << 16);
}
static const u32 stage_record_checkpoint_pool_cases_expected[] = { 0x25u, 0x25u, 0x642827u };

extern struct StageObjectRecord* D_800F43C8[13][2];
static struct StageObjectRecord records_before[256];
static struct EffectObj effects_before[32];
static const s16 positions[3] = { 6048, 6176, 6304 };
static u32 scan(u32 row)
{
    struct PlayerObj player_before = g_Player;
    struct EngineObj engine_before;
    struct StageObjectRecord* records = D_800F43C8[4][0];
    u32 i, count = 0, found = 0;
    engine_obj.stage = 4;
    engine_obj.substage = 0;
    engine_before = engine_obj;
    while (records[count].object_type != 255) {
        assert(count + 1 < COUNT(records_before));
        count++;
    }
    count++;
    c_test_copy_words((u32*)records_before, (const u32*)records, count * sizeof(*records) / 4);
    for (i = 0; i < count; i++)
        if (records[i].x == positions[row] && records[i].y == 640 && !(records[i].flags & 0x81)) {
            assert(records[i].object_type == 3 && records[i].id == 33 && records[i].subtype == 0x23);
            found++;
        }
    assert(found == 1);
    c_test_zero_words((u32*)effect_objects, sizeof(effect_objects) / 4);
    for (i = 0; i < COUNT(effect_objects); i++) {
        effect_objects[i].active = 1;
        effect_objects[i].id = 33;
        effect_objects[i].state = 1;
        effect_objects[i].unk2 = 0x22;
        effect_objects[i].x_pos.val = i * 65536 + 0x1234;
    }
    memcpy(effects_before, effect_objects, sizeof(effects_before));
    func_80028FEC(positions[row] - 1, positions[row] + 1, 639, 641, 1);
    c_test_same_words(records, records_before, count * sizeof(*records));
    c_test_same_words(effect_objects, effects_before, sizeof(effects_before));
    c_test_same_words(&g_Player, &player_before, sizeof(g_Player));
    c_test_same_words(&engine_obj, &engine_before, sizeof(engine_obj));
    assert(D_800F43C8[4][0] == records);
    return 1;
}

#ifdef MMX4_PC
extern int mmx4_pc_saturn_heat;
void func_80028F58(void);
static u32 saturn_heat(u32 row)
{
    u32 i, heat = 0;
    memset(effect_objects, 0, sizeof(effect_objects));
    memset(main_objects, 0, sizeof(main_objects));
    memset(misc_objects, 0, sizeof(misc_objects));
    memset(background_objects, 0, sizeof(background_objects));
    engine_obj.stage = 0;
    engine_obj.substage = 1;
    engine_obj.checkpoint = 0;
    background_objects[0].x_pos.i.hi = 0x2000;
    background_objects[0].y_pos.i.hi = 0x2000;
    mmx4_pc_saturn_heat = 1 - row;
    func_80028F58();
    mmx4_pc_saturn_heat = 0;
    for (i = 0; i < COUNT(effect_objects); i++)
        heat += effect_objects[i].active == 1 && effect_objects[i].id == 0x0B && effect_objects[i].x_pos.i.hi == 0
            && effect_objects[i].y_pos.i.hi == 256;
    assert(heat == 1 - row);
    return 1;
}
#endif
#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
static u8 proto_scan_direction;
static struct StageObjectRecord* proto_scan_saved;
static void proto_scan_call(void)
{
    func_80028FEC(0x100, 0x140, 0x100, 0x140, proto_scan_direction);
}
static const struct ProtoObjectRow proto_scan_rows[] = {
    { (void (*)(void))proto_scan_call, PP_NONE, 2 },
    { (void (*)(void))proto_scan_call, PP_NONE, 3 },
    { (void (*)(void))proto_scan_call, PP_NONE, 4 },
};
static const u32 proto_scan_expected[][8] = {
#include "195B4_proto_scan_expected.inc"
};
static void proto_scan_setup(struct MainObj* self, u32 row)
{
    struct StageObjectRecord** entry = &D_800F43C8[engine_obj.stage][engine_obj.substage];
    struct StageObjectRecord* stage = *entry;
    struct StageObjectRecord* list = (struct StageObjectRecord*)&misc_objects[COUNT(misc_objects) - 1];
    (void)self;
    proto_scan_direction = (u8)proto_scan_rows[row].arg;
    while (stage->object_type != 0 && stage->object_type != 0xFF)
        stage++;
    assert(stage->object_type == 0);
    memset(list, 0, sizeof(misc_objects[0]));
    list[0].flags = 1;
    list[0].object_type = 3;
    list[0].x = list[0].y = 0x120;
    list[1] = *stage;
    list[1].flags = 0x10;
    list[1].x = proto_scan_direction == 2 ? 0xF0 : 0x120;
    list[1].y = proto_scan_direction == 3 ? 0x150 : proto_scan_direction == 4 ? 0xF0
                                                                              : 0x120;
    list[2].object_type = 0xFF;
    proto_scan_saved = *entry;
    *entry = list;
}
static void proto_scan_after(void* self)
{
    (void)self;
    D_800F43C8[engine_obj.stage][engine_obj.substage] = proto_scan_saved;
}
static u32 proto_scan(u32 row)
{
    u32 seen;
    proto_object_after = proto_scan_after;
    seen = proto_object_case(1, row, proto_scan_rows, proto_scan_expected, NULL, 0, NULL, proto_scan_setup);
    proto_object_after = NULL;
    return seen;
}
#define PROTO_SCAN_CASES COUNT(proto_scan_rows)

void func_80028E24(void);
static const s16 proto_scroll_records[2][2][2] = {
    { { 0x360, 0x210 }, { 0x250, 0x310 } },
    { { 0x1E0, 0x210 }, { 0x250, 0x1E0 } },
};
static const struct ProtoObjectRow proto_scroll_rows[] = {
    { (void (*)(void))func_80028E24, PP_NONE, 0x1F0 },
    { (void (*)(void))func_80028E24, PP_NONE, 0x210 },
};
static const u32 proto_scroll_expected[][8] = {
#include "195B4_scroll_scan_proto_expected.inc"
};
static void proto_scroll_setup(struct MainObj* self, u32 row)
{
    struct StageObjectRecord** entry = &D_800F43C8[engine_obj.stage][engine_obj.substage];
    struct StageObjectRecord* stage = *entry;
    struct StageObjectRecord* list = (struct StageObjectRecord*)&misc_objects[COUNT(misc_objects) - 1];
    struct BackgroundObj* layer = &background_objects[0];
    u32 i;
    (void)self;
    while (stage->object_type != 0 && stage->object_type != 0xFF)
        stage++;
    assert(stage->object_type == 0);
    memset(list, 0, sizeof(misc_objects[0]));
    for (i = 0; i < 2; i++) {
        list[i] = *stage;
        list[i].flags = 0;
        list[i].x = proto_scroll_records[row][i][0];
        list[i].y = proto_scroll_records[row][i][1];
    }
    list[2].object_type = 0xFF;
    layer->x_pos.i.hi = layer->y_pos.i.hi = 0x200;
    layer->unk14.i.hi = layer->unk18.i.hi = (s16)proto_scroll_rows[row].arg;
    proto_scan_saved = *entry;
    *entry = list;
}
static u32 proto_scroll(u32 row)
{
    u32 seen;
    proto_object_after = proto_scan_after;
    seen = proto_object_case(2, row, proto_scroll_rows, proto_scroll_expected, NULL, 0, NULL, proto_scroll_setup);
    proto_object_after = NULL;
    return seen;
}
#define PROTO_SCROLL_CASES COUNT(proto_scroll_rows)
#else
#define PROTO_SCAN_CASES 0
#define PROTO_SCROLL_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_stage_record_scan", 0, 0, PROTO_SCAN_CASES, proto_scan },
    { "proto_scroll_scan", 0, 0, PROTO_SCROLL_CASES, proto_scroll },
#endif
    { "stage_record_checkpoint_pool", NULL, stage_record_checkpoint_pool_cases_expected, COUNT(stage_record_checkpoint_pool_cases_expected), record_case },
    { "three_real_jungle_records_remain_unspawned_when_effect_pool_is_full", NULL, NULL, 3, scan },
#ifdef MMX4_PC
    { "saturn_heat_records", NULL, NULL, 1, saturn_heat },
#endif
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SCAN_CASES + PROTO_SCROLL_CASES + COUNT(stage_record_checkpoint_pool_cases_expected) + 3
#ifdef MMX4_PC
    + 1
#endif
    ;

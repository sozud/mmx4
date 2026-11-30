#include "test_runtime.h"
#include "main/visuals/visual_20_web_flash.h"
#include "main/55C4.h"
#include "main/mains/main_43_web_spider.h"

static u32 flash_case(u32 mode)
{
    struct VisualObj obj, before;
    struct ShotObj shot, shot_before;
    struct WeaponObj weapon, weapon_before;
    struct PlayerObj player_before = g_Player;
    u32 i, animation = mode < 2 ? 17 : 21, frame = mode == 6 ? 6 : 0;
    memset(&obj, 0, sizeof(obj));
    memset(&shot, 0, sizeof(shot));
    memset(&weapon, 0, sizeof(weapon));
    obj.active = 0x41;
    obj.id = 20;
    obj.state = 1;
    obj.unk5 = 0x27;
    obj.unk6 = 0x28;
    obj.unk7 = 0x29;
    obj.unk2 = mode < 2 ? 0 : 1;
    obj.bg_offset = -1;
    obj.x_pos.val = 100 * 65536 + 0x1234;
    obj.y_pos.val = 200 * 65536 + 0x5678;
    obj.animation_table = (const u8* const*)web_spider_animations;
    set_animation_frame(&obj, animation, frame);
    weapon.active = 0x41;
    weapon.id = 0x27;
    weapon.state = mode == 5 ? 2 : 1;
    weapon.unk5 = mode == 3 ? 5 : mode == 4 ? 4
                                            : 3;
    weapon.x_pos.val = 116 * 65536 + 0x2345;
    weapon.y_pos.val = 72 * 65536 + 0x6789;
    shot.active = 0x41;
    shot.id = 22;
    shot.unk2 = mode == 0 ? 1 : 0;
    shot.unk7C = &weapon;
    obj.unk50 = mode < 2 ? (struct PlayerObj*)&shot : (struct PlayerObj*)&weapon;
    before = obj;
    shot_before = shot;
    weapon_before = weapon;
    web_flash_main(&obj);
    if (mode < 2) {
        before.animation_cursor = (const u8*)&web_spider_animations[17][1];
        before.animation_step = web_spider_animations[17][1];
        before.x_pos.val = weapon.x_pos.val;
        before.y_pos.val = weapon.y_pos.val;
    } else if (mode == 6) {
        before.animation_cursor = (const u8*)&web_spider_animations[21][7];
        before.animation_step = web_spider_animations[21][7];
    } else
        before.animation_step.fields.duration--;
    if (mode == 1 || mode >= 4)
        memset(&before, 0, 8);
    else
        before.on_screen = 1;
    for (i = 0; i < sizeof(obj) / 4; i++)
        assert(((u32*)&obj)[i] == ((u32*)&before)[i]);
    for (i = 0; i < sizeof(shot) / 4; i++)
        assert(((u32*)&shot)[i] == ((u32*)&shot_before)[i]);
    for (i = 0; i < sizeof(weapon) / 4; i++)
        assert(((u32*)&weapon)[i] == ((u32*)&weapon_before)[i]);
    for (i = 0; i < sizeof(g_Player) / 4; i++)
        assert(((u32*)&g_Player)[i] == ((u32*)&player_before)[i]);
    return (u8)obj.active | ((u32)(u8)obj.on_screen << 8) | ((u32)(u8)obj.state << 16);
}
static const u32 web_flash_pointer_views_cases_expected[] = { 0x10141u, 0x0u, 0x10141u, 0x10141u, 0x0u, 0x0u, 0x0u };

static u32 flash_start_second(void)
{
    struct VisualObj obj;
    memset(&obj, 0, sizeof(obj));
    obj.active = 0x41;
    obj.unk2 = 1;
    obj.unk54 = 7;
    obj.animation_table = (const u8* const*)web_spider_animations;
    web_flash_update(&obj);
    return obj.state | (u32)obj.unk17 << 8 | (u32)obj.unk54 << 16 | (u32)(u8)obj.on_screen << 24;
}
static const CTestCase web_flash_start_cases[] = { flash_start_second };
static const u32 web_flash_start_cases_expected[] = { 0x01001501u };

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
#define WF(field, value) PS(struct VisualObj, field, value)
static const struct ProtoPoke proto_flash_base[] = { WF(id, 20) };
static const struct ProtoObjectRow proto_flash_rows[] = {
    { PP_CALL(web_flash_update), { WF(state, 0), WF(unk2, 0), WF(unk54, 7) } },
};
#undef WF
static const u32 proto_flash_expected[][8] = {
#include "visual_20_web_flash_proto_expected.inc"
};
static void proto_flash_setup(void* object, u32 row)
{
    struct VisualObj* self = object;
    (void)row;
    self->animation_table = (const u8* const*)web_spider_animations;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_flash(u32 row)
{
    return proto_object_case_at(1, row, proto_flash_rows, proto_flash_expected, proto_flash_base,
        COUNT(proto_flash_base), NULL, proto_flash_setup,
        &visual_objects[COUNT(visual_objects) - 1], sizeof(struct VisualObj),
        COUNT(main_objects), 0);
}
#define PROTO_FLASH_CASES COUNT(proto_flash_rows)
#else
#define PROTO_FLASH_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_web_flash_start", 0, 0, PROTO_FLASH_CASES, proto_flash },
#endif
    { "web_flash_start", web_flash_start_cases, web_flash_start_cases_expected, COUNT(web_flash_start_cases), 0 },
    { "web_flash_pointer_views", NULL, web_flash_pointer_views_cases_expected, COUNT(web_flash_pointer_views_cases_expected), flash_case },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_FLASH_CASES + COUNT(web_flash_pointer_views_cases_expected) + COUNT(web_flash_start_cases);

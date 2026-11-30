#include "test_runtime.h"

#include "support/state_cases.h"
#include "main/shots/shot_08_shell_crawler_shot.h"

#define cs8 state_room.shot
#define SHELL(st, face, setup) (state_reset(0, 0, 0), memset(weapon_objects, 0, sizeof(weapon_objects)), cs8.active = 1, cs8.state = st, cs8.unk15 = face, cs8.x_pos.i.hi = 0x80, cs8.y_pos.i.hi = 0x60, setup, shell_crawler_shot_update(&cs8))
static void shell_init_right(void) { SHELL(0, PLAYER_FACING_RIGHT, 0); }
static void shell_init_left(void) { SHELL(0, 0, 0); }
static void shell_destroyed(void) { SHELL(1, 0, (((struct MainObj*)&cs8)->hp = 1, state_hit((struct MainObj*)&cs8, 0, 0, 1))); }
static void shell_off_screen(void) { SHELL(1, 0, cs8.x_pos.i.hi = 0x200); }
static void shell_despawn(void) { SHELL(2, 0, 0); }
static void (*const shell_cases[])(void) = {
    shell_init_right,
    shell_init_left,
    shell_destroyed,
    shell_off_screen,
    shell_despawn,
};
static const u32 shell_expected[] = {
    0x1u,
    0xFF400001u,
    0x900000u,
    0x630000u,
    0x28000u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x1u,
    0xFF000001u,
    0x700000u,
    0x630000u,
    0xFFFD8000u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
    0x2u,
    0x1u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x48000u,
    0x0u,
    0x2100u,
    0x2u,
    0x1u,
    0x2000000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x40000u,
    0x0u,
    0x0u,
    0x0u,
    0x0u,
    0x800000u,
    0x600000u,
    0x0u,
    0x0u,
    0x0u,
    0x50000u,
    0x0u,
    0x0u,
};
static u32 test_shell(u32 row)
{
    return object_run(shell_cases[row], row, &shell_expected[row * 10]);
}

#ifdef VERSION_SATURN_PROTO
#include "support/proto_object_fixture.h"
void shell_crawler_shot_fly(struct ShotObj* self);
static const struct ProtoPoke proto_shell_base[] = { PS(struct ShotObj, id, 8), PS(struct ShotObj, state, 1),
    PS(struct ShotObj, x_vel.val, 0x28000) };
static const struct ProtoObjectRow proto_shell_rows[] = {
    { PP_CALL(shell_crawler_shot_fly) },
};
static const u32 proto_shell_expected[][8] = {
#include "shot_08_shell_crawler_shot_fly_proto_expected.inc"
};
static void proto_shell_setup(void* object, u32 row)
{
    struct ShotObj* self = object;
    (void)row;
    memset(weapon_objects, 0, sizeof(weapon_objects));
    self->bg_offset = g_Player.bg_offset;
    self->x_pos = g_Player.x_pos;
    self->y_pos = g_Player.y_pos;
}
static u32 proto_shell(u32 row)
{
    return proto_object_case_at(1, row, proto_shell_rows, proto_shell_expected, proto_shell_base,
        COUNT(proto_shell_base), NULL, proto_shell_setup,
        &shot_objects[COUNT(shot_objects) - 1], sizeof(struct ShotObj), COUNT(main_objects),
        PO_MORE);
}
#define PROTO_SHELL_CASES COUNT(proto_shell_rows)
#else
#define PROTO_SHELL_CASES 0
#endif

const struct CTestGroup c_test_groups[] = {
#ifdef VERSION_SATURN_PROTO
    { "proto_shell_crawler_shot_fly", 0, 0, PROTO_SHELL_CASES, proto_shell },
#endif
    { "shell_crawler_shot_states", 0, 0, COUNT(shell_cases), test_shell },
};
const u32 c_test_group_count = COUNT(c_test_groups);
const u32 c_test_count = PROTO_SHELL_CASES + COUNT(shell_cases);

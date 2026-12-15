// Weapon arrange: X's eight special weapons can be moved between the pause
// menu slots. Square marks a weapon, Square on another weapon swaps the two.
// The slot order also drives L1/R1 cycling and the 1-8 weapon keys.
#include "common.h"
#include "main/55C4.h"

#define PAUSE_SLOT_FIRST 2
#define PAUSE_SLOT_COUNT 8

// mmx4_pc_weapon_slots[slot - 2] is the weapon (1..8) shown in pause slot 2..9.
u8 mmx4_pc_weapon_slots[PAUSE_SLOT_COUNT] = { 1, 2, 3, 4, 5, 6, 7, 8 };
// Pause slot of the marked weapon, or 0 when nothing is marked.
s8 mmx4_pc_weapon_mark;

void mmx4_pc_weapon_order_reset(void)
{
    u8 i;

    for (i = 0; i < PAUSE_SLOT_COUNT; i++)
        mmx4_pc_weapon_slots[i] = i + 1;
    mmx4_pc_weapon_mark = 0;
}

// Callers pass pause slots 2..9 only.
s32 mmx4_pc_weapon_in_slot(s32 slot)
{
    return mmx4_pc_weapon_slots[slot - PAUSE_SLOT_FIRST];
}

// Pause slot of weapon 1..8; the table is always a permutation of 1..8.
s32 mmx4_pc_weapon_slot(s32 weapon)
{
    u8 i;

    for (i = 0; i < PAUSE_SLOT_COUNT - 1 && mmx4_pc_weapon_slots[i] != weapon; i++)
        ;
    return i + PAUSE_SLOT_FIRST;
}

// Next or previous owned weapon in slot order; past either end is the buster.
s8 mmx4_pc_cycle_weapon(s8 weapon, u8 boss_flags, int forward)
{
    s32 position = weapon == 0 ? -1 : mmx4_pc_weapon_slot(weapon) - PAUSE_SLOT_FIRST;
    u8 next;

    for (;;) {
        position += forward ? 1 : -1;
        if (position == -2)
            position = PAUSE_SLOT_COUNT - 1;
        if (position == -1 || position == PAUSE_SLOT_COUNT)
            return 0;
        next = mmx4_pc_weapon_slots[position];
        if ((boss_flags >> (next - 1)) & 1)
            return next;
    }
}

// Square in the weapon grid. Returns 1 when the press was used.
int mmx4_pc_weapon_arrange_press(s8 cursor)
{
    u8 held;

    if (mmx4_pc_replay_path != NULL || engine_obj.cur_character != CHARACTER_X || cursor < PAUSE_SLOT_FIRST || cursor >= PAUSE_SLOT_FIRST + PAUSE_SLOT_COUNT)
        return 0;
    if (mmx4_pc_weapon_mark == 0) {
        mmx4_pc_weapon_mark = cursor;
        return 1;
    }
    held = mmx4_pc_weapon_slots[mmx4_pc_weapon_mark - PAUSE_SLOT_FIRST];
    mmx4_pc_weapon_slots[mmx4_pc_weapon_mark - PAUSE_SLOT_FIRST] = mmx4_pc_weapon_slots[cursor - PAUSE_SLOT_FIRST];
    mmx4_pc_weapon_slots[cursor - PAUSE_SLOT_FIRST] = held;
    mmx4_pc_weapon_mark = 0;
    return 1;
}

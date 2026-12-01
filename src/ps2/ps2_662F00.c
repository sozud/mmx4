#include "ps2/ps2_port.h"

void func_00662F00(void)
{
}

void func_00662F10(void)
{
    struct Ps2LibState* state;

    D_00760680 = 1;
    state = func_0012B6E0();
    if (D_00760680 == 1) {
        state->unkC |= 8;
        if (engine_obj.cur_character != CHARACTER_X) {
            state->unkE |= 8;
        }
        if ((engine_obj.collected_upgrades & 0x30FF) == 0x30FF) {
            state->unkE |= 4;
        }
        D_00760680 = 0;
    }
}

void func_00662FB0(void)
{
}

struct Ps2SaveData {
    u8 valid;
    s8 character;
    s8 max_hp;
    u8 arm_type;
    u8 armor_parts;
    u8 palette_flags;
    u8 unk6;
    u8 pad7;
    u16 collected_upgrades;
    u16 table[16];
    u8 unk2A;
    s8 unk2B;
};
extern u16 D_0075FB70[16];
extern u8 D_008658C8;

void func_00662FC0(struct Ps2SaveData* save)
{
    u8 i;

    save->valid = 1;
    save->armor_parts = engine_obj.armor_parts;
    save->character = engine_obj.cur_character;
    save->max_hp = engine_obj.max_hp;
    save->arm_type = engine_obj.arm_type;
    save->palette_flags = engine_obj.palette_flags;
    save->unk6 = engine_obj.unk5F;
    save->collected_upgrades = engine_obj.collected_upgrades;
    save->unk2B = engine_obj.unk37;
    for (i = 0; i < 16; i++) {
        save->table[i] = D_0075FB70[i];
    }
    save->unk2A = D_008658C8;
}

void func_006630A0(struct Ps2SaveData* save)
{
    u8 i;

    save->armor_parts = engine_obj.armor_parts;
    save->character = engine_obj.cur_character;
    save->max_hp = engine_obj.max_hp;
    save->arm_type = engine_obj.arm_type;
    save->palette_flags = engine_obj.palette_flags;
    save->unk6 = engine_obj.unk5F;
    save->collected_upgrades = engine_obj.collected_upgrades;
    save->unk2B = engine_obj.unk37;
    for (i = 0; i < 16; i++) {
        save->table[i] = D_0075FB70[i];
    }
    save->unk2A = D_008658C8;
}

#include "ps2/ps2_port.h"

void func_00715F60(void)
{
    struct Ps2LibState* state;

    func_0010CCD0();
    func_0010E720(4, 4, 0, 0x140, 0xF0);
    func_00106EE0(0x14, 0xFF000000);
    func_00126920();
    func_00101FB0(1);
    func_0010EC00(0, 0x46, 0x46, 0x46);
    func_0010EC00(1, 0x46, 0x46, 0x46);
    func_00127060(0x1C0000, 0x80000);
    state = func_0012B6E0();
    func_00109BF0(state->unk0, state->unk2 - 8);
}

void func_00716030(void)
{
}

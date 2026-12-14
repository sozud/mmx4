#include "ps2/ps2_port.h"

void func_006FD100(void)
{
    if (D_00764C20 != -1 && func_00132EA0(D_00764C40) == 0x30001) {
        D_00764C38 = (u8)D_00764C20;
        D_00764C30 = (u8)D_00764C20;
        func_00132EE0(D_00764C40, (u8)D_00764C20 * 100 / 128);
        D_00764C20 = -1;
    }
    func_00132BB0(D_00764C40);
}

s32 func_006FD2E0(void)
{
    s32 ready = 0;

    if (func_00132EA0(D_00764C40) == 0x30000) {
        ready = 1;
    }
    return ready;
}

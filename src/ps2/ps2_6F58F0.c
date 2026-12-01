#include "ps2/ps2_port.h"

void func_006F58F0(void)
{
    D_00869970 = 0;
    D_00869972 = 0;
    if (main_bss_state.transition.active > 0) {
        D_00869974 = 0xFF;
    } else {
        D_00869974 = 0;
    }
    func_800128B8(func_006F5950);
    func_006F5950();
}

#include "ps2/ps2_port.h"

void func_006F6560(void)
{
    main_bss_state.transition.active = 0;
    close_game_thread(2);
    func_800129F0(0x10);
    while (main_bss_state.transition.active != 0) {
        func_80013404(0);
        func_80012600(1);
    }
}

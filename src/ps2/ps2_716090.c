#include "ps2/ps2_port.h"

extern void func_00101270(s32, s32, s16*);
extern void func_00101440(void);
extern void func_00101F80(s32, s32*, s32*);

struct Ps2Stick {
    s16 x;
    s16 y;
    s16 unk4[6];
};

void func_00716090(void)
{
    s32 buttons;
    s32 status;
    struct Ps2Stick stick;
    s32 port;

    func_00101440();
    for (port = 0; port < 2; port++) {
        func_00101F80(port, &buttons, &status);
        func_00101270(port, 0, &stick.x);
        if (stick.x < 0) {
            buttons = (buttons | 4) & ~8;
        } else if (stick.x > 0) {
            buttons = (buttons | 8) & ~4;
        }
        if (stick.y < 0) {
            buttons = (buttons | 1) & ~2;
        } else if (stick.y > 0) {
            buttons = (buttons | 2) & ~1;
        }
        switch (port) {
        case 0:
            D_0098C900.previous = D_0098C900.held;
            D_0098C900.held = buttons;
            D_0098C900.pressed = buttons & (buttons ^ D_0098C900.previous);
            break;
        case 1:
            D_0098C8F0.previous = D_0098C8F0.held;
            D_0098C8F0.held = buttons;
            D_0098C8F0.pressed = buttons & (buttons ^ D_0098C8F0.previous);
            break;
        }
    }
}

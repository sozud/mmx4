#include <windows.h>

struct PadBinding {
    int mask;
    BYTE key;
};

struct PadSlot {
    int device;
    PadBinding bindings[48];
};

struct PadState {
    int buttons;
    int x;
    int y;
    int z;
    int r;
    int x_range;
    int y_range;
    int z_range;
    int r_range;
    int pov;
};

struct JoyState {
    LONG lX;
    LONG lY;
    LONG lZ;
    LONG lRx;
    LONG lRy;
    LONG lRz;
    LONG rglSlider[2];
    DWORD rgdwPOV[4];
    BYTE rgbButtons[32];
};

struct KeyEntry {
    BYTE key;
    int value;
    int enabled;
};

struct JoyDevice {
    BYTE pad0[0x128];
    int field_128;
    BYTE pad1[0x278 - 0x12C];
};

extern "C" {
extern int win32_input_value_a;
extern int win32_input_value_b;
extern int win32_input_ready;
extern int win32_input_buttons[8];
extern BYTE win32_key_state[256];
extern BYTE win32_prev_key_state[256];
extern int win32_joy_count;
extern int win32_pad_slot_count;
extern PadSlot win32_pad_slots[8];
extern KeyEntry win32_key_table[];
extern JoyDevice win32_joy_devices[];

int joy_init(int a, int b, int c, int d);
int joy_count(void);
void joy_shutdown(void);
int joy_acquire(int index);
int joy_read_keyboard(BYTE* state);
int joy_read(int index, JoyState* state);
}

class Pad {
public:
    Pad(int a, int b, int slot);
    Pad(int a, int b);
    ~Pad();
    int Init();
    void Shutdown();
    void Reset();
    int FindBinding(int mask, int nth);
    void Alloc();
    int Bind(int button, int key);
    int GetBinding(int button);
    int SetDevice(int device);
    int GetDevice();
    int Read(PadState* out);

    int index;
    PadSlot* slot;
};

Pad::Pad(int a, int b, int slot)
{
    win32_input_value_a = a;
    win32_input_value_b = b;
    Init();
    this->slot = &win32_pad_slots[slot];
    index = slot;
}

Pad::Pad(int a, int b)
{
    win32_input_value_a = a;
    win32_input_value_b = b;
    Init();
    slot = 0;
    index = 0;
    Alloc();
}

Pad::~Pad()
{
    Shutdown();
}

int Pad::Init()
{
    if (win32_joy_count < 0) {
        if (!joy_init(win32_input_value_a, win32_input_value_b, 1, 8)) {
            return 0;
        }
        win32_joy_count = joy_count() - 1;
        if (win32_joy_count > 8) {
            win32_joy_count = 8;
        }
        win32_input_ready = 0;
        memset(win32_input_buttons, 0, sizeof(win32_input_buttons));
    }
    return win32_joy_count > 0;
}

void Pad::Shutdown()
{
    if (win32_joy_count >= 0) {
        joy_shutdown();
    }
    win32_input_ready = 0;
    memset(win32_input_buttons, 0, sizeof(win32_input_buttons));
    win32_joy_count = -1;
}

void Pad::Reset()
{
    Shutdown();
    Init();
}

int Pad::FindBinding(int mask, int nth)
{
    int i;
    PadBinding* bindings;
    int m;

    bindings = slot->bindings;
    for (i = 0; i < 48; i++) {
        m = bindings[i].mask;
        if (m == 0) {
            return i;
        }
        if (m == mask) {
            if (nth <= 0) {
                return i;
            }
            nth--;
        }
    }
    return 48;
}

void Pad::Alloc()
{
    if (slot == 0) {
        if (win32_pad_slot_count < 8) {
            win32_pad_slots[win32_pad_slot_count].device = 0;
            win32_pad_slots[win32_pad_slot_count].bindings[0].mask = 0;
            slot = &win32_pad_slots[win32_pad_slot_count];
            index = win32_pad_slot_count;
            win32_pad_slot_count++;
            return;
        }
    } else {
        slot->device = 0;
        slot->bindings[0].mask = 0;
    }
}

int Pad::Bind(int button, int key)
{
    int i;
    int mask;
    PadBinding* b1;

    if (slot != 0 && button < 48) {
        mask = 1 << (button / 3);
        i = FindBinding(mask, button % 3);
        if (i < 48) {
            b1 = &slot->bindings[i];
            b1->key = key;
            if (b1->mask == 0) {
                b1->mask = mask;
                if (i < 47) {
                    b1[1].key = 0;
                    b1[1].mask = 0;
                }
            } else if (key == 0) {
                for (; i < 47; i++) {
                    b1[0] = b1[1];
                    b1++;
                    if (b1->mask == 0) {
                        break;
                    }
                }
                b1->key = 0;
                b1->mask = 0;
            }
            return 1;
        }
    }
    return 0;
}

int Pad::GetBinding(int button)
{
    int i;
    int mask;

    if (slot != 0 && button < 48) {
        mask = 1 << (button / 3);
        i = FindBinding(mask, button % 3);
        if (i < 48 && slot->bindings[i].mask != 0) {
            return slot->bindings[i].key;
        }
    }
    return 0;
}

int Pad::SetDevice(int device)
{
    if (slot != 0) {
        if (device > 0 && device <= win32_joy_count) {
            slot->device = device;
        } else {
            return 0;
        }
        return 1;
    }
    return 0;
}

int Pad::GetDevice()
{
    if (slot != 0) {
        return slot->device;
    }
    return -1;
}

int joy_device_field(int i)
{
    return win32_joy_devices[i].field_128;
}

JoyDevice* joy_device(int i)
{
    return &win32_joy_devices[i];
}

int Pad::Read(PadState* out)
{
    int device;
    int buttons2;
    PadBinding* b;
    JoyState js2;
    int axis5;
    int btns4;
    int i;

    buttons2 = 0;
    if (out != 0) {
        memset(out, 0, sizeof(*out));
    }
    if (slot != 0 && slot->bindings[0].mask != 0) {
        if (win32_input_ready == 0) {
            win32_input_ready = joy_acquire(0);
        }
        if (!joy_read_keyboard(win32_key_state)) {
            goto joystick;
        }
        for (b = slot->bindings; b->mask != 0; b++) {
            if (win32_key_state[b->key] & 0x80) {
                buttons2 |= b->mask;
            }
        }
    }
joystick:
    device = slot->device;
    if (device > 0 && device <= win32_joy_count) {
        if (win32_input_buttons[device] == 0) {
            win32_input_buttons[device] = joy_acquire(device);
        }
        if (!joy_read(device, &js2)) {
            goto digital;
        }
        if (js2.lX < -0x300) {
            buttons2 |= 4;
        } else if (js2.lX > 0x300) {
            buttons2 |= 8;
        }
        if (js2.lY < -0x300) {
            buttons2 |= 1;
        } else if (js2.lY > 0x300) {
            buttons2 |= 2;
        }
        btns4 = 0;
        for (i = 0; i < 12; i++) {
            if (js2.rgbButtons[i] & 0x80) {
                btns4 |= 1 << i;
            }
        }
        if (out != 0) {
            out->x = js2.lX;
            out->y = js2.lY;
            out->z = js2.lZ;
            out->r = js2.rglSlider[0];
            out->x_range = out->y_range = out->z_range = out->r_range = 0x400;
            out->pov = js2.rgdwPOV[0];
        }
        buttons2 |= (WORD)(btns4 & 0xFFF) << 4;
        goto done;
    }
digital:
    if (out != 0) {
        axis5 = 0;
        if (buttons2 & 4) {
            axis5--;
        }
        if (buttons2 & 8) {
            axis5++;
        }
        out->x = axis5;
        out->x_range = 1;
        axis5 = 0;
        if (buttons2 & 1) {
            axis5--;
        }
        if (buttons2 & 2) {
            axis5++;
        }
        out->y = axis5;
        out->y_range = 1;
        out->z_range = 0;
        out->r_range = 0;
    }
done:
    if (out != 0) {
        out->buttons = buttons2;
    }
    return buttons2;
}

BYTE key_first_pressed(void)
{
    int i;

    for (i = 0; i < 256; i++) {
        if (win32_key_state[i] & 0x80) {
            return (BYTE)i;
        }
    }
    return 0;
}

KeyEntry* key_find_pressed(void)
{
    int i;

    if (!joy_read_keyboard(win32_prev_key_state)) {
        return 0;
    }
    for (i = 0; win32_key_table[i].key != 0; i++) {
        if (win32_key_table[i].enabled != 0 && (win32_prev_key_state[win32_key_table[i].key] & 0x80)) {
            return &win32_key_table[i];
        }
    }
    return 0;
}

KeyEntry* key_find_pressed_from(int i)
{
    if (!joy_read_keyboard(win32_prev_key_state)) {
        return 0;
    }
    for (i = 0; win32_key_table[i].key != 0; i++) {
        if (win32_key_table[i].enabled != 0 && (win32_prev_key_state[win32_key_table[i].key] & 0x80)) {
            return &win32_key_table[i];
        }
    }
    return 0;
}

int key_value(BYTE key)
{
    int i;

    for (i = 0; win32_key_table[i].key != 0; i++) {
        if (win32_key_table[i].key == key) {
            return win32_key_table[i].value;
        }
    }
    return 0;
}

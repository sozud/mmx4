#include "mmx4.h"

struct JoyDevice;
struct KeyEntry {
    BYTE key;
    int value;
    int enabled;
};

int joy_device_field(int i);
JoyDevice* joy_device(int i);
KeyEntry* key_find_pressed(void);
int key_value(BYTE key);

struct PadButtonMap {
    int button;
    WORD mask;
};

struct KeyLabel {
    WORD mask;
    BYTE label;
};

struct PadLabel {
    BYTE key;
    BYTE label;
};

extern "C" {
extern WORD win32_config_bindings_a[16];
extern KeyConfig* win32_config_selection;
extern WORD win32_config_bindings_b[16];
extern signed char win32_bind_map[4][8];
extern WORD win32_key_low[16];
extern int win32_learn_slots[2][12];
extern WORD win32_key_high[16];
extern KeyBind win32_default_keys[14];
extern PadKey win32_default_pads[13];
extern KeyLabel win32_joy_labels[];
extern KeyLabel win32_sidewinder_labels[];
extern PadLabel win32_key_labels[];
extern const PadButtonMap win32_pad_buttons[];
extern const char win32_keyconfig_name[];
extern const char win32_keyconfig_gamepad[];
extern const char win32_keyconfig_keyboard[];
}

KeyConfig::KeyConfig()
    : dirty(0), keys(0), pads(0), joystick(0), sidewinder(0), buttons(0), current(0), extra(0)
{
    int i;

    win32_config_selection = this;
    for (i = 0; i < 14; i++) {
        key_table[i] = win32_default_keys[i];
    }
    ResetPads();
}

int KeyConfig::Load()
{
    Registry reg(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), (char*)win32_keyconfig_name);
    WORD gamepad[64];
    WORD keyboard[128];
    int i;

    sidewinder = 0;
    keys = key_table;
    if (reg.GetBinary((char*)win32_keyconfig_gamepad, gamepad, sizeof(gamepad))) {
        for (i = 0; i < 13; i++) {
            SetKey(i, gamepad[i]);
        }
    }
    if (reg.GetBinary((char*)win32_keyconfig_keyboard, keyboard, sizeof(gamepad))) {
        for (i = 0; i < 13; i++) {
            SetPadKey(i, (BYTE)keyboard[i]);
        }
    }
    dirty = 1;
    return 1;
}

int KeyConfig::Save()
{
    Registry reg(1, (char*)win32_app->GetCompany(), (char*)win32_app->GetTitle(), (char*)win32_keyconfig_name);
    WORD keyboard[14];
    WORD gamepad[28];
    int i;

    for (i = 0; i < 13; i++) {
        gamepad[i] = FindKey(i);
    }
    reg.SetBinary((char*)win32_keyconfig_gamepad, gamepad, 26);
    for (i = 0; i < 13; i++) {
        keyboard[i] = GetPadKey(i);
    }
    reg.SetBinary((char*)win32_keyconfig_keyboard, keyboard, 26);
    return 1;
}

int KeyConfig::Poll(Pad* pad1, Pad* pad2)
{
    int i;
    int button;

    if (dirty == 0) {
        return 1;
    }
    EnterCriticalSection(&win32_app_lock);
    pad2->Alloc();
    pad1->Alloc();
    joystick = pad2->SetDevice(1);
    if (joystick != 0) {
        buttons = joy_device_field(1);
        if (buttons < 2) {
            buttons = 2;
        }
        if (lstrcmpA("Microsoft SideWinder game pad", (char*)joy_device(1)) == 0) {
            sidewinder = 1;
            keys = key_table;
        } else {
            sidewinder = 0;
            keys = key_table;
        }
    } else {
        buttons = 2;
        sidewinder = 0;
        keys = key_table;
    }
    BuildBindings();
    for (i = 0; i < 13; i++) {
        button = win32_pad_buttons[pads[i].id].button;
        if (pads[i].v.key != 0) {
            pad1->Bind(button, pads[i].v.key);
        }
        switch (pads[i].id) {
        case 4:
            pad1->Bind(button + 1, 0x39);
            break;
        case 5:
            pad1->Bind(button + 1, 1);
            break;
        case 11:
            pad1->Bind(button + 1, 0x1C);
            break;
        case 12:
            pad1->Bind(button + 1, 0xF);
            break;
        }
    }
    LeaveCriticalSection(&win32_app_lock);
    dirty = 0;
    return 1;
}

int KeyConfig::BuildBindings()
{
    int i;
    int j;
    WORD mask;

    memset(win32_config_bindings_a, 0, sizeof(win32_config_bindings_a));
    memset(win32_config_bindings_b, 0, sizeof(win32_config_bindings_b));
    for (j = 0; j < 4; j++) {
        mask = win32_pad_buttons[keys[j + 4].key].mask;
        for (i = 0; i < 8; i++) {
            win32_config_bindings_a[win32_bind_map[j][i]] |= mask;
        }
    }
    for (j = 0; j < 4; j++) {
        mask = win32_pad_buttons[keys[j + 8].key].mask;
        for (i = 0; i < 8; i++) {
            win32_config_bindings_b[win32_bind_map[j][i]] |= mask;
        }
    }
    return 1;
}

DWORD KeyConfig::Translate(DWORD b2, DWORD b1)
{
    current = b1;
    extra = b2;
    return win32_config_bindings_a[(b1 >> 4) & 0xF] | win32_key_high[(b1 >> 12) & 0xF]
         | win32_config_bindings_b[(b1 >> 8) & 0xF] | win32_key_low[b1 & 0xF] | b2;
}

int KeyConfig::HasJoystick()
{
    return joystick;
}

int KeyConfig::IsSideWinder()
{
    return sidewinder;
}

int KeyConfig::GetButtonCount()
{
    return buttons;
}

DWORD KeyConfig::GetButtons()
{
    return current;
}

WORD KeyConfig::GetKeyMask(int i)
{
    return keys[i].mask;
}

void KeyConfig::ResetKeys()
{
    int i;

    for (i = 0; i < 14; i++) {
        key_table[i] = win32_default_keys[i];
    }
    dirty = 1;
}

int KeyConfig::FindKey(int key)
{
    int i;

    for (i = 0; i < 14; i++) {
        if (keys[i].key == key) {
            return i;
        }
    }
    return 0;
}

void KeyConfig::SetKey(int key, int index)
{
    int i;

    for (i = 0; i < 14; i++) {
        if (i != index && keys[i].key == key) {
            keys[i].key = keys[index].key;
            break;
        }
    }
    keys[index].key = key;
    dirty = 1;
}

inline void KeyConfig::ResetPads()
{
    int i;

    for (i = 0; i < 13; i++) {
        pad_table[i] = win32_default_pads[i];
    }
    pads = pad_table;
    dirty = 1;
}

BYTE KeyConfig::GetPadKey(int i)
{
    if (i >= 0 && i < 13) {
        return pads[i].v.key;
    }
    return 0;
}

void KeyConfig::SetPadKey(int i, BYTE key)
{
    int j;

    if (i < 0 || i >= 13) {
        return;
    }
    for (j = 0; j < 13; j++) {
        if (j != i && pads[j].v.key == key) {
            pads[j].v = pads[i].v;
            break;
        }
    }
    pads[i].v.key = key;
    pads[i].v.value = key_value(key);
    dirty = 1;
}

char KeyConfig::Learn(char type, int index)
{
    int slot;
    int i;
    KeyEntry* e;

    slot = win32_learn_slots[type == 0][index];
    static ButtonState state;
    switch (type) {
    case 1:
    case 2:
        state.Set(current);
        if (state.pressed != 0) {
            for (i = 0; i < 8; i++) {
                if (i >= buttons) {
                    break;
                }
                if (key_table[i + 4].mask & state.pressed) {
                    SetKey(slot, i + 4);
                    return 1;
                }
            }
        }
        break;
    case 0:
        e = key_find_pressed();
        if (e != 0) {
            SetPadKey(slot, e->key);
            return 1;
        }
        break;
    }
    return 0;
}

char KeyConfig::AnyPressed(char type)
{
    switch (type) {
    case 1:
    case 2:
        return current != 0;
    case 0:
        if (key_find_pressed() != 0) {
            return 1;
        }
    }
    return 0;
}

BYTE KeyConfig::GetLabel(char type, int index)
{
    int slot;
    int i;
    WORD mask;
    BYTE key;

    slot = win32_learn_slots[type == 0][index];
    switch (type) {
    case 2:
        mask = GetKeyMask(FindKey(slot));
        for (i = 0; win32_sidewinder_labels[i].mask != 0; i++) {
            if (win32_sidewinder_labels[i].mask == mask) {
                return win32_sidewinder_labels[i].label;
            }
        }
        return 0;
    case 1:
        mask = GetKeyMask(FindKey(slot));
        for (i = 0; win32_joy_labels[i].mask != 0; i++) {
            if (win32_joy_labels[i].mask == mask) {
                if (i < buttons) {
                    return win32_joy_labels[i].label;
                }
                return 0xCC;
            }
        }
        return 0;
    case 0:
        key = GetPadKey(slot);
        for (i = 0; win32_key_labels[i].key != 0; i++) {
            if (win32_key_labels[i].key == key) {
                return win32_key_labels[i].label;
            }
        }
        return 0;
    }
    return 0;
}

extern "C" char keyconfig_learn(char type, int index)
{
    return win32_config_selection->Learn(type, index);
}

extern "C" char keyconfig_any_pressed(char type)
{
    return win32_config_selection->AnyPressed(type);
}

extern "C" BYTE keyconfig_get_label(char type, int index)
{
    return win32_config_selection->GetLabel(type, index);
}

extern "C" int keyconfig_is_sidewinder(void)
{
    return win32_config_selection->IsSideWinder();
}

struct MovieEntry {
    int id;
    char* name;
};

extern "C" {
extern Game* pc_3d88_app;
extern MovieEntry pc_movie_files[];
char* pc_get_movie_path(void);
void sub_4038A0(void);
void sub_4038D0(void);
void func_800127C8(int n);
}

extern "C" void pc_play_movie(int id)
{
    char path[0x104];
    int i;
    SIZE size;

    strcpy(path, pc_get_movie_path());
    for (i = 0; pc_movie_files[i].id != -1; i++) {
        if (pc_movie_files[i].id == id) {
            strcat(path, pc_movie_files[i].name);
            break;
        }
    }
    sub_4038A0();
    size.cx = 0;
    size.cy = 0;
    pc_3d88_app->SetMovie(path, size);
    func_800127C8(1);
    sub_4038D0();
}

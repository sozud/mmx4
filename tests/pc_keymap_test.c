#include "pc_keymap.h"

#include <SDL3/SDL.h>
#include <assert.h>
#include <libetc.h>
#include <stdio.h>
#include <string.h>

static int fails(const char* line, const char* expected)
{
    char error[160] = "";

    if (mmx4_pc_keymap_parse_line(line, error, sizeof(error)) == 0)
        return 0;
    if (strstr(error, expected) == NULL) {
        fprintf(stderr, "\"%s\": got \"%s\", want \"%s\"\n", line, error, expected);
        return 0;
    }
    return 1;
}

static void test_errors(void)
{
    assert(fails("cross X", "expected"));
    assert(fails("jump = key:X", "unknown action"));
    assert(fails("cross = X", "needs key:"));
    assert(fails("cross = key:NoSuchKey", "unknown key"));
    assert(fails("cross = pad:nosuch", "unknown gamepad button"));
    assert(fails("l2 = axis:lefttrigger", "needs a + or -"));
    assert(fails("l2 = axis:nosuch+", "unknown gamepad axis"));
    assert(fails("cross = button:select", "only works for PC actions"));
    assert(fails("debug_menu = button:weapon_1", "unknown PSX button"));
    assert(fails("cross = wheel:up", "unknown binding type"));
    assert(fails("cross = key:A, key:B, key:C, key:D, key:E", "more than 4"));
}

static void test_print(void)
{
    char text[4096];
    FILE* file = tmpfile();
    size_t size;

    mmx4_pc_keymap_reset();
    assert(mmx4_pc_keymap_parse_line("  # comment", NULL, 0) == 0);
    assert(mmx4_pc_keymap_parse_line("", NULL, 0) == 0);
    assert(mmx4_pc_keymap_parse_line(" Triangle = key:Left Shift , axis:lefty- ", NULL, 0) == 0);
    assert(mmx4_pc_keymap_parse_line("weapon_8 =", NULL, 0) == 0);
    assert(file != NULL);
    mmx4_pc_keymap_print(file);
    rewind(file);
    size = fread(text, 1, sizeof(text) - 1, file);
    fclose(file);
    text[size] = '\0';
    assert(strstr(text, "\nstart = key:Return, pad:start\n") != NULL);
    assert(strstr(text, "\nr2 = key:E, axis:righttrigger+\n") != NULL);
    assert(strstr(text, "\ntriangle = key:Left Shift, axis:lefty-\n") != NULL);
    assert(strstr(text, "\nweapon_8 =\n") != NULL);
    assert(strstr(text, "\ndebug_menu = button:select\n") != NULL);
}

static void test_button_binding(void)
{
    mmx4_pc_keymap_reset();
    mmx4_pc_keymap_clear_actions();
    assert(mmx4_pc_action_pressed(PC_ACTION_WEAPON_ARRANGE, PADRleft));
    assert(!mmx4_pc_action_pressed(PC_ACTION_WEAPON_ARRANGE, PADRdown));
    assert(mmx4_pc_keymap_parse_line("weapon_arrange = key:A, button:triangle", NULL, 0) == 0);
    assert(!mmx4_pc_action_pressed(PC_ACTION_WEAPON_ARRANGE, PADRleft));
    assert(mmx4_pc_action_pressed(PC_ACTION_WEAPON_ARRANGE, PADRup));
}

static void test_event(void)
{
    SDL_Event event;

    mmx4_pc_keymap_reset();
    assert(mmx4_pc_keymap_parse_line("editor_toggle = key:F2, pad:guide", NULL, 0) == 0);
    memset(&event, 0, sizeof(event));
    event.type = SDL_EVENT_KEY_DOWN;
    event.key.scancode = SDL_SCANCODE_F2;
    assert(mmx4_pc_keymap_event(PC_ACTION_EDITOR_TOGGLE, &event));
    event.key.repeat = true;
    assert(!mmx4_pc_keymap_event(PC_ACTION_EDITOR_TOGGLE, &event));
    event.key.repeat = false;
    event.key.scancode = SDL_SCANCODE_F1;
    assert(!mmx4_pc_keymap_event(PC_ACTION_EDITOR_TOGGLE, &event));
    memset(&event, 0, sizeof(event));
    event.type = SDL_EVENT_GAMEPAD_BUTTON_DOWN;
    event.gbutton.button = SDL_GAMEPAD_BUTTON_GUIDE;
    assert(mmx4_pc_keymap_event(PC_ACTION_EDITOR_TOGGLE, &event));
}

static void test_load(void)
{
    const char* path = "pc_keymap_test.ini";
    FILE* file = fopen(path, "w");

    assert(file != NULL);
    fputs("# test\nsquare = key:A\n", file);
    fclose(file);
    mmx4_pc_keymap_reset();
    assert(mmx4_pc_keymap_load(path, 1) == 0);
    file = fopen(path, "a");
    assert(file != NULL);
    fputs("bogus = key:A\n", file);
    fclose(file);
    assert(mmx4_pc_keymap_load(path, 1) == -1);
    remove(path);
    assert(mmx4_pc_keymap_load(path, 0) == 0);
    assert(mmx4_pc_keymap_load(path, 1) == -1);
}

static int owner;

static int press(int action, SDL_Scancode code)
{
    bool* keys = (bool*)SDL_GetKeyboardState(NULL);
    int result;

    mmx4_pc_keymap_capture_begin();
    assert(mmx4_pc_keymap_capture(action, &owner) == PC_CAPTURE_WAITING);
    keys[code] = true;
    result = mmx4_pc_keymap_capture(action, &owner);
    assert(mmx4_pc_keymap_capture_held());
    keys[code] = false;
    assert(!mmx4_pc_keymap_capture_held());
    return result;
}

static int label_is(int action, const char* expected)
{
    char text[32];
    char pad[16];

    mmx4_pc_keymap_label(action, 0, text, sizeof(text));
    mmx4_pc_keymap_label(action, 1, pad, sizeof(pad));
    if (strcmp(pad, "-") != 0) {
        strcat(text, "/");
        strcat(text, pad);
    }
    return strcmp(text, expected) == 0;
}

static void test_capture(void)
{
    const char* path = "pc_keymap_capture.ini";
    char text[512];
    FILE* file = fopen(path, "w");
    size_t size;

    assert(file != NULL);
    fputs("# mine\nweapon_1 = key:1, pad:leftstick\nsquare = key:A", file);
    fclose(file);
    mmx4_pc_keymap_reset();
    assert(mmx4_pc_keymap_load(path, 1) == 0);
    assert(label_is(PC_ACTION_WEAPON_0 + 1, "1/L3"));

    assert(press(PC_ACTION_WEAPON_0 + 1, SDL_SCANCODE_X) == PC_CAPTURE_IN_USE);
    assert(press(PC_ACTION_WEAPON_0 + 1, SDL_SCANCODE_ESCAPE) == PC_CAPTURE_IN_USE);
    assert(label_is(PC_ACTION_WEAPON_0 + 1, "1/L3"));
    assert(press(PC_ACTION_WEAPON_0 + 1, SDL_SCANCODE_LSHIFT) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_WEAPON_0 + 1, "LSHIFT/L3"));
    assert(press(PC_ACTION_WEAPON_0 + 1, SDL_SCANCODE_2) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_WEAPON_0 + 1, "2/L3"));
    assert(label_is(PC_ACTION_WEAPON_0 + 2, "LSHIFT"));
    // With nothing to trade, the other weapon loses the key.
    assert(mmx4_pc_keymap_parse_line("weapon_3 =", NULL, 0) == 0);
    assert(label_is(PC_ACTION_WEAPON_0 + 3, "-"));
    assert(press(PC_ACTION_WEAPON_0 + 3, SDL_SCANCODE_4) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_WEAPON_0 + 3, "4"));
    assert(label_is(PC_ACTION_WEAPON_0 + 4, "-"));

    assert(mmx4_pc_keymap_save() == 0);
    file = fopen(path, "r");
    assert(file != NULL);
    size = fread(text, 1, sizeof(text) - 1, file);
    fclose(file);
    text[size] = '\0';
    assert(strcmp(text, "# mine\nsquare = key:A\nweapon_1 = key:2, pad:leftstick\n"
                        "weapon_2 = key:Left Shift\nweapon_3 = key:4\nweapon_4 =\n")
        == 0);
    mmx4_pc_keymap_reset();
    assert(mmx4_pc_keymap_load(path, 1) == 0);
    assert(label_is(PC_ACTION_WEAPON_0 + 2, "LSHIFT"));
    remove(path);
}

static void test_capture_controls(void)
{
    mmx4_pc_keymap_reset();
    assert(press(PC_ACTION_CROSS, SDL_SCANCODE_C) == PC_CAPTURE_BUTTON && owner == PC_ACTION_CIRCLE);
    assert(label_is(PC_ACTION_CROSS, "X/A"));
    assert(press(PC_ACTION_CROSS, SDL_SCANCODE_1) == PC_CAPTURE_IN_USE);
    assert(press(PC_ACTION_CROSS, SDL_SCANCODE_RETURN) == PC_CAPTURE_IN_USE);
    assert(press(PC_ACTION_CROSS, SDL_SCANCODE_SPACE) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_CROSS, "SPACE/A"));
    assert(press(PC_ACTION_UP, SDL_SCANCODE_W) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_UP, "W/DPU"));
    assert(label_is(PC_ACTION_L2, "UP/L2"));
}

static void test_capture_gamepad(void)
{
    SDL_VirtualJoystickDesc desc;
    SDL_JoystickID id;
    SDL_Gamepad* gamepad;
    SDL_Joystick* joystick;

    SDL_SetHint(SDL_HINT_JOYSTICK_ALLOW_BACKGROUND_EVENTS, "1");
    assert(SDL_Init(SDL_INIT_GAMEPAD));
    SDL_INIT_INTERFACE(&desc);
    desc.type = SDL_JOYSTICK_TYPE_GAMEPAD;
    desc.naxes = SDL_GAMEPAD_AXIS_COUNT;
    desc.nbuttons = SDL_GAMEPAD_BUTTON_COUNT;
    id = SDL_AttachVirtualJoystick(&desc);
    assert(id != 0);
    gamepad = SDL_OpenGamepad(id);
    assert(gamepad != NULL);
    joystick = SDL_GetGamepadJoystick(gamepad);
    // Triggers rest at the bottom of the joystick axis.
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_LEFT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MIN);
    SDL_UpdateGamepads();

    mmx4_pc_keymap_reset();
    mmx4_pc_keymap_capture_begin();
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER, SDL_JOYSTICK_AXIS_MAX);
    SDL_UpdateGamepads();
    assert(mmx4_pc_keymap_capture(PC_ACTION_CROSS, &owner) == PC_CAPTURE_BUTTON && owner == PC_ACTION_R2);
    SDL_SetJoystickVirtualAxis(joystick, SDL_GAMEPAD_AXIS_RIGHTX, SDL_JOYSTICK_AXIS_MIN);
    SDL_UpdateGamepads();
    assert(mmx4_pc_keymap_capture(PC_ACTION_WEAPON_0, &owner) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_WEAPON_0, "0/RSL"));
    SDL_SetJoystickVirtualButton(joystick, SDL_GAMEPAD_BUTTON_RIGHT_STICK, true);
    SDL_UpdateGamepads();
    assert(mmx4_pc_keymap_capture(PC_ACTION_WEAPON_0, &owner) == PC_CAPTURE_BOUND);
    assert(label_is(PC_ACTION_WEAPON_0, "0/R3"));
    SDL_CloseGamepad(gamepad);
    SDL_DetachVirtualJoystick(id);
    SDL_Quit();
}

int main(void)
{
    test_errors();
    test_load();
    test_print();
    test_button_binding();
    test_event();
    test_capture();
    test_capture_controls();
    test_capture_gamepad();
    printf("pc_keymap: ok\n");
    return 0;
}

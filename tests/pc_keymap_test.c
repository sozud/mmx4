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

int main(void)
{
    test_errors();
    test_load();
    test_print();
    test_button_binding();
    test_event();
    printf("pc_keymap: ok\n");
    return 0;
}

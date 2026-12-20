// The keys.ini format is described in README.md.
#include "pc_keymap.h"

#include <SDL3/SDL.h>
#include <ctype.h>
#include <libetc.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BINDINGS 4
#define AXIS_THRESHOLD 8000

enum BindingKind {
    BINDING_NONE,
    BINDING_KEY,
    BINDING_PAD,
    BINDING_AXIS,
    BINDING_BUTTON,
};

struct Binding {
    unsigned char kind;
    signed char direction;
    short code;
};

struct Action {
    const char* name;
    unsigned short mask;
    const char* defaults;
};

static const struct Action actions[PC_ACTION_COUNT] = {
    { "start", PADstart, "key:Return, pad:start" },
    { "select", PADselect, "key:Backspace, pad:back" },
    { "up", PADLup, "key:Up, pad:dpup" },
    { "down", PADLdown, "key:Down, pad:dpdown" },
    { "left", PADLleft, "key:Left, pad:dpleft" },
    { "right", PADLright, "key:Right, pad:dpright" },
    { "cross", PADRdown, "key:X, pad:a" },
    { "circle", PADRright, "key:C, pad:b" },
    { "square", PADRleft, "key:Z, pad:x" },
    { "triangle", PADRup, "key:V, pad:y" },
    { "l1", PADL1, "key:Q, pad:leftshoulder" },
    { "l2", PADL2, "key:W, axis:lefttrigger+" },
    { "r1", PADR1, "key:R, pad:rightshoulder" },
    { "r2", PADR2, "key:E, axis:righttrigger+" },
    { "weapon_buster", 0, "key:0" },
    { "weapon_1", 0, "key:1" },
    { "weapon_2", 0, "key:2" },
    { "weapon_3", 0, "key:3" },
    { "weapon_4", 0, "key:4" },
    { "weapon_5", 0, "key:5" },
    { "weapon_6", 0, "key:6" },
    { "weapon_7", 0, "key:7" },
    { "weapon_8", 0, "key:8" },
    { "debug_menu", 0, "button:select" },
    { "weapon_arrange", 0, "button:square" },
    { "editor_toggle", 0, "key:F1" },
    { "hover_toggle", 0, "key:D" },
};

static struct Binding bindings[PC_ACTION_COUNT][MAX_BINDINGS];
static int have_table;
static unsigned long action_held;
static unsigned long action_pressed;
static const char* file_path;
static unsigned long unsaved_actions;

static void error_text(char* error, unsigned long size, const char* format, const char* detail)
{
    if (error != NULL && size != 0)
        snprintf(error, size, format, detail);
}

static char* trim(char* text)
{
    char* end;

    while (isspace((unsigned char)*text))
        text++;
    end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1]))
        *--end = '\0';
    return text;
}

static int find_action(const char* name)
{
    int i;

    for (i = 0; i < PC_ACTION_COUNT; i++) {
        if (SDL_strcasecmp(name, actions[i].name) == 0)
            return i;
    }
    return -1;
}

static int parse_binding(int action, char* text, struct Binding* binding, char* error, unsigned long error_size)
{
    char* colon = strchr(text, ':');
    char* value;

    if (colon == NULL) {
        error_text(error, error_size, "binding \"%s\" needs key:, pad:, axis: or button:", text);
        return -1;
    }
    *colon = '\0';
    value = trim(colon + 1);
    text = trim(text);
    binding->direction = 0;
    if (SDL_strcasecmp(text, "key") == 0) {
        SDL_Scancode code = SDL_GetScancodeFromName(value);

        if (code == SDL_SCANCODE_UNKNOWN) {
            error_text(error, error_size, "unknown key \"%s\"", value);
            return -1;
        }
        binding->kind = BINDING_KEY;
        binding->code = (short)code;
    } else if (SDL_strcasecmp(text, "pad") == 0) {
        SDL_GamepadButton button = SDL_GetGamepadButtonFromString(value);

        if (button == SDL_GAMEPAD_BUTTON_INVALID) {
            error_text(error, error_size, "unknown gamepad button \"%s\"", value);
            return -1;
        }
        binding->kind = BINDING_PAD;
        binding->code = (short)button;
    } else if (SDL_strcasecmp(text, "axis") == 0) {
        size_t length = strlen(value);
        SDL_GamepadAxis axis;

        if (length < 2 || (value[length - 1] != '+' && value[length - 1] != '-')) {
            error_text(error, error_size, "axis \"%s\" needs a + or - direction", value);
            return -1;
        }
        binding->direction = value[length - 1] == '+' ? 1 : -1;
        value[length - 1] = '\0';
        axis = SDL_GetGamepadAxisFromString(value);
        if (axis == SDL_GAMEPAD_AXIS_INVALID) {
            error_text(error, error_size, "unknown gamepad axis \"%s\"", value);
            return -1;
        }
        binding->kind = BINDING_AXIS;
        binding->code = (short)axis;
    } else if (SDL_strcasecmp(text, "button") == 0) {
        int button = find_action(value);

        if (action < PC_ACTION_PAD_COUNT) {
            error_text(error, error_size, "button:%s only works for PC actions", value);
            return -1;
        }
        if (button < 0 || button >= PC_ACTION_PAD_COUNT) {
            error_text(error, error_size, "unknown PSX button \"%s\"", value);
            return -1;
        }
        binding->kind = BINDING_BUTTON;
        binding->code = (short)button;
    } else {
        error_text(error, error_size, "unknown binding type \"%s\"", text);
        return -1;
    }
    return 0;
}

static int parse_line(char* line, char* error, unsigned long error_size)
{
    struct Binding parsed[MAX_BINDINGS];
    char* equals;
    char* item;
    char* name;
    int action;
    int count = 0;

    line = trim(line);
    if (*line == '\0' || *line == '#')
        return 0;
    equals = strchr(line, '=');
    if (equals == NULL) {
        error_text(error, error_size, "expected \"action = bindings\" in \"%s\"", line);
        return -1;
    }
    *equals = '\0';
    name = trim(line);
    action = find_action(name);
    if (action < 0) {
        error_text(error, error_size, "unknown action \"%s\"", name);
        return -1;
    }
    memset(parsed, 0, sizeof(parsed));
    for (item = equals + 1; item != NULL;) {
        char* comma = strchr(item, ',');

        if (comma != NULL)
            *comma = '\0';
        item = trim(item);
        if (*item != '\0') {
            if (count == MAX_BINDINGS) {
                error_text(error, error_size, "more than 4 bindings for \"%s\"", name);
                return -1;
            }
            if (parse_binding(action, item, &parsed[count], error, error_size) != 0)
                return -1;
            count++;
        }
        item = comma == NULL ? NULL : comma + 1;
    }
    memcpy(bindings[action], parsed, sizeof(parsed));
    return 0;
}

static int apply_line(const char* text, char* error, unsigned long error_size)
{
    char line[512];

    if (strlen(text) >= sizeof(line)) {
        error_text(error, error_size, "%s", "line is too long");
        return -1;
    }
    strcpy(line, text);
    return parse_line(line, error, error_size);
}

void mmx4_pc_keymap_reset(void)
{
    char line[128];
    int i;

    memset(bindings, 0, sizeof(bindings));
    unsaved_actions = 0;
    for (i = 0; i < PC_ACTION_COUNT; i++) {
        snprintf(line, sizeof(line), "%s = %s", actions[i].name, actions[i].defaults);
        if (apply_line(line, NULL, 0) != 0)
            SDL_assert(!"bad default binding");
    }
    have_table = 1;
}

static void ensure_table(void)
{
    if (!have_table)
        mmx4_pc_keymap_reset();
}

int mmx4_pc_keymap_parse_line(const char* line, char* error, unsigned long error_size)
{
    ensure_table();
    return apply_line(line, error, error_size);
}

int mmx4_pc_keymap_load(const char* path, int required)
{
    char line[512];
    char error[160];
    unsigned long number = 0;
    FILE* file;

    ensure_table();
    file_path = path;
    file = fopen(path, "r");
    if (file == NULL) {
        if (!required)
            return 0;
        fprintf(stderr, "MMX4 PC: unable to open key bindings %s\n", path);
        return -1;
    }
    while (fgets(line, sizeof(line), file) != NULL) {
        number++;
        if (strchr(line, '\n') == NULL && !feof(file)) {
            fprintf(stderr, "MMX4 PC: %s:%lu: line is too long\n", path, number);
            fclose(file);
            return -1;
        }
        if (parse_line(line, error, sizeof(error)) != 0) {
            fprintf(stderr, "MMX4 PC: %s:%lu: %s\n", path, number, error);
            fclose(file);
            return -1;
        }
    }
    fclose(file);
    return 0;
}

static void print_action(FILE* file, int action)
{
    int j;

    fprintf(file, "%s =", actions[action].name);
    for (j = 0; j < MAX_BINDINGS && bindings[action][j].kind != BINDING_NONE; j++) {
        const struct Binding* binding = &bindings[action][j];

        fprintf(file, "%s ", j == 0 ? "" : ",");
        switch (binding->kind) {
        case BINDING_KEY:
            fprintf(file, "key:%s", SDL_GetScancodeName((SDL_Scancode)binding->code));
            break;
        case BINDING_PAD:
            fprintf(file, "pad:%s", SDL_GetGamepadStringForButton((SDL_GamepadButton)binding->code));
            break;
        case BINDING_AXIS:
            fprintf(file, "axis:%s%c", SDL_GetGamepadStringForAxis((SDL_GamepadAxis)binding->code),
                binding->direction > 0 ? '+' : '-');
            break;
        case BINDING_BUTTON:
            fprintf(file, "button:%s", actions[binding->code].name);
            break;
        }
    }
    fprintf(file, "\n");
}

void mmx4_pc_keymap_print(void* stream)
{
    FILE* file = stream;
    int i;

    ensure_table();
    fprintf(file, "# MMX4 PC key bindings: action = binding, ...\n"
                  "# key:NAME (SDL key name), pad:BUTTON (a = bottom face button),\n"
                  "# axis:AXIS+ or axis:AXIS-, button:PSX_BUTTON (PC actions only).\n");
    for (i = 0; i < PC_ACTION_COUNT; i++) {
        if (i == PC_ACTION_PAD_COUNT)
            fprintf(file, "\n# PC features\n");
        print_action(file, i);
    }
}

static int line_action(const char* text)
{
    char line[512];
    char* equals;

    snprintf(line, sizeof(line), "%s", text);
    equals = strchr(line, '=');
    if (equals == NULL)
        return -1;
    *equals = '\0';
    return find_action(trim(line));
}

int mmx4_pc_keymap_save(void)
{
    char line[512];
    char* old = NULL;
    size_t length = 0;
    size_t start;
    FILE* file;
    int failed;
    int i;

    if (file_path == NULL || unsaved_actions == 0)
        return 0;
    file = fopen(file_path, "r");
    if (file != NULL) {
        while (fgets(line, sizeof(line), file) != NULL) {
            size_t size = strlen(line) + 1;
            char* grown = realloc(old, length + size);

            if (grown == NULL) {
                free(old);
                fclose(file);
                return -1;
            }
            old = grown;
            memcpy(old + length, line, size);
            length += size;
        }
        fclose(file);
    }
    file = fopen(file_path, "w");
    if (file == NULL) {
        fprintf(stderr, "MMX4 PC: unable to write %s\n", file_path);
        free(old);
        return -1;
    }
    for (start = 0; start < length; start += strlen(old + start) + 1) {
        i = line_action(old + start);
        if (i >= 0 && (unsaved_actions & (1UL << i)))
            continue;
        fputs(old + start, file);
        if (strchr(old + start, '\n') == NULL)
            fputc('\n', file);
    }
    for (i = 0; i < PC_ACTION_COUNT; i++) {
        if (unsaved_actions & (1UL << i))
            print_action(file, i);
    }
    free(old);
    failed = ferror(file);
    if (fclose(file) != 0 || failed) {
        fprintf(stderr, "MMX4 PC: unable to write %s\n", file_path);
        return -1;
    }
    unsaved_actions = 0;
    return 0;
}

// Psy-Z opens the gamepads; use the first one.
static SDL_Gamepad* first_gamepad(void)
{
    SDL_JoystickID* ids = SDL_GetGamepads(NULL);
    SDL_Gamepad* gamepad = NULL;
    size_t i;

    if (ids == NULL)
        return NULL;
    for (i = 0; ids[i] != 0 && gamepad == NULL; i++)
        gamepad = SDL_GetGamepadFromID(ids[i]);
    SDL_free(ids);
    return gamepad;
}

static int binding_held(const struct Binding* binding, const bool* keys, SDL_Gamepad* gamepad)
{
    switch (binding->kind) {
    case BINDING_KEY:
        return keys != NULL && keys[binding->code];
    case BINDING_PAD:
        return gamepad != NULL && SDL_GetGamepadButton(gamepad, (SDL_GamepadButton)binding->code);
    case BINDING_AXIS:
        return gamepad != NULL && SDL_GetGamepadAxis(gamepad, (SDL_GamepadAxis)binding->code) * binding->direction > AXIS_THRESHOLD;
    }
    return 0;
}

unsigned short mmx4_pc_keymap_poll(int keyboard)
{
    const bool* keys = keyboard ? SDL_GetKeyboardState(NULL) : NULL;
    SDL_Gamepad* gamepad = first_gamepad();
    unsigned short buttons = 0;
    unsigned long held = 0;
    int i;
    int j;

    ensure_table();
    for (i = 0; i < PC_ACTION_COUNT; i++) {
        for (j = 0; j < MAX_BINDINGS; j++) {
            if (binding_held(&bindings[i][j], keys, gamepad)) {
                if (i < PC_ACTION_PAD_COUNT)
                    buttons |= actions[i].mask;
                else
                    held |= 1UL << i;
                break;
            }
        }
    }
    action_pressed = held & ~action_held;
    action_held = held;
    return buttons;
}

void mmx4_pc_keymap_clear_actions(void)
{
    action_held = 0;
    action_pressed = 0;
}

int mmx4_pc_action_pressed(int action, unsigned short pad_pressed)
{
    int j;

    ensure_table();
    if (action_pressed & (1UL << action))
        return 1;
    for (j = 0; j < MAX_BINDINGS; j++) {
        const struct Binding* binding = &bindings[action][j];

        if (binding->kind == BINDING_BUTTON && (pad_pressed & actions[binding->code].mask))
            return 1;
    }
    return 0;
}

int mmx4_pc_keymap_event(int action, const void* data)
{
    const SDL_Event* event = data;
    int j;

    ensure_table();
    for (j = 0; j < MAX_BINDINGS; j++) {
        const struct Binding* binding = &bindings[action][j];

        if (event->type == SDL_EVENT_KEY_DOWN && !event->key.repeat && binding->kind == BINDING_KEY && event->key.scancode == (SDL_Scancode)binding->code)
            return 1;
        if (event->type == SDL_EVENT_GAMEPAD_BUTTON_DOWN && binding->kind == BINDING_PAD && event->gbutton.button == binding->code)
            return 1;
    }
    return 0;
}

static bool captured_keys[SDL_SCANCODE_COUNT];
static bool captured_buttons[SDL_GAMEPAD_BUTTON_COUNT];
static bool captured_axes[SDL_GAMEPAD_AXIS_COUNT][2];
static int captured_held;

static void capture_input(struct Binding* found, bool* previous, int kind, int code, int direction, bool down)
{
    if (down && !*previous) {
        found->kind = (unsigned char)kind;
        found->code = (short)code;
        found->direction = (signed char)direction;
    }
    *previous = down;
    captured_held |= down;
}

static struct Binding newly_pressed(void)
{
    const bool* keys = SDL_GetKeyboardState(NULL);
    SDL_Gamepad* gamepad = first_gamepad();
    struct Binding found = { BINDING_NONE, 0, 0 };
    int i;

    captured_held = 0;
    for (i = 0; i < SDL_GAMEPAD_AXIS_COUNT; i++) {
        int value = gamepad != NULL ? SDL_GetGamepadAxis(gamepad, (SDL_GamepadAxis)i) : 0;

        capture_input(&found, &captured_axes[i][0], BINDING_AXIS, i, -1, -value > AXIS_THRESHOLD);
        capture_input(&found, &captured_axes[i][1], BINDING_AXIS, i, 1, value > AXIS_THRESHOLD);
    }
    for (i = 0; i < SDL_GAMEPAD_BUTTON_COUNT; i++)
        capture_input(&found, &captured_buttons[i], BINDING_PAD, i, 0, gamepad != NULL && SDL_GetGamepadButton(gamepad, (SDL_GamepadButton)i));
    for (i = 0; i < SDL_SCANCODE_COUNT; i++) {
        if (*SDL_GetScancodeName((SDL_Scancode)i) != '\0')
            capture_input(&found, &captured_keys[i], BINDING_KEY, i, 0, keys[i]);
    }
    return found;
}

static struct Binding* find_binding(int action, const struct Binding* binding)
{
    int j;

    for (j = 0; j < MAX_BINDINGS; j++) {
        struct Binding* other = &bindings[action][j];

        if (other->kind == binding->kind && other->code == binding->code && other->direction == binding->direction)
            return other;
    }
    return NULL;
}

static struct Binding* device_binding(int action, int key)
{
    int j;

    for (j = 0; j < MAX_BINDINGS; j++) {
        int kind = bindings[action][j].kind;

        if (key ? kind == BINDING_KEY : kind == BINDING_PAD || kind == BINDING_AXIS)
            return &bindings[action][j];
    }
    return NULL;
}

static int is_weapon(int action)
{
    return action >= PC_ACTION_WEAPON_0 && action <= PC_ACTION_WEAPON_8;
}

static int is_control(int action)
{
    return action >= PC_ACTION_UP && action <= PC_ACTION_R2;
}

static int is_action_button(int action)
{
    return action >= PC_ACTION_CROSS && action <= PC_ACTION_R2;
}

static int is_hotkey(const struct Binding* binding)
{
    return binding->kind == BINDING_KEY && (binding->code == SDL_SCANCODE_ESCAPE || binding->code == SDL_SCANCODE_F4 || binding->code == SDL_SCANCODE_F6);
}

// The owner, or -1, gets the replaced binding.
static void rebind(int action, int owner, struct Binding binding)
{
    static const struct Binding none;
    struct Binding* slot = device_binding(action, binding.kind == BINDING_KEY);
    struct Binding old = none;

    if (owner == action)
        return;
    if (slot != NULL)
        old = *slot;
    else if ((slot = find_binding(action, &none)) == NULL)
        slot = &bindings[action][MAX_BINDINGS - 1];
    if (owner >= 0) {
        struct Binding* other = find_binding(owner, &binding);
        struct Binding* last = &bindings[owner][MAX_BINDINGS - 1];

        if (old.kind != BINDING_NONE) {
            *other = old;
        } else {
            memmove(other, other + 1, (size_t)(last - other) * sizeof(*other));
            *last = none;
        }
        unsaved_actions |= 1UL << owner;
    }
    *slot = binding;
    unsaved_actions |= 1UL << action;
}

void mmx4_pc_keymap_capture_begin(void)
{
    newly_pressed();
}

int mmx4_pc_keymap_capture(int action, int* owner)
{
    struct Binding binding = newly_pressed();
    int i;

    ensure_table();
    *owner = -1;
    if (binding.kind == BINDING_NONE)
        return PC_CAPTURE_WAITING;
    for (i = 0; i < PC_ACTION_COUNT && *owner < 0; i++) {
        if (find_binding(i, &binding) != NULL)
            *owner = i;
    }
    if (is_hotkey(&binding) || (*owner >= 0 && !(is_weapon(action) && is_weapon(*owner)) && !(is_control(action) && is_control(*owner))))
        return PC_CAPTURE_IN_USE;
    if (is_action_button(action) && is_action_button(*owner))
        return PC_CAPTURE_BUTTON;
    rebind(action, *owner, binding);
    return PC_CAPTURE_BOUND;
}

int mmx4_pc_keymap_capture_held(void)
{
    newly_pressed();
    return captured_held;
}

unsigned short mmx4_pc_keymap_mask(int action)
{
    return actions[action].mask;
}

static void key_label(SDL_Scancode code, char* text, size_t size)
{
    // The menu font has no glyphs for these.
    static const struct {
        SDL_Scancode code;
        const char* label;
    } symbols[] = {
        { SDL_SCANCODE_EQUALS, "EQUAL" },
        { SDL_SCANCODE_LEFTBRACKET, "LBRKT" },
        { SDL_SCANCODE_RIGHTBRACKET, "RBRKT" },
        { SDL_SCANCODE_BACKSLASH, "BSLASH" },
        { SDL_SCANCODE_NONUSHASH, "HASH" },
        { SDL_SCANCODE_SEMICOLON, "SEMI" },
        { SDL_SCANCODE_GRAVE, "GRAVE" },
    };
    const char* name = SDL_GetScancodeName(code);
    const char* prefix = "";
    size_t i;

    for (i = 0; i < SDL_arraysize(symbols); i++) {
        if (symbols[i].code == code)
            name = symbols[i].label;
    }
    if (strncmp(name, "Left ", 5) == 0) {
        prefix = "L";
        name += 5;
    } else if (strncmp(name, "Right ", 6) == 0) {
        prefix = "R";
        name += 6;
    } else if (strncmp(name, "Keypad ", 7) == 0) {
        prefix = "KP";
        name += 7;
    }
    snprintf(text, size, "%s%s", prefix, name);
}

static const char* pad_label(const struct Binding* binding)
{
    static const char* const axes[SDL_GAMEPAD_AXIS_COUNT][2] = {
        { "LSL", "LSR" }, { "LSU", "LSD" }, { "RSL", "RSR" }, { "RSU", "RSD" }, { "L2", "L2" }, { "R2", "R2" }
    };

    if (binding->kind == BINDING_AXIS)
        return axes[binding->code][binding->direction > 0];
    switch (binding->code) {
    case SDL_GAMEPAD_BUTTON_LEFT_STICK:
        return "L3";
    case SDL_GAMEPAD_BUTTON_RIGHT_STICK:
        return "R3";
    case SDL_GAMEPAD_BUTTON_LEFT_SHOULDER:
        return "L1";
    case SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER:
        return "R1";
    case SDL_GAMEPAD_BUTTON_DPAD_UP:
        return "DPU";
    case SDL_GAMEPAD_BUTTON_DPAD_DOWN:
        return "DPD";
    case SDL_GAMEPAD_BUTTON_DPAD_LEFT:
        return "DPL";
    case SDL_GAMEPAD_BUTTON_DPAD_RIGHT:
        return "DPR";
    }
    return SDL_GetGamepadStringForButton((SDL_GamepadButton)binding->code);
}

void mmx4_pc_keymap_label(int action, int pad, char* text, unsigned long size)
{
    const struct Binding* binding;

    ensure_table();
    binding = device_binding(action, !pad);
    if (binding == NULL)
        snprintf(text, size, "-");
    else if (pad)
        snprintf(text, size, "%s", pad_label(binding));
    else
        key_label((SDL_Scancode)binding->code, text, size);
    SDL_strupr(text);
}

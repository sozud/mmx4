#include "common.h"
#include "main/128C4.h"
#include "main/1E1BC.h"
#include "main/1EC20.h"
#include "main/2824.h"
#include "main/55C4.h"
#include "main/E47C.h"
#include "main/game_info.h"
#include "main/items/item_02_pickup.h"
#include "main/items/item_11_teleporter.h"
#include "main/objects.h"
#include "main/pause_menu.h"
#include "main/player_check.h"
#include "main/xa_sequence_data.h"
#include "pc_file_dialog.h"
#include "pc_options_menu.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_X 24
#define TITLE_Y 16
#define LIST_Y 48
#define LINE_H 16
#define CONTROL_LINE_H 14
#define CATEGORY_X 32
#define CATEGORY_CURSOR_X 14
#define DIVIDER_X 108
#define ITEM_CURSOR_X 110
#define ITEM_X 127
#define VALUE_X 248
#define KEY_X 246
#define PAD_X 296
#define HELP_X 16
#define HELP_Y 208

#define FONT_TPAGE GetTPage(0, 0, 0x3C0, 0x100)
#define CURSOR_TPAGE GetTPage(0, 0, 0x380, 0x100)
#define CURSOR_V 0xC0
#define CLUT_NORMAL 0x7800
#define CLUT_BUTTON 0x7801
#define CLUT_TITLE 0x7802
#define CLUT_SELECTED 0x7803
#define CLUT_DIM 0x7804
#define CLUT_CURSOR 0x7806
#define TILE_LARGE 0x00
#define TILE_L1 0x24
#define TILE_CIRCLE 0x28
#define TILE_SLASH 0x7E
#define TILE_SMALL 0x90

#define PAD_BACK (PAD_CANCEL | PAD_SELECTION_ALT)
#define SOUND_MOVE 0xC
#define SOUND_CONFIRM 0x22
#define FADE_SPEED 8
#define PAUSE_FADE_RETAIL 8
#define PAUSE_FADE_FAST 127
#define GLYPH_MAX 512

enum Category {
    CATEGORY_GAME,
    CATEGORY_SOUND,
    CATEGORY_CONTROLS,
    CATEGORY_WEAPONS,
    CATEGORY_MEGAMAN_X,
    CATEGORY_ZERO,
    CATEGORY_EXIT,
    CATEGORY_COUNT
};

struct SettingInfo {
    const char* key;
    const char* label;
    const char* help;
};

struct CategoryInfo {
    const char* label;
    const char* help;
    int first;
    int count;
};

struct ControlInfo {
    u16 action;
    const char* label;
    const char* help;
};

static const struct SettingInfo settings[SETTING_COUNT] = {
    { "movies", "MOVIES", "PLAY THE ANIME CUTSCENES." },
    { "boss_intros", "BOSS INTROS", "SHOW THE BOSS INTRODUCTIONS." },
    { "skip_dialogue", "SKIP DIALOGUE", "START SKIPS THE WHOLE CONVERSATION." },
    { "fast_loading", "FAST LOADING", "LEAVE OUT THE DISC LOADING DELAYS." },
    { "fast_pause", "FAST PAUSE", "OPEN AND CLOSE THE PAUSE MENU FASTER." },
    { "instant_heal", "INSTANT HEAL", "HEALTH ITEMS REFILL AT ONCE." },
    { "always_exit", "ALWAYS EXIT", "LEAVE BOSS STAGES BEFORE CLEARING." },
    { "heat_haze", "HEAT HAZE", "SATURN EFFECT. STARTS NEXT STAGE." },
    { "double_tap_dash", "DOUBLE TAP", "TAP LEFT OR RIGHT TWICE TO DASH." },
    { "fast_teleport", "FAST TELEPORT", "TELEPORTERS WORK WITHOUT CHARGING UP." },
    { "stereo", "OUTPUT", "STEREO OR MONAURAL SOUND." },
    { "stage_music", "STAGE MUSIC", "APPLIES WHEN THE NEXT TRACK STARTS." },
    { "saturn_music", "MUSIC", "PLAY THE PSX OR SATURN SOUNDTRACK." },
    { "hover", "HOVER", "JUMP IN AIR TO HOVER. HOTKEY D." },
    { "hit_lag", "SABER HIT LAG", "ZERO STOPS BRIEFLY WHEN A HIT LANDS." },
};

static const struct CategoryInfo categories[CATEGORY_COUNT] = {
    { "GAME", "CUTSCENES, LOADING AND GAMEPLAY.", SETTING_MOVIES, SETTING_STEREO - SETTING_MOVIES },
    { "SOUND", "SOUND OUTPUT AND MUSIC.", SETTING_STEREO, SETTING_HOVER - SETTING_STEREO },
    { "CONTROLS", "KEYS AND BUTTONS FOR EACH ACTION.", 0, 0 },
    { "X WEAPONS", "KEYS AND ORDER OF THE WEAPONS.", 0, 0 },
    { "X", "SETTINGS FOR X.", SETTING_HOVER, SETTING_HIT_LAG - SETTING_HOVER },
    { "ZERO", "SETTINGS FOR ZERO.", SETTING_HIT_LAG, SETTING_COUNT - SETTING_HIT_LAG },
    { "EXIT", "SAVE AND LEAVE THE OPTIONS.", 0, 0 },
};

static const struct ControlInfo controls[] = {
    { 0x010, "SHOT / SABER", "FIRE THE WEAPON OR SWING THE Z-SABER." },
    { 0x080, "JUMP", "JUMP." },
    { 0x100, "DASH", "DASH." },
    { 0x040, "GIGA ATTACK", "USE THE GIGA ATTACK." },
    { 0x020, "BUSTER / MOVE", "X-BUSTER, OR ZERO'S LEARNED MOVE." },
    { 0x200, "NEXT WEAPON", "WEAPON SELECT R." },
    { 0x400, "PREV WEAPON", "WEAPON SELECT L." },
    { 0x004, "UP", "CLIMB AND MOVE IN MENUS." },
    { 0x008, "DOWN", "CLIMB AND MOVE IN MENUS." },
    { 0x002, "LEFT", "WALK LEFT." },
    { 0x001, "RIGHT", "WALK RIGHT." },
};

static const char* const weapon_names[8] = {
    "LIGHTNING WEB",
    "FROST TOWER",
    "SOUL BODY",
    "RISING FIRE",
    "GROUND HUNTER",
    "AIMING LASER",
    "DOUBLE CYCLONE",
    "TWIN SLASHER",
};

extern s32 mmx4_pc_canonical_load;
extern int mmx4_pc_movies;
extern u8 D_80171EA9;
void func_800153D4(u8 arg0);

int mmx4_pc_options_enabled;
int mmx4_pc_options_boot;

// Choices made in the menu, not command-line flags. -1: not in options.ini.
static int saved[SETTING_COUNT] = { -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1 };
static int have_saved_weapons;
static int stereo_pending;
static char saturn_disc[1024];

static int category;
static int item;
static int in_items;
static int waiting_for_button;
static int release_frames;
static int weapon_mark = -1;
static int key_in_use;
static int choosing_disc;
static const char* disc_error;
static int booted_here;
static unsigned int cursor_timer;

static SPRT_16 glyphs[2][GLYPH_MAX];
static DR_MODE font_modes[2];
static DR_MODE cursor_modes[2];
static TILE dividers[2];
static int glyph_count;

static int get_setting(int setting)
{
    switch (setting) {
    case SETTING_MOVIES:
        return mmx4_pc_movies != 0;
    case SETTING_BOSS_INTROS:
        return !mmx4_pc_skip_boss_intro;
    case SETTING_SKIP_DIALOGUE:
        return mmx4_pc_skip_dialogue != 0;
    case SETTING_FAST_LOADING:
        return !mmx4_pc_canonical_load;
    case SETTING_FAST_PAUSE:
        return mmx4_pc_pause_fade_speed != PAUSE_FADE_RETAIL;
    case SETTING_INSTANT_HEAL:
        return mmx4_pc_instant_heal != 0;
    case SETTING_ALWAYS_EXIT:
        return mmx4_pc_always_exit != 0;
    case SETTING_HEAT_HAZE:
        return mmx4_pc_saturn_heat != 0;
    case SETTING_DOUBLE_TAP_DASH:
        return !mmx4_pc_no_double_tap_dash;
    case SETTING_FAST_TELEPORT:
        return mmx4_pc_fast_teleport != 0;
    case SETTING_STEREO:
        return D_80171EA9 != 0;
    case SETTING_STAGE_MUSIC:
        return !mmx4_pc_no_music;
    case SETTING_SATURN_MUSIC:
        return mmx4_pc_saturn_music_used();
    case SETTING_HOVER:
        return !mmx4_pc_no_hover;
    case SETTING_HIT_LAG:
        return !mmx4_pc_no_hit_lag;
    }
    return 0;
}

void mmx4_pc_options_set(int setting, int on)
{
    switch (setting) {
    case SETTING_MOVIES:
        mmx4_pc_movies = on;
        break;
    case SETTING_BOSS_INTROS:
        mmx4_pc_skip_boss_intro = !on;
        break;
    case SETTING_SKIP_DIALOGUE:
        mmx4_pc_skip_dialogue = on;
        break;
    case SETTING_FAST_LOADING:
        mmx4_pc_canonical_load = !on;
        break;
    case SETTING_FAST_PAUSE:
        mmx4_pc_pause_fade_speed = on ? PAUSE_FADE_FAST : PAUSE_FADE_RETAIL;
        break;
    case SETTING_INSTANT_HEAL:
        mmx4_pc_instant_heal = on;
        break;
    case SETTING_ALWAYS_EXIT:
        mmx4_pc_always_exit = on;
        break;
    case SETTING_HEAT_HAZE:
        mmx4_pc_saturn_heat = on;
        break;
    case SETTING_DOUBLE_TAP_DASH:
        mmx4_pc_no_double_tap_dash = !on;
        break;
    case SETTING_FAST_TELEPORT:
        mmx4_pc_fast_teleport = on;
        break;
    case SETTING_STEREO:
        D_80171EA9 = on;
        func_800153D4(on);
        break;
    case SETTING_STAGE_MUSIC:
        mmx4_pc_no_music = !on;
        break;
    case SETTING_SATURN_MUSIC:
        mmx4_pc_saturn_music_use(on);
        break;
    case SETTING_HOVER:
        mmx4_pc_no_hover = !on;
        break;
    case SETTING_HIT_LAG:
        mmx4_pc_no_hit_lag = !on;
        break;
    }
}

static const char* options_path(void)
{
    const char* path = getenv("MMX4_OPTIONS_FILE");

    if (path != NULL && *path != '\0')
        return path;
    // Scripted runs do not depend on the player's settings.
    return getenv("MMX4_MAX_FRAMES") == NULL ? "options.ini" : NULL;
}

// "weapons = 2 1 3 4 5 6 7 8": the weapon in each slot.
static void load_weapons(const char* text)
{
    int order[8];
    int seen = 0;
    int i;

    if (sscanf(text, "%d %d %d %d %d %d %d %d", &order[0], &order[1], &order[2], &order[3],
            &order[4], &order[5], &order[6], &order[7])
        != 8)
        return;
    for (i = 0; i < 8; i++) {
        if (order[i] >= 1 && order[i] <= 8)
            seen |= 1 << (order[i] - 1);
    }
    if (seen != 0xFF)
        return;
    for (i = 0; i < 8; i++)
        mmx4_pc_weapon_slots[i] = order[i];
    have_saved_weapons = 1;
}

int mmx4_pc_options_saturn_disc(const char* path)
{
    if (path == NULL)
        return saturn_disc[0] == '\0' ? 0 : mmx4_pc_saturn_music_open(saturn_disc);
    if (strlen(path) >= sizeof(saturn_disc) || mmx4_pc_saturn_music_open(path) != 0)
        return -1;
    strcpy(saturn_disc, path);
    return 0;
}

void mmx4_pc_options_load(void)
{
    const char* path = options_path();
    char line[sizeof(saturn_disc) + 32];
    char key[32];
    FILE* file;
    int length;
    int value;
    int i;

    file = path == NULL ? NULL : fopen(path, "r");
    if (file == NULL)
        return;
    while (fgets(line, sizeof(line), file) != NULL) {
        length = 0;
        if (sscanf(line, " %31[a-z_] = %n", key, &length) != 1 || length == 0)
            continue;
        if (strcmp(key, "weapons") == 0) {
            load_weapons(line + length);
            continue;
        }
        if (strcmp(key, "saturn_disc") == 0) {
            line[strcspn(line, "\r\n")] = '\0';
            snprintf(saturn_disc, sizeof(saturn_disc), "%s", line + length);
            continue;
        }
        for (i = 0; i < SETTING_COUNT; i++) {
            if (strcmp(key, settings[i].key) != 0 || sscanf(line + length, "%d", &value) != 1)
                continue;
            saved[i] = value != 0;
            // The sound library is not running yet.
            if (i == SETTING_STEREO)
                stereo_pending = 1;
            else
                mmx4_pc_options_set(i, saved[i]);
        }
    }
    fclose(file);
}

static void save_options(void)
{
    const char* path = options_path();
    FILE* file;
    int i;

    if (path == NULL)
        return;
    file = fopen(path, "w");
    if (file == NULL) {
        fprintf(stderr, "MMX4 PC: unable to write %s\n", path);
        return;
    }
    for (i = 0; i < SETTING_COUNT; i++) {
        if (saved[i] >= 0)
            fprintf(file, "%s = %d\n", settings[i].key, saved[i]);
    }
    if (saturn_disc[0] != '\0')
        fprintf(file, "saturn_disc = %s\n", saturn_disc);
    if (have_saved_weapons) {
        fprintf(file, "weapons =");
        for (i = 0; i < 8; i++)
            fprintf(file, " %d", mmx4_pc_weapon_slots[i]);
        fprintf(file, "\n");
    }
    if (fclose(file) != 0)
        fprintf(stderr, "MMX4 PC: unable to write %s\n", path);
}

static void play(int sound)
{
    func_8001540C(0, sound, NULL);
}

void mmx4_pc_options_toggle_hover(void)
{
    if (waiting_for_button)
        return;
    saved[SETTING_HOVER] = !get_setting(SETTING_HOVER);
    mmx4_pc_options_set(SETTING_HOVER, saved[SETTING_HOVER]);
    save_options();
    // There is no on-screen marker, so on and off sound different.
    play(saved[SETTING_HOVER] ? SOUND_CONFIRM : SOUND_MOVE);
}

static void add_glyph(int x, int y, int u, int v, int clut)
{
    SPRT_16* sprite;

    if (glyph_count >= GLYPH_MAX)
        return;
    sprite = &glyphs[SP_DRAW_BUFFER][glyph_count++];
    setSprt16(sprite);
    setShadeTex(sprite, 1);
    setSemiTrans(sprite, 0);
    setXY0(sprite, x, y);
    setUV0(sprite, u, v);
    sprite->clut = clut;
    addPrim(&cur_draw_info->ordering_table.mid, sprite);
}

static void draw_tile(int x, int y, int tile, int clut)
{
    add_glyph(x, y, (tile & 0xF) * 16, tile & 0xF0, clut);
}

static int font_tile(int c, int base)
{
    if (c >= '0' && c <= '9')
        return base + c - '0';
    if (c >= 'A' && c <= 'Z')
        return base + 10 + c - 'A';
    switch (c) {
    case '-':
        return 0xB4;
    case ',':
        return 0xB5;
    case '.':
        return 0xB6;
    case '\'':
        return 0x8B;
    case '/':
        return TILE_SLASH;
    }
    return -1;
}

static void draw_text(int x, int y, const char* text, int base, int advance, int clut)
{
    for (; *text != '\0'; text++, x += advance) {
        int tile = font_tile(*text, base);

        if (tile >= 0)
            draw_tile(*text == ',' ? x - 7 : x, y, tile, clut); // the comma sits at the right of its cell
    }
}

static void draw_small(int x, int y, const char* text, int clut)
{
    draw_text(x, y, text, TILE_SMALL, 8, clut);
}

static int item_count(int which)
{
    switch (which) {
    case CATEGORY_SOUND:
        return categories[which].count + 1;
    case CATEGORY_CONTROLS:
        return COUNT(controls);
    case CATEGORY_WEAPONS:
        return 1 + COUNT(weapon_names);
    }
    return categories[which].count;
}

static int is_disc_row(int row)
{
    return category == CATEGORY_SOUND && row == categories[category].count;
}

static int control_binding(int control)
{
    int bit;

    for (bit = 0; !((controls[control].action >> bit) & 1); bit++)
        ;
    return bit;
}

static int control_action(int control)
{
    u16 button = D_800EE430[control_binding(control)];
    int action;

    for (action = 0; action < PC_ACTION_PAD_COUNT - 1 && mmx4_pc_keymap_mask(action) != button; action++)
        ;
    return action;
}

static int capture_action(int row)
{
    return category == CATEGORY_WEAPONS ? PC_ACTION_WEAPON_0 + row : control_action(row);
}

static int item_y(int row)
{
    return LIST_Y + row * (category == CATEGORY_CONTROLS ? CONTROL_LINE_H : LINE_H);
}

static void draw_pad_label(int y, const char* label, int clut)
{
    static const char* const buttons[] = { "L1", "L2", "R1", "R2", "B", "A", "Y", "X" };
    int i;

    for (i = 0; i < COUNT(buttons); i++) {
        if (strcmp(label, buttons[i]) == 0) {
            draw_tile(PAD_X, y, TILE_L1 + i, TILE_L1 + i < TILE_CIRCLE ? CLUT_NORMAL : CLUT_BUTTON);
            return;
        }
    }
    draw_small(PAD_X, y, label, clut);
}

static void draw_binding(int row, int clut)
{
    char key[7];
    char pad[4];

    if (waiting_for_button && row == item) {
        draw_small(KEY_X, item_y(row), "PRESS", CLUT_SELECTED);
        return;
    }
    mmx4_pc_keymap_label(capture_action(row), 0, key, sizeof(key));
    mmx4_pc_keymap_label(capture_action(row), 1, pad, sizeof(pad));
    draw_small(KEY_X, item_y(row), key, clut);
    draw_pad_label(item_y(row), pad, clut);
}

static void draw_item(int row, int clut)
{
    int y = item_y(row);
    int setting;
    const char* value;

    if (is_disc_row(row)) {
        value = saturn_disc[0] == '\0' ? "NONE" : mmx4_pc_saturn_music_has_disc() ? "SET"
                                                                                  : "MISSING";
        draw_small(ITEM_X, y, "SATURN DISC", clut);
        draw_small(VALUE_X, y, value, clut);
        return;
    }
    switch (category) {
    case CATEGORY_CONTROLS:
        draw_small(ITEM_X, y, controls[row].label, clut);
        draw_binding(row, clut);
        break;
    case CATEGORY_WEAPONS:
        if (row == weapon_mark)
            clut = CLUT_TITLE;
        draw_small(ITEM_X, y, row == 0 ? "X-BUSTER" : weapon_names[mmx4_pc_weapon_slots[row - 1] - 1], clut);
        draw_binding(row, clut);
        break;
    default:
        setting = categories[category].first + row;
        if (setting == SETTING_STEREO)
            value = get_setting(setting) ? "STEREO" : "MONO";
        else if (setting == SETTING_SATURN_MUSIC)
            value = get_setting(setting) ? "SATURN" : "PSX";
        else
            value = get_setting(setting) ? "ON" : "OFF";
        draw_small(ITEM_X, y, settings[setting].label, clut);
        draw_small(VALUE_X, y, value, clut);
        break;
    }
}

static const char* help_text(void)
{
    if (!in_items)
        return categories[category].help;
    if (waiting_for_button)
        return key_in_use ? "ALREADY IN USE. PRESS ANOTHER ONE." : "PRESS A KEY OR BUTTON. START CANCELS.";
    if (choosing_disc)
        return "CHOOSE A FILE. START CANCELS.";
    if (is_disc_row(item))
        return disc_error != NULL ? disc_error : "CHOOSE THE DISC IMAGE FOR THE MUSIC.";
    if (category == CATEGORY_SOUND && SETTING_STEREO + item == SETTING_SATURN_MUSIC && !mmx4_pc_saturn_music_has_disc())
        return "SET A SATURN DISC BELOW FIRST.";
    switch (category) {
    case CATEGORY_CONTROLS:
        return controls[item].help;
    case CATEGORY_WEAPONS:
        if (weapon_mark >= 0)
            return "CHOOSE THE WEAPON TO SWAP WITH.";
        return item == 0 ? "CONFIRM SETS THE KEY." : "CONFIRM SETS THE KEY. SQUARE MOVES.";
    }
    return settings[categories[category].first + item].help;
}

// Primitives added later are drawn first, so this goes from front to back.
static void draw_menu(void)
{
    static const u8 cursor_frames[] = { 1, 2, 0 };
    int buffer = SP_DRAW_BUFFER;
    void* table = &cur_draw_info->ordering_table.mid;
    TILE* divider = &dividers[buffer];
    int count = item_count(category);
    int frame = cursor_frames[cursor_timer++ / 8 % COUNT(cursor_frames)];
    int i;

    glyph_count = 0;
    if (in_items)
        add_glyph(ITEM_CURSOR_X, item_y(item), frame * 16, CURSOR_V, CLUT_CURSOR);
    else
        add_glyph(CATEGORY_CURSOR_X, LIST_Y + category * LINE_H, frame * 16, CURSOR_V, CLUT_CURSOR);
    SetDrawMode(&cursor_modes[buffer], 0, 0, CURSOR_TPAGE, NULL);
    addPrim(table, &cursor_modes[buffer]);

    draw_text(TITLE_X, TITLE_Y, "OPTION", TILE_LARGE, 16, CLUT_TITLE);
    for (i = 0; i < CATEGORY_COUNT; i++)
        draw_small(CATEGORY_X, LIST_Y + i * LINE_H, categories[i].label, i == category ? CLUT_SELECTED : CLUT_NORMAL);
    for (i = 0; i < count; i++)
        draw_item(i, in_items && i == item ? CLUT_SELECTED : CLUT_NORMAL);
    if (category == CATEGORY_CONTROLS || category == CATEGORY_WEAPONS) {
        draw_small(KEY_X, LIST_Y - LINE_H, "KEY", CLUT_TITLE);
        draw_small(PAD_X, LIST_Y - LINE_H, "PAD", CLUT_TITLE);
    }
    draw_small(HELP_X, HELP_Y, help_text(), CLUT_NORMAL);
    SetDrawMode(&font_modes[buffer], 0, 0, FONT_TPAGE, NULL);
    addPrim(table, &font_modes[buffer]);

    setTile(divider);
    setXY0(divider, DIVIDER_X, LIST_Y);
    setWH(divider, 1, CONTROL_LINE_H * COUNT(controls));
    setRGB0(divider, 0x60, 0x90, 0xD0);
    addPrim(table, divider);
    func_80016124();
}

static void swap_weapons(void)
{
    u8 held;

    if (item == 0)
        return;
    if (weapon_mark < 0) {
        weapon_mark = item;
        return;
    }
    held = mmx4_pc_weapon_slots[weapon_mark - 1];
    mmx4_pc_weapon_slots[weapon_mark - 1] = mmx4_pc_weapon_slots[item - 1];
    mmx4_pc_weapon_slots[item - 1] = held;
    weapon_mark = -1;
    have_saved_weapons = 1;
}

static void bind_button(u16 button)
{
    int binding = control_binding(item);
    u16 old = D_800EE430[binding];
    int i;

    D_800EE430[binding] = button;
    for (i = 0; D_800EE430[i] != 0; i++) {
        if (i != binding && D_800EE430[i] == button)
            D_800EE430[i] = old;
    }
}

static void start_capture(void)
{
    play(SOUND_CONFIRM);
    waiting_for_button = 1;
    key_in_use = 0;
    mmx4_pc_keymap_capture_begin();
}

static void update_capture(u16 pressed)
{
    int owner;
    int result = mmx4_pc_keymap_capture(capture_action(item), &owner);

    if (pressed & PADstart) {
        waiting_for_button = 0;
    } else if (result == PC_CAPTURE_IN_USE) {
        key_in_use = 1;
    } else if (result != PC_CAPTURE_WAITING) {
        if (result == PC_CAPTURE_BUTTON)
            bind_button(mmx4_pc_keymap_mask(owner));
        play(SOUND_CONFIRM);
        waiting_for_button = 0;
        release_frames = 4;
    }
}

static void update_disc(u16 pressed)
{
    char path[sizeof(saturn_disc)];
    int result = mmx4_pc_file_dialog_result(path, sizeof(path));

    if (result == PC_FILE_DIALOG_REQUESTED || result == PC_FILE_DIALOG_OPEN) {
        if (pressed & PADstart)
            choosing_disc = 0;
        return;
    }
    choosing_disc = 0;
    release_frames = 4;
    if (result == PC_FILE_DIALOG_FAILED) {
        disc_error = "UNABLE TO OPEN THE FILE PICKER.";
    } else if (result == PC_FILE_DIALOG_CHOSEN) {
        if (mmx4_pc_options_saturn_disc(path) != 0) {
            disc_error = "NO MMX4 SATURN MUSIC ON THAT DISC.";
            return;
        }
        play(SOUND_CONFIRM);
        saved[SETTING_SATURN_MUSIC] = 1;
        mmx4_pc_options_set(SETTING_SATURN_MUSIC, 1);
    }
}

static void update_items(u16 pressed)
{
    int count = item_count(category);
    int setting;

    if (pressed & (PAD_BACK | PADLleft)) {
        play(SOUND_MOVE);
        if (weapon_mark >= 0)
            weapon_mark = -1;
        else
            in_items = 0;
        return;
    }
    if (pressed & (PADLup | PADLdown)) {
        play(SOUND_MOVE);
        item = (item + count + (pressed & PADLup ? -1 : 1)) % count;
        disc_error = NULL;
        return;
    }
    if (is_disc_row(item)) {
        if (pressed & (PAD_CONFIRM | PADLright)) {
            play(SOUND_CONFIRM);
            choosing_disc = 1;
            disc_error = NULL;
            mmx4_pc_file_dialog_request();
        }
        return;
    }
    switch (category) {
    case CATEGORY_CONTROLS:
        if (pressed & PAD_CONFIRM)
            start_capture();
        break;
    case CATEGORY_WEAPONS:
        if (mmx4_pc_action_pressed(PC_ACTION_WEAPON_ARRANGE, pressed) || (weapon_mark >= 0 && (pressed & PAD_CONFIRM))) {
            play(SOUND_CONFIRM);
            swap_weapons();
        } else if (pressed & PAD_CONFIRM) {
            start_capture();
        }
        break;
    default:
        if (pressed & (PAD_CONFIRM | PADLright)) {
            setting = categories[category].first + item;
            play(SOUND_MOVE);
            if (setting == SETTING_SATURN_MUSIC && !mmx4_pc_saturn_music_has_disc())
                return;
            saved[setting] = !get_setting(setting);
            mmx4_pc_options_set(setting, saved[setting]);
        }
        break;
    }
}

static int update_menu(void)
{
    u16 pressed = controller_input.pressed;

    // The new key may be a menu button too, so wait for its release to reach the pad.
    if (release_frames > 0) {
        release_frames = mmx4_pc_keymap_capture_held() ? 4 : release_frames - 1;
        return 0;
    }
    if (waiting_for_button) {
        update_capture(pressed);
        return 0;
    }
    if (choosing_disc) {
        update_disc(pressed);
        return 0;
    }
    if (pressed & PADstart) {
        play(SOUND_CONFIRM);
        return 1;
    }
    if (in_items) {
        update_items(pressed);
        return 0;
    }
    if (pressed & PAD_BACK) {
        play(SOUND_CONFIRM);
        return 1;
    }
    if (pressed & (PADLup | PADLdown)) {
        play(SOUND_MOVE);
        category = (category + CATEGORY_COUNT + (pressed & PADLup ? -1 : 1)) % CATEGORY_COUNT;
        item = 0;
        return 0;
    }
    if (category == CATEGORY_EXIT) {
        if (pressed & PAD_CONFIRM) {
            play(SOUND_CONFIRM);
            return 1;
        }
    } else if (pressed & (PAD_CONFIRM | PADLright)) {
        play(SOUND_CONFIRM);
        in_items = 1;
    }
    return 0;
}

static void open_menu(void)
{
    category = 0;
    item = 0;
    in_items = 0;
    waiting_for_button = 0;
    release_frames = 0;
    choosing_disc = 0;
    disc_error = NULL;
    weapon_mark = -1;
    func_8001E980(0);
    func_800129A4(FADE_SPEED);
}

static int run_menu(u8* state)
{
    switch (*state) {
    case 0:
        open_menu();
        (*state)++;
        return 0;
    case 1:
        if (main_bss_state.transition.active == 0 && update_menu()) {
            save_options();
            mmx4_pc_keymap_save();
            func_800129F0(FADE_SPEED);
            (*state)++;
        }
        break;
    case 2:
        if (main_bss_state.transition.active == 0) {
            *state = 0;
            return 1;
        }
        break;
    }
    draw_menu();
    return 0;
}

int mmx4_pc_options_menu_title(void)
{
    static u8 state;
    int i;

    if (!mmx4_pc_options_enabled)
        return 0;
    if (stereo_pending) {
        stereo_pending = 0;
        mmx4_pc_options_set(SETTING_STEREO, saved[SETTING_STEREO]);
    }
    if (mmx4_pc_options_boot) {
        mmx4_pc_options_boot = 0;
        booted_here = 1;
        game_info.unk0 = 8;
        game_info.mode = 0;
    }
    if (game_info.unk0 != 8)
        return 0;
    if (state == 0) {
        reset_objects();
        for (i = 0; i < 3; i++)
            background_objects[i].unk3 = 0;
    }
    if (!run_menu(&state))
        return 1;

    // --options skipped the loading of the title art, so start from there.
    if (!booted_here)
        func_8001E980(1);
    background_objects[2].x_pos.i.hi = 0;
    for (i = 0; i < 3; i++)
        background_objects[i].unk4C = 1;
    background_objects[1].unk3 = 1;
    background_objects[2].unk3 = 1;
    game_info.unk0 = booted_here ? 1 : 6;
    game_info.mode = 0;
    game_info.unk2 = 0;
    game_info.unk3 = 0;
    booted_here = 0;
    return 1;
}

int mmx4_pc_options_menu_pause(struct BarObj* bar)
{
    static u8 state;

    if (!mmx4_pc_options_enabled)
        return 0;
    if (run_menu(&state))
        bar->unk6++;
    return 1;
}

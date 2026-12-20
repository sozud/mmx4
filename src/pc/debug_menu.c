#include "common.h"
#include "main/102FC.h"
#include "main/144A4.h"
#include "main/165A0.h"
#include "main/2824.h"
#include "main/323C.h"
#include "main/55C4.h"
#include "main/CB184.h"
#include "main/game_info.h"
#include "main/objects.h"
#include "main/player_weapon.h"
#include <stdlib.h>
#include <string.h>

#define MENU_PRIMS 0x3000
#define GLYPH_W 5
#define GLYPH_H 7
#define ADVANCE 6
#define LINE_H 9
#define LEFT 16
#define VALUE_X 100

enum {
    ROW_STAGE,
    ROW_AREA,
    ROW_CHECKPOINT,
    ROW_CHARACTER,
    ROW_ARMOR,
    ROW_STORY,
    ROW_BOSSES,
    ROW_HEARTS,
    ROW_TANKS,
    ROW_PARTS,
    ROW_ARM,
    ROW_LIVES,
    ROW_BOSS_HP,
    ROW_WARP,
    ROW_COUNT
};

struct DebugTarget {
    u8 stage;
    u8 substage;
    u8 checkpoint;
    u8 character;
    u8 armor;
    u8 story;
    u8 bosses;
    u8 hearts;
    u8 tanks;
    u8 parts;
    u8 arm;
    u8 lives;
};

static const u8 glyphs[0x40][GLYPH_H] = {
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x04, 0x04, 0x04, 0x04, 0x04, 0x00, 0x04 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x0A, 0x0A, 0x1F, 0x0A, 0x1F, 0x0A, 0x0A },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x02, 0x04, 0x08, 0x08, 0x08, 0x04, 0x02 },
    { 0x08, 0x04, 0x02, 0x02, 0x02, 0x04, 0x08 },
    { 0x00, 0x15, 0x0E, 0x1F, 0x0E, 0x15, 0x00 },
    { 0x00, 0x04, 0x04, 0x1F, 0x04, 0x04, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C },
    { 0x00, 0x01, 0x02, 0x04, 0x08, 0x10, 0x00 },
    { 0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E },
    { 0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E },
    { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F },
    { 0x1F, 0x02, 0x04, 0x02, 0x01, 0x11, 0x0E },
    { 0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02 },
    { 0x1F, 0x10, 0x1E, 0x01, 0x01, 0x11, 0x0E },
    { 0x06, 0x08, 0x10, 0x1E, 0x11, 0x11, 0x0E },
    { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08 },
    { 0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E },
    { 0x0E, 0x11, 0x11, 0x0F, 0x01, 0x02, 0x0C },
    { 0x00, 0x0C, 0x0C, 0x00, 0x0C, 0x0C, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x02, 0x04, 0x08, 0x10, 0x08, 0x04, 0x02 },
    { 0x00, 0x00, 0x1F, 0x00, 0x1F, 0x00, 0x00 },
    { 0x08, 0x04, 0x02, 0x01, 0x02, 0x04, 0x08 },
    { 0x0E, 0x11, 0x01, 0x02, 0x04, 0x00, 0x04 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 },
    { 0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E },
    { 0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E },
    { 0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E },
    { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F },
    { 0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10 },
    { 0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F },
    { 0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11 },
    { 0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E },
    { 0x07, 0x02, 0x02, 0x02, 0x02, 0x12, 0x0C },
    { 0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11 },
    { 0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F },
    { 0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11 },
    { 0x11, 0x11, 0x19, 0x15, 0x13, 0x11, 0x11 },
    { 0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E },
    { 0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10 },
    { 0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D },
    { 0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11 },
    { 0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E },
    { 0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04 },
    { 0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E },
    { 0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04 },
    { 0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A },
    { 0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11 },
    { 0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04 },
    { 0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F },
    { 0x0E, 0x08, 0x08, 0x08, 0x08, 0x08, 0x0E },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x0E, 0x02, 0x02, 0x02, 0x02, 0x02, 0x0E },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
    { 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00 },
};

static const char* const stage_names[13] = {
    "INTRO",
    "WEB SPIDER",
    "FROST WALRUS",
    "SPLIT MUSHROOM",
    "MAGMA DRAGOON",
    "JET STINGRAY",
    "CYBER PEACOCK",
    "STORM OWL",
    "SLASH BEAST",
    "MEMORIAL HALL",
    "SPACE PORT",
    "FINAL WEAPON 1",
    "FINAL WEAPON 2",
};

static const u8 checkpoint_counts[13][2] = {
    { 3, 3 },
    { 5, 6 },
    { 5, 4 },
    { 4, 4 },
    { 2, 4 },
    { 1, 2 },
    { 6, 2 },
    { 3, 4 },
    { 3, 4 },
    { 1, 0 },
    { 3, 0 },
    { 2, 3 },
    { 19, 2 },
};

static const char* const boss_labels[8] = {
    "WEB",
    "FRS",
    "MSH",
    "MAG",
    "JET",
    "CYB",
    "OWL",
    "BST",
};
static const char* const tank_labels[4] = { "SUB1", "SUB2", "WPN", "EX" };
static const char* const part_labels[4] = { "HEAD", "BODY", "ARMS", "LEGS" };
static const char* const story_names[11] = {
    "NEW GAME",
    "",
    "INTRO CLEARED",
    "BOSS SELECT",
    "MEMORIAL HALL CLEARED",
    "",
    "",
    "SPACE PORT CLEARED",
    "",
    "",
    "FINAL WEAPON 1 CLEARED",
};
static const char* const arm_names[3] = { "NORMAL", "STOCK", "PLASMA" };

extern u8 player_weapon_bits[12];

static TILE tiles[2][MENU_PRIMS];
static DR_MODE draw_modes[2];
static int tile_count;
static int menu_open;
static int menu_row;
static int menu_column;
static int allowed = -1;
static int warp_pending;
static int sigma_skip;
static int boss_hp_done;
static unsigned long last_engine_frame;
static int sigma_arena_pending;
static u8 warp_checkpoint;
static struct DebugTarget target;

static int menu_allowed(void)
{
    if (allowed < 0)
        allowed = mmx4_pc_replay_path == NULL && getenv("MMX4_ORACLE_SCENE") == NULL;
    return allowed;
}

static int popcount8(u8 value)
{
    int count = 0;

    while (value != 0) {
        count += value & 1;
        value >>= 1;
    }
    return count;
}

static void add_tile(s16 x, s16 y, s16 w, s16 h, u8 r, u8 g, u8 b, int semi)
{
    TILE* tile;

    if (tile_count >= MENU_PRIMS)
        return;
    tile = &tiles[SP_DRAW_BUFFER][tile_count++];
    setTile(tile);
    setXY0(tile, x, y);
    setWH(tile, w, h);
    setRGB0(tile, r, g, b);
    setSemiTrans(tile, semi);
    addPrim(&cur_draw_info->ordering_table.start, tile);
}

static int draw_text(int x, int y, const char* text, u8 r, u8 g, u8 b)
{
    int row;

    for (; *text != '\0'; text++, x += ADVANCE) {
        int c = (unsigned char)*text;
        const u8* glyph;

        if (c >= 'a' && c <= 'z')
            c -= 'a' - 'A';
        if (c < 0x20 || c >= 0x60)
            continue;
        glyph = glyphs[c - 0x20];
        for (row = 0; row < GLYPH_H; row++) {
            int bit = GLYPH_W - 1;

            while (bit >= 0) {
                int start;

                if (!((glyph[row] >> bit) & 1)) {
                    bit--;
                    continue;
                }
                start = bit;
                while (bit >= 0 && ((glyph[row] >> bit) & 1))
                    bit--;
                add_tile(x + GLYPH_W - 1 - start, y + row, start - bit, 1, r, g, b, 0);
            }
        }
    }
    return x;
}

static void draw_number(char* out, int value, int digits)
{
    out[digits] = '\0';
    while (digits-- > 0) {
        out[digits] = '0' + value % 10;
        value /= 10;
    }
}

static int area_count(void)
{
    return checkpoint_counts[target.stage][1] != 0 ? 2 : 1;
}

static int is_sigma_final(void)
{
    return target.stage == 12 && target.substage == 1 && target.checkpoint == 1;
}

static void clamp_target(void)
{
    if (target.substage >= area_count())
        target.substage = 0;
    if (target.checkpoint >= checkpoint_counts[target.stage][target.substage])
        target.checkpoint = 0;
}

static void load_target(void)
{
    target.stage = engine_obj.stage <= 12 ? engine_obj.stage : 0;
    target.substage = engine_obj.substage & 1;
    target.checkpoint = engine_obj.checkpoint;
    target.character = engine_obj.cur_character != 0;
    target.armor = engine_obj.unk37 != 0;
    target.story = engine_obj.unk5F;
    target.bosses = engine_obj.palette_flags;
    target.hearts = engine_obj.collected_upgrades & 0xFF;
    target.tanks = (engine_obj.collected_upgrades >> 12) & 0xF;
    target.parts = engine_obj.armor_parts & 0xF;
    target.arm = engine_obj.arm_type <= 2 ? engine_obj.arm_type : 0;
    target.lives = engine_obj.player_lives > 0 ? engine_obj.player_lives : 2;
    clamp_target();
}

static void step_value(int delta)
{
    switch (menu_row) {
    case ROW_STAGE:
        target.stage = (target.stage + 13 + delta) % 13;
        clamp_target();
        break;
    case ROW_AREA:
        target.substage = (target.substage + area_count() + delta) % area_count();
        clamp_target();
        break;
    case ROW_CHECKPOINT: {
        int count = checkpoint_counts[target.stage][target.substage];
        target.checkpoint = (target.checkpoint + count + delta) % count;
        break;
    }
    case ROW_CHARACTER:
        target.character ^= 1;
        break;
    case ROW_ARMOR:
        target.armor ^= 1;
        break;
    case ROW_STORY:
        target.story = (target.story + 11 + delta) % 11;
        break;
    case ROW_BOSSES:
    case ROW_HEARTS:
        menu_column = (menu_column + 8 + delta) % 8;
        break;
    case ROW_TANKS:
    case ROW_PARTS:
        menu_column = (menu_column + 4 + delta) % 4;
        break;
    case ROW_ARM:
        target.arm = (target.arm + 3 + delta) % 3;
        break;
    case ROW_LIVES:
        target.lives = (target.lives + 10 + delta) % 10;
        break;
    }
}

static struct MainObj* current_boss(void)
{
    if (engine_obj.state != 6 || !engine_obj.enable_boss || engine_obj.boss_ptr == NULL || !engine_obj.boss_ptr->active)
        return NULL;
    return engine_obj.boss_ptr;
}

int mmx4_pc_boss_hp_one(void)
{
    struct MainObj* boss = current_boss();

    if (boss == NULL)
        return 0;
    boss->hp = 1;
    return 1;
}

static void toggle_value(void)
{
    switch (menu_row) {
    case ROW_BOSS_HP:
        boss_hp_done = mmx4_pc_boss_hp_one();
        break;
    case ROW_BOSSES:
        target.bosses ^= 1 << menu_column;
        break;
    case ROW_HEARTS:
        target.hearts ^= 1 << menu_column;
        break;
    case ROW_TANKS:
        target.tanks ^= 1 << menu_column;
        break;
    case ROW_PARTS:
        target.parts ^= 1 << menu_column;
        break;
    }
}

static void toggle_all(void)
{
    switch (menu_row) {
    case ROW_BOSSES:
        target.bosses = target.bosses == 0xFF ? 0 : 0xFF;
        break;
    case ROW_HEARTS:
        target.hearts = target.hearts == 0xFF ? 0 : 0xFF;
        break;
    case ROW_TANKS:
        target.tanks = target.tanks == 0xF ? 0 : 0xF;
        break;
    case ROW_PARTS:
        target.parts = target.parts == 0xF ? 0 : 0xF;
        break;
    }
}

static void draw_bits(int y, const char* const* labels, int count, u8 bits, int selected)
{
    int x = VALUE_X;
    int i;

    for (i = 0; i < count; i++) {
        int on = (bits >> i) & 1;
        int cursor = selected && i == menu_column;
        u8 r = cursor ? 0xFF : (on ? 0xF0 : 0x50);
        u8 g = cursor ? 0xE0 : (on ? 0xF0 : 0x50);
        u8 b = cursor ? 0x40 : (on ? 0xF0 : 0x50);
        int end = draw_text(x, y, labels[i], r, g, b);

        if (cursor)
            add_tile(x, y + GLYPH_H + 1, end - x - 1, 1, r, g, b, 0);
        x = end + ADVANCE;
    }
}

static void draw_menu(void)
{
    static const char* const row_names[ROW_COUNT] = {
        "STAGE",
        "AREA",
        "CHECKPOINT",
        "CHARACTER",
        "ARMOR",
        "STORY",
        "BOSSES",
        "HEART TANKS",
        "TANKS",
        "ARMOR PARTS",
        "ARM CHARGE",
        "LIVES",
        "BOSS HP TO 1",
        "WARP",
    };
    char buffer[48];
    int row;
    int y;

    tile_count = 0;
    draw_text(LEFT, 12, "DEBUG MENU", 0x60, 0xC0, 0xFF);
    for (row = 0; row < ROW_COUNT; row++) {
        int selected = row == menu_row;
        u8 shade = selected ? 0xFF : 0xA0;

        y = 30 + row * LINE_H + (row == ROW_WARP ? 6 : 0);
        if (selected)
            draw_text(LEFT - 10, y, ">", 0xFF, 0xE0, 0x40);
        draw_text(LEFT, y, row_names[row], shade, shade, selected ? 0x40 : shade);
        buffer[0] = '\0';
        switch (row) {
        case ROW_STAGE:
            draw_number(buffer, target.stage, 2);
            strcat(buffer, " ");
            strcat(buffer, stage_names[target.stage]);
            break;
        case ROW_AREA:
            draw_number(buffer, target.substage, 1);
            if (area_count() == 1)
                strcat(buffer, " (ONLY)");
            break;
        case ROW_CHECKPOINT:
            draw_number(buffer, target.checkpoint, 2);
            strcat(buffer, " OF ");
            draw_number(buffer + strlen(buffer), checkpoint_counts[target.stage][target.substage], 2);
            if (target.stage == 12 && target.substage == 0 && target.checkpoint >= 2 && target.checkpoint <= 9)
                strcat(buffer, "  BOSS REFIGHT");
            if (is_sigma_final())
                strcat(buffer, "  SIGMA FINAL FORM");
            break;
        case ROW_CHARACTER:
            strcpy(buffer, target.character ? "ZERO" : "X");
            break;
        case ROW_ARMOR:
            strcpy(buffer, !target.armor ? "NORMAL" : (target.character ? "BLACK ZERO" : "ULTIMATE"));
            break;
        case ROW_STORY:
            draw_number(buffer, target.story, 2);
            if (target.story < 11 && story_names[target.story][0] != '\0') {
                strcat(buffer, " ");
                strcat(buffer, story_names[target.story]);
            }
            break;
        case ROW_BOSSES:
            draw_bits(y, boss_labels, 8, target.bosses, selected);
            break;
        case ROW_HEARTS:
            draw_bits(y, boss_labels, 8, target.hearts, selected);
            break;
        case ROW_TANKS:
            draw_bits(y, tank_labels, 4, target.tanks, selected);
            break;
        case ROW_PARTS:
            draw_bits(y, part_labels, 4, target.parts, selected);
            break;
        case ROW_ARM:
            strcpy(buffer, arm_names[target.arm]);
            break;
        case ROW_LIVES:
            draw_number(buffer, target.lives, 1);
            break;
        case ROW_BOSS_HP:
            strcpy(buffer, current_boss() == NULL ? "NO BOSS" : (boss_hp_done ? "DONE" : "PRESS CROSS"));
            break;
        }
        if (buffer[0] != '\0')
            draw_text(VALUE_X, y, buffer, shade, shade, shade);
    }
    y = 30 + ROW_COUNT * LINE_H + 16;
    draw_text(LEFT, y, "UP/DOWN ROW  LEFT/RIGHT CHANGE", 0x80, 0x80, 0x80);
    draw_text(LEFT, y + LINE_H, "CROSS TOGGLE/ACTION  SQUARE ALL", 0x80, 0x80, 0x80);
    draw_text(LEFT, y + LINE_H * 2, "START/SELECT APPLY LOADOUT AND CLOSE", 0x80, 0x80, 0x80);
    draw_text(LEFT, y + LINE_H * 3, "CHARACTER/ARMOR CHANGES NEED A WARP", 0x80, 0x80, 0x80);
    add_tile(0, 0, 320, 240, 0, 0, 0, 1);
    add_tile(0, 0, 320, 240, 0, 0, 0, 1);
    SetDrawMode(&draw_modes[SP_DRAW_BUFFER], 0, 0, GetTPage(0, 0, 0, 0), NULL);
    addPrim(&cur_draw_info->ordering_table.start, &draw_modes[SP_DRAW_BUFFER]);
}

static void apply_target(void)
{
    struct EngineObj* engine = &engine_obj;
    u16 upgrades = engine->collected_upgrades & 0x0F00;

    engine->cur_character = target.character;
    engine->unk37 = target.armor;
    engine->unk5F = target.story;
    engine->palette_flags = target.bosses;
    upgrades |= target.hearts | (target.tanks << 12);
    engine->collected_upgrades = upgrades;
    engine->max_hp = 0x20 + popcount8(target.hearts) * 2;
    engine->checkpoint_hp = engine->max_hp;
    engine->sub_tanks[0] = (target.tanks & 1) ? 0xA0 : 0;
    engine->sub_tanks[1] = (target.tanks & 2) ? 0xA0 : 0;
    engine->sub_tanks[2] = (target.tanks & 4) ? 0x20 : 0;
    engine->armor_parts = target.character ? 0 : target.parts;
    engine->arm_type = target.character ? 0 : target.arm;
    engine->player_lives = target.lives;
}

static int update_menu(void)
{
    u16 pressed = controller_input.pressed;

    if ((pressed & PADstart) || mmx4_pc_action_pressed(PC_ACTION_DEBUG_MENU, pressed)) {
        menu_open = 0;
        return -1;
    }
    if (pressed & PADLup)
        menu_row = (menu_row + ROW_COUNT - 1) % ROW_COUNT;
    if (pressed & PADLdown)
        menu_row = (menu_row + 1) % ROW_COUNT;
    if (pressed & (PADLup | PADLdown))
        menu_column = 0;
    if (pressed & PADLleft)
        step_value(-1);
    if (pressed & PADLright)
        step_value(1);
    if (pressed & PADRdown)
        toggle_value();
    if (pressed & PADRleft)
        toggle_all();
    if ((pressed & PADRdown) && menu_row == ROW_WARP) {
        menu_open = 0;
        return 1;
    }
    draw_menu();
    return 0;
}

static void apply_loadout(void)
{
    struct PlayerObj* player = &g_Player;
    u8 character = target.character;
    u8 armor = target.armor;

    target.character = engine_obj.cur_character != 0;
    target.armor = engine_obj.unk37 != 0;
    apply_target();
    target.character = character;
    target.armor = armor;
    player->boss_flags = engine_obj.palette_flags;
    player->armor_parts = engine_obj.armor_parts;
    player->arm_type = engine_obj.arm_type;
    player->hp = engine_obj.max_hp | HP_DAMAGE_FLAG(player->hp);
    player->hud_hp = engine_obj.max_hp;
    EASY_HP_SET(engine_obj.max_hp * 2 - 1);
    if (player->weapon != 0 && !(player_weapon_bits[(u8)player->weapon] & (u8)player->boss_flags)) {
        player->weapon = 0;
        player_reset_charge(player);
        player->stock_charge = 0;
        player_update_shot_types(player);
        player_equip_weapon(player);
    }
}

static void begin_warp(void)
{
    warp_pending = 1;
    sigma_skip = is_sigma_final();
    warp_checkpoint = sigma_skip ? 0 : target.checkpoint;
    engine_obj.stage = target.stage;
    engine_obj.substage = target.substage;
    engine_obj.state = 4;
    engine_obj.unk1 = 0;
    engine_obj.unk2 = 0;
    engine_obj.unk3 = 0;
    engine_obj.unkF = 0;
    engine_obj.unk1E = 0;
    engine_obj.unk42 = 0;
}

static void place_layer(struct BackgroundObj* bg, s16 x, s16 y)
{
    bg->x_pos.i.hi = x;
    bg->y_pos.i.hi = y;
    bg->unk14.i.hi = x;
    bg->unk18.i.hi = y;
    bg->unk44 = 1;
}

static void enter_sigma_final_arena(void)
{
    struct BackgroundObj* bg = background_objects;

    place_layer(&bg[0], 0x420, 0x200);
    place_layer(&bg[1], 0x420, 0x200);
    place_layer(&bg[2], 0x200, 0x100);
    bg[0].unk1C = 0x440;
    bg[0].unk1E = bg[0].unk26 = 0x420;
    bg[0].unk20 = bg[0].unk28 = 0x200;
    bg[0].unk22 = 0x100;
    bg[0].unk24 = 0x440 + 0x280;
    bg[0].unk2A = bg[0].unk28;
    bg[0].unk3B = 1;
    bg[0].unk3D = 1;
    bg[0].unk3E.half = 0x200;
    bg[0].unk46 = 2;
    g_Player.x_pos.i.hi = 0x460;
    g_Player.y_pos.i.hi = 0x2CB;
    func_800261B4(-1);
    apply_tile_effect(6, 0x430, 0x1C0);
    apply_tile_effect(7, 0, 0);
    func_80016F0C();
    engine_obj.unk42 = 0;
}

static void skip_sigma_first_form(int respawned)
{
    struct MainObj* sigma;

    if (engine_obj.stage != 12 || engine_obj.substage != 1) {
        sigma_skip = 0;
        return;
    }
    if (respawned)
        sigma_arena_pending = 1;
    if (sigma_arena_pending && !engine_obj.gameplay_locked) {
        enter_sigma_final_arena();
        sigma_arena_pending = 0;
    }
    for (sigma = &main_objects[0]; sigma < &main_objects[0x30]; sigma++) {
        if (sigma->active && sigma->id == 0x44)
            despawn_object_permanently(OBJECT_HEADER(sigma));
    }
}

int mmx4_pc_debug_menu_engine(struct EngineObj* engine)
{
    unsigned long frame = mmx4_pc_frame_number();

    if (sigma_skip)
        skip_sigma_first_form(frame - last_engine_frame > 1);
    last_engine_frame = frame;
    if (!menu_open) {
        if (!menu_allowed() || engine->unk1 != 0 || engine->gameplay_locked || main_bss_state.transition.active || !mmx4_pc_action_pressed(PC_ACTION_DEBUG_MENU, controller_input.pressed))
            return 0;
        load_target();
        menu_open = 1;
        boss_hp_done = 0;
        func_80023D68();
        draw_menu();
        return 1;
    }
    func_80023D68();
    switch (update_menu()) {
    case 1:
        engine->unk1 = 1;
        func_800129F0(8);
        warp_pending = 2;
        break;
    case -1:
        apply_loadout();
        break;
    }
    return 1;
}

int mmx4_pc_debug_menu_stage_exit(struct EngineObj* engine)
{
    int reload;

    if (warp_pending != 2)
        return 0;
    reload = engine->cur_character != target.character || engine->unk37 != target.armor;
    apply_target();
    if (reload) {
        func_8001D134();
        func_80012EB8();
    }
    begin_warp();
    return 1;
}

void mmx4_pc_debug_menu_stage_load(struct EngineObj* engine)
{
    if (warp_pending != 1)
        return;
    engine->checkpoint = warp_checkpoint;
    warp_pending = 0;
}

int mmx4_pc_debug_menu_title(void)
{
    if (!menu_open) {
        if (!menu_allowed() || game_info.unk0 != 1 || main_bss_state.transition.active || !mmx4_pc_action_pressed(PC_ACTION_DEBUG_MENU, controller_input.pressed))
            return 0;
        load_target();
        menu_open = 1;
        draw_menu();
        return 1;
    }
    if (update_menu() <= 0)
        return 1;
    func_8001D134();
    reset_game_engine();
    apply_target();
    background_objects[0].unk3 = 0;
    background_objects[1].unk3 = 0;
    background_objects[2].unk3 = 0;
    main_bss_state.transition.suspended = 0;
    main_bss_state.character_mode = 0;
    func_80012EB8();
    begin_warp();
    func_80012740(1, &func_8001FB50);
    func_800127FC();
    return 1;
}

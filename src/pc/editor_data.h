#ifndef MMX4_PC_EDITOR_DATA_H
#define MMX4_PC_EDITOR_DATA_H
#include "editor_document.h"
#include "editor_palette.h"
#include "editor_sprite.h"
#include "editor_screen.h"

#define EDITOR_PREVIEW_SLOTS 6

struct EditorState {
    int ready, stage, substage, width, height, screen_count;
    int camera_x, camera_y, player_x, player_y, checkpoint;
    int normal_count, start_count, revision;
    int can_undo, can_redo;
};

struct EditorPalettePick {
    unsigned revision;
    int found, textured, clut, working;
    int x0, y0, x1, y1;
    int match_count;
    struct EditorPaletteRef matches[EDITOR_PALETTE_MAX_MATCHES];
    char message[160];
};

struct EditorPaletteInfo {
    int kind, slot, file_index, palettes;
    char file[EDITOR_PALETTE_NAME];
    uint32_t lba, file_offset;
    uint16_t colors[EDITOR_PALETTE_COLORS], original[EDITOR_PALETTE_COLORS];
    int live;
    int working_copies;
    int tile_users;
    int draw_users;
};

#ifdef __cplusplus
extern "C" {
#endif
void mmx4_editor_set_disc(const char* path);
void mmx4_editor_arc_header(uint32_t lba, const uint32_t* header);
void mmx4_editor_arc_entry(uint32_t command, uint8_t* data, int32_t size);
int mmx4_pc_file_index_for_lba(uint32_t lba);

int mmx4_editor_palette_pick(int screen_x, int screen_y);
const struct EditorPalettePick* mmx4_editor_palette_pick_result(void);
int mmx4_editor_palette_source_count(void);
int mmx4_editor_palette_info(int source, int palette, struct EditorPaletteInfo* info);
int mmx4_editor_palette_set(int source, int color, int value, int merge, int group);
int mmx4_editor_palette_save(const char* directory);
int mmx4_editor_palette_load(const char* directory);
int mmx4_editor_palette_edit_count(void);
int mmx4_editor_palette_copies(int source, int palette, struct EditorPaletteRef* out, int capacity);
int mmx4_editor_palette_live_color(int source, int color, int* value);
void mmx4_editor_script_tick(void);
int mmx4_editor_script_paused(void);
int mmx4_editor_ui_command(const char* line);
void mmx4_editor_present_paused(void);
int mmx4_editor_find_working_on_screen(int working, int* screen_x, int* screen_y);
int mmx4_editor_palette_shared_summary(char* text, size_t capacity);

struct EditorState mmx4_editor_state(void);
const uint8_t* mmx4_editor_layout(void);
const struct EditorObject* mmx4_editor_objects(void);
int mmx4_editor_collision_at(int world_x, int world_y);
void mmx4_editor_tick(void);
int mmx4_editor_paint(int x, int y, int screen);
int mmx4_editor_place(int x, int y, int type, int id, int subtype);
int mmx4_editor_move(int index, int x, int y);
int mmx4_editor_set_object(int index, int x, int y, int type, int id, int subtype);
int mmx4_editor_delete(int index);
void mmx4_editor_undo(void);
void mmx4_editor_redo(void);
void mmx4_editor_spawn_now(void);
void mmx4_editor_restart(void);
int mmx4_editor_save(const char* directory);
int mmx4_editor_load(const char* directory);
const char* mmx4_editor_error(void);
int mmx4_editor_manages_objects(const void* records);
int mmx4_editor_wants_play(void);
int mmx4_editor_catalog_count(void);
int mmx4_editor_catalog_get(int catalog_index, struct EditorObject* object);
int mmx4_editor_catalog_index(int type, int id, int subtype);
void mmx4_editor_preview_request(int slot, int index, int type, int id, int subtype);
const uint8_t* mmx4_editor_preview_pixels(int slot);
unsigned mmx4_editor_preview_revision(int slot);
int mmx4_editor_preview_bounds(int slot, struct EditorSpriteBounds* bounds);
void mmx4_editor_screen_preview_request(int slot, int screen);
const uint8_t* mmx4_editor_screen_preview_pixels(int slot);
unsigned mmx4_editor_screen_preview_revision(int slot);
#ifdef __cplusplus
}
#endif
#endif

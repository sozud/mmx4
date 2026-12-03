#ifndef MMX4_EDITOR_DOCUMENT_H
#define MMX4_EDITOR_DOCUMENT_H

#include <stddef.h>
#include <stdint.h>

struct EditorPaletteSet;

#define EDITOR_MAX_CELLS 256
#define EDITOR_MAX_NORMAL 512
#define EDITOR_MAX_START 128
#define EDITOR_MAX_HISTORY 512

struct EditorObject {
    uint8_t flags, id, subtype, type;
    int16_t x, y;
};

enum EditorChangeKind {
    EDITOR_CHANGE_PAINT = 1,
    EDITOR_CHANGE_OBJECT = 2,
    EDITOR_CHANGE_PALETTE = 3
};
struct EditorChange {
    enum EditorChangeKind kind;
    int index;
    uint8_t before_screen, after_screen;
    struct EditorObject before_object, after_object;
    int palette_source;
    uint16_t before_color, after_color;
    int group;
};

struct EditorDocument {
    int stage, substage, width, height, screen_count, placeable_screen_count;
    int normal_count, start_count, base_normal_count, revision;
    uint64_t base_fingerprint;
    uint8_t base_layout[EDITOR_MAX_CELLS * 3];
    uint8_t layout[EDITOR_MAX_CELLS * 3];
    struct EditorObject normal[EDITOR_MAX_NORMAL + 1];
    struct EditorObject start[EDITOR_MAX_START + 1];
    struct EditorObject templates[EDITOR_MAX_NORMAL];
    struct EditorChange history[EDITOR_MAX_HISTORY];
    int history_count, history_pos;
    struct EditorPaletteSet* palettes;
};

int editor_doc_init(struct EditorDocument* doc, int stage, int substage,
    int width, int height, int screen_count, int placeable_screen_count,
    const uint8_t* layout,
    const struct EditorObject* normal, int normal_count,
    const struct EditorObject* start, int start_count, uint64_t asset_fingerprint);
int editor_doc_paint(struct EditorDocument* doc, int layer, int x, int y, int screen,
    struct EditorChange* applied);
int editor_doc_place(struct EditorDocument* doc, int x, int y, int type, int id,
    int subtype, struct EditorChange* applied);
int editor_doc_set_object(struct EditorDocument* doc, int index, int x, int y,
    int type, int id, int subtype, struct EditorChange* applied);
int editor_doc_move(struct EditorDocument* doc, int index, int x, int y,
    struct EditorChange* applied);
int editor_doc_delete(struct EditorDocument* doc, int index,
    struct EditorChange* applied);
int editor_doc_palette(struct EditorDocument* doc, int source, int color,
    int value, int merge, int group, struct EditorChange* applied);
void editor_doc_forget_palette_history(struct EditorDocument* doc);
int editor_doc_undo(struct EditorDocument* doc, struct EditorChange* applied);
int editor_doc_redo(struct EditorDocument* doc, struct EditorChange* applied);
int editor_doc_catalog_count(const struct EditorDocument* doc);
int editor_doc_catalog_get(const struct EditorDocument* doc, int catalog_index,
    struct EditorObject* object);
int editor_doc_catalog_index(const struct EditorDocument* doc, int type, int id,
    int subtype);
int editor_doc_catalog_wrap(const struct EditorDocument* doc, int index);
int editor_doc_save(const struct EditorDocument* doc, const char* directory,
    char* error, size_t error_capacity);
int editor_doc_load(struct EditorDocument* doc, const char* directory,
    char* error, size_t error_capacity);

#endif

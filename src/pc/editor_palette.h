#ifndef MMX4_EDITOR_PALETTE_H
#define MMX4_EDITOR_PALETTE_H

#include <stddef.h>
#include <stdint.h>

#define EDITOR_PALETTE_COLORS 16
#define EDITOR_PALETTE_MAX_SOURCES 16
#define EDITOR_PALETTE_MAX_SOURCE_COLORS 2048
#define EDITOR_PALETTE_MAX_DEFERRED 4096
#define EDITOR_PALETTE_NAME 64
#define EDITOR_PALETTE_MAX_MATCHES 8

enum EditorPaletteKind { EDITOR_PALETTE_ARC = 1,
    EDITOR_PALETTE_EXE = 2 };

struct EditorPaletteSource {
    int kind;
    int slot;
    int file_index;
    char file[EDITOR_PALETTE_NAME];
    uint32_t lba;
    uint32_t offset;
    uint32_t colors;
    uint64_t fingerprint;
    uint16_t pristine[EDITOR_PALETTE_MAX_SOURCE_COLORS];
    uint16_t edited[EDITOR_PALETTE_MAX_SOURCE_COLORS];
    uint16_t* live;
};

struct EditorPaletteDeferred {
    char file[EDITOR_PALETTE_NAME];
    uint32_t region_offset, region_colors;
    uint64_t fingerprint;
    uint32_t byte_offset;
    uint16_t old_color, new_color;
};

struct EditorPaletteSet {
    struct EditorPaletteSource sources[EDITOR_PALETTE_MAX_SOURCES];
    int count;
    struct EditorPaletteDeferred deferred[EDITOR_PALETTE_MAX_DEFERRED];
    int deferred_count;
    uint16_t* working;
    int working_palettes;
    unsigned revision;
};

struct EditorPaletteRef {
    int source;
    int palette;
};

#ifdef __cplusplus
extern "C" {
#endif

uint64_t editor_palette_fingerprint(const uint16_t* colors, size_t count);
void editor_palette_init(struct EditorPaletteSet* set);

int editor_palette_register(struct EditorPaletteSet* set, int kind, int slot,
    int file_index, const char* file, uint32_t lba, uint32_t offset,
    uint16_t* live, size_t colors, char* error, size_t error_capacity);

int editor_palette_match(const struct EditorPaletteSet* set,
    const uint16_t colors[EDITOR_PALETTE_COLORS], int prefer_source,
    int prefer_palette, struct EditorPaletteRef* out, int capacity);

int editor_palette_working_source(const struct EditorPaletteSet* set);

int editor_palette_resolve_working(const struct EditorPaletteSet* set, int index,
    struct EditorPaletteRef* out, int capacity);

int editor_palette_set_color(struct EditorPaletteSet* set, int source,
    int color, uint16_t value, uint16_t* before);

int editor_palette_edit_count(const struct EditorPaletteSet* set);

void editor_palette_tile_users(const uint16_t* tiles, size_t tile_count,
    const uint32_t* attributes, size_t attribute_count,
    int counts[], int count_capacity);
int editor_palette_attribute_palette(uint32_t attribute);

int editor_palette_from_clut(unsigned clut, int working_palettes);

int editor_palette_save(const struct EditorPaletteSet* set, const char* path,
    char* error, size_t error_capacity);
int editor_palette_load(struct EditorPaletteSet* set, const char* path,
    char* error, size_t error_capacity);

#ifdef __cplusplus
}
#endif

#endif

#define _POSIX_C_SOURCE 200809L
#include "editor_palette.h"

#include <errno.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define PALETTE_BYTES (EDITOR_PALETTE_COLORS * 2)
#define PALETTE_ROW_Y 480
#define PALETTES_PER_ROW 16

static void set_error(char* error, size_t capacity, const char* message)
{
    if (error && capacity)
        snprintf(error, capacity, "%s", message);
}

uint64_t editor_palette_fingerprint(const uint16_t* colors, size_t count)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    for (size_t i = 0; i < count; i++) {
        uint8_t bytes[2] = { (uint8_t)colors[i], (uint8_t)(colors[i] >> 8) };
        for (int b = 0; b < 2; b++) {
            hash ^= bytes[b];
            hash *= UINT64_C(1099511628211);
        }
    }
    return hash;
}

void editor_palette_init(struct EditorPaletteSet* set)
{
    memset(set, 0, sizeof(*set));
}

static int same_region(const struct EditorPaletteSource* source, const char* file,
    uint32_t offset, uint32_t colors)
{
    return source->offset == offset && source->colors == colors && strcmp(source->file, file) == 0;
}

static int source_edits(const struct EditorPaletteSource* source)
{
    int count = 0;
    for (uint32_t i = 0; i < source->colors; i++)
        count += source->edited[i] != source->pristine[i];
    return count;
}

int editor_palette_working_source(const struct EditorPaletteSet* set)
{
    if (!set || !set->working)
        return -1;
    for (int i = 0; i < set->count; i++)
        if (set->sources[i].live == set->working)
            return i;
    return -1;
}

static void remove_deferred(struct EditorPaletteSet* set, int index)
{
    memmove(&set->deferred[index], &set->deferred[index + 1],
        (size_t)(set->deferred_count - index - 1) * sizeof(set->deferred[0]));
    set->deferred_count--;
}

int editor_palette_register(struct EditorPaletteSet* set, int kind, int slot,
    int file_index, const char* file, uint32_t lba, uint32_t offset,
    uint16_t* live, size_t colors, char* error, size_t error_capacity)
{
    struct EditorPaletteSource* source = NULL;
    uint64_t fingerprint;
    int index = -1;
    set_error(error, error_capacity, "");
    if (!set || !file || !*file || strlen(file) >= EDITOR_PALETTE_NAME || !live || colors == 0 || colors > EDITOR_PALETTE_MAX_SOURCE_COLORS || colors % EDITOR_PALETTE_COLORS != 0) {
        set_error(error, error_capacity, "Invalid palette source");
        return -1;
    }
    for (int i = 0; i < set->count; i++) {
        struct EditorPaletteSource* other = &set->sources[i];
        if (same_region(other, file, offset, (uint32_t)colors))
            index = i;
        else if (other->live == live)
            other->live = NULL;
    }
    fingerprint = editor_palette_fingerprint(live, colors);
    if (index >= 0) {
        source = &set->sources[index];
        if (source->fingerprint != fingerprint) {
            if (source_edits(source))
                set_error(error, error_capacity,
                    "Palette file changed on disc; its edits were dropped");
            memcpy(source->pristine, live, colors * 2);
            memcpy(source->edited, live, colors * 2);
            source->fingerprint = fingerprint;
        } else {
            for (size_t i = 0; i < colors; i++)
                live[i] = source->edited[i];
        }
    } else {
        if (set->count == EDITOR_PALETTE_MAX_SOURCES) {
            for (int i = 0; i < set->count && index < 0; i++)
                if (!set->sources[i].live && !source_edits(&set->sources[i]))
                    index = i;
            if (index < 0) {
                set_error(error, error_capacity, "Too many palette sources with edits");
                return -1;
            }
        } else {
            index = set->count++;
        }
        source = &set->sources[index];
        memset(source, 0, sizeof(*source));
        snprintf(source->file, sizeof(source->file), "%s", file);
        source->offset = offset;
        source->colors = (uint32_t)colors;
        source->fingerprint = fingerprint;
        memcpy(source->pristine, live, colors * 2);
        memcpy(source->edited, live, colors * 2);
    }
    source->kind = kind;
    source->slot = slot;
    source->file_index = file_index;
    source->lba = lba;
    source->live = live;
    for (int i = 0; i < set->deferred_count;) {
        struct EditorPaletteDeferred* line = &set->deferred[i];
        if (!same_region(source, line->file, line->region_offset, line->region_colors)) {
            i++;
            continue;
        }
        uint32_t color = (line->byte_offset - source->offset) / 2;
        if (line->fingerprint != fingerprint || source->pristine[color] != line->old_color)
            set_error(error, error_capacity,
                "Saved palette patch does not match this file; its edits were skipped");
        else
            source->edited[color] = live[color] = line->new_color;
        remove_deferred(set, i);
    }
    if (kind == EDITOR_PALETTE_ARC && slot == 5) {
        set->working = live;
        set->working_palettes = (int)(colors / EDITOR_PALETTE_COLORS);
    }
    set->revision++;
    return index;
}

int editor_palette_match(const struct EditorPaletteSet* set,
    const uint16_t colors[EDITOR_PALETTE_COLORS], int prefer_source,
    int prefer_palette, struct EditorPaletteRef* out, int capacity)
{
    int found = 0;
    if (!set || !colors || !out || capacity <= 0)
        return 0;
    if (prefer_source >= 0 && prefer_source < set->count && prefer_palette >= 0 && (uint32_t)(prefer_palette + 1) * EDITOR_PALETTE_COLORS <= set->sources[prefer_source].colors && memcmp(set->sources[prefer_source].edited + prefer_palette * EDITOR_PALETTE_COLORS, colors, PALETTE_BYTES) == 0)
        out[found++] = (struct EditorPaletteRef) { prefer_source, prefer_palette };
    for (int s = 0; s < set->count && found < capacity; s++) {
        const struct EditorPaletteSource* source = &set->sources[s];
        int palettes = (int)(source->colors / EDITOR_PALETTE_COLORS);
        for (int p = 0; p < palettes && found < capacity; p++) {
            if (s == prefer_source && p == prefer_palette)
                continue;
            if (memcmp(source->edited + p * EDITOR_PALETTE_COLORS, colors,
                    PALETTE_BYTES)
                == 0)
                out[found++] = (struct EditorPaletteRef) { s, p };
        }
    }
    return found;
}

int editor_palette_resolve_working(const struct EditorPaletteSet* set, int index,
    struct EditorPaletteRef* out, int capacity)
{
    if (!set || !set->working || index < 0 || index >= set->working_palettes)
        return 0;
    return editor_palette_match(set, set->working + index * EDITOR_PALETTE_COLORS,
        editor_palette_working_source(set), index, out, capacity);
}

static int held_by_other(const struct EditorPaletteSet* set, int source, int palette,
    const uint16_t* live)
{
    struct EditorPaletteRef refs[EDITOR_PALETTE_MAX_MATCHES];
    int count = editor_palette_match(set, live, source, palette, refs,
        EDITOR_PALETTE_MAX_MATCHES);
    if (count == 0)
        return 0;
    return refs[0].source != source || refs[0].palette != palette;
}

int editor_palette_set_color(struct EditorPaletteSet* set, int source_index,
    int color, uint16_t value, uint16_t* before)
{
    struct EditorPaletteSource* source;
    uint16_t old_palette[EDITOR_PALETTE_COLORS];
    int palette, entry;
    if (!set || source_index < 0 || source_index >= set->count)
        return 0;
    source = &set->sources[source_index];
    if (color < 0 || (uint32_t)color >= source->colors)
        return 0;
    if (before)
        *before = source->edited[color];
    if (source->edited[color] == value)
        return 0;
    palette = color / EDITOR_PALETTE_COLORS;
    entry = color % EDITOR_PALETTE_COLORS;
    memcpy(old_palette, source->edited + palette * EDITOR_PALETTE_COLORS, PALETTE_BYTES);
    if (source->live && source->live[color] == old_palette[entry] && !held_by_other(set, source_index, palette, source->live + palette * EDITOR_PALETTE_COLORS))
        source->live[color] = value;
    source->edited[color] = value;
    for (int w = 0; source_index != editor_palette_working_source(set) && set->working && w < set->working_palettes; w++) {
        uint16_t* copy = set->working + w * EDITOR_PALETTE_COLORS;
        if (memcmp(copy, old_palette, PALETTE_BYTES) == 0)
            copy[entry] = value;
    }
    set->revision++;
    return 1;
}

int editor_palette_edit_count(const struct EditorPaletteSet* set)
{
    int count = 0;
    if (!set)
        return 0;
    for (int i = 0; i < set->count; i++)
        count += source_edits(&set->sources[i]);
    return count + set->deferred_count;
}

int editor_palette_from_clut(unsigned clut, int working_palettes)
{
    unsigned y = (clut >> 6) & 0x1ff;
    unsigned column = clut & 63;
    int index;
    if (y < PALETTE_ROW_Y || column >= PALETTES_PER_ROW)
        return -1;
    index = (int)((y - PALETTE_ROW_Y) * PALETTES_PER_ROW + column);
    return index < working_palettes ? index : -1;
}

int editor_palette_attribute_palette(uint32_t attribute)
{
    unsigned clut = 0x7900 | ((attribute & 0xf000) >> 6) | ((attribute & 0xf00) >> 8);
    return editor_palette_from_clut(clut, 128);
}

void editor_palette_tile_users(const uint16_t* tiles, size_t tile_count,
    const uint32_t* attributes, size_t attribute_count,
    int counts[], int count_capacity)
{
    if (!counts || count_capacity <= 0)
        return;
    memset(counts, 0, (size_t)count_capacity * sizeof(counts[0]));
    if (!tiles || !attributes)
        return;
    for (size_t i = 0; i < tile_count; i++) {
        unsigned index = tiles[i] & 0x3fff;
        int palette;
        if (index == 0 || index >= attribute_count)
            continue;
        palette = editor_palette_attribute_palette(attributes[index]);
        if (palette >= 0 && palette < count_capacity)
            counts[palette]++;
    }
}

#define PATCH_MAGIC "MMX4PAL 1"

struct PatchFile {
    char name[EDITOR_PALETTE_NAME];
    uint32_t region_offset, region_colors, lba;
    int file_index;
    uint64_t fingerprint;
    int source;
};

struct PatchLine {
    int file;
    uint32_t byte_offset;
    uint16_t old_color, new_color;
};

static void write_file_header(FILE* file, const char* name, uint32_t offset,
    uint32_t colors, uint64_t fingerprint, uint32_t lba, int file_index)
{
    fprintf(file, "file %s region 0x%" PRIx32 " %" PRIu32 " fingerprint %016" PRIx64 " lba %" PRIu32 " index %d\n", name, offset, colors, fingerprint, lba, file_index);
}

static void write_patch(FILE* file, uint32_t byte_offset, uint16_t old_color,
    uint16_t new_color)
{
    fprintf(file, "patch 0x%" PRIx32 " old %02x%02x new %02x%02x\n", byte_offset,
        old_color & 0xff, old_color >> 8, new_color & 0xff, new_color >> 8);
}

int editor_palette_save(const struct EditorPaletteSet* set, const char* path,
    char* error, size_t error_capacity)
{
    char temporary[1100];
    FILE* file;
    int fd, ok;
    if (!set || !path || !*path || strlen(path) > 1000) {
        set_error(error, error_capacity, "Invalid palette patch path");
        return 0;
    }
    snprintf(temporary, sizeof(temporary), "%s.tmp.XXXXXX", path);
    fd = mkstemp(temporary);
    if (fd < 0) {
        set_error(error, error_capacity, "Unable to create temporary palette patch");
        return 0;
    }
    file = fdopen(fd, "w");
    if (!file) {
        close(fd);
        unlink(temporary);
        set_error(error, error_capacity, "Unable to open temporary palette patch");
        return 0;
    }
    fprintf(file, "%s\n", PATCH_MAGIC);
    fprintf(file, "# MMX4 palette patch: byte offsets are within the named disc file;\n");
    fprintf(file, "# old/new are the colour's two bytes as stored (little-endian BGR555).\n");
    for (int s = 0; s < set->count; s++) {
        const struct EditorPaletteSource* source = &set->sources[s];
        if (!source_edits(source))
            continue;
        write_file_header(file, source->file, source->offset, source->colors,
            source->fingerprint, source->lba, source->file_index);
        for (uint32_t i = 0; i < source->colors; i++)
            if (source->edited[i] != source->pristine[i])
                write_patch(file, source->offset + i * 2, source->pristine[i],
                    source->edited[i]);
    }
    for (int i = 0; i < set->deferred_count; i++) {
        const struct EditorPaletteDeferred* line = &set->deferred[i];
        int first = 1;
        for (int j = 0; j < i; j++) {
            const struct EditorPaletteDeferred* prior = &set->deferred[j];
            if (strcmp(prior->file, line->file) == 0 && prior->region_offset == line->region_offset && prior->region_colors == line->region_colors)
                first = 0;
        }
        if (!first)
            continue;
        write_file_header(file, line->file, line->region_offset, line->region_colors,
            line->fingerprint, 0, -1);
        for (int j = i; j < set->deferred_count; j++) {
            const struct EditorPaletteDeferred* same = &set->deferred[j];
            if (strcmp(same->file, line->file) == 0 && same->region_offset == line->region_offset && same->region_colors == line->region_colors)
                write_patch(file, same->byte_offset, same->old_color, same->new_color);
        }
    }
    ok = fflush(file) == 0 && fsync(fd) == 0;
    if (fclose(file) != 0)
        ok = 0;
    if (ok && rename(temporary, path) == 0) {
        set_error(error, error_capacity, "");
        return 1;
    }
    unlink(temporary);
    set_error(error, error_capacity, "Unable to save palette patch");
    return 0;
}

static int parse_bytes(const char* text, uint16_t* color)
{
    unsigned lo, hi;
    if (strlen(text) != 4 || sscanf(text, "%2x%2x", &lo, &hi) != 2)
        return 0;
    *color = (uint16_t)(lo | (hi << 8));
    return 1;
}

static int load_fail(char* error, size_t capacity, const char* message,
    FILE* file, struct PatchFile* files, struct PatchLine* lines)
{
    if (file)
        fclose(file);
    free(files);
    free(lines);
    set_error(error, capacity, message);
    return 0;
}

int editor_palette_load(struct EditorPaletteSet* set, const char* path,
    char* error, size_t error_capacity)
{
    enum { MAX_FILES = 64,
        MAX_LINES = EDITOR_PALETTE_MAX_DEFERRED };
    char text[512], message[256];
    struct PatchFile* files;
    struct PatchLine* lines;
    int file_count = 0, line_count = 0, deferred = 0;
    FILE* file;
    if (!set || !path || !*path) {
        set_error(error, error_capacity, "Invalid palette patch path");
        return 0;
    }
    file = fopen(path, "r");
    if (!file) {
        set_error(error, error_capacity, "Palette patch not found");
        return 0;
    }
    files = calloc(MAX_FILES, sizeof(*files));
    lines = calloc(MAX_LINES, sizeof(*lines));
    if (!files || !lines)
        return load_fail(error, error_capacity, "Out of memory", file, files, lines);
    if (!fgets(text, sizeof(text), file) || strncmp(text, PATCH_MAGIC, strlen(PATCH_MAGIC)) != 0 || (text[strlen(PATCH_MAGIC)] != '\n' && text[strlen(PATCH_MAGIC)] != '\0'))
        return load_fail(error, error_capacity, "Not an MMX4 palette patch (version 1)",
            file, files, lines);
    while (fgets(text, sizeof(text), file)) {
        char name[EDITOR_PALETTE_NAME + 1], old_text[16], new_text[16];
        unsigned long long fingerprint;
        unsigned offset, colors, lba, byte_offset;
        int index;
        if (text[0] == '#' || text[0] == '\n')
            continue;
        if (strchr(text, '\n') == NULL && !feof(file))
            return load_fail(error, error_capacity, "Palette patch line too long",
                file, files, lines);
        if (sscanf(text, "file %64s region %x %u fingerprint %llx lba %u index %d",
                name, &offset, &colors, &fingerprint, &lba, &index)
            == 6) {
            if (file_count == MAX_FILES || strlen(name) >= EDITOR_PALETTE_NAME || colors == 0 || colors > EDITOR_PALETTE_MAX_SOURCE_COLORS || colors % EDITOR_PALETTE_COLORS != 0 || (offset & 1))
                return load_fail(error, error_capacity, "Invalid file line in palette patch",
                    file, files, lines);
            struct PatchFile* entry = &files[file_count++];
            snprintf(entry->name, sizeof(entry->name), "%s", name);
            entry->region_offset = offset;
            entry->region_colors = colors;
            entry->fingerprint = (uint64_t)fingerprint;
            entry->lba = lba;
            entry->file_index = index;
            entry->source = -1;
            continue;
        }
        if (sscanf(text, "patch %x old %15s new %15s", &byte_offset, old_text, new_text) == 3) {
            struct PatchLine* line;
            const struct PatchFile* owner;
            if (file_count == 0 || line_count == MAX_LINES)
                return load_fail(error, error_capacity, "Patch line outside a file block",
                    file, files, lines);
            owner = &files[file_count - 1];
            line = &lines[line_count];
            if (!parse_bytes(old_text, &line->old_color) || !parse_bytes(new_text, &line->new_color) || byte_offset < owner->region_offset || byte_offset >= owner->region_offset + owner->region_colors * 2 || ((byte_offset - owner->region_offset) & 1))
                return load_fail(error, error_capacity, "Invalid patch line in palette patch",
                    file, files, lines);
            for (int i = 0; i < line_count; i++)
                if (lines[i].byte_offset == byte_offset && strcmp(files[lines[i].file].name, owner->name) == 0)
                    return load_fail(error, error_capacity,
                        "Palette patch changes the same colour twice", file, files, lines);
            line->file = file_count - 1;
            line->byte_offset = byte_offset;
            line_count++;
            continue;
        }
        return load_fail(error, error_capacity, "Unrecognised line in palette patch",
            file, files, lines);
    }
    fclose(file);
    file = NULL;
    for (int f = 0; f < file_count; f++) {
        struct PatchFile* entry = &files[f];
        for (int s = 0; s < set->count; s++)
            if (same_region(&set->sources[s], entry->name, entry->region_offset,
                    entry->region_colors))
                entry->source = s;
        if (entry->source < 0) {
            continue;
        }
        if (set->sources[entry->source].fingerprint != entry->fingerprint) {
            snprintf(message, sizeof(message),
                "Base file %s does not match this patch (fingerprint differs)", entry->name);
            return load_fail(error, error_capacity, message, file, files, lines);
        }
    }
    for (int i = 0; i < line_count; i++) {
        const struct PatchLine* line = &lines[i];
        const struct PatchFile* owner = &files[line->file];
        if (owner->source < 0) {
            deferred++;
            continue;
        }
        const struct EditorPaletteSource* source = &set->sources[owner->source];
        if (source->pristine[(line->byte_offset - source->offset) / 2] != line->old_color) {
            snprintf(message, sizeof(message),
                "Base file %s does not match this patch at 0x%x", owner->name,
                line->byte_offset);
            return load_fail(error, error_capacity, message, file, files, lines);
        }
    }
    if (deferred > EDITOR_PALETTE_MAX_DEFERRED)
        return load_fail(error, error_capacity, "Palette patch is too large",
            file, files, lines);
    for (int s = 0; s < set->count; s++) {
        struct EditorPaletteSource* source = &set->sources[s];
        for (uint32_t i = 0; i < source->colors; i++)
            if (source->edited[i] != source->pristine[i])
                editor_palette_set_color(set, s, (int)i, source->pristine[i], NULL);
    }
    set->deferred_count = 0;
    for (int i = 0; i < line_count; i++) {
        const struct PatchLine* line = &lines[i];
        const struct PatchFile* owner = &files[line->file];
        if (owner->source >= 0) {
            const struct EditorPaletteSource* source = &set->sources[owner->source];
            editor_palette_set_color(set, owner->source,
                (int)((line->byte_offset - source->offset) / 2), line->new_color, NULL);
        } else {
            struct EditorPaletteDeferred* pending = &set->deferred[set->deferred_count++];
            snprintf(pending->file, sizeof(pending->file), "%s", owner->name);
            pending->region_offset = owner->region_offset;
            pending->region_colors = owner->region_colors;
            pending->fingerprint = owner->fingerprint;
            pending->byte_offset = line->byte_offset;
            pending->old_color = line->old_color;
            pending->new_color = line->new_color;
        }
    }
    set->revision++;
    free(files);
    free(lines);
    set_error(error, error_capacity, "");
    return 1;
}

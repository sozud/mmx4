#define _POSIX_C_SOURCE 200809L
#include "editor_document.h"
#include "editor_palette.h"

#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

_Static_assert(sizeof(struct EditorObject) == 8, "stage object records must be eight bytes");

static uint64_t hash_bytes(uint64_t hash, const void* source, size_t count)
{
    const uint8_t* bytes = source;
    for (size_t i = 0; i < count; i++) {
        hash ^= bytes[i];
        hash *= UINT64_C(1099511628211);
    }
    return hash;
}

static uint64_t base_fingerprint(const struct EditorDocument* doc, uint64_t asset)
{
    uint64_t hash = UINT64_C(14695981039346656037);
    uint8_t ids[4] = { (uint8_t)doc->stage, (uint8_t)doc->substage,
        (uint8_t)doc->width, (uint8_t)doc->height };
    hash = hash_bytes(hash, ids, sizeof(ids));
    hash = hash_bytes(hash, &asset, sizeof(asset));
    hash = hash_bytes(hash, doc->base_layout, (size_t)doc->width * doc->height * 3);
    for (int i = 0; i < doc->base_normal_count; i++) {
        struct EditorObject record = doc->templates[i];
        record.flags &= (uint8_t)~1;
        hash = hash_bytes(hash, &record, sizeof(record));
    }
    hash = hash_bytes(hash, doc->start, (size_t)doc->start_count * sizeof(doc->start[0]));
    return hash;
}

static int object_type_valid(int type)
{
    return type >= 0 && type <= 7;
}

static int supported_template(const struct EditorDocument* doc, int type, int id, int subtype)
{
    for (int i = 0; i < doc->base_normal_count; i++) {
        if (doc->templates[i].type == type && doc->templates[i].id == id && doc->templates[i].subtype == subtype)
            return 1;
    }
    return 0;
}

int editor_doc_init(struct EditorDocument* doc, int stage, int substage,
    int width, int height, int screen_count, int placeable_screen_count,
    const uint8_t* layout,
    const struct EditorObject* normal, int normal_count,
    const struct EditorObject* start, int start_count, uint64_t asset_fingerprint)
{
    if (!doc || !layout || !normal || !start || stage < 0 || stage > 255 || substage < 0 || substage > 255 || width <= 0 || height <= 0 || width * height > EDITOR_MAX_CELLS || screen_count <= 0 || screen_count > 256 || placeable_screen_count <= 0 || placeable_screen_count > screen_count || normal_count < 0 || normal_count > EDITOR_MAX_NORMAL || start_count < 0 || start_count > EDITOR_MAX_START)
        return 0;
    for (int i = 0; i < width * height * 3; i++)
        if (layout[i] >= screen_count)
            return 0;
    for (int i = 0; i < normal_count; i++)
        if (!object_type_valid(normal[i].type))
            return 0;
    for (int i = 0; i < start_count; i++)
        if (!object_type_valid(start[i].type))
            return 0;
    struct EditorPaletteSet* palettes = doc->palettes;
    memset(doc, 0, sizeof(*doc));
    doc->palettes = palettes;
    doc->stage = stage;
    doc->substage = substage;
    doc->width = width;
    doc->height = height;
    doc->screen_count = screen_count;
    doc->placeable_screen_count = placeable_screen_count;
    doc->normal_count = normal_count;
    doc->base_normal_count = normal_count;
    doc->start_count = start_count;
    memcpy(doc->base_layout, layout, (size_t)width * height * 3);
    memcpy(doc->layout, layout, (size_t)width * height * 3);
    memcpy(doc->normal, normal, (size_t)normal_count * sizeof(*normal));
    memcpy(doc->templates, normal, (size_t)normal_count * sizeof(*normal));
    memcpy(doc->start, start, (size_t)start_count * sizeof(*start));
    doc->normal[normal_count] = (struct EditorObject) { 0, 0, 0, 0xff, 0, 0 };
    doc->start[start_count] = (struct EditorObject) { 0, 0, 0, 0xff, 0, 0 };
    doc->base_fingerprint = base_fingerprint(doc, asset_fingerprint);
    return 1;
}

static void apply(struct EditorDocument* doc, const struct EditorChange* change)
{
    if (change->kind == EDITOR_CHANGE_PAINT) {
        doc->layout[change->index] = change->after_screen;
    } else if (change->kind == EDITOR_CHANGE_PALETTE) {
        editor_palette_set_color(doc->palettes, change->palette_source,
            change->index, change->after_color, NULL);
    } else {
        doc->normal[change->index] = change->after_object;
        if (change->index >= doc->normal_count) {
            doc->normal_count = change->index + 1;
            doc->normal[doc->normal_count] = (struct EditorObject) { 0, 0, 0, 0xff, 0, 0 };
        }
    }
    doc->revision++;
}

static int commit(struct EditorDocument* doc, const struct EditorChange* change,
    struct EditorChange* applied)
{
    if (doc->history_pos == EDITOR_MAX_HISTORY) {
        memmove(doc->history, doc->history + 1,
            (EDITOR_MAX_HISTORY - 1) * sizeof(doc->history[0]));
        doc->history_pos--;
    }
    doc->history_count = doc->history_pos;
    doc->history[doc->history_pos++] = *change;
    doc->history_count = doc->history_pos;
    apply(doc, change);
    if (applied)
        *applied = *change;
    return 1;
}

int editor_doc_paint(struct EditorDocument* doc, int layer, int x, int y, int screen,
    struct EditorChange* applied)
{
    struct EditorChange change = { 0 };
    if (!doc || layer < 0 || layer >= 3 || x < 0 || x >= doc->width || y < 0 || y >= doc->height || screen < 0 || screen >= doc->placeable_screen_count)
        return 0;
    change.kind = EDITOR_CHANGE_PAINT;
    change.index = layer * doc->width * doc->height + y * doc->width + x;
    change.before_screen = doc->layout[change.index];
    change.after_screen = (uint8_t)screen;
    if (change.before_screen == change.after_screen)
        return 0;
    return commit(doc, &change, applied);
}

int editor_doc_place(struct EditorDocument* doc, int x, int y, int type, int id,
    int subtype, struct EditorChange* applied)
{
    struct EditorChange change = { 0 };
    if (!doc || doc->normal_count >= EDITOR_MAX_NORMAL || x < INT16_MIN || x > INT16_MAX || y < INT16_MIN || y > INT16_MAX || !object_type_valid(type) || id < 0 || id > 255 || subtype < 0 || subtype > 255 || !supported_template(doc, type, id, subtype))
        return 0;
    change.kind = EDITOR_CHANGE_OBJECT;
    change.index = doc->normal_count;
    change.before_object = (struct EditorObject) { 0x80, id, subtype, type, x, y };
    change.after_object = (struct EditorObject) { 0, id, subtype, type, x, y };
    return commit(doc, &change, applied);
}

int editor_doc_set_object(struct EditorDocument* doc, int index, int x, int y,
    int type, int id, int subtype, struct EditorChange* applied)
{
    struct EditorChange change = { 0 };
    if (!doc || index < 0 || index >= doc->normal_count || (doc->normal[index].flags & 0x80) || x < INT16_MIN || x > INT16_MAX || y < INT16_MIN || y > INT16_MAX || !object_type_valid(type) || id < 0 || id > 255 || subtype < 0 || subtype > 255 || !supported_template(doc, type, id, subtype))
        return 0;
    change.kind = EDITOR_CHANGE_OBJECT;
    change.index = index;
    change.before_object = doc->normal[index];
    change.after_object = change.before_object;
    change.after_object.x = (int16_t)x;
    change.after_object.y = (int16_t)y;
    change.after_object.type = (uint8_t)type;
    change.after_object.id = (uint8_t)id;
    change.after_object.subtype = (uint8_t)subtype;
    change.after_object.flags &= (uint8_t)~1;
    if (memcmp(&change.before_object, &change.after_object, sizeof(change.before_object)) == 0)
        return 0;
    return commit(doc, &change, applied);
}

int editor_doc_move(struct EditorDocument* doc, int index, int x, int y,
    struct EditorChange* applied)
{
    if (!doc || index < 0 || index >= doc->normal_count)
        return 0;
    return editor_doc_set_object(doc, index, x, y, doc->normal[index].type,
        doc->normal[index].id, doc->normal[index].subtype, applied);
}

int editor_doc_delete(struct EditorDocument* doc, int index,
    struct EditorChange* applied)
{
    struct EditorChange change = { 0 };
    if (!doc || index < 0 || index >= doc->normal_count || (doc->normal[index].flags & 0x80))
        return 0;
    change.kind = EDITOR_CHANGE_OBJECT;
    change.index = index;
    change.before_object = doc->normal[index];
    change.after_object = change.before_object;
    change.after_object.flags |= 0x80;
    return commit(doc, &change, applied);
}

int editor_doc_palette(struct EditorDocument* doc, int source, int color,
    int value, int merge, int group, struct EditorChange* applied)
{
    struct EditorChange change = { 0 };
    struct EditorChange* last = NULL;
    const struct EditorPaletteSet* set;
    if (!doc || !doc->palettes || value < 0 || value > 0xffff)
        return 0;
    set = doc->palettes;
    if (source < 0 || source >= set->count || color < 0 || (uint32_t)color >= set->sources[source].colors)
        return 0;
    change.kind = EDITOR_CHANGE_PALETTE;
    change.index = color;
    change.palette_source = source;
    change.before_color = set->sources[source].edited[color];
    change.after_color = (uint16_t)value;
    change.group = group;
    if (change.before_color == change.after_color)
        return 0;
    if (merge && doc->history_pos == doc->history_count) {
        for (int i = doc->history_pos - 1; i >= 0; i--) {
            struct EditorChange* step = &doc->history[i];
            if (step->kind == EDITOR_CHANGE_PALETTE && step->palette_source == source && step->index == color && step->group == group) {
                last = step;
                break;
            }
            if (!group || step->group != group)
                break;
        }
    }
    if (last) {
        apply(doc, &change);
        if (applied)
            *applied = change;
        last->after_color = change.after_color;
        if (last->after_color == last->before_color) {
            memmove(last, last + 1,
                (size_t)(&doc->history[doc->history_pos] - (last + 1)) * sizeof(*last));
            doc->history_count = --doc->history_pos;
        }
        return 1;
    }
    return commit(doc, &change, applied);
}

void editor_doc_forget_palette_history(struct EditorDocument* doc)
{
    int kept = 0, kept_pos = 0;
    if (!doc)
        return;
    for (int i = 0; i < doc->history_count; i++) {
        if (doc->history[i].kind == EDITOR_CHANGE_PALETTE)
            continue;
        if (i < doc->history_pos)
            kept_pos++;
        doc->history[kept++] = doc->history[i];
    }
    doc->history_count = kept;
    doc->history_pos = kept_pos;
}

static struct EditorChange reversed(struct EditorChange change)
{
    uint8_t screen = change.before_screen;
    struct EditorObject object = change.before_object;
    uint16_t color = change.before_color;
    change.before_screen = change.after_screen;
    change.after_screen = screen;
    change.before_object = change.after_object;
    change.after_object = object;
    change.before_color = change.after_color;
    change.after_color = color;
    return change;
}

int editor_doc_undo(struct EditorDocument* doc, struct EditorChange* applied)
{
    struct EditorChange change;
    if (!doc || doc->history_pos <= 0)
        return 0;
    do {
        change = reversed(doc->history[--doc->history_pos]);
        apply(doc, &change);
    } while (change.group && doc->history_pos > 0 && doc->history[doc->history_pos - 1].group == change.group);
    if (applied)
        *applied = change;
    return 1;
}

int editor_doc_redo(struct EditorDocument* doc, struct EditorChange* applied)
{
    struct EditorChange change;
    if (!doc || doc->history_pos >= doc->history_count)
        return 0;
    do {
        change = doc->history[doc->history_pos++];
        apply(doc, &change);
    } while (change.group && doc->history_pos < doc->history_count && doc->history[doc->history_pos].group == change.group);
    if (applied)
        *applied = change;
    return 1;
}

static int catalog_first(const struct EditorDocument* doc, int index)
{
    const struct EditorObject* object = &doc->templates[index];
    for (int i = 0; i < index; i++) {
        const struct EditorObject* prior = &doc->templates[i];
        if (prior->type == object->type && prior->id == object->id && prior->subtype == object->subtype)
            return 0;
    }
    return 1;
}

int editor_doc_catalog_count(const struct EditorDocument* doc)
{
    if (!doc)
        return 0;
    int count = 0;
    for (int i = 0; i < doc->base_normal_count; i++)
        count += catalog_first(doc, i);
    return count;
}

int editor_doc_catalog_get(const struct EditorDocument* doc, int catalog_index,
    struct EditorObject* object)
{
    if (!doc || !object || catalog_index < 0)
        return 0;
    for (int i = 0; i < doc->base_normal_count; i++) {
        if (catalog_first(doc, i) && catalog_index-- == 0) {
            *object = doc->templates[i];
            return 1;
        }
    }
    return 0;
}

int editor_doc_catalog_index(const struct EditorDocument* doc, int type, int id,
    int subtype)
{
    if (!doc)
        return -1;
    int catalog_index = 0;
    for (int i = 0; i < doc->base_normal_count; i++) {
        if (!catalog_first(doc, i))
            continue;
        const struct EditorObject* object = &doc->templates[i];
        if (object->type == type && object->id == id && object->subtype == subtype)
            return catalog_index;
        catalog_index++;
    }
    return -1;
}

int editor_doc_catalog_wrap(const struct EditorDocument* doc, int index)
{
    int count = editor_doc_catalog_count(doc);
    if (!count)
        return -1;
    int wrapped = index % count;
    return wrapped < 0 ? wrapped + count : wrapped;
}

static void set_error(char* error, size_t capacity, const char* message)
{
    if (error && capacity)
        snprintf(error, capacity, "%s", message);
}

static int document_path(const struct EditorDocument* doc, const char* directory,
    char* path, size_t capacity)
{
    if (!directory || !*directory || strlen(directory) > 900 || (mkdir(directory, 0777) != 0 && errno != EEXIST))
        return 0;
    int written = snprintf(path, capacity, "%s/stage-%d-%d.mmx4ed",
        directory, doc->stage, doc->substage);
    return written > 0 && (size_t)written < capacity;
}

static void put32(uint8_t* target, uint32_t value)
{
    target[0] = (uint8_t)value;
    target[1] = (uint8_t)(value >> 8);
    target[2] = (uint8_t)(value >> 16);
    target[3] = (uint8_t)(value >> 24);
}

static uint32_t get32(const uint8_t* source)
{
    return (uint32_t)source[0] | ((uint32_t)source[1] << 8) | ((uint32_t)source[2] << 16) | ((uint32_t)source[3] << 24);
}

int editor_doc_save(const struct EditorDocument* doc, const char* directory,
    char* error, size_t error_capacity)
{
    char path[1024], temporary[1040];
    uint8_t header[40] = { 0 };
    FILE* file;
    int fd, ok;
    if (!doc || !document_path(doc, directory, path, sizeof(path))) {
        set_error(error, error_capacity, "Invalid project directory");
        return 0;
    }
    snprintf(temporary, sizeof(temporary), "%s.tmp.XXXXXX", path);
    fd = mkstemp(temporary);
    if (fd < 0) {
        set_error(error, error_capacity, "Unable to create temporary document");
        return 0;
    }
    file = fdopen(fd, "wb");
    if (!file) {
        close(fd);
        unlink(temporary);
        set_error(error, error_capacity, "Unable to open temporary document");
        return 0;
    }
    memcpy(header, "MMX4ED01", 8);
    put32(header + 8, 1);
    put32(header + 12, (uint32_t)doc->width | ((uint32_t)doc->height << 16));
    put32(header + 16, (uint32_t)doc->screen_count);
    put32(header + 20, (uint32_t)doc->normal_count);
    put32(header + 24, (uint32_t)doc->start_count);
    put32(header + 28, (uint32_t)doc->base_fingerprint);
    put32(header + 32, (uint32_t)(doc->base_fingerprint >> 32));
    put32(header + 36, (uint32_t)doc->stage | ((uint32_t)doc->substage << 8));
    ok = fwrite(header, sizeof(header), 1, file) == 1 && fwrite(doc->layout, (size_t)doc->width * doc->height * 3, 1, file) == 1 && fwrite(doc->normal, sizeof(doc->normal[0]), (size_t)doc->normal_count, file) == (size_t)doc->normal_count && fwrite(doc->start, sizeof(doc->start[0]), (size_t)doc->start_count, file) == (size_t)doc->start_count && fflush(file) == 0 && fsync(fd) == 0;
    if (fclose(file) != 0)
        ok = 0;
    if (ok && rename(temporary, path) == 0) {
        set_error(error, error_capacity, "");
        return 1;
    }
    unlink(temporary);
    set_error(error, error_capacity, "Unable to save document");
    return 0;
}

int editor_doc_load(struct EditorDocument* doc, const char* directory,
    char* error, size_t error_capacity)
{
    char path[1024];
    uint8_t header[40], layout[EDITOR_MAX_CELLS * 3];
    struct EditorObject normal[EDITOR_MAX_NORMAL], start[EDITOR_MAX_START];
    FILE* file;
    uint64_t fingerprint;
    int normal_count, start_count;
    if (!doc || !document_path(doc, directory, path, sizeof(path))) {
        set_error(error, error_capacity, "Invalid project directory");
        return 0;
    }
    file = fopen(path, "rb");
    if (!file) {
        set_error(error, error_capacity, "Document not found");
        return 0;
    }
    if (fread(header, sizeof(header), 1, file) != 1 || memcmp(header, "MMX4ED01", 8) != 0 || get32(header + 8) != 1 || get32(header + 12) != ((uint32_t)doc->width | ((uint32_t)doc->height << 16)) || get32(header + 16) != (uint32_t)doc->screen_count || get32(header + 36) != ((uint32_t)doc->stage | ((uint32_t)doc->substage << 8))) {
        fclose(file);
        set_error(error, error_capacity, "Unsupported document or stage dimensions");
        return 0;
    }
    fingerprint = (uint64_t)get32(header + 28) | ((uint64_t)get32(header + 32) << 32);
    if (fingerprint != doc->base_fingerprint) {
        fclose(file);
        set_error(error, error_capacity, "Base game data fingerprint differs");
        return 0;
    }
    if (get32(header + 20) > EDITOR_MAX_NORMAL || get32(header + 24) > EDITOR_MAX_START) {
        fclose(file);
        set_error(error, error_capacity, "Document record count exceeds editor limit");
        return 0;
    }
    normal_count = (int)get32(header + 20);
    start_count = (int)get32(header + 24);
    if (fread(layout, (size_t)doc->width * doc->height * 3, 1, file) != 1 || fread(normal, sizeof(normal[0]), (size_t)normal_count, file) != (size_t)normal_count || fread(start, sizeof(start[0]), (size_t)start_count, file) != (size_t)start_count || fgetc(file) != EOF) {
        fclose(file);
        set_error(error, error_capacity, "Document is truncated or invalid");
        return 0;
    }
    fclose(file);
    for (int i = 0; i < doc->width * doc->height * 3; i++) {
        if (layout[i] >= doc->screen_count || (layout[i] >= doc->placeable_screen_count && layout[i] != doc->base_layout[i])) {
            set_error(error, error_capacity, "Document uses an unavailable screen");
            return 0;
        }
    }
    for (int i = 0; i < normal_count; i++) {
        if (!object_type_valid(normal[i].type) || !supported_template(doc, normal[i].type, normal[i].id, normal[i].subtype)) {
            set_error(error, error_capacity, "Document uses an unsupported object");
            return 0;
        }
    }
    for (int i = 0; i < start_count; i++) {
        if (!object_type_valid(start[i].type)) {
            set_error(error, error_capacity, "Document uses an invalid start object");
            return 0;
        }
    }
    memcpy(doc->layout, layout, (size_t)doc->width * doc->height * 3);
    memcpy(doc->normal, normal, (size_t)normal_count * sizeof(normal[0]));
    memcpy(doc->start, start, (size_t)start_count * sizeof(start[0]));
    doc->normal_count = normal_count;
    doc->start_count = start_count;
    doc->normal[normal_count] = (struct EditorObject) { 0, 0, 0, 0xff, 0, 0 };
    doc->start[start_count] = (struct EditorObject) { 0, 0, 0, 0xff, 0, 0 };
    doc->history_count = doc->history_pos = 0;
    doc->revision++;
    set_error(error, error_capacity, "");
    return 1;
}

#include "editor_controller.h"
#include "editor_palette.h"

#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

static void set_error(char* error, size_t capacity, const char* message)
{
    if (error && capacity)
        snprintf(error, capacity, "%s", message);
}

static int patch_path(const char* directory, int create, char* path, size_t capacity)
{
    int written;
    if (!directory || !*directory || strlen(directory) > 900)
        return 0;
    if (create && mkdir(directory, 0777) != 0 && errno != EEXIST)
        return 0;
    written = snprintf(path, capacity, "%s/%s", directory, EDITOR_PALETTE_PATCH_NAME);
    return written > 0 && (size_t)written < capacity;
}

static void palettes_changed(const struct EditorHost* host)
{
    if (host && host->palettes_changed)
        host->palettes_changed(host->context);
}

int editor_action_apply(struct EditorDocument* doc, const struct EditorHost* host,
    const struct EditorAction* action, char* error, size_t error_capacity)
{
    struct EditorChange change;
    char path[1024];
    int changed = 0;
    if (!doc || !action) {
        set_error(error, error_capacity, "Invalid editor action");
        return 0;
    }
    const int* a = action->args;
    switch (action->kind) {
    case EDITOR_ACTION_PAINT:
        changed = editor_doc_paint(doc, a[0], a[1], a[2], a[3], &change);
        break;
    case EDITOR_ACTION_PLACE:
        changed = editor_doc_place(doc, a[0], a[1], a[2], a[3], a[4], &change);
        break;
    case EDITOR_ACTION_MOVE:
        changed = editor_doc_move(doc, a[0], a[1], a[2], &change);
        break;
    case EDITOR_ACTION_SET_OBJECT:
        changed = editor_doc_set_object(doc, a[0], a[1], a[2], a[3], a[4], a[5], &change);
        break;
    case EDITOR_ACTION_DELETE:
        changed = editor_doc_delete(doc, a[0], &change);
        break;
    case EDITOR_ACTION_UNDO:
        changed = editor_doc_undo(doc, &change);
        break;
    case EDITOR_ACTION_REDO:
        changed = editor_doc_redo(doc, &change);
        break;
    case EDITOR_ACTION_SPAWN_NOW:
        if (host && host->spawn_now)
            host->spawn_now(host->context);
        set_error(error, error_capacity, "");
        return 1;
    case EDITOR_ACTION_RESTART:
        if (host && host->restart)
            host->restart(host->context);
        set_error(error, error_capacity, "");
        return 1;
    case EDITOR_ACTION_SAVE:
        return editor_doc_save(doc, action->directory, error, error_capacity);
    case EDITOR_ACTION_LOAD:
        if (!editor_doc_load(doc, action->directory, error, error_capacity))
            return 0;
        if (host && host->document_loaded)
            host->document_loaded(host->context, doc);
        if (host && host->restart)
            host->restart(host->context);
        set_error(error, error_capacity, "");
        return 1;
    case EDITOR_ACTION_PALETTE:
        changed = editor_doc_palette(doc, a[0], a[1], a[2], a[3], a[4], &change);
        break;
    case EDITOR_ACTION_PALETTE_SAVE:
        if (!doc->palettes || !patch_path(action->directory, 1, path, sizeof(path))) {
            set_error(error, error_capacity, "Invalid project directory");
            return 0;
        }
        return editor_palette_save(doc->palettes, path, error, error_capacity);
    case EDITOR_ACTION_PALETTE_LOAD:
        if (!doc->palettes || !patch_path(action->directory, 0, path, sizeof(path))) {
            set_error(error, error_capacity, "Invalid project directory");
            return 0;
        }
        if (!editor_palette_load(doc->palettes, path, error, error_capacity))
            return 0;
        editor_doc_forget_palette_history(doc);
        doc->revision++;
        palettes_changed(host);
        return 1;
    default:
        set_error(error, error_capacity, "Unknown editor action");
        return 0;
    }
    if (!changed) {
        set_error(error, error_capacity, "Edit had no effect or is invalid");
        return 0;
    }
    if (host) {
        if (change.kind == EDITOR_CHANGE_PAINT && host->screen_changed)
            host->screen_changed(host->context, change.index, change.after_screen);
        else if (change.kind == EDITOR_CHANGE_OBJECT && host->object_changed)
            host->object_changed(host->context, change.index, &doc->normal[change.index]);
        else if (change.kind == EDITOR_CHANGE_PALETTE)
            palettes_changed(host);
    }
    set_error(error, error_capacity, "");
    return 1;
}

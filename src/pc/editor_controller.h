#ifndef MMX4_EDITOR_CONTROLLER_H
#define MMX4_EDITOR_CONTROLLER_H

#include "editor_document.h"

enum EditorActionKind {
    EDITOR_ACTION_PAINT = 1,
    EDITOR_ACTION_PLACE,
    EDITOR_ACTION_MOVE,
    EDITOR_ACTION_SET_OBJECT,
    EDITOR_ACTION_DELETE,
    EDITOR_ACTION_UNDO,
    EDITOR_ACTION_REDO,
    EDITOR_ACTION_SPAWN_NOW,
    EDITOR_ACTION_RESTART,
    EDITOR_ACTION_SAVE,
    EDITOR_ACTION_LOAD,
    EDITOR_ACTION_PALETTE,
    EDITOR_ACTION_PALETTE_SAVE,
    EDITOR_ACTION_PALETTE_LOAD
};

#define EDITOR_PALETTE_PATCH_NAME "palettes.mmx4pal"

struct EditorAction {
    enum EditorActionKind kind;
    int args[6];
    const char* directory;
};

struct EditorHost {
    void* context;
    void (*screen_changed)(void* context, int index, uint8_t screen);
    void (*object_changed)(void* context, int index, const struct EditorObject* object);
    void (*spawn_now)(void* context);
    void (*document_loaded)(void* context, const struct EditorDocument* document);
    void (*restart)(void* context);
    void (*palettes_changed)(void* context);
};

int editor_action_apply(struct EditorDocument* doc, const struct EditorHost* host,
    const struct EditorAction* action, char* error, size_t error_capacity);

#endif

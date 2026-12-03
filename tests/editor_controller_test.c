#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE
#include "editor_controller.h"
#include "editor_palette.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct FakeHost {
    uint8_t live_layout[12];
    struct EditorObject live_objects[EDITOR_MAX_NORMAL + 1];
    int screen_calls, object_calls, spawn_calls, load_calls, restart_calls;
    int palette_calls;
};

static void palettes_changed(void* context) { ((struct FakeHost*)context)->palette_calls++; }

static void screen_changed(void* context, int index, uint8_t screen)
{
    struct FakeHost* fake = context;
    fake->live_layout[index] = screen;
    fake->screen_calls++;
}

static void object_changed(void* context, int index, const struct EditorObject* object)
{
    struct FakeHost* fake = context;
    fake->live_objects[index] = *object;
    fake->object_calls++;
}

static void spawn_now(void* context) { ((struct FakeHost*)context)->spawn_calls++; }
static void restart(void* context) { ((struct FakeHost*)context)->restart_calls++; }
static void document_loaded(void* context, const struct EditorDocument* doc)
{
    struct FakeHost* fake = context;
    memcpy(fake->live_layout, doc->layout, sizeof(fake->live_layout));
    memcpy(fake->live_objects, doc->normal,
        (size_t)(doc->normal_count + 1) * sizeof(doc->normal[0]));
    fake->load_calls++;
}

int main(void)
{
    const uint8_t layout[12] = { 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3 };
    const struct EditorObject normal[1] = { { 0, 3, 0, 0, 40, 80 } };
    const struct EditorObject start[1] = { { 0, 2, 0, 3, 16, 16 } };
    struct EditorDocument doc;
    struct FakeHost fake = { 0 };
    struct EditorHost host = { &fake, screen_changed, object_changed,
        spawn_now, document_loaded, restart, palettes_changed };
    struct EditorAction action = { 0 };
    char error[160];
    char directory[] = "/tmp/mmx4-editor-controller-XXXXXX";
    assert(mkdtemp(directory));
    assert(editor_doc_init(&doc, 0, 0, 2, 2, 4, 4, layout, normal, 1, start, 1, 99));
    memcpy(fake.live_layout, doc.layout, sizeof(fake.live_layout));
    fake.live_objects[0] = normal[0];

    action = (struct EditorAction) { .kind = EDITOR_ACTION_PAINT, .args = { 0, 1, 0, 3 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.layout[1] == 3 && fake.live_layout[1] == 3 && fake.screen_calls == 1);
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.screen_calls == 1);

    action = (struct EditorAction) { .kind = EDITOR_ACTION_PLACE, .args = { 100, 150, 0, 3, 0 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.normal_count == 2 && fake.live_objects[1].x == 100 && fake.object_calls == 1);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_MOVE, .args = { 1, 110, 160 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_objects[1].x == 110 && fake.object_calls == 2);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_SET_OBJECT,
        .args = { 1, 120, 170, 0, 3, 0 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_objects[1].x == 120 && fake.live_objects[1].y == 170);
    assert(fake.live_objects[1].type == 0 && fake.live_objects[1].id == 3);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_MOVE, .args = { 1, 40000, 0 } };
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_objects[1].x == 120);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_DELETE, .args = { 1 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_objects[1].flags & 0x80);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_UNDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(!(fake.live_objects[1].flags & 0x80));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_REDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_objects[1].flags & 0x80);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_SPAWN_NOW };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.spawn_calls == 1);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_RESTART };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.restart_calls == 1 && fake.live_layout[1] == 3);

    action = (struct EditorAction) { .kind = EDITOR_ACTION_SAVE, .directory = directory };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PAINT, .args = { 0, 1, 0, 2 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_layout[1] == 2);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_LOAD, .directory = directory };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.layout[1] == 3 && fake.live_layout[1] == 3);
    assert(fake.load_calls == 1 && fake.restart_calls == 2);

    static struct EditorPaletteSet palettes;
    static uint16_t live_palette[2 * 16];
    for (int i = 0; i < 32; i++)
        live_palette[i] = (uint16_t)(i * 1000 & 0x7fff);
    editor_palette_init(&palettes);
    assert(editor_palette_register(&palettes, EDITOR_PALETTE_ARC, 9, 40,
               "ARC/PL00_U.ARC", 2000, 0x800, live_palette, 32, error, sizeof(error))
        == 0);
    doc.palettes = &palettes;
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 17, 0x7c1f } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[17] == 0x7c1f && fake.palette_calls == 1);
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 1, 0, 1 } };
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PAINT, .args = { 0, 0, 0, 2 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_UNDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.live_layout[0] == 1 && live_palette[17] == 0x7c1f);
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[17] == 17000 && fake.palette_calls == 2);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_REDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[17] == 0x7c1f && fake.palette_calls == 3);

    int steps = doc.history_pos;
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 18, 100, 0 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 18, 200, 1 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.history_count == steps + 1 && live_palette[18] == 200);
    assert(doc.history[steps].before_color == 18000 && doc.history[steps].after_color == 200);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 18, 18000, 1 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.history_count == steps && live_palette[18] == 18000);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 19, 5, 1 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(doc.history_count == steps + 1);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_UNDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[19] == 19000);

    static uint16_t twin_palette[16];
    memcpy(twin_palette, live_palette, sizeof(twin_palette));
    assert(editor_palette_register(&palettes, EDITOR_PALETTE_ARC, 5, 12,
               "ARC/COL00_0X.ARC", 1000, 0x800, twin_palette, 16, error, sizeof(error))
        == 1);
    for (int pass = 0; pass < 2; pass++) {
        for (int source = 0; source < 2; source++) {
            action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE,
                .args = { source, 4, pass ? 0x2222 : 0x1111, pass, 7 } };
            assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
        }
    }
    assert(live_palette[4] == 0x2222 && twin_palette[4] == 0x2222);
    assert(doc.history_count == steps + 2);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_UNDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[4] == 4000 && twin_palette[4] == 4000 && doc.history_pos == steps);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_REDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[4] == 0x2222 && twin_palette[4] == 0x2222);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_UNDO };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(fake.palette_calls == 15);

    action = (struct EditorAction) { .kind = EDITOR_ACTION_PAINT, .args = { 0, 1, 1, 2 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));

    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE_SAVE, .directory = directory };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE, .args = { 0, 2, 0x0003 } };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE_LOAD, .directory = directory };
    assert(editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    assert(live_palette[2] == 2000 && live_palette[17] == 0x7c1f && fake.palette_calls == 17);
    assert(doc.history_count == 1 && doc.history_pos == 1);
    assert(doc.history[0].kind == EDITOR_CHANGE_PAINT);
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE_LOAD, .directory = "" };
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));
    action = (struct EditorAction) { .kind = EDITOR_ACTION_PALETTE_SAVE, .directory = NULL };
    assert(!editor_action_apply(&doc, &host, &action, error, sizeof(error)));

    char file[512];
    snprintf(file, sizeof(file), "%s/stage-0-0.mmx4ed", directory);
    assert(unlink(file) == 0);
    snprintf(file, sizeof(file), "%s/" EDITOR_PALETTE_PATCH_NAME, directory);
    assert(unlink(file) == 0 && rmdir(directory) == 0);
    puts("editor controller tests passed");
    return 0;
}

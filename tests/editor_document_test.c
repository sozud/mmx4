#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE
#include "editor_document.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const uint8_t base_layout[12] = { 1, 1, 1, 1, 2, 2, 2, 2, 3, 3, 3, 3 };
static const struct EditorObject base_normal[2] = {
    { 0, 3, 0, 0, 40, 80 }, { 0x10, 4, 1, 1, 120, 80 }
};
static const struct EditorObject base_start[1] = { { 0, 2, 0, 3, 16, 16 } };

static struct EditorDocument fresh(uint64_t asset)
{
    struct EditorDocument doc;
    assert(editor_doc_init(&doc, 0, 0, 2, 2, 4, 4, base_layout,
        base_normal, 2, base_start, 1, asset));
    return doc;
}

static void test_paint_and_history(void)
{
    struct EditorDocument doc = fresh(11);
    struct EditorChange change;
    assert(doc.normal_count == 2 && doc.start_count == 1);
    assert(doc.normal[2].type == 0xff && doc.start[1].type == 0xff);
    assert(!editor_doc_paint(&doc, 0, -1, 0, 2, &change));
    assert(!editor_doc_paint(&doc, 3, 0, 0, 2, &change));
    assert(!editor_doc_paint(&doc, 0, 0, 0, 4, &change));
    assert(editor_doc_paint(&doc, 0, 1, 0, 2, &change));
    assert(change.kind == EDITOR_CHANGE_PAINT && change.index == 1);
    assert(change.before_screen == 1 && change.after_screen == 2);
    assert(doc.layout[1] == 2 && doc.layout[5] == 2);
    assert(editor_doc_undo(&doc, &change));
    assert(change.before_screen == 2 && change.after_screen == 1 && doc.layout[1] == 1);
    assert(editor_doc_redo(&doc, &change));
    assert(doc.layout[1] == 2);
    assert(editor_doc_undo(&doc, &change));
    assert(editor_doc_paint(&doc, 0, 0, 0, 3, &change));
    assert(!editor_doc_redo(&doc, &change));
}

static void test_objects_and_history(void)
{
    struct EditorDocument doc = fresh(12);
    struct EditorChange change;
    assert(!editor_doc_place(&doc, 10, 20, 0, 99, 0, &change));
    assert(!editor_doc_place(&doc, 40000, 20, 0, 3, 0, &change));
    assert(editor_doc_place(&doc, 100, 150, 0, 3, 0, &change));
    assert(change.kind == EDITOR_CHANGE_OBJECT && change.index == 2);
    assert(doc.normal_count == 3 && doc.normal[2].x == 100 && doc.normal[3].type == 0xff);
    assert(editor_doc_move(&doc, 2, 110, 160, &change));
    assert(change.before_object.x == 100 && change.after_object.x == 110);
    assert(doc.normal[2].x == 110);
    assert(editor_doc_delete(&doc, 2, &change));
    assert(doc.normal[2].flags & 0x80);
    assert(!editor_doc_move(&doc, 2, 120, 160, &change));
    assert(editor_doc_undo(&doc, &change));
    assert(!(doc.normal[2].flags & 0x80) && doc.normal[2].x == 110);
    assert(editor_doc_undo(&doc, &change));
    assert(doc.normal[2].x == 100);
    assert(editor_doc_undo(&doc, &change));
    assert(doc.normal[2].flags & 0x80);
    assert(editor_doc_redo(&doc, &change));
    assert(!(doc.normal[2].flags & 0x80));
    assert(editor_doc_set_object(&doc, 2, 80, 90, 1, 4, 1, &change));
    assert(doc.normal[2].type == 1 && doc.normal[2].id == 4);
    assert(!editor_doc_set_object(&doc, 2, 80, 90, 7, 4, 1, &change));
    assert(doc.start_count == 1 && doc.start[0].type == 3 && doc.start[1].type == 0xff);
}

static void test_save_load(void)
{
    struct EditorDocument doc = fresh(13), loaded = fresh(13), mismatch = fresh(14);
    struct EditorChange change;
    char path[] = "/tmp/mmx4-editor-doc-XXXXXX";
    char error[160];
    assert(mkdtemp(path));
    assert(editor_doc_paint(&doc, 0, 0, 0, 2, &change));
    assert(editor_doc_place(&doc, 90, 100, 0, 3, 0, &change));
    assert(editor_doc_delete(&doc, 1, &change));
    assert(editor_doc_save(&doc, path, error, sizeof(error)));
    assert(editor_doc_load(&loaded, path, error, sizeof(error)));
    assert(loaded.layout[0] == 2 && loaded.normal_count == 3);
    assert(loaded.normal[1].flags & 0x80);
    assert(loaded.normal[2].x == 90 && loaded.normal[3].type == 0xff);
    assert(loaded.start_count == 1 && loaded.start[1].type == 0xff);
    assert(!editor_doc_load(&mismatch, path, error, sizeof(error)));
    assert(strstr(error, "fingerprint") && mismatch.layout[0] == 1);
    char file[512];
    snprintf(file, sizeof(file), "%s/stage-0-0.mmx4ed", path);
    FILE* stream = fopen(file, "wb");
    assert(stream && fwrite("bad", 1, 3, stream) == 3);
    assert(fclose(stream) == 0);
    assert(!editor_doc_load(&loaded, path, error, sizeof(error)));
    assert(loaded.layout[0] == 2 && loaded.normal_count == 3);
    assert(unlink(file) == 0 && rmdir(path) == 0);
}

static void test_catalog(void)
{
    struct EditorDocument doc = fresh(15);
    struct EditorObject object;
    assert(editor_doc_catalog_count(&doc) == 2);
    assert(editor_doc_catalog_get(&doc, 0, &object));
    assert(object.type == 0 && object.id == 3 && object.subtype == 0);
    assert(editor_doc_catalog_get(&doc, 1, &object));
    assert(object.type == 1 && object.id == 4 && object.subtype == 1);
    assert(!editor_doc_catalog_get(&doc, 2, &object));
    assert(editor_doc_catalog_index(&doc, 1, 4, 1) == 1);
    assert(editor_doc_catalog_index(&doc, 0, 99, 0) == -1);
    assert(editor_doc_catalog_wrap(&doc, -2) == 0);
    assert(editor_doc_catalog_wrap(&doc, -1) == 1);
    assert(editor_doc_catalog_wrap(&doc, 2) == 0);
    assert(editor_doc_catalog_wrap(&doc, 3) == 1);
    assert(editor_doc_place(&doc, 100, 100, 0, 3, 0, NULL));
    assert(editor_doc_catalog_count(&doc) == 2);
}

static void test_multiple_stage_documents(void)
{
    const struct {
        int stage, substage, width, height, archive_screens,
            layout_ids;
    } cases[] = {
        { 0, 1, 32, 8, 157, 157 }, { 1, 0, 28, 9, 121, 123 }
    };
    char directory[] = "/tmp/mmx4-editor-stages-XXXXXX";
    assert(mkdtemp(directory));
    for (size_t i = 0; i < sizeof(cases) / sizeof(cases[0]); i++) {
        const int stage = cases[i].stage, substage = cases[i].substage;
        const int width = cases[i].width, height = cases[i].height;
        uint8_t layout[EDITOR_MAX_CELLS * 3] = { 0 };
        const struct EditorObject normal[] = {
            { 0, (uint8_t)(20 + stage + substage), 0, 0, 32, 64 }
        };
        const struct EditorObject start[] = { { 0, 2, 0, 3, 16, 16 } };
        struct EditorDocument doc, loaded;
        char path[512], error[160];
        memset(layout, 1, (size_t)width * height * 3);
        if (stage == 1) {
            layout[3] = 121;
            layout[4] = 122;
        }
        assert(editor_doc_init(&doc, stage, substage, width, height,
            cases[i].layout_ids, cases[i].archive_screens,
            layout, normal, 1, start, 1, 100 + i));
        assert(editor_doc_init(&loaded, stage, substage, width, height,
            cases[i].layout_ids, cases[i].archive_screens,
            layout, normal, 1, start, 1, 100 + i));
        assert(doc.placeable_screen_count == cases[i].archive_screens);
        if (stage == 1) {
            assert(!editor_doc_paint(&doc, 0, 0, 0, 121, NULL));
            assert(!editor_doc_paint(&doc, 0, 0, 0, 122, NULL));
        }
        assert(editor_doc_paint(&doc, 0, width - 1, height - 1, 3, NULL));
        assert(editor_doc_place(&doc, 128, 160, 0, normal[0].id, 0, NULL));
        assert(editor_doc_save(&doc, directory, error, sizeof(error)));
        snprintf(path, sizeof(path), "%s/stage-%d-%d.mmx4ed", directory,
            stage, substage);
        assert(access(path, F_OK) == 0);
        assert(editor_doc_load(&loaded, directory, error, sizeof(error)));
        assert(loaded.stage == stage && loaded.substage == substage);
        assert(loaded.layout[width * height - 1] == 3);
        if (stage == 1)
            assert(loaded.layout[3] == 121 && loaded.layout[4] == 122);
        assert(loaded.normal_count == 2 && loaded.normal[1].x == 128);
        if (stage == 1) {
            FILE* stream = fopen(path, "r+b");
            assert(stream && fseek(stream, 40 + 5, SEEK_SET) == 0);
            assert(fputc(121, stream) == 121 && fclose(stream) == 0);
            assert(!editor_doc_load(&loaded, directory, error, sizeof(error)));
            assert(strstr(error, "unavailable screen"));
            assert(loaded.layout[5] == 1);
        }
        assert(unlink(path) == 0);
    }
    assert(rmdir(directory) == 0);
}

int main(void)
{
    test_paint_and_history();
    test_objects_and_history();
    test_save_load();
    test_catalog();
    test_multiple_stage_documents();
    puts("editor document tests passed");
    return 0;
}

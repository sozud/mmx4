#ifndef MMX4_EDITOR_ISO_H
#define MMX4_EDITOR_ISO_H

#include <stddef.h>
#include <stdint.h>

#define EDITOR_ISO_MAX_FILES 512
#define EDITOR_ISO_NAME 64

struct EditorIsoFile {
    char path[EDITOR_ISO_NAME];
    uint32_t lba, size;
};

struct EditorIsoIndex {
    struct EditorIsoFile files[EDITOR_ISO_MAX_FILES];
    int count;
};

#ifdef __cplusplus
extern "C" {
#endif

int editor_iso_open(struct EditorIsoIndex* index, const char* path,
    char* error, size_t error_capacity);
const struct EditorIsoFile* editor_iso_by_lba(const struct EditorIsoIndex* index,
    uint32_t lba);
const struct EditorIsoFile* editor_iso_by_path(const struct EditorIsoIndex* index,
    const char* path);

#ifdef __cplusplus
}
#endif

#endif

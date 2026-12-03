#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE
#include "editor_iso.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define RAW 2352
static uint8_t image[40 * RAW];

static uint8_t* sector(int lba) { return image + lba * RAW + 24; }

static void put32(uint8_t* p, uint32_t v)
{
    p[0] = (uint8_t)v;
    p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16);
    p[3] = (uint8_t)(v >> 24);
}

static int record(uint8_t* p, const char* name, uint32_t lba, uint32_t size, int directory)
{
    size_t name_length = name[0] ? strlen(name) : 1;
    int length = (int)(33 + name_length + ((33 + name_length) & 1));
    memset(p, 0, (size_t)length);
    p[0] = (uint8_t)length;
    put32(p + 2, lba);
    put32(p + 10, size);
    p[25] = directory ? 2 : 0;
    p[32] = (uint8_t)name_length;
    memcpy(p + 33, name, name_length);
    return length;
}

static void build_image(void)
{
    uint8_t* pvd = sector(16);
    pvd[0] = 1;
    memcpy(pvd + 1, "CD001", 5);
    record(pvd + 156, "\0", 18, 2048, 1);
    uint8_t* root = sector(18);
    int offset = 0;
    offset += record(root + offset, "\0", 18, 2048, 1);
    offset += record(root + offset, "\1", 18, 2048, 1);
    offset += record(root + offset, "ARC", 19, 4096, 1);
    offset += record(root + offset, "SLUS_005.61;1", 22, 0x120000, 0);
    uint8_t* arc = sector(19);
    offset = 0;
    offset += record(arc + offset, "\0", 19, 4096, 1);
    offset += record(arc + offset, "\1", 18, 2048, 1);
    offset += record(arc + offset, "COL00_0X.ARC;1", 30, 6144, 0);
    record(sector(20), "PL00_U.ARC;1", 33, 0xc2800, 0);
}

int main(void)
{
    char directory[] = "/tmp/mmx4-iso-test-XXXXXX";
    char bin[256], cue[256], error[160];
    struct EditorIsoIndex* index = calloc(1, sizeof(*index));
    assert(index && mkdtemp(directory));
    build_image();
    snprintf(bin, sizeof(bin), "%s/disc.bin", directory);
    snprintf(cue, sizeof(cue), "%s/disc.cue", directory);
    FILE* file = fopen(bin, "wb");
    assert(file && fwrite(image, sizeof(image), 1, file) == 1);
    fclose(file);
    file = fopen(cue, "w");
    assert(file);
    fputs("FILE \"disc.bin\" BINARY\n  TRACK 01 MODE2/2352\n    INDEX 01 00:00:00\n", file);
    fclose(file);

    assert(editor_iso_open(index, cue, error, sizeof(error)));
    assert(index->count == 3);
    const struct EditorIsoFile* found = editor_iso_by_lba(index, 30);
    assert(found && strcmp(found->path, "ARC/COL00_0X.ARC") == 0 && found->size == 6144);
    found = editor_iso_by_lba(index, 33);
    assert(found && strcmp(found->path, "ARC/PL00_U.ARC") == 0);
    found = editor_iso_by_path(index, "SLUS_005.61");
    assert(found && found->lba == 22 && found->size == 0x120000);
    assert(!editor_iso_by_lba(index, 31) && !editor_iso_by_path(index, "ARC"));
    assert(editor_iso_open(index, bin, error, sizeof(error)) && index->count == 3);

    memset(sector(16), 0, 8);
    file = fopen(bin, "wb");
    assert(file && fwrite(image, sizeof(image), 1, file) == 1);
    fclose(file);
    assert(!editor_iso_open(index, cue, error, sizeof(error)));
    assert(strstr(error, "ISO9660"));
    unlink(bin);
    assert(!editor_iso_open(index, cue, error, sizeof(error)));
    unlink(cue);
    assert(!editor_iso_open(index, cue, error, sizeof(error)));
    rmdir(directory);
    free(index);
    puts("editor iso tests passed");
    return 0;
}

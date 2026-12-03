#include "editor_iso.h"

#include <stdio.h>
#include <string.h>

#define SECTOR 2048
#define RAW_SECTOR 2352

struct Image {
    FILE* file;
    long sector_size, data_offset;
};

static void set_error(char* error, size_t capacity, const char* message)
{
    if (error && capacity)
        snprintf(error, capacity, "%s", message);
}

static uint32_t le32(const uint8_t* bytes)
{
    return (uint32_t)bytes[0] | ((uint32_t)bytes[1] << 8) | ((uint32_t)bytes[2] << 16) | ((uint32_t)bytes[3] << 24);
}

static int read_sector(const struct Image* image, uint32_t lba, uint8_t* data)
{
    long position = (long)lba * image->sector_size + image->data_offset;
    return fseek(image->file, position, SEEK_SET) == 0 && fread(data, SECTOR, 1, image->file) == 1;
}

static int parse_cue(const char* cue, char* bin, size_t capacity, long* sector_size,
    long* data_offset)
{
    char line[1024];
    FILE* file = fopen(cue, "r");
    int found = 0;
    if (!file)
        return 0;
    *sector_size = RAW_SECTOR;
    *data_offset = 24;
    while (fgets(line, sizeof(line), file)) {
        char* text = line;
        while (*text == ' ' || *text == '\t')
            text++;
        if (!found && strncmp(text, "FILE ", 5) == 0) {
            char* name = strchr(text, '"');
            char* end = name ? strchr(name + 1, '"') : NULL;
            const char* slash = strrchr(cue, '/');
            size_t directory = slash ? (size_t)(slash - cue + 1) : 0;
            if (!end || directory + (size_t)(end - name - 1) + 1 > capacity)
                break;
            memcpy(bin, cue, directory);
            memcpy(bin + directory, name + 1, (size_t)(end - name - 1));
            bin[directory + (size_t)(end - name - 1)] = 0;
            found = 1;
        } else if (found && strncmp(text, "TRACK ", 6) == 0) {
            if (strstr(text, "MODE1/2048")) {
                *sector_size = SECTOR;
                *data_offset = 0;
            } else if (strstr(text, "MODE1/2352")) {
                *data_offset = 16;
            }
            break;
        }
    }
    fclose(file);
    return found;
}

static void add_file(struct EditorIsoIndex* index, const char* path, uint32_t lba,
    uint32_t size)
{
    if (index->count == EDITOR_ISO_MAX_FILES)
        return;
    struct EditorIsoFile* entry = &index->files[index->count++];
    snprintf(entry->path, sizeof(entry->path), "%s", path);
    entry->lba = lba;
    entry->size = size;
}

static void walk(struct EditorIsoIndex* index, const struct Image* image,
    uint32_t lba, uint32_t size, const char* prefix, int depth)
{
    uint8_t data[SECTOR];
    if (depth > 8)
        return;
    for (uint32_t sector = 0; sector * SECTOR < size; sector++) {
        if (!read_sector(image, lba + sector, data))
            return;
        for (uint32_t offset = 0; offset + 33 < SECTOR;) {
            const uint8_t* record = data + offset;
            uint8_t length = record[0];
            uint8_t name_length = record[32];
            char name[EDITOR_ISO_NAME], path[EDITOR_ISO_NAME];
            if (length == 0)
                break;
            if (length < 34 || offset + length > SECTOR || 33u + name_length > length)
                return;
            offset += length;
            if (name_length == 1 && (record[33] == 0 || record[33] == 1))
                continue;
            if (name_length >= sizeof(name))
                continue;
            memcpy(name, record + 33, name_length);
            name[name_length] = 0;
            char* version = strchr(name, ';');
            if (version)
                *version = 0;
            if (snprintf(path, sizeof(path), "%s%s%s", prefix, *prefix ? "/" : "", name) >= (int)sizeof(path))
                continue;
            if (record[25] & 2)
                walk(index, image, le32(record + 2), le32(record + 10), path, depth + 1);
            else
                add_file(index, path, le32(record + 2), le32(record + 10));
        }
    }
}

int editor_iso_open(struct EditorIsoIndex* index, const char* path,
    char* error, size_t error_capacity)
{
    char bin[1024];
    uint8_t data[SECTOR];
    struct Image image = { NULL, RAW_SECTOR, 24 };
    size_t length;
    if (!index || !path) {
        set_error(error, error_capacity, "No disc image");
        return 0;
    }
    memset(index, 0, sizeof(*index));
    length = strlen(path);
    if (length > 4 && strcmp(path + length - 4, ".cue") == 0) {
        if (!parse_cue(path, bin, sizeof(bin), &image.sector_size, &image.data_offset)) {
            set_error(error, error_capacity, "Unable to read the cue sheet");
            return 0;
        }
    } else {
        snprintf(bin, sizeof(bin), "%s", path);
    }
    image.file = fopen(bin, "rb");
    if (!image.file) {
        set_error(error, error_capacity, "Unable to open the disc image");
        return 0;
    }
    if (!(length > 4 && strcmp(path + length - 4, ".cue") == 0) && fseek(image.file, 0, SEEK_END) == 0) {
        long bytes = ftell(image.file);
        if (bytes > 0 && bytes % RAW_SECTOR != 0 && bytes % SECTOR == 0) {
            image.sector_size = SECTOR;
            image.data_offset = 0;
        }
    }
    if (!read_sector(&image, 16, data) || data[0] != 1 || memcmp(data + 1, "CD001", 5) != 0) {
        fclose(image.file);
        set_error(error, error_capacity, "Disc image has no ISO9660 volume");
        return 0;
    }
    walk(index, &image, le32(data + 156 + 2), le32(data + 156 + 10), "", 0);
    fclose(image.file);
    set_error(error, error_capacity, "");
    return index->count > 0;
}

const struct EditorIsoFile* editor_iso_by_lba(const struct EditorIsoIndex* index,
    uint32_t lba)
{
    for (int i = 0; index && i < index->count; i++)
        if (index->files[i].lba == lba)
            return &index->files[i];
    return NULL;
}

const struct EditorIsoFile* editor_iso_by_path(const struct EditorIsoIndex* index,
    const char* path)
{
    for (int i = 0; index && path && i < index->count; i++)
        if (strcmp(index->files[i].path, path) == 0)
            return &index->files[i];
    return NULL;
}

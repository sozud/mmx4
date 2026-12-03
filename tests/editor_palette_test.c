#define _POSIX_C_SOURCE 200809L
#define _DARWIN_C_SOURCE
#include "editor_palette.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static struct EditorPaletteSet set;
static uint16_t working[128 * 16];
static uint16_t bank[4 * 16];
static uint16_t exe[2 * 16];

static void fill(uint16_t* colors, size_t count, uint16_t seed)
{
    for (size_t i = 0; i < count; i++)
        colors[i] = (uint16_t)((seed + i * 37) & 0x7fff);
}

static void load_files(void)
{
    char error[160];
    editor_palette_init(&set);
    fill(working, 128 * 16, 1);
    fill(bank, 4 * 16, 9000);
    fill(exe, 2 * 16, 20000);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 12, "ARC/COL00_0X.ARC",
               1000, 0x800, working, 128 * 16, error, sizeof(error))
        == 0);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 9, 40, "ARC/PL00_U.ARC",
               2000, 0x800, bank, 4 * 16, error, sizeof(error))
        == 1);
    assert(editor_palette_register(&set, EDITOR_PALETTE_EXE, -1, -1, "SLUS_005.61",
               24, 0xe2660, exe, 2 * 16, error, sizeof(error))
        == 2);
    assert(set.working == working && set.working_palettes == 128);
    assert(editor_palette_working_source(&set) == 0);
}

static void test_clut_mapping(void)
{
    assert(editor_palette_from_clut((480u << 6) | 0, 128) == 0);
    assert(editor_palette_from_clut((481u << 6) | 3, 128) == 19);
    assert(editor_palette_from_clut((487u << 6) | 15, 128) == 127);
    assert(editor_palette_from_clut((479u << 6) | 3, 128) == -1);
    assert(editor_palette_from_clut((480u << 6) | 16, 128) == -1);
    assert(editor_palette_from_clut((488u << 6) | 0, 128) == -1);
    assert(editor_palette_attribute_palette(0x00000000) == 64);
    assert(editor_palette_attribute_palette(0x00002500) == 64 + 2 * 16 + 5);
    uint16_t tiles[5] = { 0, 1, 2, 2, 0x4003 };
    uint32_t attributes[4] = { 0, 0x00000100, 0x00001000, 0x00000000 };
    int counts[128];
    editor_palette_tile_users(tiles, 5, attributes, 4, counts, 128);
    assert(counts[65] == 1 && counts[80] == 2 && counts[64] == 1);
    int total = 0;
    for (int i = 0; i < 128; i++)
        total += counts[i];
    assert(total == 4);
}

static void test_tracking_and_live_edits(void)
{
    struct EditorPaletteRef refs[EDITOR_PALETTE_MAX_MATCHES];
    uint16_t before;
    load_files();
    assert(editor_palette_resolve_working(&set, 7, refs, 8) == 1);
    assert(refs[0].source == 0 && refs[0].palette == 7);
    memcpy(&working[19 * 16], &bank[2 * 16], 32);
    assert(editor_palette_resolve_working(&set, 19, refs, 8) == 1);
    assert(refs[0].source == 1 && refs[0].palette == 2);
    working[30 * 16 + 4] ^= 0x1f;
    assert(editor_palette_resolve_working(&set, 30, refs, 8) == 0);
    working[30 * 16 + 4] ^= 0x1f;

    uint16_t col19 = set.sources[0].edited[19 * 16 + 3];
    assert(editor_palette_set_color(&set, 1, 2 * 16 + 3, 0x7c00, &before));
    assert(before == (uint16_t)((9000 + 35 * 37) & 0x7fff));
    assert(bank[2 * 16 + 3] == 0x7c00 && working[19 * 16 + 3] == 0x7c00);
    assert(set.sources[0].edited[19 * 16 + 3] == col19);
    assert(editor_palette_edit_count(&set) == 1);
    assert(!editor_palette_set_color(&set, 1, 2 * 16 + 3, 0x7c00, &before));

    assert(editor_palette_set_color(&set, 0, 19 * 16 + 1, 0x03e0, NULL));
    assert(working[19 * 16 + 1] == bank[2 * 16 + 1]);
    working[7 * 16 + 5] = 0x7fff;
    assert(editor_palette_set_color(&set, 0, 7 * 16 + 5, 0x001f, NULL));
    assert(working[7 * 16 + 5] == 0x7fff);
    assert(editor_palette_set_color(&set, 0, 7 * 16 + 6, 0x0010, NULL));
    assert(working[7 * 16 + 6] == 0x0010);
    memcpy(&working[50 * 16], &working[51 * 16], 32);
    memcpy(&set.sources[0].edited[50 * 16], &working[51 * 16], 32);
    memcpy(&set.sources[0].pristine[50 * 16], &working[51 * 16], 32);
    uint16_t twin = working[50 * 16 + 9];
    assert(editor_palette_set_color(&set, 0, 51 * 16 + 9, 0x0101, NULL));
    assert(working[51 * 16 + 9] == 0x0101 && working[50 * 16 + 9] == twin);
    memcpy(&bank[3 * 16], &working[60 * 16], 32);
    memcpy(&set.sources[1].edited[3 * 16], &working[60 * 16], 32);
    memcpy(&set.sources[1].pristine[3 * 16], &working[60 * 16], 32);
    uint16_t col60 = set.sources[0].edited[60 * 16 + 2];
    assert(editor_palette_set_color(&set, 1, 3 * 16 + 2, 0x0202, NULL));
    assert(working[60 * 16 + 2] == 0x0202 && bank[3 * 16 + 2] == 0x0202);
    assert(set.sources[0].edited[60 * 16 + 2] == col60);

    assert(!editor_palette_set_color(&set, 3, 0, 1, NULL));
    assert(!editor_palette_set_color(&set, 2, 32, 1, NULL));
}

static void test_reload_reapplies_edits(void)
{
    char error[160];
    load_files();
    assert(editor_palette_set_color(&set, 0, 40, 0x1234, NULL));
    fill(working, 128 * 16, 1);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 12, "ARC/COL00_0X.ARC",
               1000, 0x800, working, 128 * 16, error, sizeof(error))
        == 0);
    assert(working[40] == 0x1234 && error[0] == 0);
    fill(working, 128 * 16, 77);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 13, "ARC/COL01_0X.ARC",
               1100, 0x800, working, 128 * 16, error, sizeof(error))
        == 3);
    assert(set.sources[0].live == NULL && editor_palette_working_source(&set) == 3);
    assert(editor_palette_edit_count(&set) == 1);
    fill(working, 128 * 16, 5);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 12, "ARC/COL00_0X.ARC",
               1000, 0x800, working, 128 * 16, error, sizeof(error))
        == 0);
    assert(strstr(error, "dropped") && editor_palette_edit_count(&set) == 0);
}

static char* read_text(const char* path)
{
    static char text[8192];
    FILE* file = fopen(path, "r");
    assert(file);
    size_t count = fread(text, 1, sizeof(text) - 1, file);
    text[count] = 0;
    fclose(file);
    return text;
}

static void write_text(const char* path, const char* text)
{
    FILE* file = fopen(path, "w");
    assert(file);
    fputs(text, file);
    fclose(file);
}

static void test_patch_round_trip(void)
{
    char directory[] = "/tmp/mmx4-palette-test-XXXXXX";
    char path[256], other[256], error[160];
    assert(mkdtemp(directory));
    snprintf(path, sizeof(path), "%s/palettes.mmx4pal", directory);
    snprintf(other, sizeof(other), "%s/other.mmx4pal", directory);

    load_files();
    uint16_t col_old = working[0x21];
    assert(editor_palette_set_color(&set, 0, 0x21, 0x7fff, NULL));
    assert(editor_palette_set_color(&set, 2, 3, 0x0421, NULL));
    assert(editor_palette_save(&set, path, error, sizeof(error)));
    char* text = read_text(path);
    char expected[128];
    assert(strncmp(text, "MMX4PAL 1\n", 10) == 0);
    snprintf(expected, sizeof(expected), "file ARC/COL00_0X.ARC region 0x800 2048 fingerprint %016llx lba 1000 index 12\n",
        (unsigned long long)set.sources[0].fingerprint);
    assert(strstr(text, expected));
    snprintf(expected, sizeof(expected), "patch 0x842 old %02x%02x new ff7f\n",
        col_old & 0xff, col_old >> 8);
    assert(strstr(text, expected));
    assert(strstr(text, "file SLUS_005.61 region 0xe2660 32"));
    assert(strstr(text, "patch 0xe2666 old "));

    load_files();
    assert(working[0x21] == col_old);
    assert(editor_palette_load(&set, path, error, sizeof(error)));
    assert(working[0x21] == 0x7fff && exe[3] == 0x0421);
    assert(editor_palette_edit_count(&set) == 2);
    assert(editor_palette_set_color(&set, 1, 5, 0x0001, NULL));
    assert(editor_palette_load(&set, path, error, sizeof(error)));
    assert(bank[5] == set.sources[1].pristine[5] && editor_palette_edit_count(&set) == 2);

    load_files();
    working[0] ^= 1;
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 12, "ARC/COL00_0X.ARC",
               1000, 0x800, working, 128 * 16, error, sizeof(error))
        == 0);
    assert(!editor_palette_load(&set, path, error, sizeof(error)));
    assert(strstr(error, "ARC/COL00_0X.ARC does not match"));
    assert(editor_palette_edit_count(&set) == 0 && exe[3] != 0x0421);

    load_files();
    snprintf(expected, sizeof(expected),
        "MMX4PAL 1\nfile SLUS_005.61 region 0xe2660 32 fingerprint %016llx lba 24 index -1\n"
        "patch 0xe2662 old 0000 new 1f00\n",
        (unsigned long long)set.sources[2].fingerprint);
    write_text(other, expected);
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    assert(strstr(error, "at 0xe2662"));

    write_text(other, "MMX4PAL 2\n");
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    write_text(other, "MMX4PAL 1\npatch 0x800 old 0000 new 0000\n");
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    assert(strstr(error, "outside a file"));
    write_text(other, "MMX4PAL 1\nfile ARC/X.ARC region 0x800 16 fingerprint 1 lba 0 index -1\n"
                      "patch 0x820 old 0000 new 0000\n");
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    write_text(other, "MMX4PAL 1\nfile ARC/X.ARC region 0x800 16 fingerprint 1 lba 0 index -1\n"
                      "patch 0x802 old 0000 new 0100\npatch 0x802 old 0000 new 0200\n");
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    assert(strstr(error, "twice"));
    write_text(other, "MMX4PAL 1\nbogus\n");
    assert(!editor_palette_load(&set, other, error, sizeof(error)));
    assert(!editor_palette_load(&set, "/nonexistent/palettes.mmx4pal", error, sizeof(error)));

    uint16_t other_col[128 * 16];
    fill(other_col, 128 * 16, 4242);
    uint64_t fingerprint = editor_palette_fingerprint(other_col, 128 * 16);
    snprintf(expected, sizeof(expected),
        "MMX4PAL 1\nfile ARC/COL02_0X.ARC region 0x800 2048 fingerprint %016llx lba 0 index -1\n"
        "patch 0x804 old %02x%02x new 3412\n",
        (unsigned long long)fingerprint,
        other_col[2] & 0xff, other_col[2] >> 8);
    write_text(other, expected);
    load_files();
    assert(editor_palette_load(&set, other, error, sizeof(error)));
    assert(set.deferred_count == 1 && editor_palette_edit_count(&set) == 1);
    assert(editor_palette_save(&set, path, error, sizeof(error)));
    assert(strstr(read_text(path), "patch 0x804 old"));
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 14, "ARC/COL02_0X.ARC",
               1200, 0x800, other_col, 128 * 16, error, sizeof(error))
        == 3);
    assert(other_col[2] == 0x1234 && set.deferred_count == 0 && error[0] == 0);
    load_files();
    assert(editor_palette_load(&set, other, error, sizeof(error)));
    fill(other_col, 128 * 16, 1);
    assert(editor_palette_register(&set, EDITOR_PALETTE_ARC, 5, 14, "ARC/COL02_0X.ARC",
               1200, 0x800, other_col, 128 * 16, error, sizeof(error))
        == 3);
    assert(strstr(error, "skipped") && set.deferred_count == 0);

    unlink(path);
    unlink(other);
    rmdir(directory);
}

int main(void)
{
    test_clut_mapping();
    test_tracking_and_live_edits();
    test_reload_reapplies_edits();
    test_patch_round_trip();
    puts("editor palette tests passed");
    return 0;
}

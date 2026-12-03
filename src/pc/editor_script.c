#include "common.h"
#include "editor_data.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static FILE* script;
static int script_done, wait_frames, script_line, retry, retries, expect_load_failure;
static char current[640];
static int picked_source = -1, picked_palette = -1;
static uint16_t vram_rows[256 * 8];
static int paused;

int mmx4_editor_script_paused(void) { return paused; }

static void fail(const char* message, const char* line)
{
    fprintf(stderr, "MMX4 editor script: FAIL line %d: %s (%s)\n", script_line, message, line);
    fflush(stderr);
    exit(3);
}

static int source_by_name(const char* name)
{
    struct EditorPaletteInfo info;
    for (int s = 0; s < mmx4_editor_palette_source_count(); s++)
        if (mmx4_editor_palette_info(s, 0, &info) && strcmp(info.file, name) == 0)
            return s;
    return -1;
}

static void write_shot(const char* path, const char* line)
{
    static uint16_t pixels[320 * 240];
    RECT rect = { cur_draw_info->dispenv.disp.x, cur_draw_info->dispenv.disp.y, 320, 240 };
    FILE* file = fopen(path, "wb");
    if (!file)
        fail("cannot write screenshot", line);
    StoreImage(&rect, (u_long*)pixels);
    fprintf(file, "P6\n320 240\n255\n");
    for (int i = 0; i < 320 * 240; i++) {
        unsigned color = pixels[i];
        unsigned char rgb[3] = {
            (unsigned char)((color & 31) * 255 / 31),
            (unsigned char)(((color >> 5) & 31) * 255 / 31),
            (unsigned char)(((color >> 10) & 31) * 255 / 31)
        };
        fwrite(rgb, 1, 3, file);
    }
    fclose(file);
}

static void expect_shown_changed(const char* path, const char* line)
{
    static unsigned char before[320 * 240 * 3], after[320 * 240 * 3];
    char header[32];
    int changed = 0;
    FILE* file = fopen(path, "rb");
    if (!file || !fgets(header, sizeof(header), file) || !fgets(header, sizeof(header), file) || !fgets(header, sizeof(header), file) || fread(before, 1, sizeof(before), file) != sizeof(before))
        fail("cannot read the earlier screenshot", line);
    fclose(file);
    write_shot(path, line);
    file = fopen(path, "rb");
    if (!file || !fgets(header, sizeof(header), file) || !fgets(header, sizeof(header), file) || !fgets(header, sizeof(header), file) || fread(after, 1, sizeof(after), file) != sizeof(after))
        fail("cannot read the screenshot", line);
    fclose(file);
    for (int i = 0; i < 320 * 240; i++)
        changed += memcmp(before + i * 3, after + i * 3, 3) != 0;
    fprintf(stderr, "MMX4 editor script: %d displayed pixel(s) changed\n", changed);
    if (changed == 0)
        fail("the displayed frame did not change", line);
}

static void run(char* line)
{
    char name[128], argument[512];
    int a, b, c;
    unsigned value;
    struct EditorPaletteInfo info;
    if (sscanf(line, "wait %d", &a) == 1) {
        wait_frames = a;
    } else if (sscanf(line, "pick-working %d", &a) == 1) {
        if (mmx4_editor_find_working_on_screen(a, &b, &c)) {
            fprintf(stderr, "MMX4 editor script: working %d on screen at %d,%d\n", a, b, c);
            if (!mmx4_editor_palette_pick(b, c))
                fail("pick refused", line);
            picked_source = -2;
        }
    } else if (sscanf(line, "pick-player %d", &a) == 1) {
        struct EditorState state = mmx4_editor_state();
        if (!mmx4_editor_palette_pick(state.player_x - state.camera_x,
                state.player_y - state.camera_y + a))
            fail("pick refused", line);
        picked_source = -2;
    } else if (sscanf(line, "pick %d %d", &a, &b) == 2) {
        const struct EditorPalettePick* pick = mmx4_editor_palette_pick_result();
        unsigned revision = pick->revision;
        if (!mmx4_editor_palette_pick(a, b))
            fail("pick refused", line);
        (void)revision;
        picked_source = -2;
    } else if (strncmp(line, "set ", 4) == 0 && sscanf(line, "set %127s %d %d %x", name, &a, &b, &value) == 4) {
        int source = source_by_name(name);
        if (source < 0 || !mmx4_editor_palette_set(source, a * 16 + b, (int)value, 0, 0))
            fail("set refused", line);
    } else if (sscanf(line, "set-picked-all %d %x", &a, &value) == 2) {
        const struct EditorPalettePick* pick = mmx4_editor_palette_pick_result();
        static int group;
        group++;
        if (pick->match_count == 0)
            fail("nothing picked", line);
        for (int i = 0; i < pick->match_count; i++)
            if (!mmx4_editor_palette_set(pick->matches[i].source,
                    pick->matches[i].palette * 16 + a, (int)value, 0, group))
                fail("set refused", line);
    } else if (sscanf(line, "set-picked %d %x", &a, &value) == 2) {
        if (picked_source < 0 || !mmx4_editor_palette_set(picked_source, picked_palette * 16 + a, (int)value, 0, 0))
            fail("nothing picked", line);
    } else if (strncmp(line, "ui-", 3) == 0) {
        if (!mmx4_editor_ui_command(line))
            fail("UI command refused (needs the sdl3_gpu panel)", line);
    } else if (strncmp(line, "pause", 5) == 0) {
        paused = 1;
    } else if (strncmp(line, "resume", 6) == 0) {
        paused = 0;
    } else if (strncmp(line, "undo", 4) == 0) {
        mmx4_editor_undo();
    } else if (strncmp(line, "redo", 4) == 0) {
        mmx4_editor_redo();
    } else if (sscanf(line, "save %511s", argument) == 1) {
        if (!mmx4_editor_palette_save(argument))
            fail(mmx4_editor_error(), line);
    } else if (sscanf(line, "load-fail %511s", argument) == 1) {
        if (!mmx4_editor_palette_load(argument))
            fail(mmx4_editor_error(), line);
        expect_load_failure = 1;
    } else if (sscanf(line, "load %511s", argument) == 1) {
        if (!mmx4_editor_palette_load(argument))
            fail(mmx4_editor_error(), line);
    } else if (strncmp(line, "restart", 7) == 0) {
        mmx4_editor_restart();
        wait_frames = 1;
    } else if (sscanf(line, "expect-live-picked %d %x", &a, &value) == 2) {
        if (picked_source < 0 || !mmx4_editor_palette_live_color(picked_source, picked_palette * 16 + a, &c) || (unsigned)c != value)
            fail("live colour of the picked palette differs", line);
    } else if (sscanf(line, "expect-live %127s %d %d %x", name, &a, &b, &value) == 4) {
        int source = source_by_name(name);
        if (source < 0 || !mmx4_editor_palette_info(source, a, &info))
            fail("unknown palette", line);
        if (!mmx4_editor_palette_live_color(source, a * 16 + b, &c) || (unsigned)c != value)
            fail("live colour differs", line);
    } else if (sscanf(line, "expect-vram %d %d %x", &a, &b, &value) == 3) {
        RECT rect = { 0, 480, 256, 8 };
        StoreImage(&rect, (u_long*)vram_rows);
        unsigned actual = vram_rows[(a / 16) * 256 + (a % 16) * 16 + b];
        if (actual != value) {
            fprintf(stderr, "MMX4 editor script: vram %d:%d = %04X\n", a, b, actual);
            fail("VRAM colour differs", line);
        }
    } else if (sscanf(line, "vram %d %d", &a, &b) == 2) {
        RECT rect = { 0, 480, 256, 8 };
        StoreImage(&rect, (u_long*)vram_rows);
        fprintf(stderr, "MMX4 editor script: vram %d:%d = %04X\n", a, b,
            vram_rows[(a / 16) * 256 + (a % 16) * 16 + b]);
    } else if (sscanf(line, "expect %127s %d %d %x", name, &a, &b, &value) == 4) {
        int source = source_by_name(name);
        if (source < 0 || !mmx4_editor_palette_info(source, a, &info))
            fail("unknown palette", line);
        if (info.colors[b] != value) {
            fprintf(stderr, "MMX4 editor script: %s %d:%d = %04X\n", name, a, b, info.colors[b]);
            fail("edited colour differs", line);
        }
    } else if (strncmp(line, "expect-shared", 13) == 0) {
        if (picked_source < 0 || !mmx4_editor_palette_info(picked_source, picked_palette, &info))
            fail("nothing picked", line);
        if (info.working_copies < 0) {
            if (++retries > 3)
                fail("usage not measured", line);
            retry = 1;
            return;
        }
        fprintf(stderr, "MMX4 editor script: usage %d slot(s), %d tile(s), %d draw(s)\n",
            info.working_copies, info.tile_users, info.draw_users);
        if (info.working_copies <= 1 && info.tile_users == 0)
            fail("palette is not shared", line);
    } else if (sscanf(line, "print %127s %d", name, &a) == 2) {
        int source = source_by_name(name);
        if (source < 0 || !mmx4_editor_palette_info(source, a, &info))
            fail("unknown palette", line);
        fprintf(stderr, "MMX4 editor script: %s palette %d at 0x%x:", name, a,
            (unsigned)info.file_offset);
        for (int i = 0; i < EDITOR_PALETTE_COLORS; i++)
            fprintf(stderr, " %04X", info.colors[i]);
        fputc('\n', stderr);
    } else if (sscanf(line, "expect-shown-changed %511s", argument) == 1) {
        expect_shown_changed(argument, line);
    } else if (sscanf(line, "shot %511s", argument) == 1) {
        write_shot(argument, line);
    } else if (strncmp(line, "quit", 4) == 0) {
        fprintf(stderr, "MMX4 editor script: done\n");
        fflush(stderr);
        exit(0);
    } else if (line[0] != '#' && line[0] != '\n' && line[0] != 0) {
        fail("unknown command", line);
    }
}

void mmx4_editor_script_tick(void)
{
    char line[640];
    if (script_done)
        return;
    if (!script) {
        const char* path = getenv("MMX4_EDITOR_SCRIPT");
        if (!path || !*path) {
            script_done = 1;
            return;
        }
        script = fopen(path, "r");
        if (!script) {
            fprintf(stderr, "MMX4 editor script: cannot open %s\n", path);
            exit(3);
        }
    }
    if (!mmx4_editor_state().ready)
        return;
    if (picked_source == -2) {
        const struct EditorPalettePick* pick = mmx4_editor_palette_pick_result();
        picked_source = pick->match_count > 0 ? pick->matches[0].source : -1;
        picked_palette = pick->match_count > 0 ? pick->matches[0].palette : -1;
        if (picked_source >= 0) {
            struct EditorPaletteInfo info;
            mmx4_editor_palette_info(picked_source, picked_palette, &info);
            fprintf(stderr, "MMX4 editor script: picked %s palette %d (clut %04X working %d) %s\n",
                info.file, picked_palette, pick->clut & 0xffff, pick->working, pick->message);
        } else {
            fprintf(stderr, "MMX4 editor script: picked nothing: %s\n", pick->message);
        }
    }
    if (wait_frames > 0) {
        wait_frames--;
        return;
    }
    if (expect_load_failure) {
        expect_load_failure = 0;
        if (!strstr(mmx4_editor_error(), "does not match"))
            fail("palette patch load was not refused", mmx4_editor_error());
        fprintf(stderr, "MMX4 editor script: load refused: %s\n", mmx4_editor_error());
    }
    if (retry) {
        retry = 0;
        run(current);
        return;
    }
    if (!fgets(line, sizeof(line), script)) {
        script_done = 1;
        return;
    }
    script_line++;
    retries = 0;
    snprintf(current, sizeof(current), "%s", line);
    run(current);
}

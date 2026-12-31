#include "common.h"
#include "main/128C4.h"
#include "main/1EC20.h"
#include "main/pause_menu.h"
#include "main/xa_sequence_data.h"
#include <psyz/cd.h>
#include <psyz/spu.h>
#include <psyz/video.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef MMX4_PC_EDITOR
#include "editor.h"
#endif

#ifdef _WIN32
#define setenv(name, value, overwrite) _putenv_s(name, value)
#endif

s32 mmx4_pc_sfx_group = -1;
u32 mmx4_pc_sfx_index;
const char* mmx4_pc_sfx_raw;
u32 mmx4_pc_sfx_frames = 360;
const char* mmx4_pc_replay_path;
static const char* saturn_music_disc;
#ifdef VERSION_EU
#define PC_MOVIE_COUNT 12
#else
#define PC_MOVIE_COUNT 11
#endif
int mmx4_pc_movie = -1;
static const char* keys_path;
static int dump_keys;

static const struct {
    const char* flag;
    int setting;
    int on;
    int in_replay;
} setting_flags[] = {
    { "--canonical-load", SETTING_FAST_LOADING, 0, 1 },
    { "--fast-load", SETTING_FAST_LOADING, 1, 1 },
    { "--saturn-heat", SETTING_HEAT_HAZE, 1, 1 },
    { "--fast-pause", SETTING_FAST_PAUSE, 1, 0 },
    { "--skip-boss-intro", SETTING_BOSS_INTROS, 0, 0 },
    { "--skip-dialogue", SETTING_SKIP_DIALOGUE, 1, 0 },
    { "--no-movies", SETTING_MOVIES, 0, 0 },
    { "--instant-heal", SETTING_INSTANT_HEAL, 1, 0 },
    { "--no-hit-lag", SETTING_HIT_LAG, 0, 0 },
    { "--no-double-tap-dash", SETTING_DOUBLE_TAP_DASH, 0, 0 },
    { "--no-hover", SETTING_HOVER, 0, 0 },
    { "--fast-teleport", SETTING_FAST_TELEPORT, 1, 0 },
    { "--no-music", SETTING_STAGE_MUSIC, 0, 0 },
    { "--always-exit", SETTING_ALWAYS_EXIT, 1, 0 },
};

static int parse_setting(const char* flag)
{
    int i;

    for (i = 0; i < COUNT(setting_flags); i++) {
        if (strcmp(flag, setting_flags[i].flag) == 0) {
            if (mmx4_pc_replay_path == NULL || setting_flags[i].in_replay)
                mmx4_pc_options_set(setting_flags[i].setting, setting_flags[i].on);
            return 1;
        }
    }
    return 0;
}

// Runs before the flags are parsed, so that they override the saved settings.
static void load_settings(int argc, char** argv)
{
    const char* canonical_load = getenv("MMX4_CANONICAL_LOAD");
    const char* saturn_heat = getenv("MMX4_SATURN_HEAT");
    int i;

    for (i = 1; i + 1 < argc; i++) {
        if (strcmp(argv[i], "--replay") == 0)
            mmx4_pc_replay_path = argv[++i];
    }
    if (mmx4_pc_replay_path == NULL) {
        mmx4_pc_options_enabled = 1;
        mmx4_pc_options_set(SETTING_MOVIES, 1);
        mmx4_pc_options_load();
    }
    if (canonical_load != NULL && canonical_load[0] != '\0')
        mmx4_pc_options_set(SETTING_FAST_LOADING, canonical_load[0] == '0');
    if (saturn_heat != NULL && saturn_heat[0] != '\0' && saturn_heat[0] != '0')
        mmx4_pc_options_set(SETTING_HEAT_HAZE, 1);
}

// Scripted runs keep the default bindings.
static int load_keys(void)
{
    if (keys_path != NULL)
        return mmx4_pc_keymap_load(keys_path, 1);
    if (getenv("MMX4_MAX_FRAMES") != NULL)
        return 0;
    return mmx4_pc_keymap_load("keys.ini", 0);
}

static int configure_replay(const char* path)
{
    unsigned char header[16];
    char value[5][4];
    FILE* replay;
    long size;
    int i;

    replay = fopen(path, "rb");
    if (replay == NULL) {
        fprintf(stderr, "MMX4 PC: unable to open replay %s\n", path);
        return -1;
    }
    if (fseek(replay, 0, SEEK_END) != 0 || (size = ftell(replay)) < 0) {
        fprintf(stderr, "MMX4 PC: unable to measure replay %s\n", path);
        fclose(replay);
        return -1;
    }
    if (size < 18 || ((size - 16) % 2) != 0) {
        fprintf(stderr, "MMX4 PC: empty, odd-length, or truncated replay %s\n",
            path);
        fclose(replay);
        return -1;
    }
    rewind(replay);
    if (fread(header, sizeof(header), 1, replay) != 1 || (memcmp(header, "MMX4RPL2", 8) != 0 && memcmp(header, "MMX4RPL3", 8) != 0) || header[12] > 2 || header[13] > 10 || header[14] != 0 || header[15] != 0) {
        fprintf(stderr, "MMX4 PC: invalid replay header in %s\n", path);
        fclose(replay);
        return -1;
    }
    fclose(replay);

    for (i = 0; i < 4; i++)
        snprintf(value[i], sizeof(value[i]), "%u", header[8 + i]);
    snprintf(value[4], sizeof(value[4]), "%u", header[13]);
    setenv("MMX4_ORACLE_SCENE", "initial-stage", 1);
    setenv("MMX4_DIRECT_STAGE", value[0], 1);
    setenv("MMX4_DIRECT_SUBSTAGE", value[1], 1);
    setenv("MMX4_DIRECT_CHECKPOINT", value[2], 1);
    setenv("MMX4_DIRECT_CHARACTER", value[3], 1);
    setenv("MMX4_DIRECT_LOADOUT", header[12] ? "1" : "0", 1);
    if (header[12] == 2)
        setenv("MMX4_DIRECT_LOADOUT", "2", 1);
    setenv("MMX4_DIRECT_STORY", value[4], 1);
    return 0;
}

static int parse_sfx(const char* text)
{
    char* end;
    unsigned long first = strtoul(text, &end, 0);
    unsigned long group = 0;
    unsigned long index = first;

    if (end == text)
        return -1;
    if (*end == ':') {
        char* index_end;
        group = first;
        index = strtoul(end + 1, &index_end, 0);
        if (index_end == end + 1 || *index_end != '\0')
            return -1;
    } else if (*end != '\0') {
        return -1;
    }
    if (group >= 8 || index > 0xff)
        return -1;
    mmx4_pc_sfx_group = (s32)group;
    mmx4_pc_sfx_index = (u32)index;
    return 0;
}

static int parse_args(int argc, char** argv, const char** disc)
{
    int i;
    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--sfx") == 0 && i + 1 < argc) {
            if (parse_sfx(argv[++i]) != 0) {
                fprintf(stderr, "MMX4 PC: invalid --sfx value (use INDEX or GROUP:INDEX)\n");
                return -1;
            }
        } else if (strcmp(argv[i], "--cue") == 0 && i + 1 < argc) {
            *disc = argv[++i];
        } else if (strcmp(argv[i], "--replay") == 0 && i + 1 < argc) {
            i++; // read by load_settings
        } else if (strcmp(argv[i], "--audio-raw") == 0 && i + 1 < argc) {
            mmx4_pc_sfx_raw = argv[++i];
        } else if (strcmp(argv[i], "--frames") == 0 && i + 1 < argc) {
            char* end;
            unsigned long frames = strtoul(argv[++i], &end, 0);
            if (*end != '\0' || frames == 0 || frames > 36000) {
                fprintf(stderr, "MMX4 PC: invalid --frames value\n");
                return -1;
            }
            mmx4_pc_sfx_frames = (u32)frames;
        } else if (parse_setting(argv[i])) {
            continue;
        } else if (strcmp(argv[i], "--movie") == 0 && i + 1 < argc) {
            char* end;
            unsigned long movie = strtoul(argv[++i], &end, 0);
            if (end == argv[i] || *end != '\0' || movie >= PC_MOVIE_COUNT) {
                fprintf(stderr, "MMX4 PC: invalid --movie value (use 0 to %d)\n", PC_MOVIE_COUNT - 1);
                return -1;
            }
            mmx4_pc_movie = (int)movie;
        } else if (strcmp(argv[i], "--saturn-music") == 0 && i + 1 < argc) {
            saturn_music_disc = argv[++i];
        } else if (strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
            keys_path = argv[++i];
        } else if (strcmp(argv[i], "--dump-keys") == 0) {
            dump_keys = 1;
        } else if (strcmp(argv[i], "--options") == 0) {
            mmx4_pc_options_boot = mmx4_pc_options_enabled;
        } else if (strcmp(argv[i], "--help") == 0) {
            printf("usage: %s [--cue GAME.cue] [--sfx INDEX|GROUP:INDEX] "
                   "[--replay FILE] "
                   "[--audio-raw FILE --frames N] "
                   "[--canonical-load|--fast-load] [--fast-pause] [--skip-boss-intro] [--skip-dialogue] "
                   "[--no-movies|--movie N] [--instant-heal] [--no-hit-lag] "
                   "[--no-double-tap-dash] [--no-hover] [--fast-teleport] "
                   "[--no-music] [--always-exit] [--saturn-heat] [--options] "
                   "[--saturn-music SATURN.cue] "
                   "[--keys FILE] [--dump-keys]\n",
                argv[0]);
            return 1;
        } else {
            fprintf(stderr, "MMX4 PC: unknown or incomplete option: %s\n", argv[i]);
            return -1;
        }
    }
    if (mmx4_pc_sfx_raw != NULL && mmx4_pc_sfx_group < 0) {
        fprintf(stderr, "MMX4 PC: --audio-raw requires --sfx\n");
        return -1;
    }
    if (mmx4_pc_replay_path != NULL && configure_replay(mmx4_pc_replay_path) != 0)
        return -1;
    return 0;
}

int main(int argc, char** argv)
{
    const char* disc = getenv("MMX4_CUE");
    int parse_result;
    saturn_music_disc = getenv("MMX4_SATURN_CUE");
    if (disc == NULL)
#ifdef VERSION_JP
        disc = "disks/mmx4.jp.cue";
#elif defined(VERSION_EU)
        disc = "disks/mmx4.eu.cue";
#else
        disc = "disks/mmx4.us.cue";
#endif
    load_settings(argc, argv);
    parse_result = parse_args(argc, argv, &disc);
    if (parse_result != 0)
        return parse_result < 0 ? 2 : 0;
    if (load_keys() != 0)
        return 2;
    if (dump_keys) {
        mmx4_pc_keymap_print(stdout);
        return 0;
    }
    if (Psyz_CdSetDiskPath(disc) != 0) {
        fprintf(stderr, "MMX4 PC: unable to load disc image %s\n", disc);
        return 1;
    }
    if (saturn_music_disc != NULL && saturn_music_disc[0] != '\0') {
        if (mmx4_pc_options_saturn_disc(saturn_music_disc) != 0)
            return 1;
        mmx4_pc_options_set(SETTING_SATURN_MUSIC, 1);
    } else {
        mmx4_pc_options_saturn_disc(NULL);
    }

    Psyz_SpuInit();
#ifdef MMX4_PC_EDITOR
    mmx4_editor_set_disc(disc);
    mmx4_pc_editor_register();
#endif
    // Movies run on the host clock, so scripted runs and replays leave them out.
    if (mmx4_pc_movie >= 0)
        mmx4_pc_options_set(SETTING_MOVIES, 1);
    else if (getenv("MMX4_MAX_FRAMES") != NULL)
        mmx4_pc_options_set(SETTING_MOVIES, 0);
    if (getenv("MMX4_MAX_FRAMES") != NULL)
        Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
    func_80012024();
    return 0;
}

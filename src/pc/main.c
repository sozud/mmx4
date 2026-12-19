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
extern s32 mmx4_pc_canonical_load;
const char* mmx4_pc_replay_path;
static const char* saturn_music_disc;
static int fast_pause;
#ifdef VERSION_EU
#define PC_MOVIE_COUNT 12
#else
#define PC_MOVIE_COUNT 11
#endif
extern int mmx4_pc_movies;
extern int mmx4_pc_instant_heal;
extern int mmx4_pc_no_hit_lag;
int mmx4_pc_movie = -1;
static int skip_boss_intro;
static int skip_dialogue;
static int no_movies;
static int no_music;
static int always_exit;
static int instant_heal;
static int no_hit_lag;
static const char* keys_path;
static int dump_keys;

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
            mmx4_pc_replay_path = argv[++i];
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
        } else if (strcmp(argv[i], "--canonical-load") == 0) {
            mmx4_pc_canonical_load = 1;
        } else if (strcmp(argv[i], "--fast-load") == 0) {
            mmx4_pc_canonical_load = 0;
        } else if (strcmp(argv[i], "--fast-pause") == 0) {
            fast_pause = 1;
        } else if (strcmp(argv[i], "--skip-boss-intro") == 0) {
            skip_boss_intro = 1;
        } else if (strcmp(argv[i], "--skip-dialogue") == 0) {
            skip_dialogue = 1;
        } else if (strcmp(argv[i], "--no-movies") == 0) {
            no_movies = 1;
        } else if (strcmp(argv[i], "--instant-heal") == 0) {
            instant_heal = 1;
        } else if (strcmp(argv[i], "--no-hit-lag") == 0) {
            no_hit_lag = 1;
        } else if (strcmp(argv[i], "--movie") == 0 && i + 1 < argc) {
            char* end;
            unsigned long movie = strtoul(argv[++i], &end, 0);
            if (end == argv[i] || *end != '\0' || movie >= PC_MOVIE_COUNT) {
                fprintf(stderr, "MMX4 PC: invalid --movie value (use 0 to %d)\n", PC_MOVIE_COUNT - 1);
                return -1;
            }
            mmx4_pc_movie = (int)movie;
        } else if (strcmp(argv[i], "--no-music") == 0) {
            no_music = 1;
        } else if (strcmp(argv[i], "--always-exit") == 0) {
            always_exit = 1;
        } else if (strcmp(argv[i], "--saturn-heat") == 0) {
            mmx4_pc_saturn_heat = 1;
        } else if (strcmp(argv[i], "--saturn-music") == 0 && i + 1 < argc) {
            saturn_music_disc = argv[++i];
        } else if (strcmp(argv[i], "--keys") == 0 && i + 1 < argc) {
            keys_path = argv[++i];
        } else if (strcmp(argv[i], "--dump-keys") == 0) {
            dump_keys = 1;
        } else if (strcmp(argv[i], "--help") == 0) {
            printf("usage: %s [--cue GAME.cue] [--sfx INDEX|GROUP:INDEX] "
                   "[--replay FILE] "
                   "[--audio-raw FILE --frames N] "
                   "[--canonical-load|--fast-load] [--fast-pause] [--skip-boss-intro] [--skip-dialogue] "
                   "[--no-movies|--movie N] [--instant-heal] [--no-hit-lag] "
                   "[--no-music] [--always-exit] [--saturn-heat] "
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
    if (fast_pause && mmx4_pc_replay_path == NULL)
        mmx4_pc_pause_fade_speed = 127;
    if (skip_boss_intro && mmx4_pc_replay_path == NULL)
        mmx4_pc_skip_boss_intro = 1;
    if (skip_dialogue && mmx4_pc_replay_path == NULL)
        mmx4_pc_skip_dialogue = 1;
    if (no_music && mmx4_pc_replay_path == NULL)
        mmx4_pc_no_music = 1;
    if (always_exit && mmx4_pc_replay_path == NULL)
        mmx4_pc_always_exit = 1;
    if (instant_heal && mmx4_pc_replay_path == NULL)
        mmx4_pc_instant_heal = 1;
    if (no_hit_lag && mmx4_pc_replay_path == NULL)
        mmx4_pc_no_hit_lag = 1;
    return 0;
}

int main(int argc, char** argv)
{
    const char* disc = getenv("MMX4_CUE");
    const char* canonical_load = getenv("MMX4_CANONICAL_LOAD");
    const char* saturn_heat = getenv("MMX4_SATURN_HEAT");
    int parse_result;
    mmx4_pc_canonical_load = canonical_load != NULL && canonical_load[0] != '\0' && canonical_load[0] != '0';
    mmx4_pc_saturn_heat = saturn_heat != NULL && saturn_heat[0] != '\0' && saturn_heat[0] != '0';
    saturn_music_disc = getenv("MMX4_SATURN_CUE");
    if (disc == NULL)
#ifdef VERSION_JP
        disc = "disks/mmx4.jp.cue";
#elif defined(VERSION_EU)
        disc = "disks/mmx4.eu.cue";
#else
        disc = "disks/mmx4.us.cue";
#endif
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
    if (saturn_music_disc != NULL && saturn_music_disc[0] != '\0' && mmx4_pc_saturn_music_open(saturn_music_disc) != 0)
        return 1;

    Psyz_SpuInit();
#ifdef MMX4_PC_EDITOR
    mmx4_editor_set_disc(disc);
    mmx4_pc_editor_register();
#endif
    // Movies run on the host clock, so scripted runs and replays leave them out.
    mmx4_pc_movies = mmx4_pc_movie >= 0 || (!no_movies && mmx4_pc_replay_path == NULL && getenv("MMX4_MAX_FRAMES") == NULL);
    if (getenv("MMX4_MAX_FRAMES") != NULL)
        Psyz_VideoSetVsyncMode(PSYZ_VSYNC_LIMITLESS);
    func_80012024();
    return 0;
}

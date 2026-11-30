#include "mmx4.h"

struct CdTrack {
    int id;
    char* name;
};

extern "C" {
extern Game* pc_3d88_app;
extern CdTrack pc_cd_tracks[];
extern char* pc_card_files[];
char* pc_get_bgm_path(void);
int PCopen(char* name, int flags, int perms);
int PCcreat(char* name, int perms);
int PCread(int fd, void* buf, int n);
int PCwrite(int fd, void* buf, int n);
int PCclose(int fd);
}

extern "C" void pc_cd_play(int track, int loop)
{
    char path[0x104];
    int i;

    strcpy(path, pc_get_bgm_path());
    for (i = 0; pc_cd_tracks[i].id != -1; i++) {
        if (pc_cd_tracks[i].id == track) {
            strcat(path, pc_cd_tracks[i].name);
            break;
        }
    }
    pc_3d88_app->PlayStream(path, loop);
}

extern "C" void pc_cd_stop(void)
{
    pc_3d88_app->ReleaseStream();
}

extern "C" void pc_cd_set_volume(int volume)
{
    pc_3d88_app->SetStreamVolume(volume);
}

extern "C" void pc_cd_pause(void)
{
    pc_3d88_app->StopStream();
}

extern "C" int pc_card_read(void* buf, int file, int size)
{
    char path[0x104];
    int fd;

    strcpy(path, win32_app->path);
    strcat(path, pc_card_files[file]);
    fd = PCopen(path, 0, 0);
    PCread(fd, buf, size);
    PCclose(fd);
    return 0;
}

extern "C" int pc_card_write(void* buf, int file, int size)
{
    char path[0x104];
    int fd;

    strcpy(path, win32_app->path);
    strcat(path, pc_card_files[file]);
    fd = PCcreat(path, 0);
    PCwrite(fd, buf, size);
    PCclose(fd);
    return 0;
}

extern "C" int pc_card_exists(int file)
{
    char path[0x104];
    int fd;

    strcpy(path, win32_app->path);
    strcat(path, pc_card_files[file]);
    fd = PCopen(path, 0, 0);
    if (fd == -1) {
        return 0;
    }
    PCclose(fd);
    return 1;
}

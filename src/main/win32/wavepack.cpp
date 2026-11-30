#include <windows.h>
#include <stdlib.h>
#include <string.h>

#pragma pack(push, 1)
struct WaveEntry {
    int offset;
    char name[13];
};
#pragma pack(pop)

struct WaveHandle {
    int used;
    int pos;
    int length;
    WaveEntry* entry;
};

extern "C" {
extern int win32_wave_from_file;
extern WaveHandle* win32_wave_path;
extern unsigned int win32_wave_resource;
extern BYTE* win32_wave_view;
extern HANDLE win32_wave_file;
extern HANDLE win32_wave_mapping;
extern int win32_wave_size;
extern WaveEntry* win32_wave_data;
extern int win32_wave_end;

int wave_compare(const void* a, const void* b);
int wave_open(char* name, unsigned int count);
void wave_close(void);
WaveHandle* wave_find(char* name);
int wave_release(WaveHandle* h);
BYTE* wave_lock(WaveHandle* h, int offset, int length);
int wave_unlock(WaveHandle* h, int offset, int length);
int wave_read(WaveHandle* h, void* buf, int length);
int wave_seek(WaveHandle* h, int offset, int whence);
int wave_tell(WaveHandle* h);
}

int wave_compare(const void* a, const void* b)
{
    return _stricmp((char*)a + 4, (char*)b + 4);
}

int wave_open(char* name, unsigned int count)
{
    HRSRC res;

    win32_wave_from_file = 0;
    wave_close();
    win32_wave_path = (WaveHandle*)LocalAlloc(LPTR, count * sizeof(WaveHandle));
    if (win32_wave_path == 0) {
        return 0;
    }
    win32_wave_resource = count;
    res = FindResourceA(0, name, RT_RCDATA);
    if (res != 0) {
        win32_wave_view = (BYTE*)LockResource(LoadResource(0, res));
        if (win32_wave_view == 0) {
            wave_close();
            return 0;
        }
    } else {
        win32_wave_file = CreateFileA(name, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING, FILE_FLAG_RANDOM_ACCESS, 0);
        if (win32_wave_file == 0 || win32_wave_file == INVALID_HANDLE_VALUE) {
            win32_wave_file = 0;
            wave_close();
            return 0;
        }
        win32_wave_mapping = CreateFileMappingA(win32_wave_file, 0, PAGE_READONLY, 0, 0, 0);
        if (win32_wave_mapping == 0) {
            wave_close();
            return 0;
        }
        win32_wave_view = (BYTE*)MapViewOfFile(win32_wave_mapping, FILE_MAP_READ, 0, 0, 0);
        if (win32_wave_view == 0) {
            wave_close();
            return 0;
        }
    }
    win32_wave_size = *(int*)win32_wave_view;
    win32_wave_data = (WaveEntry*)(win32_wave_view + 4);
    win32_wave_end = win32_wave_data[win32_wave_size - 1].offset;
    return 1;
}

void wave_close(void)
{
    if (win32_wave_from_file != 0) {
        return;
    }
    if (win32_wave_mapping != 0 && win32_wave_view != 0) {
        UnmapViewOfFile(win32_wave_view);
    }
    if (win32_wave_mapping != 0) {
        CloseHandle(win32_wave_mapping);
        win32_wave_mapping = 0;
    }
    if (win32_wave_file != 0) {
        CloseHandle(win32_wave_file);
        win32_wave_file = 0;
    }
    if (win32_wave_path != 0) {
        LocalFree(win32_wave_path);
        win32_wave_path = 0;
    }
    win32_wave_resource = 0;
    win32_wave_view = 0;
    win32_wave_size = 0;
    win32_wave_data = 0;
}

WaveHandle* wave_find(char* name)
{
    WaveEntry key;
    unsigned int i3;
    WaveEntry* found;

    if (win32_wave_data == 0) {
        return 0;
    }
    if (name == 0 || *name == 0) {
        return 0;
    }
    strcpy(key.name, name);
    found = (WaveEntry*)bsearch(&key, win32_wave_data, win32_wave_size, sizeof(WaveEntry), wave_compare);
    if (found != 0) {
        for (i3 = 0; i3 < win32_wave_resource; i3++) {
            if (win32_wave_path[i3].used == 0) {
                win32_wave_path[i3].used = 1;
                win32_wave_path[i3].pos = found->offset;
                win32_wave_path[i3].length = found[1].offset - found->offset;
                win32_wave_path[i3].entry = found;
                return &win32_wave_path[i3];
            }
        }
    }
    return 0;
}

int wave_release(WaveHandle* h)
{
    if (h == 0 || h->used != 1) {
        return 0;
    }
    h->used = 0;
    return 1;
}

BYTE* wave_lock(WaveHandle* h, int offset, int length)
{
    if (h == 0 || h->used != 1) {
        return 0;
    }
    if (length < 0) {
        return 0;
    }
    if (offset + length > h->entry[1].offset) {
        return 0;
    }
    win32_wave_from_file++;
    return win32_wave_view + h->pos + offset;
}

int wave_unlock(WaveHandle* h, int offset, int length)
{
    if (h == 0 || h->used != 1) {
        return 0;
    }
    if (length < 0) {
        return 0;
    }
    if (offset + length > h->entry[1].offset) {
        return 0;
    }
    win32_wave_from_file--;
    return 1;
}

int wave_read(WaveHandle* h, void* buf, int length)
{
    if (h == 0 || h->used != 1) {
        return 0;
    }
    if (length < 0) {
        return 0;
    }
    if (h->pos + length > h->entry[1].offset) {
        return 0;
    }
    memcpy(buf, win32_wave_view + h->pos, length);
    h->pos += length;
    return 1;
}

int wave_seek(WaveHandle* h, int offset, int whence)
{
    WaveEntry* e;

    if (h == 0 || h->used != 1) {
        return 0;
    }
    e = h->entry;
    if (whence == 0) {
        if (offset < 0 || offset >= h->length) {
            return 0;
        }
        offset += e->offset;
    } else if (whence == 2) {
        if (offset < 0 || offset >= h->length) {
            return 0;
        }
        offset = e[1].offset - offset;
    } else if (whence == 1) {
        offset = h->pos + offset;
        if (offset < e->offset || offset >= e[1].offset) {
            return 0;
        }
    } else {
        return 0;
    }
    h->pos = offset;
    return 1;
}

int wave_tell(WaveHandle* h)
{
    if (h == 0 || h->used != 1) {
        return -1;
    }
    return h->pos - h->entry->offset;
}

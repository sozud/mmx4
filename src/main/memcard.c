// 8001C6DC..8001D064
#include "common.h"
#include "main/memcard.h"

struct MemcardPath {
    char path[6];
};

extern const struct MemcardPath D_800100C0;

struct MemcardSaveName {
    char name[18];
};
extern const struct MemcardSaveName D_80010094;

struct MemcardSaveTitle {
#ifdef VERSION_JP
    u8 title[35];
#else
    u8 title[21];
#endif
};
extern const struct MemcardSaveTitle D_800100A8;

#ifdef MMX4_PC
extern s32 func_8001CEDC(void);
extern s32 func_8001CFF4(s32 arg0);
extern s32 func_8001CF74(void);
#endif

#ifdef MMX4_PC
#include "../pc/memcard.h"
#endif

#ifndef MMX4_PC
#if defined(VERSION_JP)
const struct MemcardSaveName D_80010094 = { "bu00:BISLPS-00901" };
const struct MemcardSaveTitle D_800100A8 = {
    "\x83\x8D\x83\x62\x83\x4E\x83\x7D\x83\x93\x82\x77\x82\x53\x82\xCC\x83\x5A\x81\x5B\x83\x75"
    "\x83\x66\x81\x5B\x83\x5E\x82\xC5\x82\xB7\x81\x42"
};
#else
#if defined(VERSION_EU)
const struct MemcardSaveName D_80010094 = { "bu00:BESLES-01176" };
#else
const struct MemcardSaveName D_80010094 = { "bu00:BASLUS-00561" };
#endif
const struct MemcardSaveTitle D_800100A8 = {
    "\x82\x6C\x82\x64\x82\x66\x82\x60\x82\x6C\x82\x60\x82\x6D\x81\x40\x82\x77\x82\x53"
};
#endif
#endif

const struct MemcardPath D_800100C0 = { "bu00:" };

void InitMemcards(void)
{
    EnterCriticalSection();
    D_80139670 = OpenEvent(SwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_80139674 = OpenEvent(SwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80139678 = OpenEvent(SwCARD, EvSpNEW, EvMdNOINTR, NULL);
    D_8013967C = OpenEvent(SwCARD, EvSpERROR, EvMdNOINTR, NULL);
    D_80139680 = OpenEvent(HwCARD, EvSpIOE, EvMdNOINTR, NULL);
    D_80139684 = OpenEvent(HwCARD, EvSpTIMOUT, EvMdNOINTR, NULL);
    D_80139688 = OpenEvent(HwCARD, EvSpERROR, EvMdNOINTR, NULL);
    ExitCriticalSection();
    EnableEvent(D_80139670);
    EnableEvent(D_80139674);
    EnableEvent(D_80139678);
    EnableEvent(D_8013967C);
    EnableEvent(D_80139680);
    EnableEvent(D_80139684);
    EnableEvent(D_80139688);
}

void func_8001C854(void)
{
    TestEvent(D_80139670);
    TestEvent(D_80139674);
    TestEvent(D_80139678);
    TestEvent(D_8013967C);
}

void func_8001C8AC(void)
{
    TestEvent(D_80139680);
    TestEvent(D_80139684);
    TestEvent(D_80139688);
}

#if !defined(MMX4_PC)
s32 func_8001C8F4(u8* buffer, s32 device_num, s32 size)
{
    char path[20];
    u8 verify[0x200];
    s32 fd;
    s32 count;
    u32 retries;
    s32 n;

    *(struct MemcardSaveName*)path = D_80010094;
    memset(path + 18, 0, 2);
    buffer[3] = (u32)size / 0x2000 + (((u32)size % 0x2000) != 0);
    path[2] += device_num;
    *(struct MemcardSaveTitle*)(buffer + 4) = D_800100A8;
    close(open(path, (buffer[3] << 16) | 0x200));
    retries = 0;
    do {
        count = 30;
        while ((fd = open(path, 2)) == -1) {
            VSync(2);
            if (--count == 0)
                return 1;
        }
        count = 30;
        while (write(fd, buffer, size) != size) {
            VSync(2);
            if (--count == 0)
                return 2;
        }
        close(fd);
        fd = open(path, 1);
        if (fd == -1)
            break;
        n = read(fd, verify, 0x200);
        close(fd);
        if (n == 0x200)
            return 0;
        retries++;
    } while (retries < 3);
    return 2;
}
#endif

s32 func_8001CB24(u8* buffer, s32 device_num, s32 size)
{
#ifdef MMX4_PC
    return mmx4_pc_card_read(device_num, buffer, 0x800);
#elif defined(MMX4_WIN32)
    return 0;
#else
    char path[20];
    s32 fd;

    *(struct MemcardSaveName*)path = D_80010094;
    memset(path + 18, 0, 2);
    do {
        path[2] += device_num;
    } while (0);
    device_num = 30;
    while ((fd = open(path, 1)) == -1) {
        VSync(2);
        if (--device_num == 0)
            return 1;
    }
    device_num = 30;
    do {
        if (read(fd, buffer, 0x800) == 0x800) {
            close(fd);
            return 0;
        }
        VSync(2);
        device_num--;
    } while (device_num != 0);
    return 2;
#endif
}

void func_8001CC5C(s32 device_num, struct MemcardFileList* list, const char* pattern)
{
#ifdef MMX4_PC
    mmx4_pc_card_list(device_num, list, pattern);
#else
    struct DIRENTRY dir;
    char path[0x20];

    *(struct MemcardPath*)path = D_800100C0;
    memset(path + 6, 0, 0x1A);
    strcpy(path + 5, pattern);
    path[2] += device_num;
    list->count = 0;
    list->total_size = 0;
    if (firstfile(path, &dir) == &dir) {
        do {
            strcpy(list->names[list->count], dir.name);
            list->sizes[list->count] = dir.size;
            list->total_size += dir.size;
            list->count++;
        } while (nextfile(&dir) == &dir);
    }
#endif
}

s32 func_8001CD70(s32 arg0)
{
#ifdef MMX4_PC
    return mmx4_pc_card_load(arg0);
#elif defined(MMX4_WIN32)
    return 0;
#else
    s32 retries;
    s32 result;

    retries = 3;
    func_8001C854();
    do {
        if (_card_load(arg0 * 0x10) != 0) {
            result = func_8001CEDC();
            if (result == 0) {
                return 0;
            }
        }
        retries--;
    } while (retries != 0);
    return result;
#endif
}

int func_8001CDE4(int arg0)
{
#ifdef MMX4_PC
    return mmx4_pc_card_info(arg0);
#elif defined(MMX4_WIN32)
    return 0;
#else
    int var_s0;
    int var_s1;
    int var_s2;

    var_s1 = 0x10;
    var_s2 = 0xFF;
    func_8001C854();
    do {
        if (_card_info(arg0 << 4) != 0) {
            var_s0 = func_8001CEDC();
            if ((var_s0 & 1) || (var_s0 != var_s2)) {
                var_s2 = var_s0;
            } else {
                break;
            }
        }
    } while (--var_s1 != 0);

    if (var_s0 == 2) {
        func_8001CFF4(arg0);
        var_s0 = 0;
    }
    return var_s0;
#endif
}

s32 memcard_format(s32 device_num)
{
#ifdef MMX4_PC
    return mmx4_pc_card_format(device_num);
#elif defined(MMX4_WIN32)
    return 0;
#else
    struct MemcardPath buf = D_800100C0;

    buf.path[2] += device_num;
    return format(buf.path) ^ 1;
#endif
}

s32 func_8001CEDC(void)
{
    const long MAX_LOOPS = 250000;
    long var_s0;

    for (var_s0 = MAX_LOOPS - 1; var_s0 != 0; var_s0--) {
        if (TestEvent(D_80139670)) {
            return 0;
        }
        if (TestEvent(D_80139674)) {
            return 1;
        }
        if (TestEvent(D_80139678)) {
            return 2;
        }
        if (TestEvent(D_8013967C)) {
            return 3;
        }
    }
    return 3;
}

s32 func_8001CF74(void)
{
    s32 retries;
    s32 result;

    retries = 0x3D08F;
    for (; retries != 0; retries--) {
        if (TestEvent(D_80139680) != 0) {
            return 0;
        }
        if (TestEvent(D_80139684) != 0) {
            return 1;
        }
        if (TestEvent(D_80139688) != 0) {
            return 2;
        }
    }
    return 3;
}

s32 func_8001CFF4(s32 arg0)
{
    s32 retries;
    s32 result;

    retries = 10;
    result = 2;
    func_8001C8AC();
    do {
        if (_card_clear(arg0 * 0x10) != 0) {
            result = func_8001CF74();
            if (result == 0) {
                break;
            }
        }
        retries--;
    } while (retries != 0);
    return result;
}

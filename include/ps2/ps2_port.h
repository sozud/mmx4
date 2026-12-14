#ifndef PS2_PORT_H
#define PS2_PORT_H
#include "common.h"
#include "main/objects.h"
#include "main/1AC84.h"
#include "main/2824.h"
#include "main/3A6C.h"
#include "main/55C4.h"

extern void func_00110DF0(s32);
extern void func_00110E20(void);
extern void func_00110E70(void*);
extern void func_00110E80(void);
extern void func_00111040(s32);
extern s32 func_00126420(char*, void*);
extern void func_0012B898(s32);
extern s32 func_0012CBC8(s32);
extern s32 func_00132EA0(void*);
extern void func_00167208(s32, void*, s32);
extern void func_0016B150(s32);

extern char D_0074C520[][0x40];
extern s32 D_00760D40;
extern void (*D_00760D48)(void);
extern u8 D_00764C40[];
extern s32 D_00764CF8;
extern u8 D_00764D00[];
extern u8 D_00764D40[];
extern s32 D_008656C0;
extern s32 D_00864D48;
extern s32 D_00864E80;
extern s32 D_00864EA8;
extern s16 D_00869970;
extern s16 D_00869972;
extern s16 D_00869974;

struct Ps2LibState {
    s16 unk0;
    s16 unk2;
    u8 pad4[8];
    u8 unkC;
    u8 padD;
    u16 unkE;
};
extern struct Ps2LibState* func_0012B6E0(void);
extern s32 func_0012C3B0(s32);
extern s32 func_0012D078(void);
extern void func_00132BB0(void*);
extern void func_00132EE0(void*, s32);
extern void func_00101FB0(s32);
extern void func_00106EE0(s32, s32);
extern void func_00109BF0(s32, s32);
extern void func_0010CCD0(void);
extern void func_0010E720(s32, s32, s32, s32, s32);
extern void func_0010EC00(s32, s32, s32, s32);
extern void func_00126920(void);
extern void func_00127060(s32, s32);

extern void func_00106CD0(void);
extern void func_00106CE0(void);
extern void func_0010CCE0(s32);
extern s8 func_00101F20(s32);
extern void func_00126C20(void);
extern void* func_0012AC00(void);
extern s32 func_00131270(void);
extern s32 func_00131280(void);
extern void func_00131600(void);
extern s8 func_0016B160(void);
extern void func_0016B380(s32);
extern void func_0016B4E0(void);
extern void func_0016D010(s32);
extern void func_0016D070(s32, s32);
extern s32 func_0016D090(void);
struct Ps2PadState {
    s32 held;
    s32 previous;
    s32 pressed;
};
extern struct Ps2PadState D_0098C8F0;
extern struct Ps2PadState D_0098C900;
extern s32 D_008656C8;
extern s8 D_008656D0;
void func_006FD100(void);
void func_006FD1B0(void);
void func_00715BD0(void);
void func_00715D30(void);
void func_00715F60(void);
void func_00716090(void);

extern u8 D_00760680;
extern s32 D_00764C20;
extern s32 D_00764C30;
extern s32 D_00764C38;

void func_006F5950(void);
void func_006F6730(void);
void func_006FCE40(void);
void func_00714D90(void);
void func_00715170(void);
void func_00715190(void);

struct Ps2SaveData;
extern void func_0012AD70(s32);
extern void func_001198B0(void (*)(void), void (*)(struct Ps2SaveData*), void (*)(struct Ps2SaveData*),
    void (*)(void), s32, s32, s32, s32);
void func_00662FB0(void);
void func_00662FC0(struct Ps2SaveData* save);
void func_006630A0(struct Ps2SaveData* save);
void func_00663180(void);
void func_00716000(void);
void func_00716030(void);

#endif

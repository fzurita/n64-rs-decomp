typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 lives[1];
    u8 rank[1];
    u8 pad02[10];
    u8 medals[19];
    u8 highestLevel;
    u8 pad20;
    u8 continueMode;
    u8 pad22[2];
    u8 ownerId;
} ProfileInfo;

typedef struct {
    u8 level;
    u8 pad01[3];
    u8 saveSlot;
    u8 pad05[2];
    char pilotName[1][4];
    u8 pad0B;
    u32 cheatFlags[1];
    u8 pad10[8];
    u32 progressWords[1];
} GameInfo;

typedef struct {
    char pilotName[4];
    u8 rank;
    u8 missionsCompleted;
    u8 pad06[6];
    u32 progressFlags;
    u8 highScoreId;
    u8 pad11[3];
} ProfileProgress;

typedef struct {
    u8 pad00[0x14];
    ProfileProgress slots[3];
    u8 pad50;
    u8 currentSlot;
} SaveFile;

extern void func_80007d2c(char *, char *);
extern void c_memcpy(void *, void *, s32);
extern void func_800635d4(ProfileProgress *, u8 *);
extern void func_80063c64(SaveFile *);

extern ProfileInfo D_801216e0;
extern GameInfo D_80121710;
extern SaveFile D_8012b160;
extern ProfileProgress D_8012b174[];

void func_800625ac(u8 slot) {
    u8 medals[0x14];
    ProfileProgress *p;
    u8 i;
    u32 j;

    for (i = 0; i < 1; i++) {
        D_801216e0.lives[i] = 3;
    }

    p = &D_8012b174[slot];
    for (j = 0; j < 1; j++) {
        D_801216e0.rank[j] = p->rank;
        func_80007d2c(D_80121710.pilotName[j], p->pilotName);
        D_80121710.cheatFlags[j] = (D_80121710.cheatFlags[j] & ~0x7FFE00U) | (p->progressFlags & 0x7FFE00U);
    }

    D_801216e0.highestLevel = p->missionsCompleted;
    D_80121710.level = p->missionsCompleted;
    D_801216e0.ownerId = p->highScoreId;
    D_80121710.saveSlot = slot;
    func_800635d4(p, medals);
    c_memcpy(D_801216e0.medals, medals, 19);
    D_801216e0.continueMode = 1;
    if (D_80121710.progressWords[0] & 0x01000000U) {
        D_80121710.cheatFlags[0] |= 0x0001FE00U;
    }
    if (D_8012b160.currentSlot != slot) {
        D_8012b160.currentSlot = slot;
        func_80063c64(&D_8012b160);
    }
}

/* @rodata_f32 0x3f8ccccd=ovl1_D_80099c8c 0x3f400000=ovl1_D_80099c90 0x3f4ccccd=ovl1_D_80099c94 0x40a00000=ovl1_D_80099c98 */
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
    s16 a[3];
} Tabs3;

typedef struct {
    u16 a[4];
} Ids4;

typedef struct {
    u32 time;
    u16 kills;
    u8 accuracy;
    u8 friendlies;
    u8 bonuses;
} MedalReq;

typedef struct {
    u32 time;
    u32 shotsFired;
    u32 shotsHit;
    u16 kills;
    u8 friendlies;
    u8 bonuses;
} MedalStats;

typedef struct {
    s8 lives;
    u8 rank;
    u8 pad02[0xA];
    u8 medals[0x14];
} ProfileData;

extern s32 func_80007d2c(char *, char *);
extern s32 sprintf(char *, char *, ...);
extern s32 func_8002bca0(char *);
extern char *func_8004d09c(s32);
extern void func_80059118(s32, void *, s32);
extern s32 func_800627d0(u8);
extern char *func_800630c4(u8);
extern s32 func_80063538(u8);
extern s32 func_800638e0(u8);
extern s32 func_80063a64(s32);
extern s32 func_80063aa8(void);
extern void func_80077ca4(u16, u16, f32);
extern void *func_800799b0(u16, u16);
extern void *func_80079a70(s32, char *, s32, s32, s32);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(u16, u16, void *);
extern s32 func_80079c0c(u16, s16 *, s32);
extern s32 func_80079c34(u16);
extern u8 ovl1_func_800aafe0(u8, MedalStats *);
extern u8 ovl1_func_800ab118(u8 *);
extern MedalReq *ovl1_func_800ab170(u8, u8);
extern u8 ovl1_func_800ab220(MedalReq *, MedalStats *);
extern u8 ovl1_func_800ab2e4(MedalStats *);
extern s32 ovl1_func_800bd26c(u8 *);
extern Tabs3 ovl1_D_80099c48;
extern Ids4 ovl1_D_80099c50;
extern char ovl1_D_80099c58[];
extern char ovl1_D_80099c64[];
extern char ovl1_D_80099c6c[];
extern char ovl1_D_80099c74[];
extern s32 ovl1_D_800bdc60;
extern u8 ovl1_D_800bdc64;
extern u8 ovl1_D_800bdc6c;
extern s32 ovl1_D_800bdc7c;
extern s32 ovl1_D_800bdc80;
extern u16 ovl1_D_800be1b4[];
extern s32 ovl1_D_800c0868;
extern u16 ovl1_D_800c125e;
extern u16 ovl1_D_800c1260;
extern f32 ovl1_D_800c12f0;
extern ProfileData D_801216e0;
extern u8 D_80121714;

u8 ovl1_func_800b75ec(MedalStats *stats, u8 level, u8 mode) {
    char textA[0x100];
    char textB[0x100];
    Tabs3 tabs;
    u8 newBest;
    u8 oldRank;
    u8 grade;
    MedalReq *req;
    u8 pct;
    u8 met;
    u8 rank;
    char *unlockMsg;
    u16 i;

    newBest = 0;
    tabs = ovl1_D_80099c48;
    oldRank = D_801216e0.rank;
    if (mode != 0) {
        stats->time = 0;
    } else {
        u8 earned = ovl1_func_800aafe0(level, stats);
        if (earned > D_801216e0.medals[level]) {
            D_801216e0.medals[level] = earned;
            func_800627d0(level);
            newBest = 1;
        }
        func_800638e0(level);
    }
    grade = (D_801216e0.medals[level] == 3) ? 3 : (D_801216e0.medals[level] + 1);
    req = ovl1_func_800ab170(level, grade);
    met = ovl1_func_800ab220(req, stats);
    pct = ovl1_func_800ab2e4(stats);
    rank = ovl1_func_800ab118(D_801216e0.medals);
    unlockMsg = (mode == 0) ? func_800630c4(level) : NULL;
    D_801216e0.rank = rank;
    func_80063aa8();
    ovl1_func_800bd26c(D_801216e0.medals);
    func_80063538(D_80121714);
    func_80063a64(4);

    func_80079a70(8, func_8004d09c(ovl1_D_800be1b4[mode]), 0xE, -0x100, -0x64);
    func_80079a70(8, func_8004d09c(ovl1_D_800be1b4[mode]), 0xF, -0xFF, -0x62);
    func_80079a70(5, func_8004d09c(level), 0, -0x100, -0x8C);
    func_80079a70(5, func_8004d09c(level), 1, -0xFF, -0x8A);
    if ((D_801216e0.lives <= 0) || (mode == 0)) {
        textA[0] = 0;
    } else {
        sprintf(textA, (D_801216e0.lives != 1) ? func_8004d09c(0xE6) : func_8004d09c(0xE7), D_801216e0.lives);
    }
    if (unlockMsg != NULL) {
        func_80007d2c(textA, unlockMsg);
    }
    func_80079a70(8, textA, 2, -0x100, -0x48);
    func_80079a70(8, textA, 3, -0xFF, -0x46);
    sprintf(textA, func_8004d09c(0xD9), func_8004d09c(grade + 0x6B));
    func_80079a70(8, textA, 4, -0x94, (level != 0x10) ? -0x32 : -0x16);
    func_80079a70(8, textA, 5, -0x93, (level != 0x10) ? -0x30 : -0x14);
    func_80079c0c(8, tabs.a, 3);
    func_80079ba0(1, 0, 0);
    func_80079a70(8, (level == 0x10) ? func_8004d09c(0xDB) : func_8004d09c(0xDA), 6, -0x8A, -0xF);
    func_80079a70(8, (level == 0x10) ? func_8004d09c(0xDB) : func_8004d09c(0xDA), 7, -0x89, -0xD);

    if (level == 0x10) {
        Ids4 ids = ovl1_D_80099c50;
        textB[0] = 0;
        textA[0] = 0;
        if (D_801216e0.medals[level] == 0) {
            sprintf(textB, ovl1_D_80099c58, func_8004d09c(ids.a[0]), func_8004d09c(ids.a[0]));
        } else if (D_801216e0.medals[level] != 3) {
            sprintf(textA, ovl1_D_80099c64, func_8004d09c(ids.a[D_801216e0.medals[level]]));
            sprintf(textB, ovl1_D_80099c6c, func_8004d09c(ids.a[grade]));
        } else {
            sprintf(textA, ovl1_D_80099c58, func_8004d09c(ids.a[3]), func_8004d09c(ids.a[3]));
        }
    } else {
        u16 lenB = 0;
        u16 lenA = 0;
        textB[0] = 0;
        textA[0] = 0;
        for (i = 0; i < 5; i++) {
            char *out = ((met >> i) & 1) ? &textA[lenA] : &textB[lenB];
            switch (i) {
            case 0:
                sprintf(out, func_8004d09c(0xDC), stats->time / 60, stats->time % 60);
                sprintf(&textA[func_8002bca0(textA)], func_8004d09c(0xE1), req->time / 60, req->time % 60);
                break;
            case 1:
                sprintf(out, func_8004d09c(0xDD), stats->kills);
                sprintf(&textA[func_8002bca0(textA)], func_8004d09c(0xE2), req->kills);
                break;
            case 2:
                sprintf(out, func_8004d09c(0xDE), pct);
                sprintf(&textA[func_8002bca0(textA)], func_8004d09c(0xE3), req->accuracy);
                break;
            case 3:
                sprintf(out, func_8004d09c(0xDF), stats->friendlies);
                sprintf(&textA[func_8002bca0(textA)], func_8004d09c(0xE4), req->friendlies);
                break;
            case 4:
                sprintf(out, func_8004d09c(0xE0), stats->bonuses);
                sprintf(&textA[func_8002bca0(textA)], func_8004d09c(0xE5), req->bonuses);
                break;
            }
            sprintf(&textB[func_8002bca0(textB)], ovl1_D_80099c74);
            lenA = func_8002bca0(textA);
            lenB = func_8002bca0(textB);
        }
    }
    func_80079a70(8, textA, 8, -0x8A, -0xF);
    func_80079a70(8, textA, 9, -0x89, -0xD);
    func_80079a70(8, textB, 0xA, -0x8A, -0xF);
    func_80079a70(8, textB, 0xB, -0x89, -0xD);
    func_80079c34(8);
    func_80079ba0(2, 0x200, 0);

    if (newBest == 1) {
        sprintf(textB, func_8004d09c(0xEA), func_8004d09c(D_801216e0.medals[level] + 0x6B));
    } else {
        sprintf(textB, func_8004d09c(0xEB));
    }
    sprintf(textA, (rank != oldRank) ? func_8004d09c(0xEC) : func_8004d09c(0xED), textB);
    func_80079a70(8, textA, 0xC, -0x100, 0x50);
    func_80079a70(8, textA, 0xD, -0xFF, 0x52);
    func_80079a70(5, func_8004d09c(rank + 0xA6), 2, -0x100, newBest ? 0x96 : 0x84);
    func_80079a70(5, func_8004d09c(rank + 0xA6), 3, -0xFF, newBest ? 0x98 : 0x86);

    for (i = 2; i < 0x10; i++) {
        func_80077ca4(8, i, 1.0f);
        func_80079bc8(8, i, &ovl1_D_800bdc60);
        if (i & 1) {
            func_80059118(ovl1_D_800c0868, func_800799b0(8, i), 0x19);
        }
    }
    func_80079bc8(8, 2, &ovl1_D_800bdc64);
    func_80077ca4(8, 2, 1.1f);
    func_80077ca4(8, 3, 1.1f);
    func_80079bc8(8, 4, &ovl1_D_800bdc6c);
    func_80079bc8(8, 6, &ovl1_D_800bdc6c);
    func_80079bc8(8, 8, &ovl1_D_800bdc7c);
    func_80079bc8(8, 0xA, &ovl1_D_800bdc80);
    func_80079bc8(8, 0xC, &ovl1_D_800bdc64);
    func_80079bc8(8, 0xE, &ovl1_D_800bdc6c);

    for (i = 0; i < 4; i++) {
        if (i & 1) {
            func_80079bc8(5, i, &ovl1_D_800bdc60);
            func_80059118(ovl1_D_800c0868, func_800799b0(5, i), 0x19);
        } else {
            func_80079bc8(5, i, &ovl1_D_800bdc64);
        }
        func_80077ca4(5, i, (i < 2) ? 0.8f : 0.75f);
    }
    ovl1_D_800c125e = 0;
    ovl1_D_800c1260 = 0;
    ovl1_D_800c12f0 = 5.0f;
    return D_801216e0.medals[level];
}

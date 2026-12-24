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

typedef struct HighScoreRecord {
    u8 name[3];
    u8 mission;
    union {
        u16 all;
        u8 b[2];
    } score;
    u16 pad06;
} HighScoreRecord;

typedef struct HighScoreState {
    u8 phase;
    s8 first;
    s8 dir;
    u8 pad03;
    f32 time;
    f32 posX[20];
    f32 posY[20];
} HighScoreState;

typedef struct Rgba {
    u8 c[4];
} Rgba;

typedef struct FontLayer {
    u8 pad00[0x14];
    u32 flags;
    f32 x;
    f32 y;
    u8 pad20[4];
    f32 scaleX;
    f32 scaleY;
    u8 rgba[4];
} FontLayer;

typedef struct SaveStruct {
    u8 pad00[0x24];
    u8 rank;
} SaveStruct;

extern void *memcpy(void *, const void *, u32);
extern f32 func_8002b2e0(f32);
extern s32 func_8002bca0(const char *);
extern char *func_8004d09c(s32);
extern void func_800590cc(s32, FontLayer *, s32);
extern void func_80059118(s32, FontLayer *, s32);
extern f32 func_8005ad34(f32);
extern u32 func_8006eaa0(u8);
extern void func_800779e4(s32, u16, s32);
extern void func_80077ca4(s32, u16, f32);
extern FontLayer *func_800799b0(s32, u16);
extern void func_80079a70(s32, const char *, u16, s16, s16);
extern void func_80079ba0(s32, s32, s32);
extern void func_80079bc8(s32, u16, u8 *);
extern void func_80079c0c(s32, u16 *, s32);
extern void func_80079c34(s32);
extern void func_8008db88(s32, s32, s32);
extern FontLayer *ovl1_func_800a4e38(s32);
extern s32 sprintf(char *, const char *, ...);

extern SaveStruct D_80121710;
extern u8 ovl1_D_800bdc64[];
extern u8 ovl1_D_800bdc68[];
extern u8 ovl1_D_800bdc6c[];
extern u8 ovl1_D_800bdc70[4];
extern u8 ovl1_D_800bdc88[4];
extern f32 ovl1_D_800c0864;
extern s32 ovl1_D_800c0868;
extern s32 ovl1_D_800c0870;
extern s32 ovl1_D_800c0904;
extern char ovl1_D_800c0a50[];

void ovl1_func_800b56f8(HighScoreRecord *table, HighScoreState *h_state, u8 player, f32 dt, f32 fade, u8 keys) {
    char line2[0x80];
    char cols[3][0x30];
    u16 tabs1[6] = { 45, 90, 320, 360, 400, 0 };
    u16 tabs2[4] = { 317, 357, 397, 0 };
    u8 rgb[4];
    char name[4];
    f32 amp;
    s8 k;

    amp = 0.0f;
    switch (h_state->phase) {
    case 0: {
        s8 i;
        s8 row;
        func_80079c0c(0xB, tabs1, 5);
        func_80079c0c(5, tabs1, 5);
        func_80079ba0(1, 0, 0);
        line2[0] = 0;
        ovl1_D_800c0a50[0] = 0;
        cols[2][0] = 0;
        cols[1][0] = 0;
        cols[0][0] = 0;
        row = 0;
        for (i = h_state->first; i < h_state->first + 5; i++, row++) {
            u8 grade = (u8)(((table[i].score.b[1] & 0x1F) + ((table[i].score.all >> 5) & 0x1F) * 2 + ((table[i].score.all >> 10) & 0x1F) * 4) >> 2);
            if (grade >= 0x10) {
                grade = 0xF;
            }
            sprintf(ovl1_D_800c0a50 + func_8002bca0(ovl1_D_800c0a50), "\t\t%s\t\t\t\n\t\t%s",
                    func_8004d09c(table[i].mission), func_8004d09c(grade + 0xA6) + 1);
            ovl1_D_800c0a50[func_8002bca0(ovl1_D_800c0a50) - 1] = 0;
            sprintf(ovl1_D_800c0a50 + func_8002bca0(ovl1_D_800c0a50), "\n\n");
            sprintf(line2 + func_8002bca0(line2), "%d%s\n\n\n", i + 1,
                    (i == 0) ? func_8004d09c(0xD5) :
                    (i == 1) ? func_8004d09c(0xD6) :
                    (i == 2) ? func_8004d09c(0xD7) :
                               func_8004d09c(0xD8));
            sprintf(cols[0] + func_8002bca0(cols[0]), "%d\n\n\n", (table[i].score.all >> 10) & 0x1F);
            sprintf(cols[1] + func_8002bca0(cols[1]), "%d\n\n\n", (table[i].score.all >> 5) & 0x1F);
            sprintf(cols[2] + func_8002bca0(cols[2]), "%d\n\n\n", table[i].score.all & 0x1F);
            name[0] = table[i].name[0];
            name[1] = table[i].name[1];
            name[2] = table[i].name[2];
            name[3] = 0;
            func_80079a70(5, name, row + 2, -0xB4, row * 0x33 - 0x6E);
        }
        func_80079a70(0xB, ovl1_D_800c0a50, 1, -0xDC, -0x6E);
        func_80079a70(0xB, line2, 2, -0xD1, -0x66);
        func_80079ba0(2, 0x200, 0);
        for (k = 0; k < 3; k++) {
            func_80079a70(0xB, cols[k], k + 3, tabs2[k] - 0x1C5 + (k == 2), -0x66);
        }
        func_80079ba0(1, 0, 0);
        for (row = 0; row < 5; row++) {
            func_80077ca4(5, row + 2, 0.71f);
            func_80079bc8(5, row + 2, ovl1_D_800bdc6c);
        }
        for (k = 1; k <= 5; k++) {
            func_80079bc8(0xB, k, ovl1_D_800bdc64);
            func_80077ca4(0xB, k, 1.0f);
        }
        func_80079c0c(8, tabs2, 7);
        func_80079a70(8, "\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02\n\n\n\t\x04\t\x03\t\x02", 1, -0xC4, -0x5E);
        func_80059118(ovl1_D_800c0868, func_800799b0(8, 1), 0x19);
        func_80079bc8(8, 1, ovl1_D_800bdc68);
        func_80077ca4(8, 1, 1.0f);
        func_80079ba0(2, 0x200, 0);
        func_80079c34(0xB);
        func_80079c34(8);
        func_80079c34(5);
        for (k = 0; k < 5; k++) {
            FontLayer *l = func_800799b0(0xB, k + 1);
            h_state->posX[k] = l->x;
            h_state->posY[k] = l->y;
            l = func_800799b0(5, k + 2);
            h_state->posX[k + 5] = l->x;
            h_state->posY[k + 5] = l->y;
            if (k < 1) {
                l = func_800799b0(8, k + 1);
                h_state->posX[k + 10] = l->x;
                h_state->posY[k + 10] = l->y;
            }
        }
        h_state->phase = 1;
    }
    case 1:
        h_state->time += dt * 1.2717f;
        if (h_state->time > 1.0f) {
            h_state->time = 1.0f;
        }
        amp = h_state->time * 254.0f;
        if (h_state->time == 1.0f) {
            h_state->time = 0.0f;
            h_state->phase = 2;
        }
        break;
    case 2: {
        s8 dir = 1;
        h_state->time += dt;
        amp = 254.0f;
        if (keys != 0) {
            if (func_8006eaa0(player) & 0xA00A00) {
                h_state->time = 10.0f;
                dir = -1;
            }
            if (func_8006eaa0(player) & 0x500500) {
                h_state->time = 10.0f;
            }
        }
        if (h_state->time >= 10.0f) {
            func_8008db88(0x7A, 0x3C, 0x40);
            h_state->dir = dir;
            h_state->time = 0.0f;
            h_state->phase = 3;
        }
        break;
    }
    case 3:
        h_state->time += dt * 1.2717f;
        if (h_state->time > 1.0f) {
            h_state->time = 1.0f;
        }
        amp = (1.0f - h_state->time) * 254.0f;
        if (h_state->time == 1.0f) {
            h_state->first += h_state->dir * 5;
            if (h_state->first >= 10) {
                h_state->first = 0;
            }
            if (h_state->first < 0) {
                h_state->first = 5;
            }
            h_state->time = 0.0f;
            h_state->phase = 0;
        }
        break;
    }

    for (k = 0; k < 8; k++) {
        func_800590cc(ovl1_D_800c0870, func_800799b0(0xB, k), 0);
    }

    for (k = 0; k < 5; k++) {
        f32 off = func_8005ad34(1.0f - (amp * fade) / 254.0f) * 350.0f;
        FontLayer *l;
        if (h_state->phase == 3) {
            off = -off;
        }
        func_800779e4(0xB, k + 1, 0xFF);
        l = func_800799b0(0xB, k + 1);
        l->y = h_state->posY[k] + ((k < 2) ? -1 : 1) * off;
        func_800779e4(5, k + 2, 0xFE);
        l = func_800799b0(5, k + 2);
        l->y = h_state->posY[k + 5] + off;
        if (k < 1) {
            func_800779e4(8, k + 1, 0xFE);
            l = func_800799b0(8, k + 1);
            l->y = h_state->posY[k + 10] + off;
        }
    }

    for (k = 0; k < 5; k++) {
        f32 t = func_8005ad34(func_8002b2e0(ovl1_D_800c0864 / 10.0f + ((f32)(4 - k) * 3.1415927f) / 3.0f) * 0.5f + 0.5f);
        f32 u = 1.0f - t;
        rgb[0] = (u8)((f32)ovl1_D_800bdc70[0] * t + u * 255.0f);
        rgb[1] = (u8)((f32)ovl1_D_800bdc70[1] * t + u * 255.0f);
        rgb[2] = (u8)((f32)ovl1_D_800bdc70[2] * t + u * 255.0f);
        func_80079bc8(5, k + 2, rgb);
    }

    if (D_80121710.rank != 0) {
        FontLayer *l = ovl1_func_800a4e38(ovl1_D_800c0904);
        s32 row = D_80121710.rank - 1;
        if (row >= h_state->first && row < h_state->first + 5) {
            l->flags |= 3;
            memcpy(l->rgba, ovl1_D_800bdc88, 4);
            l->scaleX = 3.9f;
            l->scaleY = 2.55f;
            l->x = -64.0f * l->scaleX;
            l->y = -16.0f * l->scaleY - 93.0f + (f32)(D_80121710.rank - h_state->first - 1) * 51.0f;
            l->rgba[3] = (u8)((func_8002b2e0(ovl1_D_800c0864 / 5.5f) * 15.0f + 75.0f) * amp / 254.0f * fade);
            func_800590cc(ovl1_D_800c0868, l, l->rgba[3] != 0);
        } else {
            func_800590cc(ovl1_D_800c0868, l, 0);
        }
    }
}

/* @rodata_f32 0xc0000000=ovl1_D_80096ad8 0x3f800000=ovl1_D_80096adc 0xbf800000=ovl1_D_80096ae0 */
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

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct TriObj {
    u32 f00;
    u32 f04;
    u32 f08;
    u32 f0C;
    void *f10;
    u32 f14;
    u8 pad18[0x34];
    u32 f4C;
    u32 f50;
    u32 f54;
    u32 f58;
    u32 f5C;
    u32 f60;
    u32 f64;
    u32 f68;
    void *f6C;
    Vec3 *f70;
    u32 f74;
    u8 pad78[0x30];
    u32 fA8;
    u32 fAC;
    void *fB0;
    u32 fB4;
    u32 fB8;
    u32 fBC;
    u32 fC0;
    u16 idx[4];
    u8 col[3][4];
    Vec3 verts[3];
} TriObj;

extern void func_80012900(void *);
extern TriObj ovl1_D_800bf320[7];

void ovl1_func_800a2520(void) {
    u32 i;
    u32 j;

    for (i = 0; i < 7; i++) {
        TriObj *obj = &ovl1_D_800bf320[i];
        obj->f0C = 0;
        obj->f08 = 0;
        obj->f04 = 0;
        obj->f00 = 0;
        obj->f10 = &obj->f4C;
        obj->f14 = 0;

        obj->f50 = 0;
        obj->f4C = 0;
        obj->f54 = 0;
        obj->f58 = 0x09000009;
        obj->f60 = 3;
        obj->f68 = 0;
        obj->f5C = 0;
        obj->f64 = 0;
        obj->f6C = &obj->fA8;
        obj->f70 = obj->verts;
        obj->f74 = 0;
        func_80012900(&obj->f4C);

        obj->fAC = 0;
        obj->fA8 = 0;
        obj->fB0 = &obj->fB8;
        obj->fB4 = 1;
        obj->fB8 = 0x10;
        obj->fBC = 0x080C5000;
        obj->fC0 = 0;
        obj->fB8 |= 0x82;
        obj->fC0 = 0;

        for (j = 0; j < 3; j++) {
            obj->idx[j] = j;
        }
        if (i == 0) {
            obj->col[0][0] = 0xB4;
            obj->col[0][1] = 0xB4;
            obj->col[0][2] = 0xF5;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0xB4;
            obj->col[1][1] = 0xB4;
            obj->col[1][2] = 0xF5;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0;
            obj->col[2][1] = 0;
            obj->col[2][2] = 0xA0;
            obj->col[2][3] = 0;
        } else if (i < 4) {
            obj->col[0][0] = 0xFF;
            obj->col[0][1] = 0xFF;
            obj->col[0][2] = 0xFF;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0xFF;
            obj->col[1][1] = 0xFF;
            obj->col[1][2] = 0xFF;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0x50;
            obj->col[2][1] = 0x50;
            obj->col[2][2] = 0xFF;
            obj->col[2][3] = 0xC8;
        } else {
            obj->col[0][0] = 0;
            obj->col[0][1] = 0;
            obj->col[0][2] = 0x37;
            obj->col[0][3] = 0;
            obj->col[1][0] = 0;
            obj->col[1][1] = 0;
            obj->col[1][2] = 0x37;
            obj->col[1][3] = 0;
            obj->col[2][0] = 0x1E;
            obj->col[2][1] = 0x1E;
            obj->col[2][2] = 0xE1;
            obj->col[2][3] = 0x9B;
        }

        {
            Vec3 *v = obj->f70;
            v[0].x = 1.0f;
            v[0].y = -2.0f;
            v[0].z = 0.0f;
            v[1].x = -1.0f;
            v[1].y = -2.0f;
            v[1].z = 0.0f;
            v[2].x = 0.0f;
            v[2].y = 0.0f;
            v[2].z = 0.0f;
        }
    }
}

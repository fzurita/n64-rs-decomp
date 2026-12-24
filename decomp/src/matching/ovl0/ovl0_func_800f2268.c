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
    s32 unk0;
    u8 *countPtr;
    u16 *ids[2];
    u8 state;
    u8 pad[7];
} Trail_800f2268;

extern s32 func_80036144(u16);
extern Trail_800f2268 ovl0_D_800feb10[];

void ovl0_func_800f2268(u8 arg0) {
    u8 i;
    u8 j;

    ovl0_D_800feb10[arg0].state = 2;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < *ovl0_D_800feb10[arg0].countPtr; j++) {
            if (ovl0_D_800feb10[arg0].ids[i][j] != 0xFFFF) {
                func_80036144(ovl0_D_800feb10[arg0].ids[i][j]);
                ovl0_D_800feb10[arg0].ids[i][j] = 0xFFFF;
            }
        }
    }
}

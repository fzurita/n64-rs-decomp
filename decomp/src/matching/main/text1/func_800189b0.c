/* @rodata_f32 0x47800000=D_8000094c 0x4b800000=D_80000950 */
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
typedef struct { s16 i[4][4]; s16 f[4][4]; } MtxFixed;
typedef struct { f32 m[3][3]; f32 t[3]; } Mat34;
void func_800189b0(MtxFixed *dst, Mat34 *src) {
    s32 row, col, v;
    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            s32 idx = col * 8 + row * 2;
            v = (s32)(src->m[row][col] * 65536.0f);
            *(s16 *)((u8 *)dst + idx) = v >> 16;
            *(s16 *)((u8 *)dst + idx + 32) = v;
        }
        dst->i[3][row] = (v = (s32)(src->t[row] * 16777216.0f)) >> 16;
        dst->f[3][row] = v;
    }
    dst->f[2][3] = 0; dst->i[2][3] = 0;
    dst->f[1][3] = 0; dst->i[1][3] = 0;
    dst->f[0][3] = 0; dst->i[0][3] = 0;
    dst->i[3][3] = 1; dst->f[3][3] = 0;
}
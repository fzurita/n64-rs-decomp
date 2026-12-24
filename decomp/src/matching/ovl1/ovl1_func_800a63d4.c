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

typedef struct JpegDec {
    u8 pad00[0x34];
    u8 *ptr;
    u8 pad38[0x11];
    u8 qtMask;
    u8 pad4A[0x2AE];
    f32 qtables[4][64];
} JpegDec;

extern const u8 ovl1_D_80096da0[];
extern const f64 ovl1_D_80096df0[];

s32 ovl1_func_800a63d4(JpegDec *dec) {
    f32 tmp[64];
    u16 rem;
    u16 id;
    u16 i;
    u16 row;
    u16 col;

    {
        rem = ((dec->ptr[0] << 8) | dec->ptr[1]) - 2;
        dec->ptr += 2;
    }
    do {
        id = *dec->ptr++;
        if (id >= 4) {
            return 9;
        }
        for (i = 0; i < 64; i++) {
            tmp[ovl1_D_80096da0[i]] = (f32)*dec->ptr++;
        }
        dec->qtMask |= (1 << id);
        i = 0;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                dec->qtables[id][i] = (f32)((f64)tmp[i] * ovl1_D_80096df0[row] * ovl1_D_80096df0[col]);
                i++;
            }
        }
        rem -= 0x41;
    } while (rem != 0);
    return 0;
}

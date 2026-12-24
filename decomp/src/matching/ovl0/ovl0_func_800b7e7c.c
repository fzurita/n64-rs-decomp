/* @rodata_f32 0x4f000000=ovl0_D_8009796c */
/* @rodata_f32 0x3f800000=ovl0_D_80097970 */
/* @rodata_f32 0x437f0000=ovl0_D_80097974 */
/* @rodata_f32 0x437f0000=ovl0_D_80097978 */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 *name;
    u8 pattern;
    u8 pad5[3];
} LightDef;

typedef struct {
    u8 data[0x48];
} LightSlot;

typedef struct {
    u8 pad0[0x18];
    LightSlot slots[6];
    f32 timer[6];
    u8 count;
    u8 phase[6];
} LightCtrl;

typedef struct {
    u8 pad0[0x24];
    u16 mat;
} GlobalTex;

extern void ovl0_func_800b58ec(LightSlot *, u16, u8 *);

extern LightDef *ovl0_D_800fc010[];
extern f32 ovl0_D_800fbdf4[][4];
extern u8 ovl0_D_800fc004[4];
extern u8 ovl0_D_800fc008[4];
extern u8 ovl0_D_800fc00c[4];
extern GlobalTex *D_801217d8;

void ovl0_func_800b7e7c(LightCtrl *arg0, u8 arg1, f32 arg2) {
    u8 i;
    u8 alpha;
    u8 *col;

    if (ovl0_D_800fc010[arg1] != NULL) {
        for (i = 0; i < arg0->count; i++) {
            f32 t;
            arg0->timer[i] -= arg2;
            if (arg0->timer[i] <= 0.0f) {
                arg0->phase[i] = (arg0->phase[i] + 1) & 3;
                arg0->timer[i] = ovl0_D_800fbdf4[ovl0_D_800fc010[arg1][i].pattern][arg0->phase[i]];
            }
            t = arg0->timer[i] / ovl0_D_800fbdf4[ovl0_D_800fc010[arg1][i].pattern][arg0->phase[i]];
            switch (arg0->phase[i]) {
                case 0:
                    alpha = 0;
                    break;
                case 1:
                    alpha = (u32)((1.0f - t) * 255.0f);
                    break;
                case 2:
                    alpha = 0xFF;
                    break;
                case 3:
                    alpha = (u32)(t * 255.0f);
                    break;
            }
            switch (ovl0_D_800fc010[arg1][i].name[5]) {
                case 'r':
                    col = ovl0_D_800fc00c;
                    break;
                case 'g':
                    col = ovl0_D_800fc008;
                    break;
                case 'w':
                    col = ovl0_D_800fc004;
                    break;
            }
            col[3] = alpha;
            if (arg0->phase[i] == 0) {
                ovl0_func_800b58ec(&arg0->slots[i], 0xFFFF, col);
            } else {
                ovl0_func_800b58ec(&arg0->slots[i], D_801217d8->mat, col);
            }
        }
    }
}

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

typedef struct { s32 f0; u8 f4; u8 pad[3]; } ElemB7;
typedef struct { f32 f0; u8 pad[12]; } RowDF4;
typedef struct { u8 d[0x48]; } Item48;
typedef struct {
    u8 pad0[0x18];
    Item48 items[6];
    f32 f1C8[6];
    u8 f1E0;
    s8 f1E1[6];
} ArgB7;
extern s32 ovl0_func_800b1540(void *, s32, s32);
extern s32 ovl0_func_800b8b04(s32);
extern RowDF4 ovl0_D_800fbdf4[];
extern ElemB7 *ovl0_D_800fc010[];
void ovl0_func_800b7d60(ArgB7 *arg0, s32 arg1) {
    u8 i;
    s32 v;

    if (ovl0_D_800fc010[(u8)arg1] != NULL) {
        arg0->f1E0 = 0;
        for (i = 0; ovl0_D_800fc010[(u8)arg1][i].f0 != 0; i++) {
            v = ovl0_func_800b8b04(ovl0_D_800fc010[(u8)arg1][i].f0);
            if (v != 0) {
                ovl0_func_800b1540(&arg0->items[arg0->f1E0], v, 1);
                arg0->f1C8[arg0->f1E0] = ovl0_D_800fbdf4[ovl0_D_800fc010[(u8)arg1][arg0->f1E0].f4].f0;
                arg0->f1E1[arg0->f1E0] = 0;
                arg0->f1E0++;
            }
        }
    }
}

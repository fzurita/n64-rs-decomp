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

typedef struct { u8 pad_0[0x8]; void *f_0x8; u8 pad_1[0x4]; s32 f_0x10; s32 f_0x14; } Arg_8004d3c8;
typedef struct { void *f_0x0; s32 f_0x4; u16 f_0x8; u8 pad_0[0x6]; void *f_0x10; u8 pad_1[0x4]; f32 f_0x18; f32 f_0x1C; } Layer_8004d3c8;
typedef struct { u16 f_0x0; u8 f_0x2; u8 f_0x3; u8 pad[8]; s16 f_0xC; u8 pad2[4]; s16 f_0x12; s16 f_0x14; } Sub_8004d3c8;
extern u16 func_8005fe50(void);
extern u16 func_8005fe60(void);
extern Layer_8004d3c8 *func_800799b0(u16, s32);
extern Sub_8004d3c8 *D_80129be0;
extern u16 D_80129be4;
void func_8004d3c8(Arg_8004d3c8 *arg0) {
    Layer_8004d3c8 *temp_v0;
    void *temp_v1;

    if ((D_80129be0->f_0x0 != 0xFFFF) && (D_80129be0->f_0x3 != 0)) {
        temp_v0 = func_800799b0(D_80129be4, 0);
        temp_v1 = arg0->f_0x8;
        temp_v0->f_0x0 = temp_v1;
        if (temp_v1 != NULL) {
            (*(void **)((s8 *)(temp_v1) + 4)) = temp_v0;
        }
        temp_v0->f_0x4 = 0;
        arg0->f_0x8 = temp_v0;
        temp_v0->f_0x18 = (f32)((-arg0->f_0x10 / 2) + D_80129be0->f_0x12);
        temp_v0->f_0x1C = (f32)((arg0->f_0x14 / 2) + D_80129be0->f_0x14 + D_80129be0->f_0xC);
        if ((func_8005fe60() == 0x154) && (func_8005fe50() == 0x140)) {
            temp_v0->f_0x1C += (f32)D_80129be0->f_0xC;
        }
        if ((D_80129be0->f_0x0 == 0x222) || (D_80129be0->f_0x0 == 0x223)) {
            void *a = temp_v0->f_0x10;
            temp_v0->f_0x18 = (f32)(((arg0->f_0x10 / 2) - *(s16 *)((s8 *)a + temp_v0->f_0x8 * 4 - 4)) - (*(s16 *)((s8 *)a + 4) * 5));
        }
    }
}

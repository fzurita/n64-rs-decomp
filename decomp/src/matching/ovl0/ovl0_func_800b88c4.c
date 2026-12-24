/* @rodata_f32 0x3ba3d70a=ovl0_D_800979c4,ovl0_D_800979c8,ovl0_D_800979cc,ovl0_D_800979d0 */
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

typedef struct { u8 pad_0[0x20]; f32 f_0x20; u8 pad_1[0x94]; s32 f_0xB8; } Arg88;
typedef struct { u8 pad_0[0x8]; f32 f_0x8; f32 f_0xC; } S0_88;
typedef struct { u8 pad_0[0x292]; u16 f_0x292; u8 pad_end[0xC]; } Elem88;
extern f32 func_80018960(void *, void *);
extern void *func_8003750c(u16);
extern Elem88 D_80128988[];
void ovl0_func_800b88c4(Arg88 *arg0, void *arg1) {
    f32 temp_f4;
    S0_88 *temp_s0;

    temp_s0 = *(S0_88 **)((s8 *)func_8003750c(D_80128988[arg0->f_0xB8].f_0x292) + 4);
    if (func_80018960(arg1, (u8 *)arg0 + 0x10) > 0.0f) {
        temp_s0->f_0x8 -= 0.005f;
    } else {
        temp_s0->f_0x8 += 0.005f;
    }
    temp_f4 = *(f32 *)((s8 *)arg1 + 4);
    if ((temp_f4 > 0.0f && arg0->f_0x20 > 0.0f) || (temp_f4 < 0.0f && arg0->f_0x20 < 0.0f)) {
        temp_s0->f_0xC += 0.005f;
    } else {
        temp_s0->f_0xC -= 0.005f;
    }
}

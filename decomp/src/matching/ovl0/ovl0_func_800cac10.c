/* @rodata_f32 0x3f800000=ovl0_D_80098b50,ovl0_D_80098b64 0x40490fdb=ovl0_D_80098b54,ovl0_D_80098b60 0x3f000000=ovl0_D_80098b58,ovl0_D_80098b68 0x41200000=ovl0_D_80098b5c,ovl0_D_80098b6c */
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

extern s32 func_80018240(s32, f32);
extern f32 func_80025000(f32);
extern u32 sndCheckEmitter();
extern s32 sndUpdateEmitter();
void ovl0_func_800cac10(void *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 temp_f2;
    u8 temp_v0;
    void *temp_s1;

    temp_f2 = (*(f32 *)((s8 *)(arg0) + (0xEC)));
    if (temp_f2 > 0.0f) {
        temp_f0 = (*(f32 *)((s8 *)(arg0) + (0xE8))) + (temp_f2 * arg1);
        (*(f32 *)((s8 *)(arg0) + (0xE8))) = temp_f0;
        if (temp_f0 > 1.0f) {
            (*(f32 *)((s8 *)(arg0) + (0xE8))) = 1.0f;
            (*(f32 *)((s8 *)(arg0) + (0xEC))) = 0.0f;
        }
        (*(f32 *)((s8 *)(arg0) + (0xE4))) = (f32) ((1.0f - ((func_80025000((*(f32 *)((s8 *)(arg0) + (0xE8))) * 3.1415927f) + 1.0f) * 0.5f)) * 10.0f);
    } else if (temp_f2 < 0.0f) {
        temp_f0_2 = (*(f32 *)((s8 *)(arg0) + (0xE8))) + (temp_f2 * arg1);
        (*(f32 *)((s8 *)(arg0) + (0xE8))) = temp_f0_2;
        if (temp_f0_2 < 0.0f) {
            (*(f32 *)((s8 *)(arg0) + (0xE8))) = 0.0f;
            (*(f32 *)((s8 *)(arg0) + (0xEC))) = 0.0f;
        }
        (*(f32 *)((s8 *)(arg0) + (0xE4))) = (f32) ((1.0f - ((func_80025000((*(f32 *)((s8 *)(arg0) + (0xE8))) * 3.1415927f) + 1.0f) * 0.5f)) * 10.0f);
    }
    func_80018240((*(s32 *)((s8 *)(arg0) + (0x98))) + 0x1C, (*(f32 *)((s8 *)(arg0) + (0xE4))));
    func_80018240((*(s32 *)((s8 *)(arg0) + (0x9C))) + 0x1C, -(*(f32 *)((s8 *)(arg0) + (0xE4))));
    temp_s1 = (unsigned char *)(arg0) + 0xA0;
    if ((*(u8 *)((s8 *)(arg0) + (0xF0))) != 0) {
        temp_v0 = sndCheckEmitter(temp_s1);
        (*(u8 *)((s8 *)(arg0) + (0xF0))) = temp_v0;
        if (temp_v0) {
            sndUpdateEmitter(temp_s1, arg0, (unsigned char *)(arg0) + 0x24, (*(u8 *)((s8 *)(arg0) + (0xF1))));
        }
    }
}

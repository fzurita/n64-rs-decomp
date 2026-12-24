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

extern void * func_800020c0();
extern s32 func_80012900();
void *func_80050af8(void *arg0, void *arg1) {
    void *temp_a0;
    void *var_s0;

    var_s0 = arg1;
    if (var_s0 == NULL) {
        var_s0 = func_800020c0(0xB4, 0);
    }
    (*(s32 **)(var_s0)) = arg0;
    temp_a0 = (unsigned char *)(var_s0) + 0x58;
    (*(u16 *)((s8 *)(arg0) + (0x3A))) = (u16) ((*(u16 *)((s8 *)(arg0) + (0x3A))) + 1);
    (*(s32 *)((s8 *)(var_s0) + (4))) = 0;
    (*(s16 *)((s8 *)(var_s0) + (8))) = 1;
    (*(s8 *)((s8 *)(var_s0) + (0xA))) = 0;
    (*(s8 *)((s8 *)(var_s0) + (0xB))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x18))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x14))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0xC))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x10))) = 0;
    (*(s32 **)((s8 *)(var_s0) + (0x1C))) = temp_a0;
    (*(s32 *)((s8 *)(var_s0) + (0x20))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x5C))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x58))) = 0;
    (*(s32 *)((s8 *)(var_s0) + (0x60))) = (s32) (*(s32 *)((s8 *)((*(s32 **)((s8 *)(arg0) + (0x18)))) + (4)));
    (*(s32 *)((s8 *)(var_s0) + (0x64))) = 4;
    func_80012900(temp_a0);
    return var_s0;
}

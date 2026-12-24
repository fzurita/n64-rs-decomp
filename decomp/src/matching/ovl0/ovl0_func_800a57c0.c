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

extern s32 func_80036144();
extern s32 func_80036498();
extern s32 func_800375e8();
extern s32 func_800868bc();
void ovl0_func_800a57c0(void *arg0) {
    s32 temp_a0;

    if ((*(u16 *)((s8 *)(arg0) + (0x1CC))) != 0xFFFF) {
        do {
            temp_a0 = func_800375e8((*(u16 *)((s8 *)(arg0) + (0x1CC)))) & 0xFFFF;
            if (temp_a0 == 0xFFFF) {
                break;
            }
            func_80036144(temp_a0);
        } while (1);
        func_80036498((*(u16 *)((s8 *)(arg0) + (0x1CC))));
        (*(u16 *)((s8 *)(arg0) + (0x1CC))) = 0xFFFFU;
    }
    if ((*(u8 *)((s8 *)(arg0) + (0x24C))) != 0) {
        (*(u8 *)((s8 *)(arg0) + (0x24C))) = 0U;
        func_800868bc((unsigned char *)(arg0) + 0x208);
    }
}

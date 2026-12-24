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

extern s32 func_80007d2c();
s32 func_800510cc(void **arg0, void *arg1) {
    void *temp_s0;

    (*(s32 **)((s8 *)(arg1) + (8))) = NULL;
    (*(s8 *)(arg1)) = 0;
    (*(s16 *)((s8 *)(arg1) + (6))) = 0;
    temp_s0 = (*(s32 **)((s8 *)(*arg0) + (0x30)));
    if (temp_s0 != NULL) {
        if ((*(u8 *)(temp_s0)) != 0) {
            func_80007d2c(arg1, temp_s0);
            (*(s16 *)((s8 *)(arg1) + (6))) = (s16) (*(u8 *)((s8 *)(temp_s0) + (7)));
            (*(s32 **)((s8 *)(arg1) + (8))) = (void *) ((unsigned char *)(((unsigned char *)(temp_s0) + ((*(u8 *)((s8 *)(temp_s0) + (7))) * 0x24))) + 8);
            return 1;
        }
        return 0;
    }
    return 0;
}

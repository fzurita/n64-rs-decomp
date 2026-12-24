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

extern s32 func_80081380();
extern s32 func_800813c8();
extern s32 func_80083e50();
extern u8 D_80095660;
extern s32 D_80139b44;
s32 func_800868bc(void *arg0) {
    s32 temp_a0;
    void **temp_v1_2;
    void *temp_v1;

    if (D_80095660 != 0) {
        func_80081380();
        temp_v1 = (*(s32 **)(arg0));
        if (temp_v1 != NULL) {
            (*(s32 ***)((s8 *)(temp_v1) + (4))) = (void **) (*(s32 ***)((s8 *)(arg0) + (4)));
        }
        temp_v1_2 = (*(s32 ***)((s8 *)(arg0) + (4)));
        if (temp_v1_2 != NULL) {
            *temp_v1_2 = (*(s32 **)(arg0));
        } else {
            D_80139b44 = (s32) (*(s32 **)(arg0));
        }
        temp_a0 = (*(s32 *)((s8 *)(arg0) + (0x34)));
        (*(s32 *)((s8 *)(arg0) + (8))) = (s32) (*(u16 *)((s8 *)(arg0) + (0xA)));
        if (temp_a0 != -1) {
            func_80083e50(temp_a0);
        }
        func_800813c8();
        return 1;
    }
    return 0;
}

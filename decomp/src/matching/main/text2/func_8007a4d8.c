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

extern s32 D_8012b7e0;
void func_8007a4d8(void *arg0) {
    s32 temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    temp_v0 = D_8012b7e0;
    D_8012b7e0 = temp_v0 + 4;
    (*(s32 *)(temp_v0)) = (s32) ((unsigned char *)(arg0) + 0x1C);
    temp_a0 = (*(s32 **)((s8 *)(arg0) + (0xC)));
    if (temp_a0 != NULL) {
        func_8007a4d8(temp_a0);
    }
    temp_a0_2 = (*(s32 **)(arg0));
    if (temp_a0_2 != NULL) {
        func_8007a4d8(temp_a0_2);
    }
}

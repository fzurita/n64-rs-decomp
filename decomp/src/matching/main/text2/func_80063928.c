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

extern s32 D_8012b174;
void *func_80063928(u8 arg0) {
    void *temp_v1;

    temp_v1 = (s32 *)((unsigned char *)&D_8012b174 + (arg0 * 0x14));
    if ((u8) (*(u8 *)((s8 *)(temp_v1) + (5))) >= 0x11U) {
        (*(u8 *)((s8 *)(temp_v1) + (5))) = 0x10U;
    }
    return temp_v1;
}

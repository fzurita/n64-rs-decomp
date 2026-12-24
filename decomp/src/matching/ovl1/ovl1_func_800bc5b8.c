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

extern void func_8000227c(void *);
extern void *func_80007654(s32);
extern s32 func_800076a8(s32, s32, void *, s32);
extern s32 func_8005afcc(s32, s32);
extern u8 func_8005b368(s32);

void ovl1_func_800bc5b8(s32 *arg0) {
    u8 sp10[20];
    void *temp_v0;

    while (1) {
        temp_v0 = func_80007654(*arg0);
        func_8005b368(*(s32 *)((s8 *)temp_v0 + 0x14));
        func_8005afcc(*arg0, *(s32 *)((s8 *)temp_v0 + 0x18));
        func_800076a8(*arg0, *(s32 *)((s8 *)temp_v0 + 0x1C), sp10, 0);
        func_8000227c(temp_v0);
    }
}

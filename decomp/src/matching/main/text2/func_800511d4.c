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

extern u16 D_8012b030;
extern u8 D_8012b038[];
void func_800511d4(void *arg0) {
    s32 temp_v0;
    if ((*(u8 *)((s8 *)arg0 + 0xB) != 0) && !((*(u16 *)((s8 *)arg0 + 8)) & 0x20)) {
        temp_v0 = D_8012b030 + 1;
        D_8012b030 = temp_v0;
        D_8012b038[temp_v0 & 0xFFFF] = *(u8 *)((s8 *)arg0 + 0xB);
        *(u8 *)((s8 *)arg0 + 0xB) = 0;
    }
}

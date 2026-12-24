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

typedef struct { u8 pad[4]; u16 unk4; u8 unk6; u8 unk7; } Elem_80063ea4;
typedef struct { u8 pad[0x52]; Elem_80063ea4 arr[16]; } S_80063ea4;
extern s32 func_80063ef4(u16);
extern u8 D_80121704;
extern S_80063ea4 D_8012b160;
s32 func_80063ea4(u32 arg0) {
    s32 var_v0;
    var_v0 = func_80063ef4(D_8012b160.arr[arg0 & 0xFF].unk4);
    if (D_8012b160.arr[arg0 & 0xFF].unk6 == D_80121704) {
        var_v0 += 1;
    }
    return var_v0;
}

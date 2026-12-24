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

typedef struct { u8 f0; u8 f1; u8 f2; s8 f3; s16 f4; u8 f6; u8 f7; } Elem_8006274c;
typedef struct { u8 pad[0x52]; Elem_8006274c arr[16]; } S_8006274c;
extern u8 *D_80093c64[];
extern S_8006274c D_8012b160;
void func_8006274c(void) {
    s8 i;
    for (i = 0; i < 10; i++) {
        D_8012b160.arr[i].f0 = D_80093c64[i][0];
        D_8012b160.arr[i].f1 = D_80093c64[i][1];
        D_8012b160.arr[i].f2 = D_80093c64[i][2];
        D_8012b160.arr[i].f4 = 9 - i;
        D_8012b160.arr[i].f3 = 9 - i;
    }
}

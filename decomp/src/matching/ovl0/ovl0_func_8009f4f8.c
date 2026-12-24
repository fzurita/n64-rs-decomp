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

typedef struct { u8 pad[0x40]; u8 f40[0xB8]; } TowElem;
extern TowElem *ovl0_D_800fd2d0;
extern void func_8000227c(void *);
extern void func_8004f000(void *);
void ovl0_func_8009f4f8(void) {
    u32 i;
    for (i = 0; i < 0x3C; i++) {
        func_8004f000(&ovl0_D_800fd2d0[i].f40);
    }
    func_8000227c(ovl0_D_800fd2d0);
}

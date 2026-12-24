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

typedef struct { u32 f0; u8 *f4; void *f8; void *fC; u8 pad[8]; } Elem2b00;
extern void func_8000227c(void *);
extern void ovl0_func_800f2154(u8);
extern Elem2b00 ovl0_D_800feb10[];
void ovl0_func_800f2b00(s32 arg0) {
    if (*ovl0_D_800feb10[(u8)arg0].f4 != 0) {
        ovl0_func_800f2154(arg0);
        func_8000227c(ovl0_D_800feb10[(u8)arg0].f8);
        func_8000227c(ovl0_D_800feb10[(u8)arg0].fC);
    }
}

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

typedef struct { u8 pad[8]; void *f8; void *fC; } S_8003ca98;
extern void func_8000227c(void *);
extern s32 func_8004092c(void);
extern s32 func_80040980(void);
extern s32 D_80121740;
extern S_8003ca98 D_80127990;
extern void *D_801279ec;
extern void *D_80127b94;
extern void *D_80127b9c;
void func_8003ca98(void) {
    if (D_80127b94 != NULL) {
        func_8000227c(D_80127990.f8);
        func_8000227c(D_80127990.fC);
        func_8000227c(D_80127b94);
        D_80127b94 = NULL;
    }
    if (D_80121740 != 0xA) {
        func_80040980();
        func_8004092c();
        func_8000227c(D_80127b9c);
        func_8000227c(D_801279ec);
    }
}

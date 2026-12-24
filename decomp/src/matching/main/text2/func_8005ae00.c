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

typedef struct { s32 id; void *ptr; } Song_8005ae00;
extern s32 func_800051dc(s32, s32, s32, void *, s32);
extern void *func_80059200(void *, s32);
extern void func_80062ef4(void);
extern void func_80084290(void *, s32, s32, void *, void *);
extern void func_8008d91c(s32, s32, s32);
extern s32 D_800334ac;
extern s32 D_800334bc;
extern s32 D_800334cc;
extern s32 D_800334dc;
extern s32 D_80092ed0;
extern s32 D_801288cc;
extern s32 D_801294f0;
extern Song_8005ae00 D_8012a5a0[16];
extern void *D_8012a6ec;
extern void *D_8012a6f0;
extern void *D_8012a6f4;
void func_8005ae00(void) {
    s32 i;
    s32 neg1 = -1;
    for (i = 15; i >= 0; i--) {
        D_8012a5a0[i].id = neg1;
    }
    D_8012a6f4 = func_80059200(&D_800334ac, 0);
    D_8012a6f0 = func_80059200(&D_800334bc, 0);
    D_8012a6ec = func_80059200(&D_800334cc, 0);
    D_80092ed0 = func_800051dc(D_801294f0, 0, D_801288cc, &D_800334dc, 0);
    func_80084290(D_8012a6f4, 0x24, D_80092ed0, D_8012a6ec, D_8012a6f0);
    func_8008d91c(0, 0, 0xFE);
    func_8008d91c(0, 0, 0xFD);
    func_80062ef4();
}

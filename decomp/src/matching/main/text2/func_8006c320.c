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

typedef struct {
    void *f0;
    u8 pad[0x18];
    u16 f1C;
    u16 f1E;
} Param_8006c320;
typedef struct { u8 pad[0x19]; s8 prio; } Obj_8006c320;
extern u16 func_800373bc(void *, void *, s32, u8);
extern Obj_8006c320 *func_8003750c(u16);
extern void func_800679c4(void);
extern u8 D_8012b4e4;
u16 func_8006c320(u16 arg0, void *arg1) {
    Param_8006c320 p;
    if (D_8012b4e4 != 0) {
        p.f1C = arg0;
        p.f0 = arg1;
        p.f1E = 0;
        return func_800373bc(&func_800679c4, &p, 1, func_8003750c(arg0)->prio + 1);
    }
    return 0xFFFF;
}

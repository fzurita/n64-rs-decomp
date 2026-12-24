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
    u16 f0;
    s16 f2;
    u32 f4;
    s32 f8;
    f32 fC;
    s32 f10;
    s32 f14;
    u8 f18;
    u8 f19;
} Param_80067370;
typedef struct { u8 pad[0x19]; u8 prio; } Obj_80067370;
extern u16 func_800373bc(void *, void *, s32, u8);
extern Obj_80067370 *func_8003750c(u16);
extern u16 func_800613c4(s32);
extern void func_80064b88(void);
extern u8 D_80121733;
extern s32 D_8012b434;
u16 func_80067370(u16 arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6) {
    Param_80067370 p;
    Obj_80067370 *obj = func_8003750c(arg0);
    if (obj != NULL) {
        if (D_80121733 == 0) {
            if (arg0 != func_800613c4(0) && D_8012b434 >= 11) {
                return 0xFFFF;
            }
        }
        p.f0 = arg0;
        p.f18 = arg5;
        p.f19 = arg6;
        p.f10 = arg3;
        p.f2 = arg2;
        if ((s16)arg2 <= 0) {
            p.f2 = 1;
        }
        p.f8 = -1;
        p.fC = arg1;
        p.f14 = arg4;
        return func_800373bc(&func_80064b88, &p, 4, obj->prio + 1);
    }
    return 0xFFFF;
}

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
    u8 pad0[0x14];
    s32 f14;
    char name[0x40];
    s32 f58;
    s32 id;
} Obj5078;

extern void *func_800020c0(s32, s32);
extern s32 func_800076a8(s32, s32, Obj5078 *, s32);
extern s32 func_80007d2c(char *, char *);
extern s32 func_80007ff0(void *, s32, s32);
extern s32 ovl1_D_800bdb94;
extern s32 ovl1_D_800bdb98;
extern s32 D_801294f0;

u8 ovl1_func_800a5078(s32 arg0, char *arg1) {
    Obj5078 *obj = (Obj5078 *)func_800020c0(0x60, 0);

    func_80007ff0(obj, 0, 0x60);
    obj->f14 = arg0;
    obj->f58 = D_801294f0;
    obj->id = ovl1_D_800bdb94;
    func_80007d2c(obj->name, arg1);
    func_800076a8(D_801294f0, ovl1_D_800bdb98, obj, 0);
    ovl1_D_800bdb94++;
    return (u8)obj->id;
}

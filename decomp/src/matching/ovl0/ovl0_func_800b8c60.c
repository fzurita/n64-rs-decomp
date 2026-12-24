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

typedef struct { u16 f0; u16 f2; s16 f4; u16 f6; s32 f8; u8 pad[4]; } MsgDmg;
typedef struct { u16 f0; s16 f2; s32 f4; } MsgHealth;
typedef struct {
    u16 f0;
    u8 pad2[4];
    u16 f6;
    u8 pad8[0x64];
    s32 f6C[1];
    s32 f70;
    s32 f74;
    s32 f78;
    s32 f7C;
    s32 f80;
    s32 f84;
} ObjRef;
typedef struct { u8 pad[6]; u16 f6; } ObjBase;
typedef struct { u8 pad[0x10]; void *f10; u8 pad14[2]; u16 f16; } ObjWrap;
extern void func_80035cac(u16, s32, void *);
extern ObjWrap *func_8003750c(u16);
extern ObjBase *func_8003eed8(const char *);
extern void func_8005a334(s32, s32, s32, s32, s32, s32);
extern s32 ovl0_func_800e3bd8(void *);
extern s32 D_801288b4;
s32 ovl0_func_800b8c60(const char *arg0, s32 arg1) {
    s32 res = 0;
    ObjBase *obj = func_8003eed8(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            MsgDmg dmg;
            ObjWrap *w;
            dmg.f4 = 7;
            dmg.f0 = 0xFFFF;
            dmg.f2 = 0xFFFF;
            dmg.f6 = (arg1 <= 0xFFFF) ? (u16)arg1 : 0xFFFF;
            dmg.f8 = 0;
            func_80035cac(obj->f6, 5, &dmg);
            w = func_8003750c(obj->f6);
            if (w->f10 != NULL) {
                res = ovl0_func_800e3bd8(func_8003750c(obj->f6)->f10);
            } else {
                MsgHealth h;
                h.f0 = 0xFFFF;
                h.f2 = -1;
                func_80035cac(w->f16, 0xB, &h);
                if (h.f2 != -1) {
                    res = h.f4;
                } else {
                    res = *(s32 *)((u8 *)obj + D_801288b4 * 4 + 0x6C);
                }
            }
        } else {
            ObjRef *a = (ObjRef *)((u32)obj | (((u32)obj << 1) & 1U));
            *(s32 *)((u8 *)a + D_801288b4 * 4 + 0x6C) -= arg1;
            res = *(s32 *)((u8 *)a + D_801288b4 * 4 + 0x6C);
            if (a->f0 == 0x14) {
                func_8005a334(a->f78, a->f7C, a->f70, a->f74, a->f80, a->f84);
            }
        }
    }
    return res;
}

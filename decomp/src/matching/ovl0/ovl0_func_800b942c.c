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

typedef struct { u16 f0; s16 f2; s32 f4; } MsgHealth;
typedef struct { u8 pad[2]; u8 f2; u8 pad3[3]; u16 f6; u8 pad8[0x64]; s32 f6C[4]; } ObjRef;
typedef struct { u8 pad[0x10]; void *f10; } ObjWrap;
extern ObjRef *func_8003eed8(const char *);
extern ObjWrap *func_8003750c(u16);
extern void func_80035cac(u16, s32, void *);
extern s32 ovl0_func_800e3bd8(void *);
extern s32 D_801288b4;
s32 ovl0_func_800b942c(const char *arg0) {
    MsgHealth msg;
    ObjRef *obj = func_8003eed8(arg0);
    if (obj != NULL) {
        if (obj->f6 != 0xFFFF) {
            void *ai = func_8003750c(obj->f6)->f10;
            if (ai != NULL) {
                return ovl0_func_800e3bd8(ai);
            }
            msg.f0 = 0xFFFF;
            msg.f2 = -1;
            func_80035cac(obj->f6, 0xB, &msg);
            if (msg.f2 != -1) {
                return msg.f4;
            }
            return 0x7FFFFFFF;
        }
        if (obj->f2 == 0) {
            return *(s32 *)((u8 *)obj + D_801288b4 * 4 + 0x6C);
        }
    }
    return 0x7FFFFFFF;
}

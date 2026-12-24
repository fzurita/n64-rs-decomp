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

typedef struct { u8 pad[0x4C]; f32 f4C; f32 f50; u8 pad2[0xBE]; u8 f112; } AiActor;
typedef struct { u8 pad[6]; u16 f6; } ObjRef;
typedef struct { u8 pad[0x10]; AiActor *f10; } ObjWrap;
extern ObjRef *func_8003eed8(const char *);
extern ObjWrap *func_8003750c(u16);
extern u8 ovl0_func_800eb1fc(void *, void *, f32, f32, f32, f32, f32);
s32 ovl0_func_800b937c(const char *arg0, const char *arg1) {
    ObjRef *a = func_8003eed8(arg0);
    if (a != NULL && a->f6 != 0xFFFF) {
        ObjRef *b = func_8003eed8(arg1);
        if (b != NULL) {
            AiActor *p = func_8003750c(a->f6)->f10;
            if (p != NULL && p->f112 == 1) {
                f32 t = p->f4C;
                f32 s = p->f50;
                return ovl0_func_800eb1fc(p, b, s, 0.0f, 0.0f, 0.0f, t);
            }
        }
    }
    return 0;
}

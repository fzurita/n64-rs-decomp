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

typedef struct { s32 f0; f32 f4; s32 f8; f32 fC; s8 f10; u8 pad[7]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[6]; u16 f6; } ObjRef;
extern ObjRef *func_8003eed8(const char *);
extern void func_80035cac(u16, s32, void *);
void ovl0_func_800b9244(const char *arg0, f32 arg1, s8 arg2, f32 arg3) {
    Msg20 msg;
    ObjRef *obj = func_8003eed8(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF) {
        msg.f18 = 5;
        msg.f4 = arg1;
        msg.f8 = 0;
        msg.fC = arg3;
        msg.f10 = arg2;
        func_80035cac(obj->f6, 9, &msg);
    }
}

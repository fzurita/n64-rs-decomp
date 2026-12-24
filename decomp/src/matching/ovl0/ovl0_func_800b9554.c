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

typedef struct { s32 f0; u8 pad[0x14]; s8 f18; u8 pad2[7]; } Msg20;
typedef struct { u8 pad[6]; u16 f6; } ObjRef;
extern ObjRef *func_8003eed8(const char *);
extern void func_80035cac(u16, s32, void *);
void ovl0_func_800b9554(const char *arg0, s32 arg1) {
    Msg20 msg;
    ObjRef *obj = func_8003eed8(arg0);
    if (obj != NULL && obj->f6 != 0xFFFF && arg1 >= 0 && arg1 < 3) {
        msg.f18 = 8;
        msg.f0 = arg1;
        func_80035cac(obj->f6, 9, &msg);
    }
}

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

typedef struct MatSlot {
    u16 flags;
    u16 idx;
} MatSlot;
extern u16 func_8001cab8(s32, s32, s32, u8, s32);
extern MatSlot *D_8010c034;
extern u16 D_8010c4ac;
u16 func_8001d284(s32 arg0, s32 arg1, u8 arg2) {
    s32 i;
    for (i = 0; i < D_8010c4ac && D_8010c034[i].flags != 0; i++) {
    }
    return func_8001cab8(i, arg0, arg1, arg2, 0);
}

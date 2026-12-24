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

typedef struct DriveSlot {
    u8 pad0[0x20];
    u8 name[0x30];
} DriveSlot;
extern s32 func_80007d2c(u8 *, u8 *);
extern DriveSlot D_80102670[];
s32 func_80005748(s32 arg0, u8 *arg1) {
    if (arg0 == -1) {
        return 0;
    }
    if (arg1 != NULL) {
        func_80007d2c(D_80102670[arg0].name, arg1);
    } else {
        D_80102670[arg0].name[0] = 0;
    }
    return 1;
}

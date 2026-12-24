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
    u16 flags;
    u16 idx;
} Slot4;

typedef struct {
    u16 f0;
    u8 f2;
    u8 pad3[9];
    s32 fC;
    void *f10;
} OutD474;

extern void memcpy(void *, void *, s32);
extern void func_8000227c(void *);
extern Slot4 *D_8010c034;

s32 func_8001d520(OutD474 *arg0, void *arg1) {
    if (D_8010c034[arg0->f0].flags & 1) {
        memcpy(arg0->f10, arg1, arg0->fC);
        if (arg0->f2 & 1) {
            func_8000227c(arg1);
        }
        return 1;
    }
    return 0;
}

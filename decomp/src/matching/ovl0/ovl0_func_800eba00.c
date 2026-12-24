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
    s32 ptr;
    char name[0x20];
} Anim24;
extern void func_80007d2c(char *, const char *);
extern s32 func_80007e08(const char *, const char *);
extern s32 func_800592ac(const char *);
extern void func_8007a610(s32);
extern Anim24 ovl0_D_800fe090[16];
s32 ovl0_func_800eba00(const char *arg0) {
    s32 i;
    s32 slot;
    i = 0;
    slot = -1;
    for (; i < 16; i++) {
        if (ovl0_D_800fe090[i].ptr != 0) {
            if (func_80007e08(ovl0_D_800fe090[i].name, arg0) == 0) {
                return ovl0_D_800fe090[i].ptr;
            }
        } else {
            slot = i;
        }
    }
    if (slot == -1) {
        return 0;
    }
    func_80007d2c(ovl0_D_800fe090[slot].name, arg0);
    ovl0_D_800fe090[slot].ptr = func_800592ac(arg0);
    func_8007a610(ovl0_D_800fe090[slot].ptr);
    return ovl0_D_800fe090[slot].ptr;
}

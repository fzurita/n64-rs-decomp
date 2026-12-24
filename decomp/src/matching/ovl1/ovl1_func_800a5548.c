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

extern s32 func_80007d2c(char *, const char *);
extern u32 func_8002bca0(const char *);
extern char ovl1_D_80096c20[];
extern char ovl1_D_800bfa10[];

char *ovl1_func_800a5548(const char *arg0) {
    char *ext = ovl1_D_80096c20;
    s32 len;
    u32 i;

    func_80007d2c(ovl1_D_800bfa10, arg0);
    len = func_8002bca0(ovl1_D_800bfa10);
    for (i = 0; i < func_8002bca0(ext) + 1; i++) {
        ovl1_D_800bfa10[len + i] = ext[i];
    }
    return ovl1_D_800bfa10;
}

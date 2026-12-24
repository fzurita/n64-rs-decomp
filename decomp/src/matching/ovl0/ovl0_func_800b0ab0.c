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

typedef struct { u8 pad[0x10]; s32 f10; } S_121710;
extern s32 sprintf(char *, const char *, ...);
extern void *func_800592ac(char *);
extern void ovl0_func_800b02a0(void);
extern const char ovl0_D_80097244[];
extern const char *ovl0_D_800fb6d4[];
extern void *ovl0_D_800fd890;
extern S_121710 D_80121710;
void ovl0_func_800b0ab0(s32 arg0) {
    char buf[0x20];
    sprintf(buf, ovl0_D_80097244, ovl0_D_800fb6d4[arg0]);
    ovl0_D_800fd890 = func_800592ac(buf);
    ovl0_func_800b02a0();
    D_80121710.f10 |= 0x20;
}

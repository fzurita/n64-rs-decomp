/* @rodata_f32 0x3ecccccd=D_80032574 0x3f59999a=D_80032578 */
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
    void *f0;
    s32 f4;
    f32 f8;
    f32 fC;
    u8 f10;
} Param_80058bdc;
extern u16 func_800373bc(void *, void *, s32, s8);
extern void func_800581f0(void);
void func_80058bdc(void *arg0, f32 arg1) {
    Param_80058bdc p;
    p.f0 = arg0;
    p.f10 = 0;
    p.f4 = 0;
    p.f8 = arg1 * 0.4f;
    p.fC = arg1 * 0.85f;
    func_800373bc(&func_800581f0, &p, 1, 10);
}

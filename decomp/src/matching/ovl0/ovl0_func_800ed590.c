/* @rodata_f32 0x4f000000=ovl0_D_8009a32c 0x3f4ccccd=ovl0_D_8009a330 */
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

extern void func_80036fc8(void);
extern void func_800371a8(void);
extern void func_80038f18(void);
extern void func_8003ca98(void);
extern void func_8003ee88(void);
extern void func_8004c27c(void);
extern void func_8004d0d4(void);
extern void func_8004db40(void);
extern void func_80050a38(void);
extern void func_80056404(void);
extern void func_8005a32c(void);
extern void func_8005b2e0(void);
extern void func_8005b300(void);
extern void func_8005c270(void);
extern void func_8005c334(void);
extern void ovl0_func_800b8bf0(void);
extern void ovl0_func_800ddfd4(void);
extern void ovl0_func_800e0c70(f32);
extern void ovl0_func_800e1600(void);
extern void ovl0_func_800ebb2c(void);
extern u32 D_80121748;
extern f32 D_80121774;
void ovl0_func_800ed590(void) {
    if ((D_80121748 = (u32)D_80121774) >= 0x1735U) {
        D_80121748 = 0x1734;
    }
    ovl0_func_800e0c70(0.8f);
    func_8005c270();
    func_8005c334();
    func_8004db40();
    func_80056404();
    func_8005a32c();
    func_8004d0d4();
    func_800371a8();
    func_80038f18();
    func_8005b2e0();
    func_8005b300();
    func_8004c27c();
    func_80050a38();
    func_80036fc8();
    func_8003ee88();
    func_8003ca98();
    ovl0_func_800e1600();
    ovl0_func_800ebb2c();
    ovl0_func_800b8bf0();
    ovl0_func_800ddfd4();
}

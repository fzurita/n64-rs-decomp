/* @rodata_f32 0x3f666666=D_80031698 0x3e99999a=D_8003169c 0x40a00000=D_800316a0 0x40000000=D_800316a4 0x41800000=D_800316a8 0x41c00000=D_800316ac 0xc0000000=D_800316b0 0xc1000000=D_800316b4 0xc1a00000=D_800316b8 0x3f800000=D_800316bc */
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

typedef struct { u8 pad[0x18]; u16 f18; } World_8003c758;
extern void *func_800020c0(u32, s32);
extern void func_80012988(s32);
extern void func_80012998(u8, u8, u8);
extern s32 sprintf(char *, char *, ...);
extern void func_8003b144(s32, char *, char *);
extern void func_8003bf74(s32);
extern void func_8003cb60(void *, u16);
extern void func_8003db14(char *);
extern void func_8003f220(s32);
extern void func_8004bbf8(char *);
extern void func_8005ffe8(u8 *);
extern char D_80031680[];
extern char D_8003168c[];
extern f32 D_80091f7c;
extern u8 D_80121709;
extern s32 D_80121740;
extern u16 D_8012181c;
extern f32 D_80121820;
extern f32 D_80121824;
extern f32 D_80121828;
extern f32 D_8012182c;
extern f32 D_80121830;
extern u8 D_80127990[];
extern u8 D_801279e8[3];
extern void *D_801279ec;
extern char D_80127b50[];
extern f32 D_80127b7c;
extern f32 D_80127b8c;
extern World_8003c758 *D_80127b94;
extern s32 D_80129468;
extern s32 D_801294f8;
void func_8003c758(s32 arg0) {
    char buf[40];
    D_8012181c = arg0;
    sprintf(D_80127b50, D_80031680, D_80121740 < 10 ? D_80121740 + '0' : D_80121740 + 'W');
    D_80127b94 = NULL;
    if (D_80121740 != 10) {
        func_8003f220(arg0);
        D_801279ec = func_800020c0(arg0 * 0x18, 0);
    }
    func_8003b144(0, D_80127b50, D_80127b50);
    func_8003db14(D_80127b50);
    sprintf(buf, D_8003168c, D_80127b50);
    func_8004bbf8(buf);
    func_8003cb60(D_80127990, D_80127b94->f18);
    D_80127b8c = 0.9f;
    if (D_80121740 == 2) {
        D_80127b8c = 0.3f;
    }
    D_80127b7c = 5.0f;
    func_8005ffe8(D_801279e8);
    func_80012998(D_801279e8[0], D_801279e8[1], D_801279e8[2]);
    func_80012988(1);
    D_80121824 = 16.0f;
    D_80121828 = 24.0f;
    D_80091f7c = 16.0f;
    D_8012182c = (D_80121740 == 12) ? -2.0f : 2.0f;
    D_80121830 = (D_80121740 == 12) ? -20.0f : -8.0f;
    D_80121820 = 1.0f;
    if (D_80121709 == 0 && D_80121740 != 17) {
        func_8003bf74(D_80121740);
    }
    D_801294f8 = 0;
    D_80129468 = 0;
}

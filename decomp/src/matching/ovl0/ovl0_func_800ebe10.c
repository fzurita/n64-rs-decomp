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
    u8 f0;
    u8 f1;
    u8 f2;
    u8 pad3[9];
    s32 fC;
    s32 f10;
    u8 pad14[0xE];
    s16 f22;
    u8 pad24[0x14];
    s32 f38;
    s32 f3C;
    s32 f40;
    s16 f44;
    s8 f46;
    s8 f47;
} S_121710;
typedef struct {
    u16 f0;
    u16 f2;
    u16 f4;
    u8 pad6[0x18];
    u16 f1E;
    u16 f20;
    u16 f22;
} Bind24;
typedef struct { u8 pad[0x2A0]; } Craft2A0;
typedef struct { u16 f0; s16 f2; u8 pad4[0x70]; void *f74; u8 pad78[0x558]; } Cam5D0;
typedef struct { u8 active; u8 pad[0x143]; } Vp144;
typedef struct { s32 f0; s32 f4; s32 f8; s16 fC; s8 fE; s8 fF; } Stats10;
extern void func_80003b90(s32);
extern void func_80007ff0(void *, s32, s32);
extern void func_80012988(s32);
extern void func_80012a50(s32);
extern void func_80012a78(s32);
extern void func_80035930(void);
extern void func_80037124(void);
extern s16 func_800373bc(void *, void *, s32, s32);
extern void func_800376e0(void);
extern void func_8003bab4(void);
extern void func_8003c758(s32);
extern void func_8003eed8(const char *);
extern void func_8003f4d4(s32);
extern void func_8004745c(void);
extern void func_8004a778(void *, void *, void *);
extern void func_8004aafc(void);
extern void func_8004c218(s32);
extern void func_8004c454(void);
extern void func_8004cdf0(void);
extern void func_8004d080(const char *);
extern void func_8004d230(void);
extern void func_8004da40(s32, s32);
extern void func_8004dbe0(void);
extern void func_80053e30(void);
extern void func_8005604c(void);
extern void func_8005ae00(void);
extern void func_8005af08(void);
extern void func_8005b4e0(s32, u8);
extern s32 func_800600b0(void);
extern void func_800610f8(void);
extern void func_80063470(void);
extern void func_80063884(void);
extern void func_8006e5c0(void);
extern void func_8008d91c(s32, s32, s32);
extern void ovl0_func_800b054c(void);
extern void ovl0_func_800b57fc(void);
extern void ovl0_func_800b5878(void);
extern void ovl0_func_800b8b80(void);
extern void ovl0_func_800ddf98(void);
extern void ovl0_func_800e0b08(void);
extern void ovl0_func_800e1654(void);
extern void ovl0_func_800ebaec(void);
extern void ovl0_func_800ebcf4(void);
extern void ovl0_func_800ed280(s32 *);
extern s16 D_8002e4e6;
extern s32 D_80092d14;
extern const char ovl0_D_8009a210[];
extern const char ovl0_D_8009a21c[];
extern Bind24 ovl0_D_800fda08[];
extern u16 ovl0_D_800fdb98[];
extern s32 ovl0_D_800fe5d0;
extern f32 ovl0_D_800fe5d4;
extern s32 ovl0_D_800fe5d8;
extern s32 ovl0_D_800fe5e8[8];
extern s32 ovl0_D_800fe60c;
extern s32 ovl0_D_800fe610;
extern S_121710 D_80121710;
extern u8 D_80121732;
extern s32 D_80121740;
extern Stats10 D_80121748;
extern s16 D_80121772;
extern f32 D_80121774;
extern s32 D_801288b4;
extern s8 D_801288c4;
extern Craft2A0 D_80128bdc[];
extern s32 D_80128c30;
extern Cam5D0 D_80128e38[];
extern s8 D_80129408;
extern s8 D_80129409;
extern s8 D_80129460;
extern s32 D_8012946c;
extern s32 D_80129470;
extern s8 D_801294f4;
extern s8 D_801294f5;
extern s8 D_801294f7;
extern s32 D_801298e0;
extern Vp144 D_801298e8[];
void ovl0_func_800ebe10(void) {
    char unused[0x50];
    s32 crafts[1];
    s32 i;
    if (D_80121710.f10 & 0x60) {
        func_80003b90(1);
    }
    func_80035930();
    func_80037124();
    func_80053e30();
    func_8004dbe0();
    func_80012988(1);
    func_8004c218(0x10);
    func_8004c454();
    func_8005ae00();
    ovl0_func_800ebaec();
    ovl0_func_800ddf98();
    ovl0_func_800ebcf4();
    func_800376e0();
    func_800610f8();
    func_80012a50(1);
    if (D_8002e4e6 >= 0x11) {
        func_80012a50(0);
        func_80012a78(0);
    }
    func_8004d080(ovl0_D_8009a210);
    func_8004d230();
    func_8004da40((D_80121710.f1 != 4) ? 0x24 : 0, -10);
    ovl0_D_800fe610 = 0;
    ovl0_D_800fe60c = 0;
    ovl0_D_800fe5d0 = 0;
    ovl0_D_800fe5d8 = 0;
    D_801288b4 = D_80121710.f2;
    D_80121740 = D_80121710.f0;
    func_80063470();
    func_80063884();
    if (D_80121740 == 0xA) {
        ovl0_D_800fe60c |= 0x200;
    }
    if (D_80121740 == 0x14) {
        ovl0_D_800fe60c |= 0x800;
    }
    if (D_80121710.fC & 8) {
        ovl0_D_800fe60c &= ~0x80;
    } else {
        ovl0_D_800fe60c |= 0x80;
    }
    D_801288c4 = 0;
    D_80129460 = 0;
    D_801294f5 = 0;
    D_80129408 = 0;
    D_80129409 = 0;
    D_801294f7 = 0;
    D_801294f4 = 0;
    D_801298e0 = 0;
    D_8012946c = 0;
    func_80007ff0(&D_80128c30, 0, 0x200);
    func_80007ff0(&D_80129470, 0, 0x80);
    func_8004cdf0();
    ovl0_func_800b054c();
    for (i = 0; i < 1; i++) {
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f0;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f4;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f2;
        ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f1E;
        if (D_80121710.f1 != 1) {
            ovl0_D_800fdb98[i] |= ovl0_D_800fda08[i].f22;
        }
    }
    func_8004aafc();
    func_8004745c();
    for (i = 0; i < 1; i++) {
        if (D_801298e8[i].active != 0) {
            D_80128e38[i].f0 &= ~1;
            D_80128e38[i].f74 = &D_80128bdc[i];
            func_8004a778(&D_80128e38[i], &D_80092d14, &D_80092d14);
            D_80128e38[i].f2 = 2;
        }
    }
    func_8005604c();
    func_8003c758(func_800600b0());
    D_80121772 = func_800373bc((void *)&func_8003bab4, NULL, 4, 0x64);
    for (i = 0; i < 1; i++) {
        crafts[i] = D_80121710.f1;
    }
    ovl0_func_800ed280(crafts);
    ovl0_func_800b57fc();
    func_8005b4e0(0, D_80121732);
    func_8005af08();
    ovl0_func_800e0b08();
    ovl0_func_800e1654();
    func_8008d91c(0x7A, 0x3E8, 0xFE);
    D_80121774 = 0.0f;
    ovl0_D_800fe5d4 = 0.0f;
    for (i = 7; i >= 0; i--) {
        ovl0_D_800fe5e8[i] = 0;
    }
    D_80121748.f0 = 0;
    D_80121748.f4 = 0;
    D_80121748.f8 = 0;
    D_80121748.fC = 0;
    D_80121748.fE = 0;
    D_80121748.fF = 0;
    ovl0_func_800b5878();
    func_8003eed8(ovl0_D_8009a21c);
    ovl0_func_800b8b80();
    func_8006e5c0();
    if (D_80121740 != 0xA) {
        func_8003f4d4(0x1000);
    }
}

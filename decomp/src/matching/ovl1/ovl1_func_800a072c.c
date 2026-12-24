/* @rodata_base_mod8 4 */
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

typedef struct HalMatrix {
    f32 m[12];
} HalMatrix;

typedef struct BridgeObj {
    u8 pad00[0x4];
    s32 inst;
    u8 pad08[0x18];
} BridgeObj;

extern void func_800166c8(s32);
extern void func_8001700c(void *, HalMatrix *);
extern void func_80017e0c(HalMatrix *);
extern void func_80017e4c(HalMatrix *, f32, f32, f32);
extern void func_80017edc(HalMatrix *, f32);
extern void func_80017f78(HalMatrix *, f32);
extern f32 func_8002b2e0(f32);
extern s32 func_8004d09c(s32);
extern void func_80050dc0(s32, void *, s32, s32);
extern void func_80050e78(s32);
extern f32 func_8005ad34(f32);
extern u32 func_8006eaa0(u8);
extern void func_800785c4(s32, s32);
extern void func_80078c4c(s32, s32, s32);
extern void func_80079ba0(s32, s32, s32);
extern u8 func_80079c58(s32);
extern void func_80079cf0(s32);
extern u8 func_80079d10(s32);
extern void func_8008d91c(s32, s32, s32);
extern s32 func_8008db88(s32, s32, s32);
extern void func_8008dc34(s32);
extern void ovl1_func_800a28fc(s32, u8);
extern void ovl1_func_800a2ae0(u8, s32);
extern void ovl1_func_800a3694(void);
extern void ovl1_func_800a5078(s32, char *);
extern u8 ovl1_func_800a512c(u8 *);
extern u8 ovl1_func_800a53b8(void);
extern void ovl1_func_800aaf9c(s32);
extern void sndFXPitchbend(s32, s32);
extern void sndSeqVolume(s32, s32, s32, s32);
extern s32 sprintf(char *, const char *, ...);

extern char ovl1_D_8009688c[];
extern s32 ovl1_D_800bda40;
extern char ovl1_D_800bedf0[];
extern u8 ovl1_D_800bee18;
extern u8 ovl1_D_800bee19;
extern u8 ovl1_D_800bee1a;
extern u8 ovl1_D_800bee1b;
extern s8 ovl1_D_800bee1c;
extern u8 ovl1_D_800bee1d;
extern s8 ovl1_D_800bee1f;
extern s8 ovl1_D_800bee20;
extern u8 ovl1_D_800bee21;
extern u8 ovl1_D_800bee22;
extern u8 ovl1_D_800bee23;
extern u8 ovl1_D_800bee24;
extern u8 ovl1_D_800bee25;
extern s8 ovl1_D_800bee26;
extern u8 ovl1_D_800bee27;
extern u8 ovl1_D_800bee28;
extern s32 ovl1_D_800bee2c;
extern s32 ovl1_D_800bee30;
extern f32 ovl1_D_800bee34;
extern f32 ovl1_D_800bee38;
extern f32 ovl1_D_800bee3c;
extern f32 ovl1_D_800bee40;
extern f32 ovl1_D_800bee44;
extern f32 ovl1_D_800bee48;
extern f32 ovl1_D_800bee4c;
extern f32 ovl1_D_800bee50;
extern s32 ovl1_D_800bee54;
extern f32 ovl1_D_800bee58;
extern f32 ovl1_D_800bee5c;
extern f32 ovl1_D_800bee60;
extern f32 ovl1_D_800bee68;
extern f32 ovl1_D_800bee6c;
extern f32 ovl1_D_800bee70;
extern f32 ovl1_D_800bee74;
extern s32 ovl1_D_800bef30;
extern HalMatrix ovl1_D_800bf00c;
extern s32 ovl1_D_800bf03c;
extern s32 ovl1_D_800bf040;
extern BridgeObj ovl1_D_800bf050[4];
extern s32 ovl1_D_800bf0d0;
extern s32 ovl1_D_800bf304;
extern s32 ovl1_D_800bf308;
extern s32 ovl1_D_800bf30c;
extern s32 ovl1_D_800bf310;
extern f32 ovl1_D_800bfa08;

static __inline__ void Bridge_StopGlowText(void) {
    func_80079cf0(ovl1_D_800bf30c);
    if (ovl1_D_800bda40 != -1) {
        func_8008dc34(ovl1_D_800bda40);
        ovl1_D_800bda40 = -1;
    }
}

void ovl1_func_800a072c(void) {
    HalMatrix view;
    u8 scratch;

    ovl1_D_800bee40 += ovl1_D_800bee70 * 5.0f;
    if (ovl1_D_800bee40 >= 360.0f) {
        ovl1_D_800bee40 -= 360.0f;
    }

    switch (ovl1_D_800bee25) {
    case 0:
        if (ovl1_D_800bee22 != ovl1_D_800bee21) {
            sndFXPitchbend(func_8008db88(0x2B, 0x51, 0x40), 0);
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee25 = 1;
        }
        break;
    case 1:
        ovl1_D_800bee60 += ovl1_D_800bee70 * 1.2717f;
        if (ovl1_D_800bee60 > 1.0f) {
            ovl1_D_800bee60 = 1.0f;
        }
        ovl1_D_800bee50 = 1.0f - func_8005ad34(ovl1_D_800bee60);
        if (ovl1_D_800bee60 >= 1.0f) {
            if (ovl1_D_800bee19 == 1) {
                if (!ovl1_func_800a53b8()) {
                    ovl1_func_800a3694();
                }
                ovl1_D_800bee24 = 4;
                ovl1_D_800bee2c = ovl1_D_800bee21;
            } else {
                ovl1_D_800bee26 = 0;
                ovl1_D_800bee25 = 2;
                ovl1_D_800bee22 = ovl1_D_800bee21;
                if (ovl1_D_800bee1a == 0) {
                    sprintf(ovl1_D_800bedf0, ovl1_D_8009688c, ovl1_D_800bee22);
                    ovl1_func_800a5078(ovl1_D_800bf0d0, ovl1_D_800bedf0);
                    ovl1_func_800a28fc(ovl1_D_800bf03c, ovl1_D_800bee22);
                }
            }
        }
        break;
    case 2:
        if (ovl1_func_800a512c(&scratch) || ovl1_D_800bee1a != 0) {
            sndFXPitchbend(func_8008db88(0x2B, 0x51, 0x40), 0x3000);
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee1a = 0;
            ovl1_D_800bee25 = 3;
        }
        break;
    case 3: {
        f32 s;
        ovl1_D_800bee60 += ovl1_D_800bee70 * 1.2717f;
        if (ovl1_D_800bee60 > 1.0f) {
            ovl1_D_800bee60 = 1.0f;
        }
        ovl1_D_800bee50 = s = func_8005ad34(ovl1_D_800bee60);
        if (ovl1_D_800bee18 == 1) {
            ovl1_D_800bee44 = func_8005ad34(ovl1_D_800bee60) * -300.0f;
            ovl1_D_800bee5c = s;
            ovl1_D_800bee3c = (1.0f - s) * -8.0f + s * -1.6f;
            ovl1_D_800bee34 = (1.0f - s) * -6.1f + s * -3.6f;
            ovl1_D_800bee38 = (1.0f - s) * -43.0f + s * -36.5f;
        }
        if (ovl1_D_800bee60 == 1.0f) {
            if (ovl1_D_800bee18 == 1) {
                ovl1_D_800bef30 = 0;
                func_80050dc0(ovl1_D_800bf050[2].inst, NULL, 0x20000000, 0);
                func_80050dc0(ovl1_D_800bf050[3].inst, NULL, 0x20000000, 0);
                func_80050e78(ovl1_D_800bf050[2].inst);
                func_80050e78(ovl1_D_800bf050[3].inst);
                func_800166c8(1);
                ovl1_D_800bee18 = 0;
            }
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee24 = (ovl1_D_800bee27 == 1) ? 3 : 2;
            ovl1_D_800bee1f = 0;
            ovl1_D_800bee25 = 0;
        }
        break;
    }
    }

    if ((ovl1_D_800bee24 == 2 || ovl1_D_800bee24 == 3) && ovl1_D_800bee25 == 0 && ovl1_D_800bee20 == 0 &&
        ((func_8006eaa0(ovl1_D_800bee28) & 0xF) != 0 || ovl1_D_800bee1d != 0)) {
        ovl1_D_800bee1d = 0;
        if (ovl1_D_800bee1b == 0) {
            if (func_80079d10(ovl1_D_800bf30c)) {
                ovl1_D_800bee1b = 1;
                func_80079ba0(5, 0, 0x128);
                func_80078c4c(ovl1_D_800bf30c, func_8004d09c(ovl1_D_800bee21 + 0x21), 8);
                func_80079ba0(2, 0x200, 0);
                ovl1_D_800bee20 = -1;
            }
        } else {
            Bridge_StopGlowText();
            ovl1_D_800bee1c = 1;
            ovl1_D_800bee1f = 1;
            ovl1_D_800bee6c = -10.0f;
        }
    }

    switch (ovl1_D_800bee24) {
    case 0:
        ovl1_D_800bee48 = 0.0f;
        ovl1_D_800bee4c = 0.0f;
        ovl1_D_800bee44 = 0.0f;
        ovl1_D_800bee18 = 1;
        ovl1_D_800bee19 = 0;
        ovl1_D_800bee50 = 0.0f;
        ovl1_D_800bee54 = 0;
        ovl1_D_800bee5c = 0.0f;
        ovl1_D_800bee24 = 1;
        ovl1_D_800bee1a = 0;
        ovl1_D_800bee1d = 0;
        ovl1_D_800bee58 = 5.0f;
        ovl1_D_800bee3c = -8.0f;
        ovl1_D_800bee34 = -6.1f;
        ovl1_D_800bee38 = -43.0f;
        ovl1_D_800bee68 = 0.8f;
    case 1:
        ovl1_D_800bee48 += ovl1_D_800bee70;
        if (ovl1_D_800bee48 >= 0.5f) {
            ovl1_D_800bee48 = 0.0f;
            ovl1_D_800bee24 = 2;
            ovl1_D_800bee60 = 0.0f;
            ovl1_D_800bee25 = 3;
            sndFXPitchbend(func_8008db88(0x2B, 0x51, 0x40), 0x3000);
            ovl1_D_800bfa08 = 1.0f;
        }
        break;
    case 2:
        ovl1_D_800bee48 += ovl1_D_800bee70;
        ovl1_D_800bee4c = ovl1_D_800bee48 / 5.0f;
        if (ovl1_D_800bee4c >= 0.3f) {
            ovl1_D_800bee4c = 0.3f;
        }
        if (func_8006eaa0(ovl1_D_800bee28) & 0x800200) {
            ovl1_D_800bee23 = ovl1_D_800bee21;
            if (ovl1_D_800bee21 > 0) {
                ovl1_D_800bee21--;
            }
        check_level:
            if (ovl1_D_800bee23 != ovl1_D_800bee21) {
                func_8008db88(0x16, 0x64, 0x40);
                func_800785c4(ovl1_D_800bf304, func_8004d09c(ovl1_D_800bee21));
                if (ovl1_D_800bf310 != 0) {
                    ovl1_func_800aaf9c(ovl1_D_800bf310);
                }
                ovl1_D_800bee6c = 1.0f;
                if (ovl1_D_800bee1b != 0) {
                    Bridge_StopGlowText();
                    ovl1_D_800bee1c = 1;
                    ovl1_D_800bee1b = 0;
                    ovl1_D_800bee1d = 1;
                }
            }
        } else if (func_8006eaa0(ovl1_D_800bee28) & 0x400100) {
            ovl1_D_800bee23 = ovl1_D_800bee21;
            if ((1 << (ovl1_D_800bee21 + 1)) & ovl1_D_800bee30) {
                ovl1_D_800bee21++;
            }
            goto check_level;
        } else if ((func_8006eaa0(ovl1_D_800bee28) & 0x9000) && !func_80079c58(ovl1_D_800bf308) && ovl1_D_800bee25 == 0) {
            if (ovl1_D_800bee1b != 0) {
                Bridge_StopGlowText();
                ovl1_D_800bee1b = 0;
                ovl1_D_800bee1c = 1;
            }
            func_8008db88(0x17, 0x5F, 0x40);
            func_800785c4(ovl1_D_800bf308, func_8004d09c(0x3A));
            ovl1_func_800a2ae0(ovl1_D_800bee21, 0);
            ovl1_func_800a28fc(ovl1_D_800bf03c, ovl1_D_800bee21);
            ovl1_D_800bee24 = 3;
            ovl1_D_800bee27 = 1;
            ovl1_D_800bfa08 = -1.0f;
        }
        break;
    case 3:
        if ((func_8006eaa0(ovl1_D_800bee28) & 0x9000) && !func_80079c58(ovl1_D_800bf308) && ovl1_D_800bee19 == 0) {
            if (ovl1_D_800bee1b != 0) {
                Bridge_StopGlowText();
                ovl1_D_800bee1b = 0;
                ovl1_D_800bee1c = 1;
            }
            func_8008db88(0x17, 0x5F, 0x40);
            sndSeqVolume(0, 1000, ovl1_D_800bf040, 1);
            func_8008d91c(0, 1000, 0xFE);
            ovl1_D_800bee19 = 1;
            ovl1_D_800bee1a = 1;
            ovl1_D_800bee22 = 0xFF;
            ovl1_D_800bee24 = 4;
        }
        break;
    case 4:
        break;
    }

    func_80017e0c(&view);
    func_80017edc(&view, ovl1_D_800bee3c);
    func_80017e4c(&view, 0.0f, ovl1_D_800bee34, ovl1_D_800bee38 + func_8002b2e0(ovl1_D_800bee74 / 10.0f) * ovl1_D_800bee4c * 0.1f + 0.2f);
    func_80017f78(&view, ovl1_D_800bee40);
    func_8001700c(&ovl1_D_800bf00c, &view);
}

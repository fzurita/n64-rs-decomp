typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct {
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
} OSViCommonRegs;

typedef struct {
    u32 origin;
    u32 yScale;
    u32 vStart;
    u32 vBurst;
    u32 vIntr;
} OSViFieldRegs;

typedef struct {
    u8 type;
    OSViCommonRegs comRegs;
    OSViFieldRegs fldRegs[2];
} OSViMode;

typedef struct {
    u32 addrs[3];
    u8 unk_0C[6];
    u8 states[3];
    u8 count;
    u8 unk_16;
    u8 def_val;
    u8 unk_18[4];
    s32 limit;
} ViFrameRecordTable;

extern u8 func_80002dfc(void);
extern void func_80007ff0(void *, s32, s32);
extern void func_80012b18(void);
extern void func_80014260(void *);
extern void D_80014564(void *);
extern void func_80016340(void);
extern void *func_8001649c(s32);
extern void func_80016770(void);
extern void func_800167b8(void);
extern void func_80016ad4(void *);
extern void osCreateMesgQueue(void *, void *, s32);
extern void osCreateThread(void *, s32, void (*)(void *), void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osStartThread(void *);
extern void osViSetMode(OSViMode *);
extern void osViSetSpecialFeatures(u32);
extern void osWritebackDCache(void *, s32);

extern u8 D_8002e79c[];
extern u8 D_8002e7a0[];
extern u8 D_8002e7a4[];
extern u8 D_8002e7a8[];
extern u8 D_8002e7ac[];
extern u8 D_8002e7b0[];
extern u8 D_8002e7b4[];
extern u8 D_8002e7b8[];
extern u8 D_8002e7bc[];
extern u8 D_8002e7c0[];
extern OSViMode D_800302e0[];

extern u8 D_8010e520[];
extern u8 D_8010e920[];
extern u8 D_8010e920_stack[];
extern u8 D_8010ead0[];
extern u8 D_8010f090[];
extern u8 D_8010f690[];
extern u8 D_8011a910[];
extern u8 D_8011a928[];
extern OSViMode D_8011a950[4];
extern ViFrameRecordTable D_8011aa98;

void func_800148fc(
    s16 width, s16 height, u16 vTop, u16 vBot, s16 bpp,
    u8 fbSlotSel, u8 dither, u8 divot, u8 gamma,
    u8 interlace, u8 dupFb, u8 fieldSel, u8 is32bpp,
    u32 *fbPtrs, u8 defVal, u8 skipThreadSpawn
) {
    OSViMode modes[4];
    void *fb0;
    s32 fbSize;
    s32 palOff;
    u16 bot;
    f32 scale;
    f32 invScale;
    u16 i;
    u16 *vs;

    D_8011aa98.states[0] = 0;
    D_8011aa98.states[1] = 0;
    D_8011aa98.states[2] = 0;
    D_8011aa98.addrs[0] = fbPtrs[0];
    if (dupFb != 0) {
        D_8011aa98.addrs[1] = fbPtrs[0];
    } else {
        D_8011aa98.addrs[1] = fbPtrs[1];
    }
    D_8011aa98.addrs[2] = fbPtrs[2];
    if (D_8011aa98.addrs[2] != 0) {
        D_8011aa98.count = 3;
    } else {
        D_8011aa98.count = 2;
    }
    D_8011aa98.def_val = defVal;
    D_8011aa98.limit = -1;

    osCreateMesgQueue(&D_8011a910, &D_8011a928, 1);
    osSendMesg(&D_8011a910, 0, 0);

    if (skipThreadSpawn == 0) {
        func_80012b18();
        osCreateThread(&D_8010e920, 0, func_80014260, 0, &D_8010e520, 0x75);
        osStartThread(&D_8010e920);
        osCreateThread(&D_8010f690, 0, D_80014564, 0, &D_8010f090, 0x7A);
        osStartThread(&D_8010f690);
        osCreateThread(&D_8010ead0, 0, func_80016ad4, 0, &D_8010e920_stack, 0x7A);
        osStartThread(&D_8010ead0);
    }

    fb0 = func_8001649c(0);
    if (bpp < 24) {
        fbSize = width * height * 2;
        func_80007ff0(fb0, 0, fbSize);
    } else {
        fbSize = width * height * 4;
        func_80007ff0(fb0, 0, fbSize);
    }
    osWritebackDCache(fb0, fbSize);
    func_800167b8();
    func_80016340();

    if (func_80002dfc() == 1) {
        palOff = 0x17;
        scale = 0.84f;
        invScale = 1.1904762f;
        bot = (vBot != 0) ? (vBot + 2) : vBot;
    } else {
        palOff = 0;
        scale = 1.0f;
        invScale = 1.0f;
        bot = vBot;
    }

    if (is32bpp != 0) {
        if (interlace != 0) {
            modes[1] = D_800302e0[D_8002e7c0[func_80002dfc()]];
            modes[3] = D_800302e0[D_8002e7bc[func_80002dfc()]];
            modes[0] = modes[1];
            modes[2] = modes[3];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                modes[i].fldRegs[0].origin = width * 4;
                modes[i].fldRegs[1].origin = width * 8;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[0].yScale &= 0xFFFF0000;
                modes[i].fldRegs[1].yScale &= 0xFFFF0000;
                if (dupFb != 0) {
                    modes[i].comRegs.width = width * 2;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                } else {
                    modes[i].comRegs.width = width;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                }
            }
        } else {
            modes[1] = D_800302e0[D_8002e7a8[func_80002dfc()]];
            modes[3] = modes[1];
            modes[0] = D_800302e0[D_8002e7a4[func_80002dfc()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 4) : 0;
                modes[i].comRegs.width = width;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
            }
            if (width > 320) {
                modes[0].comRegs.ctrl &= ~0x100;
                modes[2].comRegs.ctrl &= ~0x100;
            }
        }
    } else {
        if (interlace != 0) {
            modes[1] = D_800302e0[D_8002e7b8[func_80002dfc()]];
            modes[0] = D_800302e0[D_8002e7b4[func_80002dfc()]];
            modes[3] = D_800302e0[D_8002e7b0[func_80002dfc()]];
            modes[2] = D_800302e0[D_8002e7ac[func_80002dfc()]];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u32)((f32)vTop * invScale);
                vs[1] -= (u32)((f32)bot * invScale);
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                modes[i].fldRegs[1].origin = width * 4;
                modes[i].fldRegs[0].origin = width * 2;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[0].yScale &= 0xFFFF0000;
                modes[i].fldRegs[1].yScale &= 0xFFFF0000;
                if (dupFb != 0) {
                    modes[i].comRegs.width = width * 2;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 9) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                } else {
                    modes[i].comRegs.width = width;
                    modes[i].fldRegs[0].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                    modes[i].fldRegs[1].yScale |= (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - ((s32)(vTop + vBot) >> 1))));
                }
            }
        } else {
            modes[1] = D_800302e0[D_8002e7a0[func_80002dfc()]];
            modes[3] = modes[1];
            modes[0] = D_800302e0[D_8002e79c[func_80002dfc()]];
            modes[2] = modes[0];

            for (i = 0; i < 4; i++) {
                vs = (u16 *)&modes[i].fldRegs[0].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                vs = (u16 *)&modes[i].fldRegs[1].vStart;
                vs[0] += (u16)(u32)((f32)vTop * invScale) * 2;
                vs[1] -= (u16)(u32)((f32)bot * invScale) * 2;
                vs[0] -= palOff * 2;
                vs[1] += palOff * 2;
                modes[i].fldRegs[1].origin = modes[i].fldRegs[0].origin = (vTop != 0) ? (width * 2) : 0;
                modes[i].comRegs.width = width;
                modes[i].comRegs.xScale = (width << 10) / 640;
                modes[i].fldRegs[1].yScale = modes[i].fldRegs[0].yScale = (u16)(u32)(scale * (f32)((height << 10) / (s32)(240 - (vTop + vBot))));
            }
            if (width > 320) {
                modes[0].comRegs.ctrl &= ~0x100;
                modes[2].comRegs.ctrl &= ~0x100;
            }
        }
    }

    func_80016770();
    for (i = 0; i < 4; i++) {
        D_8011a950[i] = modes[i];
    }

    if ((fieldSel == 0) || (dupFb != 0)) {
        osViSetMode(fbSlotSel != 0 ? &D_8011a950[0] : &D_8011a950[1]);
    } else {
        osViSetMode(fbSlotSel != 0 ? &D_8011a950[2] : &D_8011a950[3]);
    }

    if (is32bpp == 0) {
        osViSetSpecialFeatures(dither != 0 ? 0x40 : 0x80);
    }
    osViSetSpecialFeatures(divot != 0 ? 0x10 : 0x20);
    osViSetSpecialFeatures(gamma != 0 ? 1 : 2);
}

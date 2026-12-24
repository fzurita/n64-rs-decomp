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
    u8 pad0[0x90];
    u32 type;
} SpeechCfg;

typedef struct {
    f32 t0;
    f32 t1;
    u8 pad8[4];
    u8 flag0;
    u8 padD[3];
    f32 t2;
    u8 flag1;
    u8 pad15[3];
    f32 t3;
    u8 flag2;
} SpeechState;

typedef struct {
    u8 pad0[0x34];
    SpeechCfg *cfg;
    s32 ai;
    u8 pad3C[0x68 - 0x3C];
    SpeechState sp;
} PilotObj;

extern f64 fabs(f64);
extern s32 func_80003b60(void);
extern void func_8005b934(s32, s32, f32, s32);
extern f32 ovl0_func_800e3c88(s32);

extern s32 ovl0_D_800fe610;
extern f32 D_80121774;

void ovl0_func_800c9a84(PilotObj *arg0, s32 arg1, s32 arg2) {
    SpeechState *sp;
    s32 snd1;
    s32 snd2;
    f32 delay;

    if (ovl0_D_800fe610 != 0) {
        return;
    }
    snd1 = -1;
    if (arg0->cfg->type == 7) {
        return;
    }
    delay = 0.0f;
    sp = &arg0->sp;
    switch (arg2) {
    case 0:
        snd2 = -1;
        switch (arg0->cfg->type) {
        case 0:
            if (sp->t0 == 0.0f) {
                snd1 = 0x1E4;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x221;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x1EE;
            }
            break;
        case 1:
            if (sp->t0 == 0.0f) {
                snd1 = 0x26;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x23;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x29;
            }
            break;
        case 2:
            if (sp->t0 == 0.0f) {
                snd1 = 0x257;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x254;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x25A;
            }
            break;
        case 3:
            if (sp->t0 == 0.0f) {
                snd1 = 0x96;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x93;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x99;
            }
            break;
        case 4:
            if (sp->t0 == 0.0f) {
                snd1 = 0xBC;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0xB5;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0xCB;
            }
            break;
        case 6:
            if (sp->t0 == 0.0f) {
                snd1 = 0x3B;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x3E;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x41;
            }
            break;
        case 5:
            if (sp->t0 == 0.0f) {
                snd1 = 0x1AF;
                sp->t0 = D_80121774;
                sp->t1 = 30.0f;
            } else if (D_80121774 - sp->t0 >= sp->t1) {
                snd1 = 0x1AC;
                sp->t0 = D_80121774;
                sp->t1 = 1000000.0f;
            }
            if (sp->flag0 == 0 && ovl0_func_800e3c88(arg0->ai) <= 50.0f) {
                sp->flag0 = 1;
                snd2 = 0x1B2;
            }
            break;
        }
        if (snd1 != -1) {
            func_8005b934(snd1, 0x73, delay, 0);
        }
        if (snd2 != -1) {
            func_8005b934(snd2, 0x73, delay, 0);
        }
        break;
    case 2:
        if (sp->flag1 == 0) {
            if (sp->t2 == 0.0f) {
                sp->t2 = D_80121774 + 5.0f + (f32)((s16)func_80003b60() % 8) * 3.5f;
            }
            if (D_80121774 >= sp->t2) {
                sp->flag1 = 1;
                switch (arg0->cfg->type) {
                case 0:
                    snd1 = 0x1EA;
                    break;
                case 4:
                    snd1 = 0xCC;
                    break;
                }
                if (snd1 != -1) {
                    func_8005b934(snd1, 0x73, delay, 9);
                }
            }
        }
        break;
    case 3:
        switch (arg0->cfg->type) {
        case 0:
            snd1 = (s16)func_80003b60() % 6 + 0x1FD;
            break;
        case 1:
            snd1 = (s16)func_80003b60() % 5 + 0x1E;
            break;
        case 2:
            snd1 = (s16)func_80003b60() % 3 + 0x260;
            break;
        case 3:
            snd1 = 0x9F;
            break;
        case 4:
            snd1 = (s16)func_80003b60() % 4 + 0xD1;
            break;
        case 6:
            snd1 = 0x47;
            break;
        case 5:
            snd1 = (s16)func_80003b60() % 6 + 0x1B8;
            break;
        }
        if (snd1 != -1) {
            func_8005b934(snd1, 0x73, delay, 1);
        }
        break;
    case 4:
        if (sp->flag2 == 0) {
            if (sp->t3 == 0.0f) {
                sp->t3 = (f32)((f64)D_80121774 + fabs((f64)(((f32)(func_80003b60() & 0x7F) - 64.0f) * 0.03125f)) + 3.0);
            }
            if (D_80121774 >= sp->t3) {
                sp->flag2 = 1;
                switch (arg0->cfg->type) {
                case 0:
                    snd1 = 0x1E7;
                    break;
                case 1:
                    snd1 = 0x24;
                    break;
                case 2:
                    snd1 = 0x255;
                    break;
                case 3:
                    snd1 = 0x94;
                    break;
                case 4:
                    snd1 = 0xBB;
                    break;
                case 6:
                    snd1 = 0x3C;
                    break;
                case 5:
                    snd1 = 0x1AD;
                    break;
                }
                if (snd1 != -1) {
                    func_8005b934(snd1, 0x73, delay, 1);
                }
            }
        }
        break;
    }
}

typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 origin;
    u32 yScale;
    u16 vStartHi;
    u16 vStartLo;
    u32 vBurst;
    u32 vIntr;
} ViFieldRegs;

typedef struct {
    u32 type;
    u32 comRegs[9];
    ViFieldRegs fldRegs[2];
} ViMode;

typedef struct {
    u8 pad0[0x2A];
    u8 fb_slot_sel;
    u8 pad2b;
    u8 dup_fb_flag;
    u8 mode_code_u8;
} HalCtx;

extern void osViSetMode(void *);
extern void func_80016770(void);
extern HalCtx D_8010c430;
extern ViMode D_8011a890;
extern ViMode D_8011a950[4];

void func_800169f0(void) {
    ViMode *dst = &D_8011a890;
    u8 *modes_base = (u8 *)D_8011a950;
    s32 mode_byte_off;
    u16 *vstart;

    if (D_8010c430.mode_code_u8 == 0 || D_8010c430.dup_fb_flag != 0) {
        mode_byte_off = (D_8010c430.fb_slot_sel == 0) ? (s32)sizeof(ViMode) : 0;
    } else {
        mode_byte_off = (D_8010c430.fb_slot_sel != 0) ? (s32)(2 * sizeof(ViMode)) : (s32)(3 * sizeof(ViMode));
    }
    *dst = *(ViMode *)(modes_base + mode_byte_off);
    vstart = &D_8011a890.fldRegs[0].vStartHi;
    vstart[1] = vstart[0];
    vstart += 10;
    vstart[1] = vstart[0];
    osViSetMode(&D_8011a890);
    func_80016770();
}

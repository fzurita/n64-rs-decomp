/* @rodata_f64 0x41f0000000000000=D_80000580,D_80000598,D_800005b0,D_800005c8,D_800005e0,D_800005f8 0x3fe8a6a012599ed8=D_80000588,D_800005a0,D_800005b8,D_800005d0,D_800005e8,D_80000600 0x41e0000000000000=D_80000590,D_800005a8,D_800005c0,D_800005d8,D_800005f0,D_80000608 */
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
    u32 w0;
    u32 w1;
} Gfx;

typedef struct {
    u16 idx;
    u16 stamp;
} VtxCacheSlot;

typedef struct {
    u8 pad00[0x58];
    s32 frameCount;
    u8 pad5C[5];
    u8 parity;
    u8 pad62[3];
    volatile u8 f65;
    volatile u8 f66;
    u8 pad67[0x2D];
} HalCtx;

typedef struct {
    u32 type;
    u32 flags;
    u32 ucode_boot;
    u32 ucode_boot_size;
    u32 ucode;
    u32 ucode_size;
    u32 ucode_data;
    u32 pad1c[5];
    u32 data_ptr;
    u32 data_size;
} ViLatchCfg;

typedef struct {
    u8 kind;
    u8 pad[3];
    void *ptr;
} EngineMsg8;

typedef struct {
    s32 f00;
    u8 pad04[0xC];
    s32 f10;
    s32 f14;
} HalTimer;

extern u8 func_80001d80(void);
extern void func_800086e8(void);
extern void func_80008890(void *);
extern void func_80016340(void);
extern u32 func_8001649c(u8);
extern void func_800166e8(void);
extern void func_80016704(void);
extern void func_800167b8(void);
extern void func_80016808(void);
extern u8 func_800168cc(void);
extern void func_8001e2fc(void);
extern s32 func_8001e340(void);
extern void osDpGetCounters(u32 *);
extern void osDpSetStatus(u32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void func_8002cc30(void);
extern u8 func_8007a010[];
extern u8 func_8007a0e0[];

extern u32 D_8002e750;
extern u32 D_8002e754;
extern ViLatchCfg D_8002e758;
extern u16 D_800ff18c;
extern Gfx *D_800ffb40[];
extern u16 D_800ffbc4;
extern u16 D_800ffbc6;
extern Gfx *D_800ffc00[];
extern void *D_800ffc80[];
extern EngineMsg8 D_801046d0;
extern VtxCacheSlot D_80104e30[32];
extern u8 D_80105eb2;
extern s32 D_80107fb8[2];
extern s32 ai_done_response_ring;
extern u32 D_8010c0b0;
extern s32 D_8010c3e0;
extern s32 D_8010c410;
extern HalCtx D_8010c430;
extern HalTimer D_8010c4e8;
extern s32 D_8010c4f8;
extern s32 D_8010c50c;
extern u32 D_8010c518;
extern u32 D_8010f844;
extern u32 D_8010f84c;
extern s32 D_8011aad8;

s32 func_8000a3a8(void) {
    u32 counters[4];
    s32 i;
    u8 hadRdp;

    D_8010c50c = func_8001e340();
    if (D_8010c430.f66 != 0) {
        osRecvMesg(&D_8010c410, NULL, 1);
        func_800166e8();
    }
    func_800167b8();
    func_800086e8();
    for (i = 0; i < D_800ffbc4; i++) {
        func_80008890(D_800ffc80[i]);
    }

    hadRdp = D_8010c430.f65;
    if (D_80107fb8[D_8010c430.parity] != 0) {
        u32 fb = func_8001649c(1);
        if (fb != 0) {
            u8 field = func_800168cc();
            u32 seg;
            s32 j;
            for (j = 0; j < D_800ffbc6; j++) {
                D_800ffc00[j]->w1 = fb;
            }
            seg = field ? 0x02000000 : 0x03000000;
            for (j = 0; j < D_800ff18c; j++) {
                D_800ffb40[j]->w1 &= 0xFCFFFFFF;
                D_800ffb40[j]->w1 |= seg;
            }
            func_8002cc30();
            D_8002e758.ucode_boot = (u32)func_8007a010;
            D_8002e758.ucode_boot_size = (u32)func_8007a0e0 - (u32)func_8007a010;
            D_8002e758.data_size = 0;
            D_8002e758.data_ptr = D_8010c0b0 - 8;
            D_8002e758.ucode = D_8002e750;
            D_8002e758.ucode_data = D_8002e754;
            D_8010c430.f66 = 1;
            D_8010c430.f65 = 1;
            D_801046d0.kind = 1;
            D_801046d0.ptr = &D_8002e758;
            osSendMesg(&ai_done_response_ring, &D_801046d0, 0);
            if (hadRdp != 0) {
                osRecvMesg(&D_8010c3e0, NULL, 1);
                func_80016704();
            }
            osDpGetCounters(counters);
            D_8010c518 = (u32)((f64)(f32)counters[1] * 0.77034);
            D_8010f84c = (u32)((f64)(f32)counters[2] * 0.77034) - D_8010c518;
            D_8010f844 = (u32)((f64)(f32)counters[3] * 0.77034);
            osDpSetStatus(0x1C0);
            func_80016340();
            if (D_8010c4e8.f10 == -1) {
                D_8010c4e8.f14 = 0;
            } else {
                D_8010c4e8.f14 = D_8011aad8 - D_8010c4e8.f10;
            }
            D_8010c4f8 = D_8011aad8;
        } else {
            if (hadRdp != 0) {
                osRecvMesg(&D_8010c3e0, NULL, 1);
                func_80016704();
            }
            osDpGetCounters(counters);
            D_8010c518 = (u32)((f64)(f32)counters[1] * 0.77034);
            D_8010f84c = (u32)((f64)(f32)counters[2] * 0.77034) - D_8010c518;
            D_8010f844 = (u32)((f64)(f32)counters[3] * 0.77034);
            func_80016340();
            func_80016808();
        }
    } else {
        D_8010c430.f65 = 0;
        D_8010c430.f66 = 0;
        func_80016340();
    }

    while (func_80001d80() != 0) {
    }
    D_8010c430.frameCount++;
    D_8010c430.parity ^= 1;
    D_80104e30[D_80105eb2++].stamp = 0;
    if (D_80105eb2 == 0x20) {
        D_80105eb2 = 0;
    }
    func_8001e2fc();
    return 1;
}

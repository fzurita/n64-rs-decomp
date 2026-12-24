typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x65];
    u8 f65;
    u8 f66;
    u8 pad67[0x29];
    volatile u8 f90;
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

extern u32 func_8001649c(u8);
extern void func_80012ce0(u32, u8);
extern void func_80012d80(void);
extern void func_8002cc30(void);
extern void osDpSetStatus(u32);
extern s32 osSendMesg(void *, void *, s32);
extern u8 func_8007a010[];
extern u8 func_8007a0e0[];

extern HalCtx D_8010c430;
extern volatile u8 D_8011a92c;
extern ViLatchCfg D_8002e758;
extern u32 D_8010c0b0;
extern u32 D_8002e750;
extern u32 D_8002e754;
extern s32 ai_done_response_ring;
extern EngineMsg8 D_8011a8e0;

void func_800165e0(void) {
    if (D_8010c430.f90 != 0) {
        u32 slot = func_8001649c(1);
        if (slot != 0) {
            D_8010c430.f90 = 0;
            func_80012ce0(slot, D_8011a92c ^ 1);
            func_80012d80();
            func_8002cc30();
            D_8002e758.ucode_boot = (u32)func_8007a010;
            D_8002e758.ucode_boot_size = (u32)func_8007a0e0 - (u32)func_8007a010;
            D_8002e758.data_size = 0;
            D_8002e758.data_ptr = D_8010c0b0 - 8;
            D_8002e758.ucode = D_8002e750;
            D_8002e758.ucode_data = D_8002e754;
            osDpSetStatus(0x1C0);
            D_8010c430.f66 = 1;
            D_8010c430.f65 = 1;
            D_8011a8e0.kind = 1;
            D_8011a8e0.ptr = &D_8002e758;
            osSendMesg(&ai_done_response_ring, &D_8011a8e0, 0);
        }
    }
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int s32;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u32 addrs[3];
    u16 counters[3];
    u8 states[3];
    u8 count;
} FrameRecTbl;

extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern FrameRecTbl D_8011aa98;
extern volatile u8 D_8002e798;
extern s32 D_8011a8f0;

u32 func_80016c20(void) {
    while (1) {
        s32 i;
        for (i = 0; i < D_8011aa98.count; i++) {
            if (D_8011aa98.states[i] == 0) {
                return D_8011aa98.addrs[i];
            }
        }
        D_8002e798 = 1;
        osRecvMesg(&D_8011a8f0, NULL, 1);
        D_8002e798 = 0;
        osYieldThread();
    }
}

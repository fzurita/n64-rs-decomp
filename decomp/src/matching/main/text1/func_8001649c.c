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
    void *fb[3];
    u16 f0C[3];
    u8 state[3];
    u8 numBufs;
    u8 f16;
    u8 f17;
    u8 pad18[0x10];
    s32 f28[3];
    s32 f34[3];
} FbMgr;

extern void func_80002d40(void);
extern s32 osRecvMesg(void *, void *, s32);
extern void osYieldThread(void);
extern volatile u8 D_8002e798;
extern s32 D_8010c430[];
extern s32 D_8011a8f0;
extern FbMgr D_8011aa98;

void *func_8001649c(u8 mode) {
    u8 first = 1;
    s32 i;

    do {
        for (i = 0; i < D_8011aa98.numBufs; i++) {
            if (D_8011aa98.state[i] == 0) {
                D_8011aa98.state[i] = 1;
                D_8011aa98.f28[i] = D_8010c430[0x58 / 4];
                func_80002d40();
                return D_8011aa98.fb[i];
            }
        }
        if (mode == 1) {
            break;
        }
        switch (mode) {
            case 0:
                D_8002e798 = 1;
                osRecvMesg(&D_8011a8f0, NULL, 1);
                D_8002e798 = 0;
                osYieldThread();
                break;
            case 2:
                if (!first) {
                    D_8002e798 = 0;
                    osYieldThread();
                }
                D_8002e798 = 1;
                osRecvMesg(&D_8011a8f0, NULL, 1);
                break;
        }
        first = 0;
    } while (1);
    return NULL;
}

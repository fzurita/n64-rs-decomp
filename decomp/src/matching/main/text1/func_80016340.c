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

extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern void osViSwapBuffer(void *);
extern s32 D_8011a910;
extern s32 D_8011a934;
extern FbMgr D_8011aa98;

void func_80016340(void) {
    s32 i, j;
    osRecvMesg(&D_8011a910, NULL, 1);
    for (i = 0; i < D_8011aa98.numBufs; i++) {
        if (D_8011aa98.state[i] == 2) {
            s32 m1 = -1; s32 v = D_8011a934; if (v == m1) v = 0; D_8011aa98.f34[i] = v;
            for (j = 0; j < D_8011aa98.numBufs; j++) {
                if (D_8011aa98.state[j] == 4) {
                    D_8011aa98.state[i] = 3;
                    D_8011aa98.f0C[i] = 0;
                    goto done;
                }
            }
            for (j = 0; j < D_8011aa98.numBufs; j++) {
                if (D_8011aa98.state[j] == 5) {
                    if (D_8011aa98.f16 < D_8011aa98.f17 - 1) {
                        D_8011aa98.state[i] = 3;
                        D_8011aa98.f0C[i] = 0;
                        goto done;
                    }
                    break;
                }
            }
            osViSwapBuffer(D_8011aa98.fb[i]);
            D_8011aa98.state[i] = 4;
            break;
        }
    }
done:
    osSendMesg(&D_8011a910, NULL, 0);
}

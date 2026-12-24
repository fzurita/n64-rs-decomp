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

typedef struct HalCtx {
    u8 pad0[0x2A];
    u8 f2a;
    u8 pad2b;
    u8 f2c;
    u8 f2d;
    u8 f2e;
    u8 f2f;
    u8 f30;
} HalCtx;
typedef struct FbModeBlock {
    u32 words[0x14];
} FbModeBlock;
extern void osViSetMode(void *);
extern void osViSetSpecialFeatures(u32);
extern HalCtx D_8010c430;
extern FbModeBlock D_8011a950[2];
extern FbModeBlock D_8011a9f0;
extern FbModeBlock D_8011aa40;
extern volatile u32 D_8011aa90;
extern volatile u32 D_8011aa94;
void func_800160c0(void) {
    if (D_8011aa94 & 1) {
        D_8010c430.f2a = 0;
    }
    if (D_8011aa94 & 8) {
        D_8010c430.f2d = 0;
    }
    if (D_8011aa90 & 1) {
        D_8010c430.f2a = 1;
    }
    if (D_8011aa90 & 8) {
        D_8010c430.f2d = 1;
    }
    if ((D_8011aa94 | D_8011aa90) & 9) {
        FbModeBlock *blk;
        if (D_8010c430.f2d == 0 || D_8010c430.f2c != 0) {
            blk = (D_8010c430.f2a != 0) ? &D_8011a950[0] : &D_8011a950[1];
        } else {
            blk = (D_8010c430.f2a != 0) ? &D_8011a9f0 : &D_8011aa40;
        }
        osViSetMode(blk);
        if (!((D_8011aa90 | D_8011aa94) & 2)) {
            osViSetSpecialFeatures((D_8010c430.f30 != 0) ? 1 : 2);
        }
        if (!((D_8011aa90 | D_8011aa94) & 4)) {
            osViSetSpecialFeatures((D_8010c430.f2e != 0) ? 0x40 : 0x80);
        }
        if (!((D_8011aa90 | D_8011aa94) & 0x10)) {
            osViSetSpecialFeatures((D_8010c430.f2f != 0) ? 0x10 : 0x20);
        }
    }
    if (D_8011aa94 & 2) {
        osViSetSpecialFeatures(2);
        D_8010c430.f30 = 0;
    }
    if (D_8011aa94 & 4) {
        osViSetSpecialFeatures(0x80);
        D_8010c430.f2e = 0;
    }
    if (D_8011aa94 & 0x10) {
        osViSetSpecialFeatures(0x20);
        D_8010c430.f2f = 0;
    }
    if (D_8011aa90 & 2) {
        osViSetSpecialFeatures(1);
        D_8010c430.f30 = 1;
    }
    if (D_8011aa90 & 4) {
        osViSetSpecialFeatures(0x40);
        D_8010c430.f2e = 1;
    }
    if (D_8011aa90 & 0x10) {
        osViSetSpecialFeatures(0x10);
        D_8010c430.f2f = 1;
    }
    D_8011aa94 = 0;
    D_8011aa90 = 0;
}

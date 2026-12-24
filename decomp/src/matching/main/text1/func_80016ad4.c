typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct {
    u8 pad0[0x63];
    volatile u8 f63;
    u8 pad64;
    u8 f65;
} HalCtx;

extern void osCreateMesgQueue(void *, void *, s32);
extern void osSetEventMesg(s32, void *, s32);
extern s32 osRecvMesg(void *, void *, s32);
extern s32 osSendMesg(void *, void *, s32);
extern u64 osGetTime(void);
extern u32 func_8001e340(void);

extern s32 D_8010bff8;
extern s32 D_8010c428;
extern s32 D_8010c3e0;
extern s32 D_8010f85c;
extern u32 D_8011a930;
extern u32 D_8011a934;
extern u32 D_8011aae4;
extern HalCtx D_8010c430;

void func_80016ad4(void) {
    osCreateMesgQueue(&D_8010bff8, &D_8010c428, 1);
    osSetEventMesg(9, &D_8010bff8, 0);
    osCreateMesgQueue(&D_8010c3e0, &D_8010f85c, 1);
    while (1) {
        osRecvMesg(&D_8010bff8, NULL, 1);
        D_8011a934 = (u32)osGetTime() - D_8011a930;
        D_8011aae4 = func_8001e340();
        if (D_8010c430.f65 != 0) {
            osSendMesg(&D_8010c3e0, NULL, 0);
        }
        D_8010c430.f63 = 0;
    }
}

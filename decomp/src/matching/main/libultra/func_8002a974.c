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

extern s32 osCreateMesgQueue();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern s32 D_80030110;
extern s32 D_80120360;
extern s32 D_80120368;
void func_8002a974(void) {
    s32 sp10;

    if (D_80030110 == 0) {
        D_80030110 = 1;
        osCreateMesgQueue(&D_80120368, &D_80120360, 1);
        osSendMesg(&D_80120368, 0, 0);
    }
    osRecvMesg(&D_80120368, &sp10, 1);
}

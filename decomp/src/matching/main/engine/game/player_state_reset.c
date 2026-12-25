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
    u8 active;
    u8 pad1[0x253];
    f32 orient[12];
    u8 pad284[0x14];
    s32 timer;
    s32 timer2;
} Player_8004cdf0;
extern void hal_MtxIdentity(void *);
extern u8 D_801288c4;
extern Player_8004cdf0 D_80128988[1];
extern u8 D_80129408;
extern u8 D_80129409;
extern u8 D_80129460;
extern u8 D_801294f4;
extern u8 D_801294f5;
extern u8 D_801294f7;
void GameLoop_ResetPlayerState(void) {
    s32 i;
    for (i = 0; i < 1; i++) {
        hal_MtxIdentity(D_80128988[i].orient);
        D_80128988[i].active = 0;
        D_80128988[i].timer = 0;
        D_80128988[i].timer2 = 0;
    }
    D_80128988[0].active = 1;
    D_801288c4 = 0;
    D_80129460 = 0;
    D_801294f5 = 0;
    D_80129408 = 0;
    D_80129409 = 0;
    D_801294f7 = 0;
    D_801294f4 = 0;
}

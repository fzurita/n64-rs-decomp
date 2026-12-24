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

extern s32 pad_pak_eeprom_reset_all_channels();
extern void func_80005700();
extern s32 osCreateMesgQueue();
extern s32 osRecvMesg();
extern void osSetEventMesg();
extern s32 osViBlack();
extern s32 osViSetMode();
extern s32 osTvType;
extern s32 D_800302e0;
extern s32 D_80030740;
extern s32 D_80030ba0;
extern s32 D_800ff188;
extern s32 D_800ffbc8;
extern u8 D_8010c0bc;
s32 func_80001d90(void) {
    osCreateMesgQueue(&D_800ffbc8, &D_800ff188, 1);
    osSetEventMesg(0xE, &D_800ffbc8, 0);
    osRecvMesg(&D_800ffbc8, 0, 1);
    D_8010c0bc = 1;
    switch (osTvType) {
    case 0:
        osViSetMode(&D_80030740);
        break;
    case 1:
        osViSetMode(&D_800302e0);
        break;
    case 2:
        osViSetMode(&D_80030ba0);
        break;
    }
    osViBlack(1);
    func_80005700();
    pad_pak_eeprom_reset_all_channels();
    while (1) {
    }
    return 0;
}
